// The full text search in the texts of a package: an index of all characters with their places.

#ifndef GRAM_H
#define GRAM_H

#include <stdio.h>

/* The vendor's handle is the pointer in an int */
struct GRAM;
#ifdef __mips__
typedef int GramHandle;
#define GRAM_IS_OPEN(handle) ((handle) > 0)
#else
typedef GRAM *GramHandle;
#define GRAM_IS_OPEN(handle) ((handle) != 0)
#endif

struct GRAM {
    char flag;                      // +0
    int num;                        // +4 texts
    int rowBytes;                   // +8 bits of the square root of num, in bytes
    int order;                      // +12 the numbers here and below: see YccMainIndex
    int unused16;                   // +16
    int huf1Offset;                 // +20
    int huf2Offset;                 // +24
    int text;                       // +28
    int starts;                     // +32 the place where each text starts
    int chars;                      // +36 the places of each character
    int dir;                        // +40
    int question[2];                // +44
    int names;                      // +52 the names of the texts, one after the other
    int testId[2];                  // +56
    int test;                       // +64
    unsigned char *bits;            // +68 one bit for each text: found
    unsigned char *buf;             // +72
    int pos[10000];                 // +76 places
    int posMax;                     // +40076
    int start[2000];                // +40080 part of the starts
    int startMax;                   // +48080
    int bytes;                      // +48084 of bits
    int found;                      // +48088
    int hufLen[2];                  // +48092
    unsigned char *huf[2];          // +48100
    int bufA[256];                  // +48108 places of the first character
    int bufB[256];                  // +49132 places of the next one
    FILE *fpA;                      // +50156
    FILE *fpB;                      // +50160
    int param;                      // +50164
};

struct WORD_LIST {
    int num;
    char word[40][200];
    char unused[2052];
};

struct GramParam {
    char *key;                      // words, parted by blanks
    char *found;                    // out: the words that were found
    int size;                       // of found
};

GramHandle GramOpen(const char *file, int param);
int GramClose(GramHandle *handle);
/* The number of texts with all the words */
int GramSearch(GramHandle handle, GramParam *param);
/* The text number index of those found; -1: none */
int GramGetId(GramHandle handle, int index);
/* Both: the size needed */
int GramGetName(GramHandle handle, int id, int size, char *name);
int GramGetContent(GramHandle handle, int id, int size, char *text);

#endif
