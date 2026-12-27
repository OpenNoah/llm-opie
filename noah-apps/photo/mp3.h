/* libmadplayer: noah-libs/libmadplayer/mp3wrap.c */
#ifndef MP3_H
#define MP3_H

#ifdef __cplusplus
extern "C" {
#endif

int InitMp3(void);
int DestroyMp3(void);
int StopMp3(void);
int IsMp3OnIdle(void);
int playmp3(const char *path);

#ifdef __cplusplus
}
#endif

#endif
