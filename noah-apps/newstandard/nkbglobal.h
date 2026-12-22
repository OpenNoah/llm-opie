/*
 * nkbglobal.h: the state newstandard (新课标) shares between its windows.
 * The exported variables keep the vendor's names; the rest is ours.
 */
#ifndef NKBGLOBAL_H
#define NKBGLOBAL_H

#include <qstring.h>

/* The font family of the windows. Every source object of the vendor binary
   except button.o, and the moc objects of wordlist.h and querymain.h, construct
   their own copy of this string at start-up, so the vendor defined it static in
   a header they include (as idiomdic does). The variable name is ours. */
static QString g_nkbFontFamily("noah");

class QWidget;
class NKBDisplay;

extern QString g_NKB_Opie_Path;         /* $OPIEDIR */
extern QString g_NKB_Opie_Pic_Path;     /* the same, never read (vendor) */
extern QString g_NKB_Opie_Data_Path;    /* $OPIEDIR/data/ */
extern bool g_NKB_bQueryFlag;
extern bool g_bCanSpeak;                /* Speakword_Init succeeded */
extern bool g_bCanTTSSpeak;             /* TTS_Init succeeded */
extern unsigned short m_wFontSize;      /* the entry window's: 12, 16 or 24 */
extern unsigned int g_NKB_dwWordIndex;  /* the entry shown */
extern QWidget *g_pDispParent;
extern NKBDisplay *g_pDisplay;          /* the entry window */

#endif
