/*
 * gradefont.h: the font family of the gradedic windows. The vendor's main,
 * entry, input, list, detail and dictinfo objects (and the moc objects of
 * the last five) each construct their own copy of this string at start-up,
 * so the vendor defined it static in a header those class headers include
 * (lineedit and itembtn do not: their objects have no static initialiser).
 * The header and variable names are ours.
 */
#ifndef GRADEFONT_H
#define GRADEFONT_H

#include <qstring.h>

static QString g_gradeFontFamily("noah");

#endif
