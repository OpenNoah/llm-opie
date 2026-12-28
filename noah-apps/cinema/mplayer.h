#ifndef MPLAYER_H
#define MPLAYER_H

/* The interface of libmplayer, with the program mplayer in a process of its own */

struct mp4_rect_t { int left, top, right, bottom; };

class QRect;
#ifdef NOAH_HOST_PORT
/* libmplayer itself, in this process (noah-qws's video/): the program
 * mplayer is not started */
extern "C" {
int InitMp4Media(void *window);
int DestroyMp4Media();
int SetVolume(int vol);
int IsMp4OnIdle();
int PlayMp4MediaFileA(char *name, mp4_rect_t *rect, int mode);
int StopMp4Media();
int PauseMp4Media();
int ContinueMp4MediaPlay();
int PlayerGetPosition();
int PlayerGetTimeLen();
int PlayerSetPlayPosA(int mode, int pos, int maxtime);
void ChangeValidRect(mp4_rect_t *r);
void noahMp4Fill(const QRect *part);
void noahMp4Repaint();
int getVolume();                // librecorder
}
static bool bGetTime;           // the position after a seek is right at once

#else
extern "C" {
int InitMp4Media(void *);
int DestroyMp4Media();
int SetVolume(int vol);
int getVolume();
int IsMp4OnIdle();
int PlayMp4MediaFileA(char *name, mp4_rect_t *rect, int mode);
int StopMp4Media();
int PauseMp4Media();
int ContinueMp4MediaPlay();
int PlayerGetPosition();
int PlayerGetTimeLen();
int PlayerSetPlayPosA(int mode, int pos, int maxtime);
int ChangeValidRect(mp4_rect_t *r);
}

extern bool forked;             // mplayer runs
extern bool bGetTime;           // the length is known
extern int fd[2];               // [0]: its input and output
extern char Recbuf[1024];       // its last answer

#endif
#endif
