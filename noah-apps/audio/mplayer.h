#ifndef MPLAYER_H
#define MPLAYER_H

/* The interface of libmplayer, with the program mplayer in a process of its own */

struct mp4_rect_t { int left, top, right, bottom; };

extern "C" {
int InitMp4Media(long);
void DestroyMp4Media();
int SetVolume(int vol);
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
extern bool bGetTime;           // it has just been sent to another place
extern int SetPostiontime;      // that place, 0.1 s
extern int fd[2];               // [0]: its input and output
extern char Recbuf[1024];       // its last answer

#endif
