/*
 * necfont.h: the font family of the entry views. Every source file of the
 * vendor binary (the moc ones too) constructs its own copy of this string
 * at start-up, so the vendor defined it static in a header all the class
 * headers include. The header and variable names are ours.
 */
#ifndef NECFONT_H
#define NECFONT_H

#include <qstring.h>

static QString g_necFontFamily("noah");

#endif
