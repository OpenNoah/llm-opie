#ifndef VIDEOSTUDY_H
#define VIDEOSTUDY_H

/* The interface of libmplayer, with the program mplayer in a process of its own: an older state of the player that
   the program cinema has inside (noah-apps/cinema/mplayer.cpp) */

struct mp4_rect_t { int left, top, right, bottom; };

extern "C" {
int InitMp4Media(void *);
int DestroyMp4Media();
int SetVolume(int vol);
int getVolume();
int IsMp4OnIdle();
int PlayMp4MediaFile(char *name, int offset, int length, mp4_rect_t *rect, char *file, int start, int mode);
int PlayMp4MediaFileA(char *name, mp4_rect_t *rect, int mode);
int StopMp4Media();
int PauseMp4Media();
int ContinueMp4MediaPlay();
void Mp4_QuickForword();
void Mp4_QuickBackword();
int PlayerGetPosition();
int PlayerGetTimeLen();
int PlayerSetPlayPos(int pos);
int PlayerSetPlayPosA(int mode, int pos, int maxtime);
int ChangeValidRect(mp4_rect_t *r);
}

extern bool forked;             // mplayer runs
extern bool bGetTime;           // the length is known
extern int fd[2];               // [0]: its input and output
extern char Recbuf[1024];       // its last answer

#endif
