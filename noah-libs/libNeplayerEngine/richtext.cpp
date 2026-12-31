/*
 * richtext.cpp: text with control codes (see neplayerengine.h), its rows, and the
 * resources of a movie.
 */
#include <qfont.h>
#include <qpixmap.h>
#include <qstring.h>
#include <ctype.h>
#include <string.h>

#include "engine.h"
#include "glyphs.h"

extern "C" {
#include "glyphs.inc"
T_RULE RULE[3] = { { 62, 0x20, 2, 16, 32 }, { 95, 0x21, 2, 16, 32 }, { 255, 1, 1, 16, 16 } };
unsigned char CHWIDTH[3] = { 8, 6, 8 };
unsigned char *pCharAll[3] = { CUSTOM_CHAR_PY, CUSTOM_CHAR_YB, CUSTOM_CHAR_TS };
}

#define NM_ROW_STEP 16          /* scrolling a picture */
#define NM_LINK_MARK 0x0b

/* One kind of resource of a V2 movie: a 16-bit number of entries and their offsets of
   `bytes` bytes. id counts from 0. vendor: id equal to the number is let through. */
#define NM_RESOURCE_START(field, message) \
    NM_FileSeek(p, g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[field] + g_tNeplayerEngine.dwOffset, \
                SEEK_SET); \
    NM_FileRead(aCount, 1, 2, p); \
    nIDtmp = NM_GETWORD(aCount); \
    if (nIDtmp < id || id < 0) { \
        message; \
        return NM_BAD_PARAM; \
    }
#define NM_RESOURCE_PLACE(field, bytes, get) \
    NM_FileSeek(p, g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[field] + id * bytes + \
                       g_tNeplayerEngine.dwOffset + 2, SEEK_SET); \
    NM_FileRead(aAddr, 1, bytes, p); \
    *offset = get(aAddr); \
    NM_FileSeek(p, g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[field] + id * bytes + \
                       g_tNeplayerEngine.dwOffset + 2 + bytes, SEEK_SET); \
    NM_FileRead(aAddr, 1, bytes, p); \
    dwNext = get(aAddr);
#define NM_RESOURCE_LEN() \
    *len = dwNext - *offset;
/* The last one of the last kind ends with the movie. */
#define NM_RESOURCE_LEN_LAST() \
    if (dwNext < g_tNeplayerEngine.dwLength) \
        *len = dwNext - *offset; \
    else \
        *len = g_tNeplayerEngine.dwLength - *offset;
#define NM_ID_MESSAGE printf("((nIDtmp < nID) || (nID < 0))")

/* Reads a picture: one byte type (3 to 6), five more, the file. */
#define NM_READ_IMAGE(image) \
    buf = (char *)NM_Malloc(len); \
    if (!buf) \
        return NM_NO_MEMORY; \
    memset(aExt, 0, sizeof(aExt)); \
    NM_FileSeek(fp, offset, SEEK_SET); \
    if (NM_FileRead(buf, 1, len, fp) < len || !NM_GetBitmapExt(buf[0], aExt)) { \
        NM_SAFE_FREE(buf); \
        return NM_FAIL; \
    } \
    status = NM_LoadBitmapFromMem(0, image, buf + 6, len - 6, aExt); \
    NM_SAFE_FREE(buf); \
    return (unsigned char)status;

static void setFontSize(QPainter *dc, unsigned char size);
static void setFontStyle(QPainter *dc, unsigned char style);
static NM_LONG controlCode(QPainter *dc, const unsigned char *text, NM_LONG len, unsigned short *height,
                           unsigned char *spacing, unsigned char *style);
static NM_LONG drawLink(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG h, short right, const unsigned char *text,
                        unsigned short *len, unsigned short *width);
static T_LINK *newLink(QPainter *dc, NM_LONG right, NM_LONG x, const unsigned char *text, NM_LONG size,
                       NM_LONG *ok, unsigned short *len, unsigned short *width);
static NM_LONG typeSetRich(QPainter *dc, NM_LONG width, const unsigned char *text, NM_LONG len, NM_LONG whole,
                           NM_LONG *fit, unsigned short *w, unsigned short *h, unsigned char *spacing,
                           unsigned char *style);
static const char *wordAt(const char *text, QPainter *dc, NM_RECT r, NM_LONG rowH, NM_LONG *x, NM_LONG *y);
static NM_LONG loadImage(const unsigned char *text, NM_LONG size, QPixmap *image, NM_DWORD *align, NM_DWORD *valign);
static NM_LONG placeImage(T_RowInfo *row, const unsigned char *text, unsigned short x, QPixmap *image,
                          unsigned short *width, unsigned short *picX, unsigned short *textX);
NM_LONG RichText_Textout(QPainter *dc, NM_LONG x, NM_LONG y, short h, short right, unsigned char *text, NM_LONG size,
                         unsigned short *len, unsigned short *width, unsigned char *style);

int NM_GetCustomCharWidth(int type)
{
    if (type < 0 || type >= 3)
        return 8;
    return CHWIDTH[type];
}

QRgb NM_GetColorByIndex(unsigned char index)
{
    static const unsigned char aColor[16][3] = {
        { 0xff, 0xff, 0xff }, { 0xff, 0xff, 0x00 }, { 0xc0, 0xc0, 0xc0 }, { 0x00, 0xff, 0xff },
        { 0x00, 0xff, 0x00 }, { 0x80, 0x80, 0x80 }, { 0x80, 0x80, 0x00 }, { 0xff, 0x00, 0xff },
        { 0x00, 0x80, 0x80 }, { 0xff, 0x00, 0x00 }, { 0x00, 0x80, 0x00 }, { 0x80, 0x00, 0x80 },
        { 0x80, 0x00, 0x00 }, { 0x00, 0x00, 0xff }, { 0x00, 0x00, 0x80 }, { 0x00, 0x00, 0x00 }
    };
    unsigned char r = 0, g = 0, b = 0;
    if (index >= 16)
        index = 15;
    r = aColor[index][0];
    g = aColor[index][1];
    b = aColor[index][2];
    return qRgb(r, g, b);
}

/* The height from first to last; of a first one with a picture the visible part. */
static NM_DWORD rowsHeight(T_RowInfo *first, T_RowInfo *last)
{
    unsigned short h = 0;
    T_RowInfo *row = first;
    if (!first->picH) {
        while (last != row) {
            h += row->height;
            row = row->next;
        }
        h += row->height;
    } else {
        h = first->picH - first->picY;
        while (last != row) {
            row = row->next;
            h += row->height;
        }
    }
    return h;
}

/* Moves picY to the edge of a line of the text beside the picture. */
static void alignPicY(T_RowInfo *row, NM_LONG forward)
{
    unsigned short y = 0, top = 0, i = 0;
    if (row->valign == 1)
        top = (row->picH - row->textH) / 2;
    else if (row->valign == 2)
        top = row->picH - row->textH;
    y = row->picY;
    if (y > top && y < row->picH - top) {
        y = top;
        for (i = 0; i < row->sub[0]; i++) {
            if (y + (!forward ? (*(row->sub + i + 1) & 0xff) : 0) >= row->picY)
                break;
            y += (*(row->sub + i + 1) & 0xff);
        }
    }
    row->picY = row->picY >= y ? row->picY : y;
}

/* The first row to show after moving down by one; 0: the end is in sight. */
T_RowInfo *forwardRow(T_RowInfo *first, T_RowInfo *last, unsigned short h)
{
    T_RowInfo *row = 0;
    if (!last->next) {
        if (rowsHeight(first, last) <= h)
            return 0;
    }
    if (!first->picH) {
        row = first->next;
    } else {
        row = first;
        row->picY = row->picY + NM_ROW_STEP;
        alignPicY(row, 1);
        if (row->picY >= row->picH) {
            row->picY = 0;
            row = row->next;
        }
    }
    return row;
}

T_RowInfo *backwardRow(T_RowInfo *first, T_RowInfo *last, unsigned short h)
{
    T_RowInfo *row = 0;
    if (!first->prev) {
        if (!first->picH || !first->picY)
            return 0;
        row = first;
    } else {
        if (first->picH && first->picY)
            row = first;
        else
            row = first->prev;
    }
    if (first != row) {
        if (!row->picH)
            return row;
        row->picY = row->picH;
    }
    if (row->picY < NM_ROW_STEP) {
        row->picY = 0;
        return row;
    }
    row->picY = row->picY - NM_ROW_STEP;
    alignPicY(row, 0);
    return row;
}

T_RowInfo *forwardPage(T_RowInfo *first, T_RowInfo *last, unsigned short h)
{
    T_RowInfo *ret = 0;
    T_RowInfo *row = 0;
    NM_DWORD sum = 0;
    if (!last->next) {
        if (rowsHeight(first, last) <= h)
            return 0;
        row = last;
        sum = rowsHeight(first, last) - h;
    } else {
        if (!last->picH) {
            row = last->next;
            sum = row->height;
        } else {
            row = last;
            sum = rowsHeight(first, last) - h;
        }
    }
    while (row->next && sum + row->next->height <= h) {
        row->picY = 0;
        row = row->next;
        sum += row->height;
    }
    if (row->next && rowsHeight(first, last) <= h)
        return last->next;
    sum = row->height;
    while (row->prev && sum + row->prev->height <= h) {
        row->picY = 0;
        row = row->prev;
        sum += row->height;
    }
    if (!row->prev || !row->prev->picH)
        return row;
    row->prev->picY = row->prev->picH - (h - sum);
    ret = row->prev;
    alignPicY(ret, 1);
    if (ret->picY >= ret->picH) {
        ret->picY = 0;
        ret = ret->next;
    }
    return ret;
}

T_RowInfo *backwardPage(T_RowInfo *first, T_RowInfo *last, unsigned short h)
{
    T_RowInfo *ret = 0;
    T_RowInfo *row = 0;
    NM_DWORD sum = 0;
    if (!first->prev) {
        if (!first->picH || !first->picY)
            return 0;
        row = first;
    } else {
        if (first->picH && first->picY)
            row = first;
        else
            row = first->prev;
    }
    if (row != first) {
        sum = 0;
    } else {
        sum = first->picY;
        first->picY = first->picY - (sum < h ? sum : h);
    }
    while (row->prev && sum + row->prev->height < h) {
        row->picY = 0;
        row = row->prev;
        sum += row->height;
    }
    if (!row->prev || !row->prev->picH)
        return row;
    ret = row->prev;
    ret->picY = h - sum;
    alignPicY(ret, 0);
    return ret;
}

/* Pictures wider than w; 0: nothing moved */
T_RowInfo *leftMove(T_RowInfo *first, T_RowInfo *last, unsigned short w)
{
    T_RowInfo *ret = 0;
    T_RowInfo *row = 0;
    row = first;
    while (row->next) {
        if (row->picW > w && row->picX + w < row->picW) {
            row->picX = row->picX + (row->picW - (row->picX + w) < 16 ? row->picW - (row->picX + w) : 16);
            ret = first;
        }
        if (row == last)
            break;
        row = row->next;
    }
    return ret;
}

T_RowInfo *rightMove(T_RowInfo *first, T_RowInfo *last, unsigned short w)
{
    T_RowInfo *ret = 0;
    T_RowInfo *row = 0;
    row = first;
    while (row->next) {
        if (row->picW > w && row->picX) {
            row->picX = row->picX - (row->picX < 16 ? row->picX : 16);
            ret = first;
        }
        if (row == last)
            break;
        row = row->next;
    }
    return ret;
}

/* The first line of the text beside a picture that is below picY, and its place; -1: none */
static NM_LONG firstSubRow(T_RowInfo *row, unsigned short y, short *index, unsigned short *rowY)
{
    unsigned short top = 0, i = 0;
    if (row->valign == 0)
        top = 0;
    else if (row->valign == 1)
        top = (row->picH - row->textH) / 2;
    else
        top = row->picH - row->textH;
    *index = 0;
    if (row->sub && row->sub[0] >= 2) {
        for (i = 0; i < row->sub[0] && top < row->picY; i++) {
            top += (*(row->sub + i + 1) & 0xff);
            *index = i + 1;
        }
    }
    if (top < row->picY)
        return -1;
    *rowY = top - row->picY + y;
    return 0;
}

/* vendor: size is not checked (0 to 7) */
static void setFontSize(QPainter *dc, unsigned char size)
{
    QFont font = NM_GetCurFont(dc);
    int aSize[] = { 12, 16, 24, 32, 6, 8, 20, 12 };
#ifndef __mips__
    size &= 7;
#endif
    NM_SetFontSize(&font, aSize[size]);
    NM_SelectFont(dc, &font);
}

static void setFontStyle(QPainter *dc, unsigned char style)
{
    char italic = style & 1 ? 'i' : 0;
    char weight = style & 2 ? 'b' : 0;
    char underline = style & 4 ? 'u' : 'n';
    char strikeOut = style & 8 ? 's' : 'n';
    QFont font = NM_GetCurFont(dc);
    QFont *made = NM_CreateLogFont(0, font.family().ascii(), font.charSet(), weight, italic, 'n', 'c', underline,
                                   strikeOut, NM_FontSize(&font), 0);
    NM_SelectFont(dc, made);
    NM_DestroyLogFont(made);
}

/* Does what the control code at text says; returns its length, 0 for unknown ones,
   -1 if there is only one byte. */
static NM_LONG controlCode(QPainter *dc, const unsigned char *text, NM_LONG len, unsigned short *height,
                           unsigned char *spacing, unsigned char *style)
{
    NM_LONG n = 0;
    const unsigned char *p = text;
    NM_LONG index = 0;
    QRgb color = 0;
    /* 05 10 to 05 17 */
    unsigned char aLen[] = { 4, 4, 4, 4, 4, 6, 7, 6 };
    if (len < 2)
        return -1;
    switch (p[0]) {
    default:
        return 0;
    case 5:
        n = aLen[text[1] - 0x10];
        switch (p[1]) {
        default:
            return 0;
        case 0x10:
            setFontSize(dc, p[2]);
            if (height)
                *height = NM_GetFontHeight(dc) > *height ? NM_GetFontHeight(dc) : *height;
            break;
        case 0x11:
            index = p[2];
            color = NM_GetColorByIndex(index);
            NM_SetTextColor(dc, color);
            break;
        case 0x12:
            index = p[2];
            color = NM_GetColorByIndex(index);
            NM_SetBkColor(dc, color);
            break;
        case 0x13:
            setFontStyle(dc, p[2]);
            *style = p[2] & 0x10 ? *style | 0x10 : *style & ~0x10;
            break;
        case 0x14:
            if (spacing)
                *spacing = p[2];
            break;
        case 0x17:
            *style = p[2] == 0xff ? *style & ~0x20 : *style | 0x20;
            break;
        case 0x15:
        case 0x16:
            break;
        }
        break;
    case 0x0b:
    case 0x0c:
        break;
    }
    return (signed char)n;
}

unsigned char NM_GetTextWidth(QPainter *dc, const unsigned char *text, NM_LONG len, NM_LONG *width,
                              NM_LONG custom)
{
    int fit = 0;
    NM_SIZE size = { 0 };
    NM_LONG i = 0;
    NM_LONG w = 0;
    const unsigned char *p = 0;
    unsigned char mode = 0;
    unsigned char status = 0;
    NM_LONG left = 0;
    int unit = 0;
    if (!text)
        return NM_FAIL;
    *width = 0;
    if (custom)
        mode = 7;
    while (i < len) {
        p = text + i;
        if (mode == 6 || mode == 7 || mode == 8) {
            if (*p == 7) {
                mode = 0;
                i++;
                continue;
            }
            i++;
            w += NM_GetCustomCharWidth(mode - 6);
            if (mode != 7)
                mode = 0;
        } else {
            if (*p == 6 || *p == 7 || *p == 8) {
                mode = *p;
                i++;
                continue;
            }
            left = len - i;
            status = NM_GetTextFirstUnitLen(p, left, &unit);
            if (status)
                return status;
            if (left < unit)
                return NM_CUT_CHAR;
            if (unit == 1 && (*p == '\r' || *p == '\n' || *p == 0))
                size.cx = 0;
            else
                NM_GetTextExtentPoint(dc, (const char *)p, unit, 0x7fffffff, &fit, 0, 0, &size);
            i += unit;
            w += size.cx;
        }
        *width = w;
    }
    return NM_SUCCESS;
}

/* A link: 0b 10 type text 0b. Its text is only underlined here; type 2 counts twice.
   Returns 0 if it fits. vendor: h may be cut. */
static NM_LONG drawLink(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG h, short right, const unsigned char *text,
                        unsigned short *len, unsigned short *width)
{
    unsigned char status = 0;
    unsigned char ret = 1;
    if (text[0] == NM_LINK_MARK && text[1] == 0x10) {
        NM_LONG n = 0;
        NM_LONG w = 0;
        NM_LONG unused = 0;
        if (text[3] == NM_LINK_MARK)
            return ret;
        n += 3;
        while (text[n] != NM_LINK_MARK)
            n++;
        status = NM_GetTextWidth(dc, text + 3, n - 3, &w, 0);
        if (status)
            return status;
        if (x + w > right)
            return ret;
        if (text[2] == 2)
            w = w * 2;
        NM_MoveTo(dc, x, y + h - 1);
        NM_LineTo(dc, x + w, y + h - 1);
        *len = *len + n + 1;
        *width = *width + w;
        return 0;
    }
    return ret;
}

/* *ok 0: an error. vendor: *len and *width keep the values of the call before, to which
   the new ones are added; without a link nothing is returned. */
static T_LINK *newLink(QPainter *dc, NM_LONG right, NM_LONG x, const unsigned char *text, NM_LONG size,
                       NM_LONG *ok, unsigned short *len, unsigned short *width)
{
    static NM_LONG nLink;
    unsigned char status = 0;
    if (text[0] == NM_LINK_MARK && text[1] == 0x10) {
        NM_LONG n = 0;
        NM_LONG w = 0;
        NM_LONG unused = 0;
        if (text[3] == NM_LINK_MARK) {
            *ok = 0;
            *len = 0;
            *width = 0;
            return 0;
        }
        n += 3;
        while (text[n] != NM_LINK_MARK)
            n++;
        status = NM_GetTextWidth(dc, text + 3, n - 3, &w, 0);
        if (!status) {
            if (x + w > right) {
                *ok = 1;
                *len = 0;
                return 0;
            }
            T_LINK *link = (T_LINK *)NM_Malloc(sizeof(T_LINK));
            if (link) {
                memset(link, 0, sizeof(T_LINK));
                link->id = nLink;
                link->x = x;
                link->type = text[2];
                nLink++;
                if (text[2] == 2)
                    w = w * 2;
                *len = *len + n + 1;
                *width = *width + w;
                *ok = 1;
                return link;
            }
        }
        *ok = 0;
        *len = 0;
        *width = 0;
        return 0;
    }
#ifndef __mips__
    return 0;
#endif
}

/* The bytes of rich text that fit in width, with the size they have. A word is not cut
   unless whole is set. */
static NM_LONG typeSetRich(QPainter *dc, NM_LONG width, const unsigned char *text, NM_LONG len, NM_LONG whole,
                           NM_LONG *fit, unsigned short *w, unsigned short *h, unsigned char *spacing,
                           unsigned char *style)
{
    NM_LONG i = 0;
    NM_LONG sum = 0;
    const unsigned char *p = 0;
    int n = 0;
    NM_LONG cw = 0;
    if (!text)
        return NM_FAIL;
    if (!fit)
        return NM_FAIL;
    *fit = 0;
    if (h)
        *h = NM_GetFontHeight(dc);
    while (i < len) {
        cw = 0;
        p = text + i;
        if ((*style & 0xf) == 7 && *p != 7) {
            cw = NM_GetCustomCharWidth(*p - 6);
            n = 1;
        } else if (*style & 0x20 && *p != 5) {
            n = 1;
            NM_GetTextWidth(dc, p, n, &cw, 0);
        } else if (*p == 6 || *p == 8) {
            cw = NM_GetCustomCharWidth(*p - 6);
            n = 2;
        } else if (*p == 7) {
            n = 1;
            if (whole) {
                while (p[n] != 7) {
                    cw += NM_GetCustomCharWidth(1);
                    n++;
                }
                n++;
            } else {
                *style = (*style & 0xf) == 7 ? *style & ~0xf : *style | 7;
            }
        } else if (*p == '\r' || *p == '\n') {
            i++;
            if (p[1] == '\n')
                i++;
            break;
        } else if (*p == 5 || *p == 0x0b || *p == 0x0c) {
            if ((*p == 5 && p[1] == 0x15 && i) || (*p == NM_LINK_MARK && p[1] == 0x10))
                break;
            n = controlCode(dc, p, len - i, h, spacing, style);
            if (n == -1)
                return NM_BAD_PARAM;
            if (!n)
                goto unit;
        } else {
unit:
            NM_GetTextFirstUnitLen(p, len - i, &n);
            NM_GetTextWidth(dc, p, n, &cw, 0);
            if (n == 1 && isalpha(*p) && !whole) {
                NM_LONG word = 0;
                word = cw;
                while (isalpha(p[n])) {
                    NM_GetTextWidth(dc, p + n, 1, &cw, 0);
                    word += cw;
                    n++;
                }
                cw = word;
            }
        }
        if (sum + cw > width)
            break;
        sum += cw;
        i += n;
    }
    *w = sum;
    *fit = i;
    return NM_SUCCESS;
}

/* The word or character at *x, *y of a text shown in left to bottom. */
static const char *wordAt(const char *text, QPainter *dc, NM_RECT r, NM_LONG rowH, NM_LONG *x, NM_LONG *y)
{
    const unsigned char *p = 0;
    NM_LONG px = r.left;
    NM_LONG py = r.top;
    NM_LONG i = 0;
    NM_LONG row = 0;
    NM_LONG w = 0;
    int n = 0;
    NM_LONG word = 0;
    NM_LONG cw = 0;
    NM_LONG len = strlen(text);
    if (!text || !dc)
        return 0;
    if (*x < r.left || *x > r.right || *y < r.top || *y > r.bottom)
        return 0;
    row = (*y - r.top) / rowH + 1;
    while (text[i] && (py < (row - 1) * rowH + r.top ||
                       (py >= (row - 1) * rowH + r.top && py < row * rowH + r.top && px < *x))) {
        p = (const unsigned char *)(text + i);
        n = 0;
        if (*p == 6 || *p == 8) {
            w = NM_GetCustomCharWidth(*p - 6);
            n = 2;
        } else if (*p == 7) {
            w = NM_GetCustomCharWidth(*p - 6);
            n = 2;
            while (p[n] != 7) {
                w += NM_GetCustomCharWidth(1);
                n++;
            }
            n++;
        } else if (*p == '\r' || *p == '\n' || *p == 0) {
            n++;
            if (*p == '\r' && p[1] == '\n')
                n++;
            if (!p[n])
                n++;
            i += n;
            px = r.left;
            py += rowH;
            continue;
        } else {
            NM_GetTextFirstUnitLen(p, len - i, &n);
            NM_GetTextWidth(dc, p, n, &w, 0);
            if (n == 1 && isalpha(*p)) {
                word = w;
                while (isalpha(p[n])) {
                    NM_GetTextWidth(dc, p + n, 1, &cw, 0);
                    word += cw;
                    n++;
                }
                w = word;
            }
        }
        px += w;
        i += n;
        if (px > r.right) {
            px = r.left + w;
            py += rowH;
        }
    }
    if (py >= row * rowH + r.top)
        return 0;
    if (i > 0 && text[i]) {
        i -= n;
        *x = px - w;
        *y = py;
    }
    return text + i;
}

NM_LONG NM_TypeSet(QPainter *dc, NM_LONG width, const unsigned char *text, NM_LONG len, NM_LONG whole,
                   NM_LONG *fit, NM_BOOL *custom)
{
    NM_LONG i = 0;
    NM_LONG sum = 0;
    const unsigned char *p = 0;
    int n = 0;
    NM_LONG cw = 0;
    if (!text)
        return NM_FAIL;
    if (!fit)
        return NM_FAIL;
    *fit = 0;
    while (i < len) {
        cw = 0;
        n = 0;
        p = text + i;
        if (*p == 6 || *p == 8) {
            cw = NM_GetCustomCharWidth(*p - 6);
            n = 2;
        } else if (*p == 7) {
            n = 1;
            if (whole) {
                while (p[n] != 7) {
                    cw += NM_GetCustomCharWidth(1);
                    n++;
                }
                n++;
            } else {
                *custom = *custom != 1 ? NM_TRUE : NM_FALSE;
            }
        } else if (*custom) {
            cw = NM_GetCustomCharWidth(*p - 6);
            n = 1;
        } else if (*p == '\r' || *p == '\n' || *p == 0) {
            i++;
            if (*p == '\r' && p[1] == '\n')
                i++;
            if (!text[i])
                i++;
            break;
        } else {
            NM_GetTextFirstUnitLen(p, len - i, &n);
            NM_GetTextWidth(dc, p, n, &cw, 0);
            if (n == 1 && isalpha(*p) && !whole) {
                NM_LONG word = 0;
                word = cw;
                while (isalpha(p[n])) {
                    NM_GetTextWidth(dc, p + n, 1, &cw, 0);
                    word += cw;
                    n++;
                }
                cw = word;
            }
        }
        if (sum + cw > width)
            break;
        sum += cw;
        i += n;
    }
    *fit = i;
    return NM_SUCCESS;
}

/* Where a resource is in the file */
NM_LONG NM_GetResourcePtr(NM_LONG kind, NM_LONG id, FILE **fp, NM_LONG *offset, NM_DWORD *len)
{
    FILE *p = 0;
    unsigned char status = 0;
    NM_LONG nIDtmp = 0;
    unsigned char aCount[2] = { 0 };
    unsigned char aAddr[4] = { 0 };
    NM_DWORD dwNext = 0;
    if (g_tNeplayerEngine.ptEngine->fpCurfile) {
        p = g_tNeplayerEngine.ptEngine->fpCurfile;
        *fp = g_tNeplayerEngine.ptEngine->fpCurfile;
    } else {
        return NM_FAIL;
    }
    if (NM_IS_V1()) {
        NM_DWORD aField[5] = { 0 };
        aField[0] = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[4];
        aField[1] = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[4];
        aField[2] = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[2];
        aField[3] = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[3];
        aField[4] = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[4];
        NM_FileSeek(p, aField[kind - 1] + g_tNeplayerEngine.dwOffset, SEEK_SET);
        NM_FileRead(aCount, 1, 2, p);
        nIDtmp = NM_GETWORD(aCount);
        if (nIDtmp < id || id < 0) {
            NM_ID_MESSAGE;
            return NM_BAD_PARAM;
        }
        NM_FileSeek(p, aField[kind - 1] + id * 4 + g_tNeplayerEngine.dwOffset + 2, SEEK_SET);
        NM_FileRead(aAddr, 1, 4, p);
        *offset = NM_Get4ByteToDWord(aAddr);
        NM_FileSeek(p, aField[kind - 1] + id * 4 + g_tNeplayerEngine.dwOffset + 6, SEEK_SET);
        NM_FileRead(aAddr, 1, 4, p);
        dwNext = NM_Get4ByteToDWord(aAddr);
        NM_RESOURCE_LEN_LAST()
        *offset += g_tNeplayerEngine.dwOffset;
    } else {
        switch ((NM_DWORD)kind) {
        case NM_RES_1:
            NM_RESOURCE_START(0, )
            NM_RESOURCE_PLACE(0, 3, NM_Get3ByteToDWord)
            NM_RESOURCE_LEN()
            *offset += g_tNeplayerEngine.dwOffset;
            break;
        case NM_RES_2:
            NM_RESOURCE_START(1, NM_ID_MESSAGE)
            NM_RESOURCE_PLACE(1, 3, NM_Get3ByteToDWord)
            NM_RESOURCE_LEN()
            *offset += g_tNeplayerEngine.dwOffset;
            break;
        case NM_RES_5:
            NM_RESOURCE_START(4, NM_ID_MESSAGE)
            NM_RESOURCE_PLACE(4, 4, NM_Get4ByteToDWord)
            NM_RESOURCE_LEN_LAST()
            *offset += g_tNeplayerEngine.dwOffset;
            break;
        case NM_RES_IMAGE:
            NM_RESOURCE_START(2, NM_ID_MESSAGE)
            NM_RESOURCE_PLACE(2, 3, NM_Get3ByteToDWord)
            NM_RESOURCE_LEN()
            *offset += g_tNeplayerEngine.dwOffset;
            break;
        case NM_RES_4:
            NM_RESOURCE_START(3, NM_ID_MESSAGE)
            NM_RESOURCE_PLACE(3, 3, NM_Get3ByteToDWord)
            NM_RESOURCE_LEN_LAST()
            *offset += g_tNeplayerEngine.dwOffset;
            break;
        default:
            status = NM_BAD_PARAM;
            break;
        }
    }
    return status;
}

/* type: 6 to 8, as in the text. vendor: RULE is read before type is checked. */
NM_LONG NM_DrawCustomChar(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG ch, NM_LONG type)
{
    unsigned short row = 0, col = 0, bit = 0;
    NM_DWORD px = 0, py = 0;
    unsigned char dots = 0, mask = 0;
    QRgb color = 0;
    type -= 6;
#ifndef __mips__
    if (type < 0 || type >= 3)
        return NM_FAIL;
#endif
    ch -= RULE[type].nFirst;
    if (type < 0 || type >= 3)
        return NM_FAIL;
    if (ch < 0 || ch > RULE[type].nMax)
        return NM_FAIL;
    if (NM_GetBkMode(dc) == 1) {
        QRgb bk = 0;
        QRgb brush = 0;
        bk = NM_GetBkColor(dc);
        brush = NM_SetBrushColor(dc, bk);
        NM_FillBox(dc, x, y, CHWIDTH[type], 16);
        NM_SetBrushColor(dc, brush);
    }
    color = NM_GetTextColor(dc);
    py = y;
    ch *= RULE[type].nSize;
    for (; row < RULE[type].nRows; row++) {
        px = x;
        for (col = 0; col < RULE[type].nRowBytes; col++) {
            mask = 0x80;
            dots = pCharAll[type][ch];
            for (bit = 0; bit < 8; bit++) {
                if (mask & dots)
                    NM_SetPixel(dc, px, py, color);
                px++;
                mask >>= 1;
            }
            ch++;
        }
        py++;
    }
    return NM_SUCCESS;
}

void NM_RestoreScreen()
{
    if (g_tNeplayerEngine.hMemDC) {
        QPainter *dc = 0;
        dc = NM_GetDC(NM_GetWindow());
        NM_BitBlt(g_tNeplayerEngine.hMemDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H, dc, 0, 0, 0);
        NM_ReleaseDC(dc);
    }
}

/* The kind of a picture: the first byte of its resource. 0: unknown */
NM_LONG NM_GetBitmapExt(unsigned char type, char *ext)
{
    switch (type) {
    case 3:
        strcpy(ext, "jpg");
        break;
    case 4:
        strcpy(ext, "bmp");
        break;
    case 5:
        strcpy(ext, "gif");
        break;
    case 6:
        strcpy(ext, "png");
        break;
    default:
        return 0;
    }
    return 1;
}

void NM_Prompt(const unsigned char *text, NM_LONG clear)
{
    if (text && g_tNeplayerEngine.hMemDC) {
        if (clear) {
            NM_SetBrushColor(g_tNeplayerEngine.hMemDC, 0xffffff);
            NM_FillBox(g_tNeplayerEngine.hMemDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
        }
        NM_RECT rc;
        rc.left = 0;
        rc.right = NM_SCREEN_W - 1;
        rc.top = 150;
        rc.bottom = rc.top + NM_GetFontHeight(g_tNeplayerEngine.hMemDC) + 2;
        NM_SetTextColor(g_tNeplayerEngine.hMemDC, 0x808080);
        NM_SetBkColor(g_tNeplayerEngine.hMemDC, 0xffffff);
        NM_DrawText(g_tNeplayerEngine.hMemDC, (const char *)text, -1, &rc, 0x24);
        NM_RestoreScreen();
    }
}

/* Text without control codes but the custom characters; not cut at a width */
NM_LONG NM_RowTextOut(QPainter *dc, NM_LONG x, NM_LONG y, const unsigned char *text, NM_LONG len, NM_BOOL custom)
{
    NM_LONG i = 0;
    NM_LONG w = 0;
    const unsigned char *p = 0;
    unsigned char mode = 0;
    unsigned char unused = 0;
    NM_LONG n = 0;
    if (!text)
        return NM_FAIL;
    if (custom)
        mode = 7;
    while (i < len) {
        p = text + i;
        n = 0;
        if (mode == 7 && *p != 7) {
            NM_DrawCustomChar(dc, x + w, y, *p, mode);
            w += NM_GetCustomCharWidth(1);
            i++;
        } else if (*p == 7) {
            mode = mode == 7 ? 0 : 7;
            i++;
        } else if (*p == 6 || *p == 8) {
            NM_DrawCustomChar(dc, x + w, y, p[1], *p);
            w += NM_GetCustomCharWidth(*p - 6);
            i += 2;
        } else if (*p == '\r' || *p == '\n' || *p == 0) {
            i++;
            if (*p == '\r' && p[1] == '\n')
                i++;
            break;
        } else {
            NM_LONG left = 0;
            int unit = 0;
            NM_SIZE size = { 0 };
            left = len - i;
            while (n < left) {
                NM_GetTextFirstUnitLen(p + n, left - n, &unit);
                if (unit == 1) {
                    if (p[n] == 6)
                        break;
                    if (p[n] == 7)
                        break;
                    if (p[n] == 8)
                        break;
                }
                n += unit;
            }
            NM_GetTextExtentPoint(dc, (const char *)p, n, 0x7fffffff, 0, 0, 0, &size);
            NM_TextOutLen(dc, x + w, y, (const char *)p, n);
            i += n;
            w += size.cx;
        }
    }
    return NM_SUCCESS;
}

T_RowInfo::T_RowInfo()
{
    offset = 0;
    len = 0;
    height = 0;
    picY = 0;
    picX = 0;
    picH = 0;
    picW = 0;
    align = 1;
    valign = 2;
    textH = 0;
    sub = 0;
    style = 0;
    spacing = 0;
    penColor = 0;
    bkColor = 0xffffff;
    prev = 0;
    next = 0;
    link = 0;
}

T_RowInfo *mallocRtRow()
{
    T_RowInfo *row = 0;
    row = new T_RowInfo;
    return row;
}

void get_words_from_screen(const char *text, QPainter *dc, NM_RECT *r, NM_LONG rowH, NM_LONG x, NM_LONG y,
                           char *word, NM_LONG size)
{
    const char *from = text;
    const char *to = text;
    NM_LONG w = 0;
    NM_RECT rc = { 0, 0, 0, 0 };
    if (size <= 0) {
        memcpy(r, &rc, sizeof(rc));
        return;
    }
    *word = 0;
    if (!size || !text || !word || !dc) {
        memcpy(r, &rc, sizeof(rc));
        return;
    }
    to = wordAt(text, dc, *r, rowH, &x, &y);
    if (!to) {
        memcpy(r, &rc, sizeof(rc));
        return;
    }
    from = to;
    rc.left = rc.right = x;
    rc.top = rc.bottom = y;
    if (isalpha(*to)) {
        while (isalpha(*to)) {
            NM_GetTextWidth(dc, (const unsigned char *)to, 1, &w, 0);
            rc.right += w;
            to++;
        }
        rc.bottom += rowH;
    } else {
        int n = 0;
        /* vendor: word - from is no length */
        NM_GetTextFirstUnitLen((const unsigned char *)from, size - (from - word), &n);
        NM_GetTextWidth(dc, (const unsigned char *)from, n, &w, 0);
        to = from + n;
        rc.right += w;
        rc.bottom += rowH;
    }
    memcpy(word, from, to - from > size - 1 ? size - 1 : to - from);
    word[to - from > size - 1 ? size - 1 : to - from] = 0;
    memcpy(r, &rc, sizeof(rc));
}

void NM_ClearScreen()
{
    if (g_tNeplayerEngine.hMemDC) {
        NM_SetBrushColor(g_tNeplayerEngine.hMemDC, 0xffffff);
        NM_FillBox(g_tNeplayerEngine.hMemDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
        NM_RestoreScreen();
    }
}

/* vendor: sub comes from NM_Malloc(); link is not freed. */
void freeRtRow(T_RowInfo *row)
{
    if (row) {
        if (!row->next) {
            if (row->prev)
                row->prev->next = 0;
        } else {
            if (!row->prev) {
                row->next->prev = 0;
            } else {
                row->next->prev = row->prev;
                row->prev->next = row->next;
            }
        }
        delete row->sub;
        delete row;
    }
}

/* Draws a row of rich text; *len and *width get what has been drawn. */
NM_LONG RichText_Textout(QPainter *dc, NM_LONG x, NM_LONG y, short h, short right, unsigned char *text, NM_LONG size,
                         unsigned short *len, unsigned short *width, unsigned char *style)
{
    NM_LONG i = 0;
    NM_LONG w = 0;
    unsigned char *p = 0;
    unsigned char status = 0;
    int n = 0;
    NM_LONG cw = 0;
    NM_RECT rc = { 0, 0, 0, 0 };
    QRgb textColor = 0;
    QRgb bkColor = 0;
    if (!text)
        return NM_FAIL;
    while (i < size) {
        n = 0;
        cw = 0;
        p = text + i;
        if ((*style & 0xf) == 7 && *p != 7) {
            if (w + NM_GetCustomCharWidth(1) > right)
                break;
            NM_DrawCustomChar(dc, x + w, y, *p, 7);
            w += NM_GetCustomCharWidth(1);
            i++;
        } else if (*style & 0x20 && *p != 5) {
            n = 1;
            NM_GetTextWidth(dc, p, n, &cw, 0);
            if (w + cw > right)
                break;
            textColor = NM_SetTextColor(dc, 0x0000ff);
            bkColor = NM_SetBkColor(dc, 0xffffff);
            NM_SetRect(&rc, x + w, y, x + w + cw, y + h);
            NM_DrawText(dc, (const char *)p, n, &rc, 0x10);
            NM_SetTextColor(dc, textColor);
            NM_SetBkColor(dc, bkColor);
            NM_LineEx(dc, x + w, y + h - 3, x + w + cw, y + h - 3);
            w += cw;
            i += n;
        } else if (*p == 7) {
            *style = (*style & 0xf) == 7 ? *style & ~0xf : *style | 7;
            i++;
        } else if (*p == 6 || *p == 8) {
            if (w + NM_GetCustomCharWidth(*p - 6) > right)
                break;
            w += NM_GetCustomCharWidth(*p - 6);
            i += 2;
            NM_DrawCustomChar(dc, x + w, y, p[1], *p);  /* vendor: one place too far right */
        } else if (*p == '\r' || *p == '\n') {
            i++;
            break;
        } else {
            if (*p == 5 || *p == 0x0b || *p == 0x0c) {
                if ((*p == 5 && p[1] == 0x15 && i) || (*p == NM_LINK_MARK && p[1] == 0x10 && i))
                    break;
                n = controlCode(dc, p, size - i, 0, 0, style);
                if (n == -1)
                    break;
                if (n) {
                    i += n;
                    continue;
                }
            }
            status = NM_GetTextFirstUnitLen(p + n, size - i - n, &n);
            NM_GetTextWidth(dc, p, n, &cw, 0);
            if (w + cw > right)
                break;
            NM_SetRect(&rc, x + w, y, x + w + cw, y + h);
            NM_DrawText(dc, (const char *)p, n, &rc, 0x10);
            if (*style & 0x10 && (n != 1 || *p != ' ')) {
                NM_ArcEx(dc, x + w + cw / 2 - 2, y + h - 3, 4, 4, 64, 361 * 64);
                NM_SetPixel(dc, x + w + cw / 2, y + h - 1, 0);
            }
            i += n;
            w += cw;
        }
    }
    *len = i;
    *width = w;
    return NM_SUCCESS;
}

/* The picture of 05 15 id id align|valign 05 */
static NM_LONG loadImage(const unsigned char *text, NM_LONG size, QPixmap *image, NM_DWORD *align, NM_DWORD *valign)
{
    NM_LONG status = 0;
    char aExt[4] = { 0 };
    NM_DWORD id = 0;
    FILE *fp = 0;
    NM_DWORD offset = 0;
    NM_DWORD len = 0;
    char *buf = 0;
    if (size < 6 || text[0] != 5 || text[1] != 0x15)
        return NM_BAD_PARAM;
    *align = (text[4] & 0xf0) >> 4;
    *valign = text[4] & 0xf;
    id = NM_GETWORD(text + 2);
    status = NM_GetResourcePtr(NM_RES_IMAGE, id, &fp, (NM_LONG *)&offset, &len);
    if (status || !len)
        return NM_FAIL;
    NM_READ_IMAGE(image)
}

/* Makes the next row of a text: *row is the one before it (0: gets the first one), the
   new one is linked behind. *fit: its bytes. */
NM_LONG NM_RichText_Typeset(QPainter *dc, NM_LONG width, const unsigned char *text, NM_LONG len, NM_LONG whole,
                            T_RowInfo **row, NM_LONG *fit)
{
    unsigned char status = NM_BAD_PARAM;
    NM_LONG n = 0;
    unsigned short cw = 0, ch = 0;
    unsigned char spacing = 0, style = 0;
    NM_LONG ok;
    NM_LONG i = 0;
    NM_LONG left = width;
    NM_LONG x = 0;
    T_LINK *link = 0;
    QPixmap image;
    NM_DWORD align, valign;
    T_RowInfo *prev = *row;
    T_RowInfo *p = mallocRtRow();
    if (!p)
        return NM_NO_MEMORY;
    p->offset = prev ? prev->offset + prev->len : 0;
    p->bkColor = NM_GetBkColor(dc);
    p->penColor = NM_GetPenColor(dc);
    p->font = NM_GetCurFont(dc);
    p->height = NM_GetFontHeight(dc);
    p->height = p->height + (prev ? prev->spacing : 0);
    while (p->len < len) {
        if (text[i] == 5 && len - i >= 6 && *(text + i + 1) == 0x15 && *(text + i + 5) == 5) {
            status = loadImage(text + i, len - i, &image, &align, &valign);
            if (status) {
                printf("***********error in NM_RichText_Typeset()******************\n");
                freeRtRow(p);
                return status;
            }
            if (align != 1) {
                if (left != width)
                    break;
                p->align = align;
                left = width - image.width();
                if (align == 3)
                    left = left / 2;
                x = align != 4 ? width - left : 0;
            } else {
                if ((p->picH && p->sub[0] >= 2) || (left < image.width() && left != width))
                    break;
                left -= image.width();
                x += image.width();
            }
            p->picW = p->picW > image.width() ? p->picW : image.width();
            p->picH = p->picH > image.height() ? p->picH : image.height();
            p->valign = valign;
            p->len = p->len + 6;
            i += 6;
            if (left <= 0)
                break;
            continue;
        }
        if (text[i] == NM_LINK_MARK && len - i >= 3 && *(text + i + 1) == 0x10) {
            link = newLink(dc, left, x, text + i, len - i, &ok, (unsigned short *)&n, &cw);
            if (!ok) {
                freeRtRow(p);
                return status;
            }
            if (!n)
                break;
            p->len = p->len + n;
            left -= cw;
            i += n;
            p->link = link;
            continue;
        }
        style = prev ? prev->style : 0;
        spacing = prev ? prev->spacing : 0;
        status = typeSetRich(dc, left, text + i, len - i, whole, &n, &cw, &ch, &spacing, &style);
        if (status) {
            freeRtRow(p);
            return status;
        }
        if (!n)
            break;
        /* vendor: compares len - i - n with 6 here, to no effect */
        if (!p->picH || p->align == 1) {
            p->textH = ch + spacing;
            p->height = ch + spacing;
            left -= cw;
            x += cw;
        } else {
            if (ch + spacing > p->picH)
                break;
            if (!p->sub) {
                p->sub = (unsigned short *)NM_Malloc(16 * sizeof(unsigned short));
                memset(p->sub, 0, 16 * sizeof(unsigned short));
            }
            if (p->textH + ch + spacing > p->picH)
                break;
#ifndef __mips__
            if (p->sub[0] >= 15)        /* vendor: not checked */
                break;
#endif
            p->sub[0] = p->sub[0] + 1;
            *(p->sub + p->sub[0]) = ((unsigned char)n << 8) | (ch + spacing);
            p->textH = p->textH + (ch + spacing);
        }
        p->len = p->len + n;
        p->style = style;
        p->spacing = spacing;
        i += n;
        if (*(text + i - 1) == '\n')
            break;
    }
    p->height = p->picH > p->height ? p->picH : p->height;
    *fit = p->len;
    if (!prev) {
        *row = p;
    } else {
        prev->next = p;
        p->prev = prev;
    }
    return NM_SUCCESS;
}

/* Loads the picture of a row and shares *width out: *picX and *textX. */
static NM_LONG placeImage(T_RowInfo *row, const unsigned char *text, unsigned short x, QPixmap *image,
                          unsigned short *width, unsigned short *picX, unsigned short *textX)
{
    unsigned char status = NM_BAD_PARAM;
    NM_DWORD align, valign;
    NM_LONG w = 0;
    if (!row->picH)
        return -1;
    status = loadImage(text, 6, image, &align, &valign);
    if (status)
        return status;
    w = image->width();
    if (row->align == 2 || row->align == 1) {
        *picX = x;
        *textX = *picX + w;
        *width = *width - w;
    } else if (row->align == 3) {
        *picX = *width >= w ? (*width - w) / 2 + x : x;
        *textX = *picX + w;
        *width = *width + x - *textX;
    } else {
        *picX = x + *width >= w ? *width + x - w : x;
        *textX = x;
        *width = *width - w;
    }
    return 0;
}

NM_LONG NM_GetImageByID(unsigned short id, QPixmap *image)
{
    NM_LONG status = 0;
    char aExt[4] = { 0 };
    FILE *fp = 0;
    NM_DWORD offset = 0;
    NM_DWORD len = 0;
    char *buf = 0;
    status = NM_GetResourcePtr(NM_RES_IMAGE, id, &fp, (NM_LONG *)&offset, &len);
    if (status || !len)
        return NM_FAIL;
    NM_READ_IMAGE(image)
}

/* Draws one row at the place r; *width and *height: what it has taken. */
NM_LONG NM_RichText_Textout(QPainter *dc, NM_RECT *r, const unsigned char *text, NM_LONG len, T_RowInfo *row,
                            unsigned short *width, unsigned short *height)
{
    NM_LONG i = 0;
    NM_LONG left = 0;
    unsigned short x = r->left;
    unsigned short y = r->top;
    unsigned short textX = 0, textY = 0;
    NM_LONG w = r->right - r->left;
    NM_LONG h = r->bottom - r->top;
    unsigned short k;
    unsigned short picX = 0;
    unsigned char style = 0;
    unsigned short n = 0, cw = 0;
    short index = 0;
    QPixmap image;
    if (!row)
        return NM_BAD_PARAM;
    *width = 0;
    *height = 0;
    if (!row->picH && h < row->height)
        return NM_SUCCESS;
    textX = x;
    textY = y;
    left = w;
    style = row->prev ? row->prev->style : 0;
    NM_SetBkColor(dc, row->bkColor);
    NM_SetPenColor(dc, row->penColor);
    NM_SelectFont(dc, &row->font);
    while (i < len) {
        if (text[i] == 5 && len - i >= 6 && *(text + i + 1) == 0x15 && *(text + i + 5) == 5) {
            if (placeImage(row, text + i, x, &image, (unsigned short *)&left, &picX, &textX) == 0) {
                NM_FillBoxWithBitmapPart(dc, picX, y, 0, 0, &image, row->picX, row->picY, 0, 0);
                if (picX + row->picW - row->picX > *width)
                    *width = row->picW - row->picX + picX;
                *height = row->picH - row->picY;
            } else {
                printf("***********error in NM_RichText_Textout()******************\n");
            }
            i += 6;
            continue;
        }
        if (text[i] == NM_LINK_MARK && len - i >= 3 && *(text + i + 1) == 0x10) {
            /* vendor: n and cw keep the values of the last call */
            drawLink(dc, textX, textY, row->height, left, text + i, &n, &cw);
            textX += cw;
            i += n;
            left -= cw;
            *width = *width >= textX ? *width : textX;
            continue;
        }
        if (!row->picH) {
            /* vendor: the whole length, though i bytes are done */
            RichText_Textout(dc, textX, textY, row->height, left, (unsigned char *)text + i, len, &n, &cw, &style);
            textX += cw;
            i += n;
            *height = row->height;
            *width = *width >= textX ? *width : textX;
            continue;
        }
        if (firstSubRow(row, y, &index, &textY) != 0) {
            for (k = 0; k < row->sub[0]; k++)
                i += (*(row->sub + k + 1) & 0xff00) >> 8;
            continue;
        }
        if (row->sub && row->sub[0] >= 2) {
            short rowH = 0;
            NM_LONG rowLen = 0;
            for (k = 0; k < index; k++)
                i += (*(row->sub + k + 1) & 0xff00) >> 8;
            for (; k < row->sub[0]; k++) {
                rowH = (*(row->sub + k + 1) & 0xff);
                rowLen = (*(row->sub + k + 1) & 0xff00) >> 8;
                if (textY + rowH > r->bottom)
                    goto done;
                RichText_Textout(dc, textX, textY, rowH, left, (unsigned char *)text + i, rowLen, &n, &cw, &style);
                textY += rowH;
                i += rowLen;
                *width = *width < textX + cw ? textX + cw : *width;
            }
            break;
        }
        RichText_Textout(dc, textX, textY, row->textH, left, (unsigned char *)text + i, len - i, &n, &cw, &style);
        left -= cw;
        x += cw;
        i += n;
        *width = *width < textX + cw ? textX + cw : *width;
    }
done:
    return NM_SUCCESS;
}
