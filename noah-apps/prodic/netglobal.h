/*
 * netglobal.h: the state prodic (专业词典) shares between its windows. The
 * exported variables keep the vendor's names; the rest is ours.
 */
#ifndef NETGLOBAL_H
#define NETGLOBAL_H

#include <qstring.h>
#include "netengine.h"

extern QString g_NET_Opie_Path;         /* $OPIEDIR */
extern QString g_NET_Opie_Pic_Path;     /* the same, never read (vendor) */
extern QString g_NET_Opie_Data_Path;    /* $OPIEDIR/data/ */
extern unsigned int g_NET_dwWordIndex;  /* the entry shown */
extern bool g_bCanSpeak;                /* Speakword_Init succeeded */
extern bool g_bCanTTSSpeak;             /* TTS_Init succeeded */
extern unsigned short m_wFontSize;      /* the entry window's: 12, 16 or 24 */
extern QString g_strCaption;            /* the open dictionary's name */
extern bool g_engine;                   /* the open dictionary's engine: TRUE CENET_*
                                           (Chinese-English), FALSE ECNET_* */
extern unsigned int g_dwWordMax;        /* its number of entries */
extern unsigned short usDefVal;         /* the word list's input method ... */
extern unsigned short usGroup;          /* ... and the methods to choose from */

/* The open dictionary's engine, chosen by g_engine. Inline in the vendor's
   code: how the results are converted at the calls shows that a function
   returning int is between the engines and their callers. The names are ours. */
inline unsigned int NET_GetEntryCount()
{
    return g_engine ? CENET_GetEntryCount() : ECNET_GetEntryCount();
}

inline int NET_GetEntryByIndex(unsigned int index, char *buf)
{
    return g_engine ? CENET_GetEntryByIndex(index, buf) : ECNET_GetEntryByIndex(index, buf);
}

inline int NET_GetWordlistByIndex(unsigned int index, unsigned int before, unsigned int count,
                                  unsigned int size, char *buf)
{
    return g_engine ? CENET_GetWordlistByIndex(index, before, count, size, buf)
                    : ECNET_GetWordlistByIndex(index, before, count, size, buf);
}

inline unsigned int NET_GetEntryIndexByHeadword(const char *word, int nearest)
{
    return g_engine ? CENET_GetEntryIndexByHeadword(word, nearest)
                    : ECNET_GetEntryIndexByHeadword(word, nearest);
}

#endif
