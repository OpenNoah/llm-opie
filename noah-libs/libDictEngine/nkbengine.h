/*
 * nkbengine.h: libDictEngine's new curriculum standard dictionary (新课标)
 * API: Nkb_* over data/NewKeBiao.bin, as newstandard and engspirit use
 * it. A header of its own, as idiomengine.h (the declaration-count effect,
 * notes 21).
 *
 * The argument widths, return types and record layouts are those of the
 * library's code (nkb.c, which has its own private declarations with other
 * field names). Not declared (no caller in the apps): Nkb_GetShemeCount,
 * Nkb_GetTestByIndex, Nkb_GetHeadwordByIndex.
 */
#ifndef NKBENGINE_H
#define NKBENGINE_H

#include "dictengine.h"

/* A decoded test or attribute (0x6a6 bytes). The name is the vendor's (in the
   mangled name of newstandard's NKBDisplayExam constructor); the names of the
   fields and of the other records are ours. */
struct tagNkbAttr {
    unsigned short size;        /* bytes in the file */
    char text[0x6a4];           /* GBK */
} __attribute__((packed));

/* An entry (0x705 bytes). */
struct NkbEntry {
    char word[0xff];            /* the headword */
    char mp3[0x100];            /* +0x0ff the pronunciation's record name */
    struct {
        unsigned char has;
        unsigned int addr;      /* for Nkb_GetAttrByAddrOffset */
    } __attribute__((packed)) attr[6];      /* +0x1ff 0 to 3: 助记, 词块, 联想,
                                   辨析; 4: the tests; 5: not used by the apps */
    char phonetic[0x100];       /* +0x21d */
    char expl[1000];            /* +0x31d */
} __attribute__((packed));

/* A record of Nkb_GetWordlistByIndex (0x101 bytes). */
struct NkbWord {
    unsigned short index;
    char word[0xff];
} __attribute__((packed));

extern "C" {
int Nkb_DictInit(const char *file);             /* 0: success */
int Nkb_DictFinal();
unsigned int Nkb_GetEntryCount();
unsigned int Nkb_GetEntryIndexByHeadword(const char *word, int nearest);    /* -1: not found */
int Nkb_GetEntryByIndex(unsigned int index, NkbEntry *entry);               /* 0: failure */
/* The headwords of the entries from index - before up to, not including,
   index + after; returns their number, 0 on failure. The library clears max
   bytes of list and fails if before + 1 + after > max: newstandard passes the
   size of list in bytes. */
int Nkb_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int after,
                           unsigned int max, NkbWord *list);
/* The attributes of type (0 to 4) at off (NkbEntry's attr[type].addr); returns
   their number, 0 on failure (then *list is not to be used). *list is
   malloc'ed; newstandard releases it with delete[]. */
int Nkb_GetAttrByAddrOffset(int type, unsigned int off, tagNkbAttr **list);

/* Wildcard search, as NEC_FuzzySearchIndex in dictengine.h. */
int Nkb_FuzzySearchInit(const char *word, FuzzySearchContext *ctx);         /* 0: success */
unsigned int Nkb_FuzzySearchIndex(FuzzySearchContext *ctx, int back, unsigned int size,
                                  char *buf);                               /* -1: no more */
void Nkb_FuzzySearchFinal(FuzzySearchContext *ctx);
}

#endif
