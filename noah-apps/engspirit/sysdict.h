/*
 * sysdict.h: SysDict, the system dictionary (/mnt/Data/NewKeBiao.bin through
 * the Nkb_* engine) and the word pronunciations (libspeakword). One static
 * instance, returned by get_sysDictHandle(). Vendor TU 0x67b2c0..0x67bf50.
 */
#ifndef SYSDICT_H
#define SYSDICT_H

#include <qstring.h>

/* One dictionary entry as filled by Nkb_GetEntryByIndex() (1800 bytes on
 * the vendor's stack; only the two fields used here are known). */
struct NkbEntry
{
    char headword[255];     /* +0 (guess) */
    char mp3[286];          /* +255 the pronunciation's mp3 name */
    char phon[1259];        /* +541 the phonetic symbols (dictionary coding) */
};

/* size 1 (no data) */
class SysDict
{
public:
    void stopPlay();
    QString getMP3Name(const char *word);
    void playSound(const char *word);
    bool canSound(const char *word);
    QString getPhon(const char *word);
    ~SysDict();
    SysDict();
};

SysDict *get_sysDictHandle();

#endif
