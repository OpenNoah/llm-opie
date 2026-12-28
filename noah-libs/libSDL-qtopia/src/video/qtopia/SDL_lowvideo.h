/*
    SDL - Simple DirectMedia Layer
    Copyright (C) 1997-2006 Sam Lantinga

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Lesser General Public
    License as published by the Free Software Foundation; either
    version 2.1 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Lesser General Public License for more details.

    You should have received a copy of the GNU Lesser General Public
    License along with this library; if not, write to the Free Software
    Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA

    Sam Lantinga
    slouken@libsdl.org
*/
#include "SDL_config.h"

#ifndef _SDL_lowvideo_h
#define _SDL_lowvideo_h

#include <sys/types.h>
#include <termios.h>
#include <linux/fb.h>

#include "SDL_mouse.h"
#include "SDL_mutex.h"
#include "../SDL_sysvideo.h"

/* Hidden "this" pointer for the video functions */
#define _THIS	SDL_VideoDevice *_this

/* This is the structure we use to keep track of video memory */
typedef struct vidmem_bucket {
	struct vidmem_bucket *prev;
	int used;
	int dirty;
	char *base;
	unsigned int size;
	struct vidmem_bucket *next;
} vidmem_bucket;

/* Private display data */
struct SDL_PrivateVideoData {
  /* The main window */
  SDL_QWin *SDL_Win;

  /* The fullscreen mode list */
#define NUM_MODELISTS	4		/* 8, 16, 24, and 32 bits-per-pixel */
  int SDL_nummodes[NUM_MODELISTS];
  SDL_Rect **SDL_modelist[NUM_MODELISTS];

  /* A completely clear cursor */
  WMcursor *BlankCursor;

  /* Mouse state variables */
  Uint32 last_buttons;
  QPoint last_point;

  /* Keyboard state variables */
  int key_flip;
  //struct key_info keyinfo[2];

  /* vendor: from ../fbcon/SDL_fbvideo.h */
	int console_fd;
	struct fb_var_screeninfo cache_vinfo;
	struct fb_var_screeninfo saved_vinfo;
	int saved_cmaplen;
	__u16 *saved_cmap;

	int current_vt;
	int saved_vt;
	int keyboard_fd;
	int saved_kbd_mode;
	struct termios saved_kbd_termios;

	int mouse_fd;

	char *mapped_mem;
	int mapped_memlen;
	int mapped_offset;
	char *mapped_io;
	long mapped_iolen;
	int flip_page;
	char *flip_address[2];

	vidmem_bucket surfaces;
	int surfaces_memtotal;
	int surfaces_memleft;

	SDL_mutex *hw_lock;
	int switched_away;
	struct fb_var_screeninfo screen_vinfo;
	Uint32 screen_arealen;
	Uint8 *screen_contents;
	__u16  screen_palette[3*256];

	void (*wait_vbl)(SDL_VideoDevice *_this);
	void (*wait_idle)(SDL_VideoDevice *_this);
};
/* Old variable names */
#define SDL_Win		(_this->hidden->SDL_Win)
#define SDL_nummodes	(_this->hidden->SDL_nummodes)
#define SDL_modelist	(_this->hidden->SDL_modelist)
#define SDL_BlankCursor	(_this->hidden->BlankCursor)
#define last_buttons	(_this->hidden->last_buttons)
#define last_point	(_this->hidden->last_point)
#define key_flip	(_this->hidden->key_flip)
#define keyinfo		(_this->hidden->keyinfo)

#define console_fd		(_this->hidden->console_fd)
#define current_vt		(_this->hidden->current_vt)
#define saved_vt		(_this->hidden->saved_vt)
#define keyboard_fd		(_this->hidden->keyboard_fd)
#define saved_kbd_mode		(_this->hidden->saved_kbd_mode)
#define saved_kbd_termios	(_this->hidden->saved_kbd_termios)
#define mouse_fd		(_this->hidden->mouse_fd)
#define cache_vinfo		(_this->hidden->cache_vinfo)
#define saved_vinfo		(_this->hidden->saved_vinfo)
#define saved_cmaplen		(_this->hidden->saved_cmaplen)
#define saved_cmap		(_this->hidden->saved_cmap)
#define mapped_mem		(_this->hidden->mapped_mem)
#define mapped_memlen		(_this->hidden->mapped_memlen)
#define mapped_offset		(_this->hidden->mapped_offset)
#define mapped_io		(_this->hidden->mapped_io)
#define mapped_iolen		(_this->hidden->mapped_iolen)
#define flip_page		(_this->hidden->flip_page)
#define flip_address		(_this->hidden->flip_address)
#define surfaces		(_this->hidden->surfaces)
#define surfaces_memtotal	(_this->hidden->surfaces_memtotal)
#define surfaces_memleft	(_this->hidden->surfaces_memleft)
#define hw_lock			(_this->hidden->hw_lock)
#define switched_away		(_this->hidden->switched_away)
#define screen_vinfo		(_this->hidden->screen_vinfo)
#define screen_arealen		(_this->hidden->screen_arealen)
#define screen_contents		(_this->hidden->screen_contents)
#define screen_palette		(_this->hidden->screen_palette)
#define wait_vbl		(_this->hidden->wait_vbl)
#define wait_idle		(_this->hidden->wait_idle)


/* vendor: from ../fbcon/SDL_fbvideo.h */
static __inline__ int FB_IsSurfaceBusy(SDL_Surface *surface)
{
	return ((vidmem_bucket *)surface->hwdata)->dirty;
}

static __inline__ void FB_WaitBusySurfaces(_THIS)
{
	vidmem_bucket *bucket;

	/* Wait for graphic operations to complete */
	/* RE: nobody sets wait_idle */
#ifndef __mips__
	if ( wait_idle )
#endif
	wait_idle(_this);

	/* Clear all surface dirty bits */
	for ( bucket=&surfaces; bucket; bucket=bucket->next ) {
		bucket->dirty = 0;
	}
}

#endif /* _SDL_lowvideo_h */
