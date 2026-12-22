/*
 * oxglobal.h: the state oxforddict shares between its windows (one heap
 * structure, set up by OX_Init) and the helpers of main.cpp. The function
 * and variable names are exported by the vendor binary; the structure's
 * type and member names are ours.
 */
#ifndef OXGLOBAL_H
#define OXGLOBAL_H

#include <qstring.h>
#include "dictquery.h"

/* 24 bytes (operator new in OX_Init). */
struct OXGlobalVar {
    QString opiepath;               /* +0x00 getenv("OPIEDIR") */
    QString enter;                  /* +0x04 the initial input of the word list (never set) */
    UINT32 dwWordIndex;             /* +0x08 the entry shown */
    UINT32 dwWordCount;             /* +0x0c OXGetWordCount() */
    unsigned char bTTS;             /* +0x10 TTS_Init succeeded */
    unsigned char bTTSPlaying;      /* +0x11 the entry window is reading aloud */
    int bQueryFlag;                 /* +0x14 0 (never read) */
};

extern OXGlobalVar *g_OX_ptGlobalVar;

int OX_Init(QString file);                  /* 1: the dictionary (file) opened; 0: not */
void OX_UnInit();
void OXSetFontSize(unsigned short size);    /* 12, 16 or 24 points into the setup */
int OXGetFontSize();                        /* the setup's size in points */
QString OX_Loadbmp(const char *dir, const char *file);  /* the embedded picture dir+file */
void OXTTSSetMode(const char *text);        /* speaks text (GBK) */

#endif
