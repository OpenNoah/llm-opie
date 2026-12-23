/*
 * abbrevengine.h: libDictEngine's 缩略语 (abbrevdic) API, ABBREV_* over
 * $OPIEDIR/data/breviary.bin. A header of its own, as eeengine.h. Names ours.
 */
#ifndef ABBREVENGINE_H
#define ABBREVENGINE_H

#include "dictengine.h"         /* FuzzySearchContext, FuzzySearchInit/Final */

extern "C" {

/* An entry (0x900 bytes), NUL-terminated strings. */
struct AbbEntry {
    char head[128];             /* +0x000 the headword */
    char phonetic[128];         /* +0x080 */
    char text[2048];            /* +0x100 the definition */
};

/* A record of the word lists. */
struct AbbWord {
    unsigned short index;
    char word[128];
} __attribute__((packed));

int ABBREV_EngineInit(const char *file);            /* 0: success (also when open) */
int ABBREV_EngineUninit(void);
unsigned int ABBREV_GetWordCount(void);             /* 0 when not open */
int ABBREV_GetEntryByIndex(unsigned int index, struct AbbEntry *entry);      /* 0: success */
/* The headword only; size includes the NUL. 0: success. */
int ABBREV_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
/* The entry of word; nearest: else the closest one. 0: success, *index is set. */
int ABBREV_GetIndexByHeadword(const char *word, int nearest, unsigned int *index);
/* n records (at most max) from index + delta on into list. 0: success. */
int ABBREV_GetWordListByIndex(unsigned int index, int delta, unsigned int n, unsigned int max,
                          struct AbbWord *list);
/* As NEC_FuzzySearchIndex. */
unsigned int ABBREV_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size,
                                 char *word);

/* Rewrites a headword the way the search compares it: characters such as
   '-', '.' and '/' are dropped. */
void AbbPreprocHeadword(char *s);
}

#endif
