/*
 * qtextformat.h: word-wrap helper (vendor TU 0x61e590..0x61eac0, followed by
 * its weak QString::operator=(QChar)).
 */
#ifndef QTEXTFORMAT_H
#define QTEXTFORMAT_H

#include <qstring.h>
#include <qstringlist.h>

/* No data members, never instantiated. */
class QTextFormat
{
public:
    /* Splits text into lines no wider than width pixels in the font
     * (family, size); '\n' forces a break. */
    static void StringToStringList(const QString &text, QStringList &list, int width,
                                   const char *family, int size);
};

#endif
