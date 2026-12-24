/* librecorder: plays and records WAV files. */
#ifndef LIBRECORDER_H
#define LIBRECORDER_H

#ifdef __cplusplus
extern "C" {
#endif

void setVolume(int vol);                        /* 0 to 100 */
int getVolume(void);

/* Playing. Times are in 0.1 s. */
int InitPlayWAV(void);
int PlayWAVFile(const char *name, int loop);
int StopPlayWAV(void);
int PausePlayWAV(void);
int ContinuePlayWAV(void);
int DestroyPlayWAV(void);
int DestroyPlayWAVfast(void);
int IsPlayWAVOnIdle(void);
void set_playwav_position(int tenths);
int wav_getCurTime(void);
unsigned int wav_getTotalTime(void);
int wav_set_filestream(const unsigned char *buf, int len);
void wav_seek(float fraction);
unsigned int getWavFileTime(const char *path);

/* Recording */
int InitRecordWAV(void);
int RecordWAVFile(const char *name);
int StopRecordWAV(void);
int PauseRecordWAV(void);
int ContinueRecordWAV(void);
int DestroyRecordWAV(void);
unsigned int RecordgetRecTime(void);            /* 0.1 s */
int getRecordMaxTime(const char *path);         /* s, from the free space */

#ifdef __cplusplus
}
#endif

#endif
