/*
 * glyphs.h: bitmaps for characters that GBK or the fonts have not: pinyin with
 * tones (0), phonetic letters (1) and phonetic symbols (2). A set bit is a dot, the high
 * bit is on the left. glyphs.inc is made from the vendor library by glyphs.py.
 */
#ifndef GLYPHS_H
#define GLYPHS_H

typedef struct {
    int nMax;                   /* the last character, counted from nFirst */
    int nFirst;
    int nRowBytes;
    int nRows;
    int nSize;                  /* bytes per character */
} T_RULE;

extern "C" {
extern unsigned char CUSTOM_CHAR_PY[], CUSTOM_CHAR_YB[], CUSTOM_CHAR_TS[];
extern T_RULE RULE[3];
extern unsigned char CHWIDTH[3];
extern unsigned char *pCharAll[3];
}

#endif
