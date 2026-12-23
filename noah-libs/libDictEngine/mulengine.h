/*
 * mulengine.h: the part of libDictEngine's 多国语 engine (Mul_*, *.lan) that
 * only the 多国语 app (multinational) uses. A header of its own, as
 * lmddengine.h: more declarations in metaengine.h could change searchall (the
 * declaration-count effect, notes 21). Signatures from the library's code
 * (mul.c); the parameter names are ours.
 */
#ifndef MULENGINE_H
#define MULENGINE_H

#include "metaengine.h"

/* The dictionaries' ids (Mul_GetDictID, byte 0x40 of the file). */
enum MulDictID {
    MUL_CHI_JPN = 74, MUL_JPN_CHI = 75, MUL_CHI_KOR = 76, MUL_KOR_CHI = 77,
    MUL_CHI_RUS = 78, MUL_RUS_CHI = 79, MUL_CHI_FRE = 80, MUL_FRE_CHI = 81,
    MUL_CHI_GER = 82, MUL_GER_CHI = 83
};

/* A headword of MUL_KOR_CHI for Mul_GetIndexByWordHead and Mul_StartsWith,
   cast to const char * (204 bytes; the library's struct MulWord). */
struct MulKorWord {
    unsigned short text[100];       /* UTF-16 */
    int len;                        /* characters */
};

extern "C" {
unsigned short Mul_GetWordCount(void);
/* The headwords of num entries from index on, 100 bytes each; *bufLen is the
   room in entries on input and the number written on output. Returns the
   number written, 0: failure. */
unsigned short Mul_GetDataNextByIndex(unsigned short index, unsigned short num, char *buf, int *bufLen);
/* The entry's mp3 into buf; *bufLen is the size of buf on input and of the
   data on output. -1: failure. */
int Mul_GetSoundDataByIndex(unsigned short index, unsigned int *bufLen, char *buf);
int Mul_StartsWith(const char *s, const char *prefix);
}

#endif
