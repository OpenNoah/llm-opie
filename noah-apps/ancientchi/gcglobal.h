/*
 * gcglobal.h: the state ancientchi shares between its windows, and the
 * font-size and TTS helpers of main.cpp. Exported by the vendor binary
 * under these names. Defined in main.cpp (start-up state), mainwindow.cpp
 * (the input) and display.cpp (the entry's attributes).
 */
#ifndef GCGLOBAL_H
#define GCGLOBAL_H

#include <qstring.h>
#include "dictquery.h"

/* The font family of the windows. Every object of the vendor binary with
   windows (and main) constructs its own copy of this string at start-up,
   so the vendor defined it static in a header they all include. The
   variable name is ours. */
static QString g_gcFontFamily("noah");

extern bool g_GC_bQueryFlag;            /* started with -EXT (dictionary query service) */
extern QString g_GC_opiepath;           /* getenv("OPIEDIR") */
extern bool g_GC_bTTSFlag;              /* TTS_Init succeeded */
extern UINT32 g_GC_dwWordIndex;         /* the entry shown (0 .. GC_LAST_INDEX) */
extern int g_GC_EnterMethod;            /* 1 with -EXT, else 0; never read */
extern unsigned short g_GC_wInputMethod;    /* the input widget's input method */
extern QString g_GC_Enter;              /* the text typed in the start window */
extern unsigned char g_GC_bAttrFlag;    /* the entry has attributes (entry byte 0x33) */
extern long g_GC_lAttrAddr;             /* their address in the data file (entry +0x34) */
extern unsigned int g_GC_imageIndex;    /* the attribute shown: 0 all, else one */
extern char *pcDelByte;                 /* delSomeWord: bytes left out of a headword */
extern char *pcDelWord;                 /* delSomeWord: GBK characters left out */

/* The last entry index of GuChnDic.bin (12074 entries). */
#define GC_LAST_INDEX 12073

void GCSetFontSize(unsigned short size);    /* 12, 16 or 24 points into the setup */
int GCGetFontSize();                        /* the setup's size in points */
void GCTTSSetMode(const char *text);        /* speaks text (GBK) */

#endif
