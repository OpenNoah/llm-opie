/*
 * lmddengine.h: PROVISIONAL local declarations of libDictEngine's 朗文当代
 * (lmdd_dict) API, until dictengine.h has them (library request filed).
 * Types from lmdd_dict's call sites; argument masking not checked against
 * the library code. The entry record's name tagLmddWord is in lmdd_dict's
 * mangled names (LmddListDlg, LmddContentDlg); its member names are ours.
 */
#ifndef LMDDENGINE_H
#define LMDDENGINE_H

#include "dictengine.h"

/* An entry record (LmddGetWordContentByIndex; 0x93a4 bytes). The
   attribute fields hold the address of the entry's part, -1 when the
   entry has none. */
struct tagLmddWord {
    char headword[0x80];            /* +0x0000 GBK */
    char mp3[0x380];                /* +0x0080 the pronunciation's MP3 name */
    char definition[0x8ca0];        /* +0x0400 the entry text */
    long yongf;                     /* +0x90a0 用法 (usage) */
    long piany;                     /* +0x90a4 片语 (phrases) */
    long fany;                      /* +0x90a8 反义 (antonyms) */
    long bij;                       /* +0x90ac 比较 (compare) */
    long pais;                      /* +0x90b0 派生 (derived words) */
    long cig;                       /* +0x90b4 词根 (word root) */
    long shiy;                      /* +0x90b8 释义 (explanations) */
    long lij;                       /* +0x90bc 例句 (examples) */
    char reserved1[8];              /* +0x90c0 */
    long illustration;              /* +0x90c8 the picture */
    int lijCount;                   /* +0x90cc the examples (LmddGetLijAttr) */
    char reserved2[0x9268 - 0x90d0];
    /* The attribute tables (LmddGet*Attr fill them): entry indices of the
       related words, the explanations' line numbers. The array sizes are
       the gaps between the fields the app uses (not checked against the
       library). */
    int bijCount;                   /* +0x9268 比较 (compare) */
    int bijIndex[7];                /* +0x926c */
    int cigCount;                   /* +0x9288 词根 (word root) */
    int cigIndex[2];                /* +0x928c */
    int paisCount;                  /* +0x9294 派生 (derived words) */
    int paisIndex[6];               /* +0x9298 */
    int shiyCount;                  /* +0x92b0 释义 (explanations); not used by the app */
    unsigned char shiyLine[24];     /* +0x92b4 the explanation's line in the definition */
    int fanyCount;                  /* +0x92cc 反义 (antonyms) */
    int fanyIndex[8];               /* +0x92d0 */
    int pianyCount;                 /* +0x92f0 片语 (phrases) */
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
/* The entry's picture: its length, and the picture into buf (len bytes;
   0: failure). */
int LmddGetIlluLen(tagLmddWord *word);
/* Fill the entry's attribute tables (the return values are not used). */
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
