/*
 * Text with characters that GBK or the fonts have not. In the text stand for them:
 *   \6c \7c \8c   phonetic symbol c
 *   \Sc           pinyin letter c
 *   \P<...>       phonetic letters
 */
#include "msgcluedlg.h"         // not needed; with it the compiler makes the same code as the vendor's
#include <qstring.h>
#include <qtextcodec.h>
#include "nmchar.h"
#include <qpainter.h>
#include <qrect.h>
#include <qfontmetrics.h>
#include <string.h>
#include "glyphs.h"
#include "glyphs.inc"

extern "C" {
T_RULE RULE[3] = { { 62, 0x20, 2, 16, 32 }, { 95, 0x21, 2, 16, 32 }, { 255, 1, 1, 16, 16 } };
}

static unsigned char s_width[3] = { 8, 6, 8 };
extern "C" {
unsigned char *pCharAll[3] = { CUSTOM_CHAR_PY, CUSTOM_CHAR_YB, CUSTOM_CHAR_TS };
}

int NM_DrawCustomChar(QPainter *dc, int x, int y, unsigned int ch, int type)
{
    unsigned short row, col, bit;
    int dots;
    unsigned char mask;

    if (type < 0 || type >= 3)
        return 1;
    ch -= RULE[type].nFirst;
    if (ch > (unsigned int)RULE[type].nMax)
        return 1;
    if (type == 1)
        y += 3;
    int index = ch * RULE[type].nSize;
    for (row = 0; row < RULE[type].nRows; row++) {
        int px = x;
        for (col = 0; col < RULE[type].nRowBytes; col++) {
            mask = 0x80;
            dots = pCharAll[type][index];
            for (bit = 0; bit < 8; bit++) {
                if (dots & mask)
                    dc->drawPoint(px, y);
                px++;
                mask >>= 1;
            }
            index++;
        }
        y++;
    }
    return 0;
}

/* The type of character after the backslash at i, -1: none; p goes behind the sign */
static inline int charType(const unsigned char *&p, int i, int length)
{
    if (i < length - 2) {
        if (p[1] >= '6' && p[1] <= '8') {
            p += 2;
            return 2;
        }
        if (p[1] == 'S') {
            p += 2;
            return 0;
        }
        if (p[1] == 'P' && p[2] == '<') {
            p += 2;
            return 1;
        }
    }
    p += 2;
    return -1;
}

void NM_RowTextOut(QPainter *dc, const QRect &rect, const char *text)
{
    QFontMetrics metrics(dc->font());
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    char part[256];
    int length = strlen(text);
    int x = rect.left() + 1;
    int y = rect.top();

    memset(part, 0, sizeof(part));
    bool phonetic = false;
    const unsigned char *p = (const unsigned char *)text;
    int count = 0;
    int width = 0;
    for (int i = 0; i < length; i++, p++) {
        if (phonetic) {
            if (*p == '>')
                phonetic = false;
            else if (*p != '<') {
                NM_DrawCustomChar(dc, x + width, y, *p, 1);
                width += s_width[1];
            }
        } else { unsigned char c = *p; if (c == '\\') {
            int type = charType(p, i, length);
            i += 2;
            if (part[0]) {
                QString s = codec->toUnicode(part);
                dc->drawText(x + width, y + 14, s);
                width += metrics.width(s);
                memset(part, 0, sizeof(part));
                count = 0;
            }
            if (type == 0) {
                NM_DrawCustomChar(dc, x + width, y, *p, 0);
                width += s_width[0];
            } else if (type == 2) {
                NM_DrawCustomChar(dc, x + width, y, *p, 2);
                width += s_width[2];
            } else
                phonetic = true;
        } else if (*p == '\n') {
            if (part[0]) {
                y += 14;
                QString s = codec->toUnicode(part);
                dc->drawText(x + width, y, s);
                memset(part, 0, sizeof(part));
                width = 0;
                count = 0;
            } else {
                y += 14;
                width = 0;
            }
        } else {
#ifdef NOAH_HOST_PORT           // the text is not checked
            if (count < 255)
#endif
            {
            part[count] = *p;
            count++;
            }
        }
        }
    }
    if (part[0]) {
        QString s = codec->toUnicode(part);
        dc->drawText(x + width, y + 14, s);
        width += metrics.width(s);
        memset(part, 0, sizeof(part));
    }
}
