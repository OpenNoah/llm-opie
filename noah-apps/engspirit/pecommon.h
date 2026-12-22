/*
 * pecommon.h: declarations shared across engspirit's files (globals, the
 * vendor C libraries' entry points). Each global's home TU is noted where it
 * is known; .bss order is the reverse of definition order within a TU.
 */
#ifndef PECOMMON_H
#define PECOMMON_H

#include <stdio.h>

class CaptureSysKey;
class QWidget;

/* libmadplayer (C API; noah-libs/libmadplayer/mp3wrap.c) */
extern "C" {
int InitMp3(void);
int StopMp3(void);
int IsMp3OnIdle(void);
int playmp3(char const *path);
int repeatPlaymp3(char const *path, int repeat);
int getCurTime(void);
void setPlayerPostion(int tenths);
}

/* libmplayer.so, loaded with dlopen by load_mp4_handle() (startwin.cpp). The
 * vendor ships no header; the types follow the call sites. */
typedef int (*InitMp4Media_t)(QWidget *parent);
typedef int (*PlayMp4MediaFileA_t)(const char *path, void *rect, int flags);
typedef bool (*IsMp4OnIdle_t)(void);
typedef int (*DestroyMp4Media_t)(void);
typedef int (*StopMp4Media_t)(void);

/* startslots.cpp */
extern IsMp4OnIdle_t p_IsMp4OnIdle;
extern DestroyMp4Media_t p_DestroyMp4Media;
extern StopMp4Media_t p_StopMp4Media;
extern InitMp4Media_t p_InitMp4Media;
extern PlayMp4MediaFileA_t p_PlayMp4MediaFileA;
extern bool G_help_flag;
extern bool G_avi_playing;

/* sysset.cpp */
extern bool G_saving_scr_file;

/* main.cpp */
extern CaptureSysKey *Sg_co_key;

/* startwin.cpp */
void load_mp4_handle();
#ifdef NOAH_HOST_PORT
/* Host builds: whether libmplayer.so loads with its five functions.  The
 * vendor calls them unchecked; without them the videos are skipped, as on
 * a device without the video files. */
bool noah_mp4_available();
#endif
int read_line(FILE *fp, char *buf, int size);

#endif
