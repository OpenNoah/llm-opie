/*
 * nkbengine.h: PROVISIONAL. The part of libDictEngine's Nkb_* API (the 新课标
 * dictionary, data/NewKeBiao.bin) that newstandard calls, until the library's
 * headers have it. Signatures and structures from noah-libs/libDictEngine/nkb.c.
 */
#ifndef NKBENGINE_H
#define NKBENGINE_H

#include "dictengine.h"

/* A decoded test or attribute (0x6a6 bytes). The name is the vendor's (in the
   mangled name of the NKBDisplayExam constructor). */
struct tagNkbAttr {
    unsigned short size;
    char text[0x6a4];
} __attribute__((packed));

/* An entry (0x705 bytes). */
struct NkbEntry {
    char word[0xff];
    char mp3[0x100];            /* +0xff the pronunciation's record name */
    struct {
        unsigned char has;
        unsigned int addr;      /* for Nkb_GetAttrByAddrOffset */
    } __attribute__((packed)) attr[6];      /* +0x1ff */
    char phonetic[0x100];       /* +0x21d */
    char expl[1000];            /* +0x31d */
} __attribute__((packed));

/* A record of Nkb_GetWordlistByIndex. */
struct NkbWord {
    unsigned short index;
    char word[0xff];
} __attribute__((packed));

extern "C" {
int Nkb_DictInit(const char *file);             /* 0: success */
int Nkb_DictFinal();
unsigned int Nkb_GetEntryCount();
unsigned int Nkb_GetEntryIndexByHeadword(const char *word, int nearest);
int Nkb_GetEntryByIndex(unsigned int index, NkbEntry *entry);       /* 0: failure */
int Nkb_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int after,
                           unsigned int max, NkbWord *list);        /* their number */
int Nkb_GetAttrByAddrOffset(int type, unsigned int off, tagNkbAttr **list);
int Nkb_FuzzySearchInit(const char *word, FuzzySearchContext *ctx); /* 0: success */
unsigned int Nkb_FuzzySearchIndex(FuzzySearchContext *ctx, int back, unsigned int size, char *buf);
void Nkb_FuzzySearchFinal(FuzzySearchContext *ctx);
}

#endif
