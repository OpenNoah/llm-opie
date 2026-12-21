/*
 * speakword.h: libspeakword, the word pronunciations (mp3 records in
 * /opt/QtPalmtop/data/realmp3_Sound.bin, plus the Longman headword index
 * longman_mp3_index.bin). The library ships without a header: the names are the
 * vendor's exports, the return types follow the code generated for each
 * function (see speakword.c) and the parameter names are ours.
 *
 * The library is C (built with gcc); bool is C99 _Bool there and C++ bool
 * in the apps, both one byte returned in v0.
 */
#ifndef SPEAKWORD_H
#define SPEAKWORD_H

#ifndef __cplusplus
#include <stdbool.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Opens the sound file and the Longman index. dir is ignored (the paths
   are fixed). Non-zero: success. */
int Speakword_Init(const char *dir);
void Speakword_Final(void);

/* By mp3 record name (the sound file's own key). */
int SpeakwordExistsByMp3Name(const char *name);
bool SpeakwordByMp3Name(const char *name);
bool SpeakwordByMp3NameIndex(int index);
bool SpeakwordRepeatByMp3Name(const char *name, int count); /* count -1: forever */

/* By Longman headword / entry index (through longman_mp3_index.bin). */
unsigned char SpeakwordExistsByHeadword(const char *word);
int SpeakwordByHeadword(const char *word);
int SpeakwordRepeatByHeadword(const char *word, int count);
unsigned char SpeakwordByLongmanIndex(int index);
unsigned char SpeakwordRepeatByLongmanIndex(int index, int count); /* plays once */

void SpeakwordStop(void);
bool SpeakwordIsPlaying(void);
void SpeakwordSetRepeat(int mode);      /* 1: pause for the last play time between repeats */
void SpeakwordSetMode(int mode);        /* stored, never read */
int SpeakwordGetLastPlaytime(void);     /* ms, capped at 5000 */

/* The last Longman entry read (malloc'd, 256 bytes: headword, mp3 name at +0x80). */
extern char *ptSpeakLmecEntry;

#ifdef __cplusplus
}
#endif

#endif
