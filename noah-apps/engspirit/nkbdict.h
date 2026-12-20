/*
 * nkbdict.h: the part of libDictEngine's C API that engspirit uses, the
 * system dictionary /mnt/Data/NewKeBiao.bin (see sysdict.cpp). The library
 * ships without a header: the signatures follow the calls in the vendor
 * binary, the parameter names are ours.
 */
#ifndef NKBDICT_H
#define NKBDICT_H

/* One dictionary entry as filled by Nkb_GetEntryByIndex() (1800 bytes on
 * the vendor's stack; only the two fields used here are known). */
struct NkbEntry
{
    char headword[255];     /* +0 (guess) */
    char mp3[286];          /* +255 the pronunciation's mp3 name */
    char phon[1259];        /* +541 the phonetic symbols (dictionary coding) */
};

extern "C" {
int Nkb_DictInit(const char *file);
void Nkb_DictFinal();
int Nkb_GetEntryIndexByHeadword(const char *word, int flags);   /* -1: not found */
int Nkb_GetEntryByIndex(int index, NkbEntry *e);                /* 0: failed */
}

#endif
