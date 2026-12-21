/*
 * speakword.h: libspeakword, the word pronunciations (mp3 files; newecdic
 * passes /mnt/UsrDisk/). The library ships without a header: the
 * signatures follow the calls in the vendor binaries (engspirit and
 * newecdic), the parameter names are ours.
 */
#ifndef SPEAKWORD_H
#define SPEAKWORD_H

extern "C" {
int Speakword_Init(const char *dir);        /* non-zero: success */
void Speakword_Final();
void SpeakwordStop();
void SpeakwordByMp3Name(const char *name);
int SpeakwordExistsByMp3Name(const char *name);
void SpeakwordSetRepeat(int count);
void SpeakwordRepeatByMp3Name(const char *name, int count);
}

#endif
