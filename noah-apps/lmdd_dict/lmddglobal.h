/*
 * lmddglobal.h: the state lmdd_dict shares between its windows (one heap
 * structure, set up by Lmdd_Init) and the helpers of main.cpp. The function
 * and variable names are exported by the vendor binary (except the two
 * uncalled helpers, see main.cpp); the structure's type and member names
 * are ours.
 */
#ifndef LMDDGLOBAL_H
#define LMDDGLOBAL_H

#include <qstring.h>
#include "dictquery.h"

/* 20 bytes (operator new in Lmdd_Init). */
struct LmddGlobalVar {
    QString opiepath;               /* +0x00 getenv("OPIEDIR") */
    QString enter;                  /* +0x04 the text typed in the start window */
    UINT32 dwWordIndex;             /* +0x08 the entry shown */
    unsigned char bSpeakword;       /* +0x0c Speakword_Init succeeded */
    unsigned char bTTS;             /* +0x0d TTS_Init succeeded */
    unsigned short wInputMethod;    /* +0x0e the input widget's input method */
    int bQueryFlag;                 /* +0x10 started with -EXT (dictionary query service) */
};

extern LmddGlobalVar *g_LMDD_GlobalVar;
extern bool g_isListWndFlag;          /* set by the word list's constructor */
extern bool isListWnd;                /* the entry window was opened from an
                                         attribute list (display.cpp) */

int Lmdd_Init();                            /* 1: the data, speakword and TTS opened; 0: no data */
void Lmdd_UnInit();
void CHSSetFontSize(unsigned short size);   /* 12, 16 or 24 points into the setup */
unsigned short CHSGetFontSize();            /* the setup's size in points */
/* s = the GBK headword in with the engine's preprocessing (sort option
   0x200) and without digits. */
void procLmddString(QString &s, const char *in);
QString Lmdd_Loadbmp(const char *dir, const char *file);   /* uncalled (unexported) */
void LmddTTSSetMode(const char *text);                     /* uncalled (unexported) */

#endif
