/*
 * formatstring.h: FormatStringNode, the font and colour of one character,
 * and a QString carrying one node per character, drawn run by run (vendor
 * TU 0x642ea0..0x646720). The string class is never called from outside
 * its TU, so none of its members are exported: its name and the member
 * names are ours.
 */
#ifndef FORMATSTRING_H
#define FORMATSTRING_H

#include <qstring.h>
#include <qfont.h>
#include <qcolor.h>
#include <qvaluelist.h>

class QPainter;

/* size 8 */
class FormatStringNode
{
public:
    FormatStringNode();
    int operator!=(const FormatStringNode &o);
    int operator==(const FormatStringNode &o);              /* not exported */
    FormatStringNode &operator=(const FormatStringNode &o); /* not exported */
    FormatStringNode(const FormatStringNode &o);
    ~FormatStringNode();

    QFont *font;            /* +0 NULL = the painter's */
    QColor *color;          /* +4 NULL = the painter's */
};

/* size 8 (name ours) */
class FormatString : public QString
{
public:
    /* Drops the font (font != 0) and/or colour (color != 0) of len
     * characters from start (len < 0: to the end). */
    int unsetFormat(int start, int len, int color, int font);
    int setFormat(int start, int len, const QColor *color, const QFont *font);
    /* Draws the string with its top-left corner at (x, y). */
    int draw(QPainter *p, int x, int y);
    ~FormatString();
    FormatString &operator=(const char *s);
    FormatString &operator=(const QString &s);
    FormatString &operator=(const FormatString &s);
    FormatString(const FormatString &s);
    FormatString(const QString &s);
    FormatString(const char *s);
    FormatString();

private:
    QValueList<FormatStringNode> nodes;     /* +4 one per character */
};

#endif
