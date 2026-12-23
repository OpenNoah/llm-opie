/*
 * idiomengine.h: libDictEngine's idiom (idiomdic) API: Idiom* over
 * $OPIEDIR/data/idiom.bin, and the CB* functions on the 诺亚词霸（汉）
 * extension dictionary beyond dictengine.h's CBInit and
 * CBSearchWordIndexByEnter. A header of its own, as xhsyengine.h: only
 * idiomdic uses it, and a section in dictengine.h could change other apps
 * (the declaration-count effect, notes 21).
 */
#ifndef IDIOMENGINE_H
#define IDIOMENGINE_H

/* The library returns a narrower type than declared here for the apps, which
 * the o32 calls do not show (the callee extends the value); x86-64's leave
 * the upper bits undefined. */
#ifndef NOAH_NARROW
#if defined(__LP64__) || defined(_WIN64)
#define NOAH_NARROW(narrow, vendor) narrow
#else
#define NOAH_NARROW(narrow, vendor) vendor
#endif
#endif

#include "dictengine.h"

/* From idiomdic's call sites (its agent's request, 2026-12-22); the argument
   widths and return values read in libDictEngine's code. Not declared (no
   caller in the apps): IdiomGetDirAttrContentByIndex,
   IdiomGetIndexAddrByIndex, IdiomGetWordByIndex, IdiomGetWordByIndex_meta,
   CBGetAttrNameByIndex, CBGetWordByIndex, CBConvertString, CBCE*. */

/* The record IdiomGetWordContentByIndex fills (0x620 bytes). Packed: the
   vendor reads its ints with unaligned loads. Names ours. */
struct IdiomEntry {
    char word[0x20];                /* +0x000 the headword (GBK) */
    int hasSee;                     /* +0x020 non-zero: the entry has a 另见 */
    char pinyin[0x80];              /* +0x024 */
    char expl[0x578];               /* +0x0a4 the explanation */
    unsigned int seeIndex;          /* +0x61c the 另见 entry's index */
} __attribute__((packed));

/* The record CBGetWordContentByIndex fills (0x83c8 bytes in idiomdic): which
   of the four attributes the headword has, and their addresses for
   CBGetDirAttrContentByIndex. Packed, as IdiomEntry. Only the fields idiomdic
   reads; names ours. */
struct CBAttr {
    unsigned int addr;              /* +0x000 */
    char rest[0x200];
} __attribute__((packed));

struct CBEntry {
    int hasAttr[4];                 /* +0x000 1: the attribute exists (0 提示, 1 同反义辨析,
                                       2 出处, 3 典故) */
    char head[0x2bc];               /* +0x010 */
    CBAttr attr[4];                 /* +0x2cc */
    char rest[0x83c8 - 0x2cc - 4 * 0x204];
} __attribute__((packed));

extern "C" {
int IdiomInit(const char *file);                        /* 1: success (or already open) */
void IdiomUnInit();
unsigned int IdiomGetWordCount();
/* count headwords of 32 bytes each from index into buf (size bytes); returns
   the number read (0: size < count * 32, or past the last entry). */
NOAH_NARROW(unsigned short, unsigned int) IdiomGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                     unsigned int size);
/* buf: an IdiomEntry (cleared first). Non-zero: success. */
int IdiomGetWordContentByIndex(unsigned int index, char *buf);
/* 1: found; else *index is where the search ended. */
int IdiomSearchWordIndexByEnter(const char *word, unsigned int *index);

void CBUnInit();
NOAH_NARROW(unsigned char, int) CBGetWordContentByIndex(unsigned int index, void *buf);     /* 0: failure; buf: a CBEntry */
/* addr: a CBAttr's (a file offset, not an index). 0: no dictionary open. */
int CBGetDirAttrContentByIndex(unsigned int addr, char *buf);
}

#endif
