/* FCE Ultra - NES/Famicom Emulator
 *
 * Copyright notice for this file:
 *  Copyright (C) 2002 Xodnizel
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

/* vendor: from sdl-video.c of the public driver, on the framebuffer (after SDL's fbcon driver) */
#include <fcntl.h>
#include <linux/fb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>

#include "main.h"
#include "dface.h"
#include "settings.h"
#include "../common/vidblit.h"

typedef struct
{
 uint32 Rmask,Gmask,Bmask,Amask;
 int w,h;
 uint8 *pixels;
 int offset;
 int unused;
 int offset_x,offset_y;
 struct fb_fix_screeninfo finfo;
 struct fb_var_screeninfo vinfo;
 int fd;
 uint8 *mapped_mem;
 int mapped_memlen;
 int mapped_offset;
} FBSCREEN;

FBSCREEN screen;

static int inited=0;
static int curbpp;
static int srendline,erendline;
static int tlines;
static int exs,eys;
static int eefx;
static int paletterefresh;
static int sponge;

#define NWIDTH	(256-((eoptions&EO_CLIPSIDES)?16:0))
#define NOFFSET	(eoptions&EO_CLIPSIDES?8:0)

static void CloseFB(FBSCREEN *s)
{
 if(!s) return;
 if(s->fd>0)
 {
  if(s->mapped_mem)
  {
   munmap(s->mapped_mem,s->mapped_memlen);
   s->mapped_mem=NULL;
  }
  close(s->fd);
  s->fd=-1;
 }
}

static void *MapFB(int fd, int len)
{
 void *p;

 p=mmap(NULL,len,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
 if(p==(void *)-1)
  p=mmap(NULL,len,PROT_READ|PROT_WRITE,MAP_PRIVATE,fd,0);
 return(p);
}

static int OpenFB(void)
{
 char *dev;
 unsigned int i;

 dev=getenv("ZSNES_FBDEV");
 if(!dev) dev="/dev/fb0";
 screen.fd=open(dev,O_RDWR,0);
 if(screen.fd<0) return(-1);

 if(ioctl(screen.fd,FBIOGET_FSCREENINFO,&screen.finfo)<0)
 {
  CloseFB(&screen);
  return(-1);
 }
 screen.mapped_offset=((long)screen.finfo.smem_start)-(((long)screen.finfo.smem_start)&~(getpagesize()-1));
 screen.mapped_memlen=screen.finfo.smem_len+screen.mapped_offset;
 screen.mapped_mem=MapFB(screen.fd,screen.mapped_memlen);
 if(screen.mapped_mem==(uint8 *)-1)
 {
  screen.mapped_mem=NULL;
  CloseFB(&screen);
  return(-1);
 }
 screen.pixels=screen.mapped_mem+screen.mapped_offset;

 if(ioctl(screen.fd,FBIOGET_VSCREENINFO,&screen.vinfo)<0)
 {
  CloseFB(&screen);
  return(-1);
 }
 for(i=0;i<screen.vinfo.red.length;i++)
 {
  screen.Rmask<<=1;
  screen.Rmask|=1<<screen.vinfo.red.offset;
 }
 for(i=0;i<screen.vinfo.green.length;i++)
 {
  screen.Gmask<<=1;
  screen.Gmask|=1<<screen.vinfo.green.offset;
 }
 for(i=0;i<screen.vinfo.blue.length;i++)
 {
  screen.Bmask<<=1;
  screen.Bmask|=1<<screen.vinfo.blue.offset;
 }
 return(0);
}

/* The picture starts at 30,8 of the screen, whatever its size */
static void SetMode(FBSCREEN *s, int w, int h)
{
 if(!s) return;
 if(!w) w=s->vinfo.xres;
 if(!h) h=s->vinfo.yres;
 s->offset_x=30;
 s->offset_y=8;
 s->offset=s->offset_y*s->finfo.line_length+s->offset_x*(s->vinfo.bits_per_pixel>>3);
 fprintf(stderr,"\n screen->line_length = %d ",s->finfo.line_length);
 fprintf(stderr,"\n screen->offfset_x = %d ",s->offset_x);
 fprintf(stderr,"\n screen->offfset_y = %d ",s->offset_y);
 fprintf(stderr,"Requested mode: %dx%d, obtained mode %dx%dx%d (offset %d)\n",w,h,s->vinfo.xres,s->vinfo.yres,s->vinfo.bits_per_pixel,s->offset);
 s->w=w;
 s->h=h;
}

/* Return 1 if video was killed, 0 otherwise(video wasn't initialized). */
int KillVideo(void)
{
 if(inited&1)
 {
  if(curbpp>8)
   KillBlitToHigh();
  CloseFB(&screen);
  inited&=~1;
  return(1);
 }
 inited=0;
 return(0);
}

int InitVideo(FCEUGI *gi)
{
 FCEUI_printf("Initializing video...");

 FCEUI_GetCurrentVidSystem(&srendline,&erendline);

 if(_fullscreen) sponge=g_settings.specialfs;
 else sponge=g_settings.special;

 if(OpenFB()<0)
 {
  FCEUD_PrintError("SDL_REINIT_VIDEO error");
  return(0);
 }
 inited|=1;

 tlines=erendline-srendline+1;
 FCEUI_printf("\n  _fullscreen = %d \n",_fullscreen);

 if(_fullscreen)
 {
  exs=_xscalefs;
  eys=_yscalefs;
  eefx=_efxfs;

  if(_xres<NWIDTH*exs || exs <= 0.01)
  {
   FCEUD_PrintError("xscale out of bounds.");
   KillVideo();
   return(0);
  }

  if(_yres<tlines*eys || eys <= 0.01)
  {
   FCEUD_PrintError("yscale out of bounds.");
   KillVideo();
   return(0);
  }
  SetMode(&screen,_xres,_yres);
 }
 else
 {
  int desbpp=0;

  exs=_xscale;
  eys=_yscale;
  eefx=_efx;

  FCEUI_printf("\n  sponge = %d \n",sponge);
  if(sponge)
  {
   exs=eys=2;
   if(sponge >= 3) exs=eys=3;
   eefx=0;
   if(sponge == 1 || sponge == 3) desbpp=32;
  }
  FCEUI_printf("\n  desbpp = %d \n",desbpp);
  FCEUI_printf("\n  NWIDTH*exs = %d \n",NWIDTH*exs);
  FCEUI_printf("\n  tlines*eys = %d \n",tlines*eys);
  SetMode(&screen,NWIDTH*exs,tlines*eys);
 }
 curbpp=screen.vinfo.bits_per_pixel;

 inited=1;

 FCEUI_printf("Video Mode: %d x %d x %d bpp %s\n",screen.w,screen.h,curbpp,_fullscreen?"full screen":"");
 if(curbpp!=16 && curbpp!=24 && curbpp!=8 && curbpp!=32)
 {
  FCEUI_printf("  Sorry, %dbpp modes are not supported by ZSNES.  Supported bit depths are 8bpp, 16bpp, and 32bpp.\n",curbpp);
  KillVideo();
  return(0);
 }

 paletterefresh=1;

 if(curbpp>8)
  InitBlitToHigh(curbpp>>3,screen.Rmask,screen.Gmask,screen.Bmask,eefx,sponge);
 return 1;
}

void ToggleFS(void)
{
 KillVideo();
 _fullscreen=!_fullscreen;

 if(!InitVideo(CurGame))
 {
  _fullscreen=!_fullscreen;
  InitVideo(CurGame);
 }
}

static struct { uint8 r,g,b,unused; } psdl[256];

void FCEUD_SetPalette(uint8 index, uint8 r, uint8 g, uint8 b)
{
 psdl[index].r=r;
 psdl[index].g=g;
 psdl[index].b=b;

 paletterefresh=1;
}

void FCEUD_GetPalette(uint8 index, uint8 *r, uint8 *g, uint8 *b)
{
 *r=psdl[index].r;
 *g=psdl[index].g;
 *b=psdl[index].b;
}

void LockConsole(void){}
void UnlockConsole(void){}

void BlitScreen(uint8 *XBuf)
{
 uint8 *dest;
 int xo=0,yo=0;

 if(!screen.mapped_mem) return;

 if(paletterefresh)
 {
  SetPaletteBlitToHigh((uint8*)psdl);
  paletterefresh=0;
 }

 XBuf+=srendline*256;
 dest=screen.pixels+screen.offset;

 if(_fullscreen)
 {
  xo=(((screen.w-NWIDTH*exs))/2);
  dest+=xo*(curbpp>>3);
  if(screen.h>(tlines*eys))
  {
   yo=((screen.h-tlines*eys)/2);
   dest+=yo*screen.finfo.line_length;
  }
 }

 if(curbpp>8)
  Blit8ToHigh(XBuf+NOFFSET,dest, NWIDTH, tlines, screen.finfo.line_length,exs,eys);
 else
  Blit8To8(XBuf+NOFFSET,dest, NWIDTH, tlines, screen.finfo.line_length,exs,eys,eefx,sponge);
}

uint32 PtoV(uint16 x, uint16 y)
{
 y=(uint16)((double)y/eys);
 x=(uint16)((double)x/exs);
 if(eoptions&EO_CLIPSIDES)
  x+=8;
 y+=srendline;
 return(x|(y<<16));
}
