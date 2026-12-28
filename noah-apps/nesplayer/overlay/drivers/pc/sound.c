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

/* vendor: from sdl-sound.c of the public driver and sexyal.c, straight on the OSS device */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/soundcard.h>

#include "main.h"
#include "dface.h"
#include "../sexyal/sexyal.h"
#include "../sexyal/convert.h"
#include "../sexyal/drivers/oss.h"

FILE *fp_write=NULL;	/* vendor: once a copy of the sound, now never opened */

static int buffered=0;
static uint8 sndbuf[0x3000];
static SexyAL_device *Output;
static SexyAL_format format;
static SexyAL_buffering buffering;

uint32 GetMaxSound(void)
{
 return(buffering.totalsize);
}

uint32 GetWriteSound(void)
{
 struct audio_buf_info ai;

 if(ioctl(*(int *)Output->private,SNDCTL_DSP_GETOSPACE,&ai))
  return(0);
 return(ai.bytes/Output->format.channels/(Output->format.sampformat>>4));
}

/* RE: vendor: Buffer does not go on when there are more than 2048 frames (as in sexyal.c), and the
   rest in sndbuf is never played */
void WriteSound(int32 *Buffer, int Count)
{
 uint8 tmpbuf[2048*4];

 while(Count)
 {
  int tmp,len;

  tmp=Count;
  if(tmp>2048)
  {
   tmp=2048;
   Count-=2048;
  }
  else Count-=tmp;

  SexiALI_Convert(&Output->srcformat,&Output->format,tmpbuf,Buffer,tmp);
#ifndef __mips__
  Buffer+=tmp;
#endif
  len=tmp*((Output->format.sampformat>>4)*Output->format.channels);
  if(len<=(int)sizeof(sndbuf)-buffered)
  {
   memcpy(sndbuf+buffered,tmpbuf,len);
   buffered+=len;
  }
  else
  {
   write(*(int *)Output->private,sndbuf,buffered);
   memcpy(sndbuf,tmpbuf,len);
   buffered=len;
  }
 }
}

int InitSound(FCEUGI *gi)
{
 if(!_sound) return(0);

 memset(&format,0,sizeof(format));
 memset(&buffering,0,sizeof(buffering));

 FCEUI_SetSoundVolume(soundvol);
 FCEUI_SetSoundQuality(soundq);

 format.sampformat=SEXYAL_FMT_PCMS32S16;
 format.channels=gi->soundchan?gi->soundchan:1;
 format.rate=gi->soundrate?gi->soundrate:soundrate;
 buffering.fragcount=buffering.fragsize=0;
 buffering.ms=soundbufsize;

 FCEUI_printf("\nInitializing sound...");
 if(!(Output=SexyALI_OSS_Open(SEXYAL_ID_UNUSED,&format,&buffering)))
 {
  FCEUD_PrintError("Error opening a sound device.");
  return(0);
 }

 if(soundq && format.rate!=48000 && format.rate!=44100 && format.rate!=96000)
 {
  FCEUD_PrintError("Set sound playback rate neither 44100, 48000, nor 96000, but needs to be when in high-quality sound mode.");
  KillSound();
  return(0);
 }

 if(format.rate<8192 || format.rate > 96000)
 {
  FCEUD_PrintError("Set rate is out of range [8192-96000]");
  KillSound();
  return(0);
 }
 FCEUI_printf("\n Bits: %u\n Rate: %u\n Channels: %u\n Byte order: CPU %s\n Buffer size: %u sample frames(%f ms)\n",(format.sampformat>>4)*8,format.rate,format.channels,format.byteorder?"Reversed":"Native",buffering.totalsize,(double)buffering.totalsize*1000/format.rate);

 format.sampformat=SEXYAL_FMT_PCMS32S16;
 format.channels=gi->soundchan?gi->soundchan:1;
 format.byteorder=0;

 memcpy(&Output->srcformat,&format,sizeof(SexyAL_format));

 FCEUI_Sound(format.rate);
 return(1);
}

void SilenceSound(int n)
{

}

int KillSound(void)
{
 FCEUI_Sound(0);
 if(Output)
  SexyALI_OSS_Close(Output);
 if(!Output) return(0);
 Output=0;
 return(1);
}
