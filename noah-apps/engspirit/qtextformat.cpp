/*
 * qtextformat.cpp: QTextFormat (vendor TU 0x61e590..0x61eac0).
 *
 * Vendor quirk: a character wider than width on its own (or the first
 * character of the text if it overflows) appends an empty line first.
 */
#include <qfont.h>
#include <qfontmetrics.h>

#include "qtextformat.h"

void QTextFormat::StringToStringList(const QString &text, QStringList &list, int width,
                                     const char *family, int size)
{
    if (text.length() == 0)
        return;
    if (width <= 0)
        return;

    QFont font(QString(family), size);
    QFontMetrics fm(font);
    list.clear();
    int i = 0;
    QString line;
    for (i = 0; i < (int)text.length(); i++) {
        if (QChar('\n') == text[i]) {
            list.append(line);
            line = "";
        } else if (fm.width(line) + fm.width(text[i]) > width) {
            list.append(line);
            line = text[i];
        } else {
            line += text[i];
        }
    }
    if (line.length())
        list.append(line);
}
