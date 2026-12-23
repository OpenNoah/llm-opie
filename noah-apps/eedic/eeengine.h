/*
 * eeengine.h: the English-English dictionary (Data/EngEng.bin) in
 * libDictEngine's C API: EE_*. The library ships without a header: the
 * signatures follow the library's code, the names are ours.
 *
 * Provisional place: meant for noah-libs/libDictEngine, next to the other
 * dictionaries' headers.
 */
#ifndef EEENGINE_H
#define EEENGINE_H

#include "dictengine.h"         /* FuzzySearchContext, FuzzySearchInit/Final */

extern "C" {

/* An entry (0x980 bytes), NUL-terminated strings. */
struct EEEntry {
    char head[128];             /* +0x000 the headword */
    char phonetic[128];         /* +0x080 */
    char text[2048];            /* +0x100 the definition */
    char sound[128];            /* +0x900 the record name of the pronunciation
                                   (libspeakword, SpeakwordByMp3Name) */
};

/* A record of the word lists. */
struct EEWord {
    unsigned short index;
    char word[128];
} __attribute__((packed));

int EE_EngineInit(const char *file);            /* 0: success (also when open) */
int EE_EngineUninit(void);
unsigned int EE_GetWordCount(void);             /* 0 when not open */
int EE_GetEntryByIndex(unsigned int index, struct EEEntry *entry);      /* 0: success */
/* The headword only; size includes the NUL. 0: success. */
int EE_GetHeadwordByIndex(unsigned int index, unsigned int size, char *buf);
/* The entry of word; nearest: else the closest one. 0: success, *index is set. */
int EE_GetIndexByHeadword(const char *word, int nearest, unsigned int *index);
/* n records (at most max) from index + delta on into list. 0: success. */
int EE_GetWordListByIndex(unsigned int index, int delta, unsigned int n, unsigned int max,
                          struct EEWord *list);
/* As NEC_FuzzySearchIndex. */
unsigned int EE_FuzzySearchIndex(struct FuzzySearchContext *ctx, int back, unsigned int size,
                                 char *word);
}

#endif
