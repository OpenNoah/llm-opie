/*
 * speakword.h: libspeakword, the word pronunciations (mp3 files under
 * /mnt/Data/). The library ships without a header: the signatures follow
 * the calls in the vendor binary, the parameter names are ours.
 */
#ifndef SPEAKWORD_H
#define SPEAKWORD_H

extern "C" {
int Speakword_Init(const char *dir);
void Speakword_Final();
void SpeakwordSetMode(int mode);
#if defined(__LP64__) || defined(_WIN64)
bool SpeakwordIsPlaying();      /* the library returns a bool: the upper bits are undefined */
#else
int SpeakwordIsPlaying();
#endif
void SpeakwordStop();
void SpeakwordByMp3Name(const char *name);
int SpeakwordExistsByMp3Name(const char *name);
}

#endif
