/*
 * nmdengine.h: libDictEngine's 动漫词典 (cartondic) API, NMD_*. The format is
 * described in nmd.c. A header of its own, as eeengine.h. The function names
 * are the vendor's exports, all others ours.
 */
#ifndef NMDENGINE_H
#define NMDENGINE_H

#include "dictengine.h"         /* NOAH_NARROW */

extern "C" {

/* An entry (0x99a bytes), NUL-terminated strings. */
struct NMDData {
    char word[100];
    char sound[100];            /* +0x064 the name of the pronunciation (mp3) */
    unsigned int pics;          /* +0x0c8 -1: none */
    unsigned int bgSound;       /* +0x0cc -1: none */
    char phonetics[250];        /* +0x0d0 */
    char text[2000];            /* +0x1ca */
} __attribute__((packed));

/* The place of a picture or a piece of music in the file. */
struct NMDInfo {
    unsigned int addr;
    unsigned int len;
} __attribute__((packed));

int NMD_EngineInit(const char *file);           /* 0: success (also when open) */
int NMD_EngineUninit(void);
NOAH_NARROW(unsigned short, unsigned int) NMD_GetWordCount(void);
/* The index of word; if it is not there, -1 (exact) or the next word's. */
int NMD_GetIndexByWordHead(const char *word, unsigned char exact);
int NMD_GetDataByIndex(unsigned short index, int wordOnly, struct NMDData *data);  /* 0, or -1 */
/* Up to num words of 100 bytes each from index on; returns their number. */
NOAH_NARROW(unsigned short, unsigned int) NMD_GetDataNextByIndex(unsigned short index, unsigned short num,
                                                                char *buf);
/* The pictures of a word; info has room for max. Returns their number. */
int NMD_GetPicInfoByIndex(unsigned short index, unsigned int max, struct NMDInfo *info);
int NMD_GetPicData(struct NMDInfo *info, char *buf);        /* the length */
/* The background music (mp3) of a word. Both return its length, 0: none. */
unsigned int NMD_GetBGSoundInfoByIndex(unsigned short index, struct NMDInfo *info);
/* The library's function has two more parameters, which it does not use; its
 * caller, cartondic, passes these two only. */
unsigned int NMD_GetBGSoundData(struct NMDInfo *info, char *buf);

}

#endif
