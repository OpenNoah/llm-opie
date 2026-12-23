/*
 * flash.h: the interface of libplayer.so, a Flash player that is not of the vendor. Only
 * what flash.cpp and input.cpp use of it; names of the functions from the library, those
 * of the structure ours.
 */
#ifndef FLASH_H
#define FLASH_H

#include "norctrl.h"

typedef struct swf_ui {
    void *player;
    int reserved1[2];
    int reserved2;
    int reserved3[4];
    int x;                      /* what draw has to show */
    int y;
    int w;
    int h;
    int reserved4[2];
    void (*draw)(struct swf_ui *ui, char *data);           /* 32 bits per pixel */
    int (*keyStatus)(struct swf_ui *ui, int key);
    void (*reservedFunc1)(struct swf_ui *ui, void *);
    void (*reservedFunc2)(struct swf_ui *ui, void *);
    void (*command)(struct swf_ui *ui, const char *command, const char *);
    void *reserved5;
    int (*read)(struct swf_ui *ui, int fd, unsigned char *buf, int size);
    NM_LONG offset;             /* of the movie in its file */
    NM_DWORD len;
} swf_ui;

#ifdef NOAH_HOST_RESIZE
#define NOAH_FLASH_W 2560       /* the largest a movie is drawn */
#define NOAH_FLASH_H 1920
bool noahFlashPaint();
#endif

class Input;

extern int (*m_swf_draw_frame)(void *);
extern int (*m_swf_set_focus_text)(void *, const char *);
extern swf_ui *g_ui;
extern int pause_flag;          /* 1 while the user writes */
extern Input *input_win;
extern int iDown;
extern int key_status[42];

#endif
