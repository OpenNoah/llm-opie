/*
 * lmecfont.h: the font family of the entry views. Every source file of the
 * vendor binary (the moc ones too) constructs its own copy of this string
 * at start-up, so the vendor defined it static in a header all the class
 * headers include (as newecdic's necfont.h). The header and variable names
 * are ours.
 */
#ifndef LMECFONT_H
#define LMECFONT_H

#include <qstring.h>

static QString g_lmecFontFamily("noah");

#endif
