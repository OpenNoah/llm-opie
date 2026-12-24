/*
 * colortextchain.cpp: ColorChar, ColorTextChain, DrumColorTextChain,
 * MusicianColorTextChain (vendor TU 0x5985a0..0x59ddc0). Function order
 * follows the vendor's addresses.
 *
 * Vendor quirks kept:
 * - MusicianColorTextChain::ReCalculLayout() reads and may write chars[i + 1]
 *   for the last character (one past the end of the vector), and computes
 *   rect.x()/rect.y() without using them.
 * - DrumColorTextChain::RandomBlank() loops forever if no character left can
 *   be blanked (GetCharCount() counts letters already blanked too).
 */
#include <stdlib.h>
#include <qfontmetrics.h>
#include <qpen.h>
#include <qbrush.h>

#include "colortextchain.h"

ColorTextChain::ColorTextChain()
    : rect(48, 124, 250, 65), font(QString("noah"), 16, QFont::Bold)
{
}

void ColorTextChain::SetString(const QString &s, unsigned int color)
{
    int i;
    chars.clear();
    int x = rect.x();
    int y = rect.y();
    QFontMetrics fm(font);
    for (i = 0; i < (int)s.length(); i++) {
        ColorChar c;
        c.ch = s[i];
        c.color = color;
        c.pos = QPoint(x, y);
        x += fm.width(s[i]);
        if (x > rect.x() + rect.width()) {
            x = rect.x();
            y += fm.height();
        }
        chars.push_back(c);
    }
}

ColorChar::ColorChar()
{
    color = 0;
}

/* Position value meaning "past the last character". */
int MusicianColorTextChain::End()
{
    return -1;
}

void ColorTextChain::setGeometry(const QRect &r)
{
    rect = r;
}

/* Sets the colour of position pos, and its character unless c is 0. */
void ColorTextChain::SetColor(int pos, int color, QChar c)
{
    if (chars.size() == 0)
        return;
    if (pos < 0 || pos >= (int)chars.size())
        return;
    chars[pos].color = color;
    if (c)
        chars[pos].ch = c;
}

/* Position of the first letter, or -1. */
int ColorTextChain::GetFirstCharPos()
{
    for (unsigned int i = 0; i < chars.size(); i++) {
        QChar c = chars[i].ch;
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
            return i;
    }
    return -1;
}

QChar ColorTextChain::GetAChar(int pos)
{
    if (chars.size() == 0)
        return QChar();
    if (pos < 0 || pos >= (int)chars.size())
        return QChar();
    return chars[pos].ch;
}

/* Position of the next letter after pos, or -1. */
int ColorTextChain::GetNextCharPos(int pos)
{
    if (chars.size() == 0)
        return -1;
    if (pos < 0 || pos >= (int)chars.size())
        return -1;
    for (int i = pos + 1; i < (int)chars.size(); i++) {
        QChar c = chars[i].ch;
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
            return i;
    }
    return -1;
}

/* Number of letters before position pos (End(): all). */
int MusicianColorTextChain::GetCharNum(int pos)
{
    int n = 0;
    if (pos == -1)
        pos = chars.size();
    for (int i = 0; i < pos; i++) {
        QChar c = chars[i].ch;
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
            n++;
    }
    return n;
}

/* Number of letters. */
int ColorTextChain::GetCharCount()
{
    int n = 0;
    for (int i = chars.size() - 1; i >= 0; i--) {
        QChar c = chars[i].ch;
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
            n++;
    }
    return n;
}

/* Number of letters played right (pink). */
int MusicianColorTextChain::GetRedCharCount()
{
    int n = 0;
    for (int i = chars.size() - 1; i >= 0; i--) {
        QChar c = chars[i].ch;
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            if (chars[i].color == 2)
                n++;
        }
    }
    return n;
}

/* Fills the first blank with c: true (pink) if c is the right letter. */
bool DrumColorTextChain::Hit(QChar c)
{
    for (int i = 0; i < chars.size(); i++) {
        if (chars[i].color == 6) {
            if (chars[i].ch == c) {
                chars[i].color = 2;
                return true;
            }
            chars[i].ch = c;
            chars[i].color = 3;
            return false;
        }
    }
    return false;
}

/* Marks the first blank wrong. */
void DrumColorTextChain::Miss()
{
    for (int i = 0; i < chars.size(); i++) {
        if (chars[i].color == 6) {
            chars[i].color = 3;
            break;
        }
    }
}

bool DrumColorTextChain::IsFinished()
{
    for (int i = 0; i < chars.size(); i++) {
        if (chars[i].color == 6)
            return false;
    }
    return true;
}

/* true unless a letter was answered wrong (colour 3); false while a blank is
 * left. */
bool DrumColorTextChain::GetResult()
{
    for (int i = 0; i < chars.size(); i++) {
        if (chars[i].color == 6)
            return false;
        if (chars[i].color == 3)
            return false;
    }
    return true;
}

void ColorTextChain::Paint(QPainter &p)
{
    for (unsigned int i = 0; i < chars.size(); i++)
        Paint(p, i);
}

ColorTextChain::~ColorTextChain()
{
}

void ColorTextChain::Paint(QPainter &p, int i)
{
    if (chars.size() == 0)
        return;
    if (i < 0 || i >= (int)chars.size())
        return;
    p.setFont(font);
    ColorChar c = chars[i];
    switch (c.color) {
    case 0:
        return;
    case 1:
        p.setPen(QPen(Qt::darkGray));
        break;
    case 2:
        p.setPen(QPen(QColor(236, 0, 140)));
        break;
    case 4:
        p.setPen(QPen(QColor(227, 119, 255)));
        break;
    case 5:
        p.setPen(QPen(QColor(22, 120, 201)));
        break;
    case 3:
        p.setPen(QPen(Qt::black));
        break;
    case 6:
        p.fillRect(c.pos.x(), c.pos.y() - 16, 11, 16, QBrush(QColor(22, 120, 201)));
        return;
    }
    p.drawText(c.pos, QString(c.ch));
}

QString ColorChar::TrimChinese(const QString &s)
{
    QString r;
    for (int i = 0; i < s.length(); i++) {
        QChar c = s[i];
        if (c.unicode() > 0x80)
            break;
        r += c;
    }
    return r;
}

/* Appends s at x on the first line of rect, wrapping like SetString(). */
void MusicianColorTextChain::AppendStringAt(int x0, const QString &s, unsigned int color)
{
    int i;
    int x = x0;
    int y = rect.y();
    QFontMetrics fm(font);
    for (i = 0; i < (int)s.length(); i++) {
        ColorChar c;
        c.ch = s[i];
        c.color = color;
        c.pos = QPoint(x, y);
        x += fm.width(s[i]);
        if (x > rect.x() + rect.width()) {
            x = rect.x();
            y += fm.height();
        }
        chars.push_back(c);
    }
}

/* Blanks n random letters (at most all of them). */
void DrumColorTextChain::RandomBlank(int n)
{
    int count = GetCharCount();
    if (count == 0)
        return;
    if (count < n)
        n = count;
    int k = 0;
#ifdef NOAH_HOST_PORT
    /* only the letters that are not blank yet, or the search never ends */
    int left = 0;
    for (int c = 0; c < (int)chars.size(); c++) {
        if (chars[c].color != 6
            && ((chars[c].ch >= QChar('a') && chars[c].ch <= QChar('z'))
                || (chars[c].ch >= QChar('A') && chars[c].ch <= QChar('Z'))))
            left++;
    }
    if (n > left)
        n = left;
#endif
    /* Vendor quirk: loops forever when fewer than n letters are left
     * unblanked (GetCharCount() also counts blanked letters). */
    while (k < n) {
        int pos = rand() % chars.size();
    retry:
        if (chars[pos].color != 6
            && ((chars[pos].ch >= QChar('a') && chars[pos].ch <= QChar('z'))
                || (chars[pos].ch >= QChar('A') && chars[pos].ch <= QChar('Z')))) {
            chars[pos].color = 6;
            k++;
        } else {
            pos++;
            pos %= chars.size();
            goto retry;
        }
    }
}

/* Lays the characters out from the top left of rect (blanks are 12 wide). */
void DrumColorTextChain::ReCalculLayout()
{
    int i;
    int x = rect.x();
    int y = rect.y();
    QFontMetrics fm(font);
    for (i = 0; i < chars.size(); i++) {
        chars[i].pos = QPoint(x, y);
        if (chars[i].color == 6)
            x += 12;
        else
            x += fm.width(chars[i].ch);
        if (x > rect.x() + rect.width()) {
            x = rect.x();
            y += fm.height();
        }
    }
}

/* Pushes overlapping characters to the right. */
void MusicianColorTextChain::ReCalculLayout()
{
    int i;
    int x = rect.x();
    int y = rect.y();
    QFontMetrics fm(font);
    for (i = 0; i < (int)chars.size(); i++) {
        int right = chars[i].pos.x() + fm.width(chars[i].ch);
        /* Vendor quirk: chars[i + 1] is past the end for the last one. */
#ifndef __mips__
        if (i + 1 == (int)chars.size())
            break;
#endif
        if (chars[i + 1].pos.x() < right)
            chars[i + 1].pos.setX(right);
    }
}
