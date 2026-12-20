/*
 * formatstring.cpp: FormatStringNode and FormatString (vendor TU
 * 0x642ea0..0x646720). Function order follows the vendor's addresses.
 *
 * Vendor quirks kept:
 * - FormatStringNode::operator= leaks the old font and colour.
 * - FormatString::draw() compares node pos + cnt with its predecessor
 *   before checking that it exists: at the end of the string it reads one
 *   node past the list (QValueList::operator[] asserts / reads the end
 *   node).
 */
#include <qpainter.h>
#include <qpen.h>
#include <qfontmetrics.h>

#include "formatstring.h"

FormatStringNode::FormatStringNode()
{
    font = 0;
    color = 0;
}

int FormatStringNode::operator!=(const FormatStringNode &o)
{
    int same_font;
    int same_color;

    if (font == NULL && o.font == NULL)
        same_font = 1;
    else if (font != NULL && o.font != NULL) {
        if (*font == *o.font)
            same_font = 1;
        else
            same_font = 0;
    } else
        same_font = 0;
    if (color == NULL && o.color == NULL)
        same_color = 1;
    else if (color != NULL && o.color != NULL) {
        if (*color == *o.color)
            same_color = 1;
        else
            same_color = 0;
    } else
        same_color = 0;
    if (same_font && same_color)
        return 0;
    return 1;
}

int FormatStringNode::operator==(const FormatStringNode &o)
{
    int same_font;
    int same_color;

    if (font == NULL && o.font == NULL)
        same_font = 1;
    else if (font != NULL && o.font != NULL) {
        if (*font == *o.font)
            same_font = 1;
        else
            same_font = 0;
    } else
        same_font = 0;
    if (color == NULL && o.color == NULL)
        same_color = 1;
    else if (color != NULL && o.color != NULL) {
        if (*color == *o.color)
            same_color = 1;
        else
            same_color = 0;
    } else
        same_color = 0;
    if (same_font && same_color)
        return 1;
    return 0;
}

FormatStringNode &FormatStringNode::operator=(const FormatStringNode &o)
{
    if (this == &o)
        return *this;
    /* Vendor quirk: the old font and colour are not deleted */
    if (o.font != NULL)
        font = new QFont(*o.font);
    else
        font = 0;
    if (o.color != NULL)
        color = new QColor(*o.color);
    else
        color = 0;
    return *this;
}

FormatStringNode::FormatStringNode(const FormatStringNode &o)
{
    if (o.font != NULL)
        font = new QFont(*o.font);
    else
        font = 0;
    if (o.color != NULL)
        color = new QColor(*o.color);
    else
        color = 0;
}

FormatStringNode::~FormatStringNode()
{
    if (font != NULL)
        delete font;
    if (color != NULL)
        delete color;
}

int FormatString::unsetFormat(int start, int len, int color, int font)
{
    if (start < 0 || len == 0)
        return 0;
    int n = length();
    if (n <= 0)
        return 0;
    if (start >= n)
        return 0;
    int rest = n - start;
    if (len < 0 || len > rest)
        len = rest;
    for (int i = 0; i < len; i++) {
        if (font && nodes[start + i].font) {
            delete nodes[start + i].font;
            nodes[start + i].font = 0;
        }
        if (color && nodes[start + i].color) {
            delete nodes[start + i].color;
            nodes[start + i].color = 0;
        }
    }
    return 1;
}

int FormatString::setFormat(int start, int len, const QColor *color, const QFont *font)
{
    if (start < 0 || len == 0)
        return 0;
    int n = length();
    if (n <= 0)
        return 0;
    if (start >= n)
        return 0;
    int rest = n - start;
    if (len < 0 || len > rest)
        len = rest;
    for (int i = 0; i < len; i++) {
        if (font) {
            if (nodes[start + i].font)
                delete nodes[start + i].font;
            nodes[start + i].font = new QFont(*font);
        }
        if (color) {
            if (nodes[start + i].color)
                delete nodes[start + i].color;
            nodes[start + i].color = new QColor(*color);
        }
    }
    return 1;
}

int FormatString::draw(QPainter *p, int x, int y)
{
    int pos;
    int cnt;

    if (p == NULL)
        return 0;
    if (!p->isActive())
        return 0;
    int n = length();
    if (n <= 0)
        return 0;
    for (pos = 0, cnt = 0; pos < n; ) {
        int rest = n - pos;
        int w;
        int saved;
        int h;
        while (cnt < rest) {
            cnt++;
            /* Vendor quirk: reads nodes[n] at the end */
            if (nodes[pos + cnt - 1] != nodes[pos + cnt])
                break;
        }
        if (nodes[pos].font != NULL || nodes[pos].color != NULL) {
            saved = 1;
            p->save();
            if (nodes[pos].font)
                p->setFont(*nodes[pos].font);
            if (nodes[pos].color) {
                QPen pen;
                pen.setColor(*nodes[pos].color);
                p->setPen(pen);
            }
        } else
            saved = 0;
        w = p->fontMetrics().width(mid(pos, cnt));
        h = p->fontMetrics().height();
        p->drawText(x, y + h, mid(pos, cnt));
        if (saved)
            p->restore();
        x += w;
        pos += cnt;
        cnt = 0;
    }
    return 1;
}

FormatString::~FormatString()
{
}

FormatString &FormatString::operator=(const char *s)
{
    FormatStringNode node;
    QString::operator=(s);
    nodes.clear();
    int i;
    int n = length();
    for (i = 0; i < n; i++)
        nodes.append(node);
    return *this;
}

FormatString &FormatString::operator=(const QString &s)
{
    FormatStringNode node;
    QString::operator=(s);
    nodes.clear();
    int i;
    int n = length();
    for (i = 0; i < n; i++)
        nodes.append(node);
    return *this;
}

FormatString &FormatString::operator=(const FormatString &s)
{
    if (this == &s)
        return *this;
    QString::operator=(s);
    nodes = s.nodes;
    return *this;
}

FormatString::FormatString(const FormatString &s)
    : QString(s)
{
    nodes = s.nodes;
}

FormatString::FormatString(const QString &s)
    : QString(s)
{
    FormatStringNode node;
    int i;
    int n = length();
    nodes.clear();
    for (i = 0; i < n; i++)
        nodes.append(node);
}

FormatString::FormatString(const char *s)
    : QString(s)
{
    FormatStringNode node;
    int i;
    int n = length();
    nodes.clear();
    for (i = 0; i < n; i++)
        nodes.append(node);
}

FormatString::FormatString()
{
}
