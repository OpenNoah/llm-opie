/*
 * xhsyengine.h: libDictEngine's 现代汉语 (modernchi) API, XH_* over
 * $OPIEDIR/data/NewXHSJ.bin. A header of its own, as lmddengine.h: only
 * modernchi uses it, and a section in dictengine.h could change other apps
 * (the declaration-count effect, notes 21).
 */
#ifndef XHSYENGINE_H
#define XHSYENGINE_H

#include "dictengine.h"

/* From modernchi's call sites and the argument widths of libDictEngine's
   code (the modernchi agent's request, 2026-12-22); the first four as in
   libCaptureWord's private cwengine.h. The other XH_* exports (14 more) are
   not declared (no caller in the apps). */

/* The record XH_GetExplFromIndex fills (0x3270 bytes): the headword, then
   the addresses of the entry's synonym, antonym and see-also lists (-1:
   none), then the explanation. Names ours. */
struct XHEntry {
    char word[0x70];                /* +0x00 */
    int synoAddr;                   /* +0x70 */
    int reveAddr;                   /* +0x74 */
    int seeAddr;                    /* +0x78 */
    char expl[0x3270 - 0x7c];       /* +0x7c */
};

extern "C" {
int XH_EngineInit(const char *file, int mode);          /* 0: success; modernchi passes mode 1 */
int XH_EngineUninit(bool flag, int mode);               /* modernchi: (FALSE, 1) */
int XH_GetIndexFromWord(const char *word, int flag);    /* -1: not found */
int XH_GetExplFromIndex(int index, int unused, char *buf);  /* 0: failure; buf: an XHEntry */
unsigned int XH_GetWordCount();
/* The headwords of the n entries from index on, 0x101 bytes each (the text
   at +2); returns their number. */
int XH_GetNextNFrmIndex(unsigned short index, unsigned short n, char *buf, int *count);
/* The number of entries in the list at addr, and the entry index of its
   i-th entry (-1: none). */
int XH_GetSeeNumFromAddr(int addr);
int XH_GetSynoNumFromAddr(int addr);
int XH_GetReveNumFromAddr(int addr);
int XH_GetSeeDataFromAddr(int addr, unsigned short i);
int XH_GetSynoDataFromAddr(int addr, unsigned short i);
int XH_GetReveDataFromAddr(int addr, unsigned short i);
}

#endif
