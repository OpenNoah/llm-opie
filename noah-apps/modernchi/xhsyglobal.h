/*
 * xhsyglobal.h: the state modernchi (现代汉语) shares between its windows.
 * The two exported variables keep the vendor's names; the rest is ours.
 */
#ifndef XHSYGLOBAL_H
#define XHSYGLOBAL_H

#include <qstring.h>

/* The font family of the windows. Every object of the vendor binary
   constructs its own copy of this string at start-up, so the vendor
   defined it static in a header they all include (as ancientchi does).
   The variable name is ours. */
static QString g_xhFontFamily("noah");

/* The type of the entry indexes in the slots' signatures (reDisplay,
   clicked); the vendor's own typedef. */
typedef int INT32;

extern bool g_isListWndFlag;            /* the word list window is up */
extern unsigned short currentMethod;    /* the input widget's input method */

#endif
