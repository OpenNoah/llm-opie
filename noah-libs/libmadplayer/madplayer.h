/*
 * madplayer.h: the part of libmadplayer's player API that the dictionary apps
 * use (C linkage). The library ships without a header; the functions are
 * defined in mp3wrap.c (mp3wrap.h is the library's internal state and is not
 * for the apps). Only the functions an app calls are declared.
 */
#ifndef MADPLAYER_H
#define MADPLAYER_H

#ifdef __cplusplus
extern "C" {
#endif

int IsMp3OnIdle(void);          /* non-zero: no playback thread is active */
int StopMp3(void);              /* 1: stopped, 0: nothing was playing */
int DestroyMp3(void);           /* frees the player semaphore; returns 1 */

#ifdef __cplusplus
}
#endif

#endif
