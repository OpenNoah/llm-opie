/*
 * lmecengine.h: libDictEngine's 朗文双解 (longman) API, Lmec_* over
 * $OPIEDIR/data/longman.bin. The format is described in lmec.c. A header of
 * its own, as eeengine.h: only longman uses it (metaengine.h has the two
 * functions its apps need). Function names from the library, all others ours.
 */
#ifndef LMECENGINE_H
#define LMECENGINE_H

#include "dictengine.h"         /* FuzzySearchContext, the headword functions */

extern "C" {

/* An entry (0x141c bytes), NUL-terminated strings. The parts are 0 examples,
   1 usage, 3 derivatives, 4 phrases, 5 compare, 6 synonyms, 7 see also. */
struct LmecEntry {
    unsigned int off[8];        /* offsets in the parts, 0xffffffff: none */
    char head[0xff];            /* +0x020 the headword */
    char sound[0xff];           /* +0x11f the name of the pronunciation (mp3) */
    char phonetic[0xff];        /* +0x21e */
    char pos[0xff];             /* +0x31d the part of speech */
    char text[0x1000];          /* +0x41c the definition */
} __attribute__((packed));

int Lmec_DictInit(const char *file);            /* 1: success, 0: failure */
void Lmec_DictFinal(void);
unsigned int Lmec_GetEntryCount(void);
int Lmec_GetEntryByIndex(unsigned int index, struct LmecEntry *entry);  /* 0: failure */
int Lmec_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);  /* 0: failure */
/* The place of word in the sort order; nearest: else the next one's. */
unsigned int Lmec_GetEntryIndexByHeadword(const char *word, int nearest);
/* The entry at a place of the sort order. */
unsigned int Lmec_GetVersionIndexBySortIndex(unsigned int sort);
/* As NEC_FuzzySearchIndex; returns a place in the sort order. */
unsigned int Lmec_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size,
                                   char *buf);
/* The number of groups (examples) at offset of a part. */
unsigned int Lmec_GetSubAttrCntByAddr(unsigned int part, unsigned int offset);
int Lmec_GetExampAttrContentByIndex(unsigned int offset, int n, char *buf);     /* 0: failure */
int Lmec_GetUsageAttrContentByIndex(unsigned int offset, char *buf);            /* 0: failure */
/* The entry numbers at offset of a part: attr gets their number (one byte) and
   as many 32-bit values. Parts 1 to 5; parts 5 to 7: group n, or all groups.
   0: failure. */
int Lmec_GetDERIVEWordAddrByIndex(unsigned int part, unsigned int offset, unsigned char *attr);
int Lmec_GetSubAttrContentAddrByIndex(unsigned int part, unsigned int offset, unsigned int n,
                                      unsigned char *attr, unsigned char all);
}

#endif
