/*
 * metaengine.h: libDictEngine's search across all dictionaries (Meta_*), and
 * the functions of the other engines that only the search app (searchall)
 * uses: Lmec_* (朗文, longman.bin), Mul_* (多国语, *.lan), StrCmpIgnoreCase
 * and the rest of the CB* interface. A header of its own, as lmddengine.h: a section in
 * dictengine.h could change other apps (the declaration-count effect, notes
 * 21). Signatures from the library's code (meta.c, lmec.c, mul.c, cb.c) and
 * searchall's calls; the member and parameter names are ours.
 */
#ifndef METAENGINE_H
#define METAENGINE_H

#include "dictengine.h"
#include "dictquery.h"

/* A match of Meta_SearchWord (0x108 bytes). The name is in searchall's mangled
   names. */
struct tagMetaHeadword {
    int dict;                       /* +0x00 E_NM_DICTNAME */
    char unused[0x80];              /* +0x04 not set by the library */
    unsigned int index;             /* +0x84 the entry's index */
    char word[0x80];                /* +0x88 */
} __attribute__((packed));

/* What Mul_GetDataByIndex fills (0x3381 bytes). */
struct MulEntry {
    unsigned int id;                /* +0x000 */
    char word[100];                 /* +0x004 */
    char phonetics[384];            /* +0x068 */
    char text[12697];               /* +0x1e8 */
} __attribute__((packed));

extern "C" {
/* path: the data directory. 0: success (always). */
int Meta_DictInit(const char *path);
int Meta_DictFinal(void);
/* The entries for word (chinese: 0 English, 1 Chinese), up to max; returns
   their number. */
unsigned int Meta_SearchWord(int chinese, const char *word, unsigned int max, tagMetaHeadword *list);
/* The headword into buf (size bytes); 0: failure. unused: not used. */
int Meta_GetHeadwordByIndex(int dict, int unused, unsigned int index, unsigned int size, char *buf);
/* The entry in new memory, for the dictionary's parser; 0: failure. */
void *Meta_GetEntryByIndex(int dict, int unused, unsigned int index);
void Meta_FreeEntry(int dict, void *entry);

void Lmec_DictFinal(void);
unsigned int Lmec_GetEntryIndexByHeadword(const char *word, int nearest);

int Mul_EngineInit(const char *file);
int Mul_EngineUninit(void);
int Mul_GetIndexByWordHead(const char *word, unsigned char exact);
int Mul_GetDataByIndex(unsigned short index, int wordOnly, MulEntry *data);
NOAH_NARROW(unsigned char, int) Mul_GetDictID(void);
int Mul_WordCmp(const char *a, const char *b);

/* a and b compared without regard to the case of ASCII letters. */
int StrCmpIgnoreCase(const char *a, const char *b);

void CBUnInit(void);
int CBCESearchWordIndexByEnter(const char *word, unsigned int *index);
}

#endif
