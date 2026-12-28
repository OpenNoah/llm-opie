#ifndef MPLAYER_H
#define MPLAYER_H

/* The interface of libmplayer, which is loaded with the first call */

class QRect;
struct mp4_rect_t { int left, top, right, bottom; };

extern "C" {
bool InitMp4Media(void *);
/* A part of a file; its bytes are XORed with key */
int PlayMp4MediaFile(char *name, int start, int size, mp4_rect_t *rect, unsigned char key);
int PlayMp4MediaFileA(char *name, mp4_rect_t *rect, int mode);
bool StopMp4Media();
bool DestroyMp4Media();
void Mp4_QuickForword();
void Mp4_QuickBackword();
int PlayerGetPosition();
int PlayerGetTimeLen();
int PlayerSetPlayPos(int pos);
bool PauseMp4Media();
bool ContinueMp4MediaPlay();
bool IsMp4OnIdle();
bool SetVolume(int vol);
int PlayerSetPlayPosA(int mode, int pos, int maxtime);
bool ChangePlayMode(mp4_rect_t *rect, int mode);
bool ChangeValidRect(mp4_rect_t *r);
#ifdef NOAH_HOST_PORT           // noah-qws's libmplayer (video/), linked
void noahMp4Fill(const QRect *part);
void noahMp4Repaint();
#endif
}

#endif
