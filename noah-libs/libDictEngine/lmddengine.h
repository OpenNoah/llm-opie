/*
 * lmddengine.h: libDictEngine's 朗文当代 (Longman, lmdd_dict) API, Lmdd*. A header
 * of its own rather than a section of dictengine.h: as a section there these
 * declarations changed gcc's code for newtech's display.o (the declaration-count
 * effect, notes 21; hdrcheck.sh 2026-12-22), and only lmdd_dict uses them.
 */
#ifndef LMDDENGINE_H
#define LMDDENGINE_H

#include "dictengine.h"

/* Types from lmdd_dict's call sites (argument masking not yet checked against the
   library code). LmddGetWordListByIndex and LmddVariableInit are exported too but
   not declared (no caller). */
/* An entry record (LmddGetWordContentByIndex; 0x93a4 bytes). The name is in
   lmdd_dict's mangled names; the member names are ours. The part fields hold
   the address of the entry's part, -1 when the entry has none. The attribute
   tables (filled by LmddGet*Attr) hold entry indices of the related words and
   the explanations' line numbers; their array sizes are the gaps between the
   fields lmdd_dict uses (not checked against the library). */
struct tagLmddWord {
    char headword[0x80];            /* +0x0000 GBK */
    char mp3[0x380];                /* +0x0080 the pronunciation's MP3 name */
    char definition[0x8ca0];        /* +0x0400 the entry text */
    int yongf;                      /* +0x90a0 用法 (usage) */
    int piany;                      /* +0x90a4 片语 (phrases) */
    int fany;                       /* +0x90a8 反义 (antonyms) */
    int bij;                        /* +0x90ac 比较 (compare) */
    int pais;                       /* +0x90b0 派生 (derived words) */
    int cig;                        /* +0x90b4 词根 (word root) */
    int shiy;                       /* +0x90b8 释义 (explanations) */
    int lij;                        /* +0x90bc 例句 (examples) */
    char reserved1[8];              /* +0x90c0 */
    int illustration;               /* +0x90c8 the picture */
    int lijCount;                   /* +0x90cc the examples (LmddGetLijAttr) */
    char reserved2[0x9268 - 0x90d0];
    int bijCount;                   /* +0x9268 比较 */
    int bijIndex[7];                /* +0x926c */
    int cigCount;                   /* +0x9288 词根 */
    int cigIndex[2];                /* +0x928c */
    int paisCount;                  /* +0x9294 派生 */
    int paisIndex[6];               /* +0x9298 */
    int shiyCount;                  /* +0x92b0 释义; not used by the app */
    unsigned char shiyLine[24];     /* +0x92b4 the explanation's line in the definition */
    int fanyCount;                  /* +0x92cc 反义 */
    int fanyIndex[8];               /* +0x92d0 */
    int pianyCount;                 /* +0x92f0 片语 */
    int pianyIndex[44];             /* +0x92f4 */
};

extern "C" {

int LmddInit(const char *file);                 /* 0: failure */
void LmddUnInit(void);
unsigned int LmddGetEntryCount(void);
/* The headword of entry index into buf (size bytes); 0: no entry. */
int LmddGetWordByIndex(unsigned int index, char *buf, int size);
/* The entry record of index into buf (size bytes, 0x93a4); 0: failure. */
int LmddGetWordContentByIndex(unsigned int index, tagLmddWord *buf, int size);
/* The entry index the typed word leads to. */
unsigned int LmddSearchWordIndexByEnter(const char *word, int flag);
int LmddFuzzySearchIndex(FuzzySearchContext *ctx, int backward, int size, char *word);
/* The entry's picture: its length, and (LmddGetIllustration, below) the picture
   into buf (len bytes; 0: failure). */
int LmddGetIlluLen(tagLmddWord *word);
/* Fill the entry's attribute tables (lmdd_dict does not use the return values). */
int LmddGetCigAttr(tagLmddWord *word);
int LmddGetPaisAttr(tagLmddWord *word);
int LmddGetPianyAttr(tagLmddWord *word);
int LmddGetFanyAttr(tagLmddWord *word);
int LmddGetBijAttr(tagLmddWord *word);
int LmddGetShiyAttr(tagLmddWord *word);
int LmddGetLijAttr(tagLmddWord *word);
/* Example index (0-based) of the entry into buf (size bytes). */
int LmddGetLijContentByIndex(tagLmddWord *word, int index, char *buf, int size);
/* The usage note into buf (size bytes). */
int LmddGetYongfContent(tagLmddWord *word, char *buf, int size);
/* The explanations into buf (size bytes), \r between them. */
int LmddGetShiyContentAll(tagLmddWord *word, char *buf, int size);
int LmddGetIllustration(tagLmddWord *word, char *buf, int len);
}

#endif
