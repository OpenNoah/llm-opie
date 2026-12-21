/*
 * ntglobal.h: the state newtech shares between its windows (one heap
 * structure, set up by NT_Init) and the helpers of main.cpp. The function
 * and variable names are exported by the vendor binary; the structure's
 * type and member names are ours.
 */
#ifndef NTGLOBAL_H
#define NTGLOBAL_H

#include <qstring.h>
#include "dictquery.h"

/* The font family of the windows. Every object of the vendor binary with
   windows (and main) constructs its own copy of this string at start-up,
   so the vendor defined it static in a header they all include. The
   variable name is ours. */
static QString g_ntFontFamily("noah");

/* 24 bytes (operator new in NT_Init). */
struct NTGlobalVar {
    QString opiepath;               /* +0x00 getenv("OPIEDIR") */
    QString enter;                  /* +0x04 the text typed in the start window */
    UINT32 dwWordIndex;             /* +0x08 the entry shown */
    long direction;                 /* +0x0c 0: English->Chinese (NT*), 1: Chinese->English
                                       (NTCE*), from the first character typed */
    unsigned char bSpeakword;              /* +0x10 Speakword_Init succeeded */
    unsigned char bTTS;                    /* +0x11 TTS_Init succeeded */
    unsigned short wInputMethod;    /* +0x12 the input widget's input method */
    int bQueryFlag;                 /* +0x14 started with -EXT (dictionary query service) */
};

extern NTGlobalVar *g_NT_ptGlobalVar;

int NT_Init();                              /* 1: the data, speakword and TTS opened; 0: no data */
void NT_UnInit();
void NTSetFontSize(unsigned short size);    /* 12, 16 or 24 points into the setup */
int NTGetFontSize();                        /* the setup's size in points */
QString NT_Loadbmp(const char *dir, const char *file);  /* the embedded picture dir+file */
void NTTTSSetMode(const char *text);        /* speaks text (GBK) */

#endif
