/*
 * idiomglobal.h: the state idiomdic (成语大辞典) shares between its windows.
 * The two exported variables keep the vendor's names; the rest is ours.
 */
#ifndef IDIOMGLOBAL_H
#define IDIOMGLOBAL_H

#include <qstring.h>

/* The font family of the windows. Every object of the vendor binary
   constructs its own copy of this string at start-up, so the vendor
   defined it static in a header they all include (as modernchi does).
   The variable name is ours. */
static QString g_idiomFontFamily("noah");

/* Started with -EXT: only the query-service receiver runs. */
extern bool g_CHS_bQueryFlag;
extern unsigned short currentMethod;    /* the input widget's input method */

#endif
