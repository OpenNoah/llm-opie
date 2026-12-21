/*
 * cbfont.h: the font family of the standingdic windows. The vendor's main,
 * entry, input, list, detail and dictinfo objects each construct their own
 * copy of this string at start-up, so the vendor defined it static in a
 * header those files include (lineedit does not: its object has no static
 * initialiser). The header and variable names are ours.
 */
#ifndef CBFONT_H
#define CBFONT_H

#include <qstring.h>

static QString g_cbFontFamily("noah");

#endif
