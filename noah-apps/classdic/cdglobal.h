/*
 * cdglobal.h: the font family of the classdic windows. The vendor's main,
 * entry, list and detail objects each construct their own copy of this
 * string at start-up, so the vendor defined it static in a header those
 * files include (the list box's object has no static initialiser). Only the
 * detail window uses it. The header and variable names are ours.
 */
#ifndef CDGLOBAL_H
#define CDGLOBAL_H

#include <qstring.h>

static QString g_cdFontFamily("noah");

#endif
