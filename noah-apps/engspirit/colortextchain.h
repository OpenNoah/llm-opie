/*
 * colortextchain.h: the coloured word lines of the music games (vendor TU
 * 0x5985a0..0x59ddc0). A ColorTextChain lays a string out character by
 * character inside a rectangle; each character has a colour code:
 *   0 hidden, 1 dark grey, 2 pink (right), 3 black (wrong), 4 violet,
 *   5 blue, 6 blank (a blue box to fill in).
 */
#ifndef COLORTEXTCHAIN_H
#define COLORTEXTCHAIN_H

#include <qpoint.h>
#include <qrect.h>
#include <qfont.h>
#include <qstring.h>
#include <qpainter.h>
#include <vector>

/* size 16 */
struct ColorChar
{
    QPoint pos;                     /* +0x0 baseline position */
    QChar ch;                       /* +0x8 */
    unsigned int color;             /* +0xc colour code */

    ColorChar();
    /* The leading part of s up to the first non-ASCII character. */
    static QString TrimChinese(const QString &s);
};

/* size 36 */
class ColorTextChain
{
public:
    ColorTextChain();
    virtual ~ColorTextChain();
    void setGeometry(const QRect &r);
    int GetCharCount();
    int GetNextCharPos(int i);
    QChar GetAChar(int i);
    int GetFirstCharPos();
    void SetColor(int i, int color, QChar c);
    void SetString(const QString &s, unsigned int color);
    void Paint(QPainter &p, int i);
    void Paint(QPainter &p);
protected:
    std::vector<ColorChar> chars;   /* +0x4 */
    QRect rect;                     /* +0x10 */
    QFont font;                     /* +0x20 */
};

/* The drum game's line: letters blanked out (colour 6) to be hit in order. */
class DrumColorTextChain : public ColorTextChain
{
public:
    bool GetResult();
    bool IsFinished();
    void Miss();
    bool Hit(QChar c);
    void ReCalculLayout();
    void RandomBlank(int n);
};

/* The piano game's lines. */
class MusicianColorTextChain : public ColorTextChain
{
public:
    int End();
    int GetRedCharCount();
    int GetCharNum(int n);
    void ReCalculLayout();
    void AppendStringAt(int x, const QString &s, unsigned int color);
};

#endif
