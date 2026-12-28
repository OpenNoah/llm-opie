/*
 * commonfuncs.cpp: the text engine of ebook (see commonfuncs.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#include <qimage.h>
#include <qtextcodec.h>
#include "commonfuncs.h"

#define EB_BOOK_SIZE (EB_BOOKMARKS * sizeof(T_Bookmark))

#define EB_ISALPHA(c) (((c) >= 'A' && (c) <= 'Z') || ((c) >= 'a' && (c) <= 'z'))
#define EB_ISDIGIT(c) ((c) >= '0' && (c) <= '9')
#define EB_MIN(a, b) ((a) < (b) ? (a) : (b))

/* the text of a row */
#define EB_ROW(read, row) ((read)->buf + ((read)->rows[row] - (read)->bufPos))

#define EB_MAKEWORD(lo, hi) ((short)((lo) | (hi) << 8))
#define EB_MAKEDWORD(lo, hi) ((lo) | (hi) << 16)
#define EB_GETDWORD(p) EB_MAKEDWORD(EB_MAKEWORD((p)[0], (p)[1]), EB_MAKEWORD((p)[2], (p)[3]))

/* punctuation for vertical writing in GBK, and where the font has it */
#ifdef NOAH_HOST_PORT
#include <qpe/noahrootfs.h>
#define fopen(name, mode) fopen(NOAH_PATH_C(name), mode)
#define access(name, mode) access(NOAH_PATH_C(name), mode)
// The window: its size without the title, and the part for the text
int ebWidth = 320, ebHeight = 214;
#define EB_WIDTH read->w
#else
#define EB_WIDTH 304
#endif

unsigned char old_gb[92][2] = {
    { 0xa1, 0x7f }, { 0xa2, 0x7f }, { 0xa2, 0xab }, { 0xa2, 0xac }, { 0xa2, 0xad }, { 0xa2, 0xae },
    { 0xa2, 0xaf }, { 0xa3, 0x7f }, { 0xa4, 0xf4 }, { 0xa4, 0xf5 }, { 0xa4, 0xf6 }, { 0xa4, 0xf7 },
    { 0xa4, 0xf8 }, { 0xa4, 0xf9 }, { 0xa4, 0xfa }, { 0xa4, 0xfb }, { 0xa4, 0xfc }, { 0xa4, 0xfd },
    { 0xa4, 0xfe }, { 0xa5, 0xf7 }, { 0xa5, 0xf8 }, { 0xa5, 0xf9 }, { 0xa5, 0xfa }, { 0xa5, 0xfb },
    { 0xa5, 0xfc }, { 0xa5, 0xfd }, { 0xa5, 0xfe }, { 0xa6, 0x7f }, { 0xa6, 0xb9 }, { 0xa6, 0xba },
    { 0xa6, 0xbb }, { 0xa6, 0xbc }, { 0xa6, 0xbd }, { 0xa6, 0xbe }, { 0xa6, 0xbf }, { 0xa6, 0xd9 },
    { 0xa6, 0xda }, { 0xa6, 0xdb }, { 0xa6, 0xdc }, { 0xa6, 0xdd }, { 0xa6, 0xde }, { 0xa6, 0xdf },
    { 0xa6, 0xe1 }, { 0xa6, 0xe2 }, { 0xa6, 0xe3 }, { 0xa6, 0xe4 }, { 0xa6, 0xe5 }, { 0xa6, 0xe6 },
    { 0xa6, 0xe7 }, { 0xa6, 0xe8 }, { 0xa6, 0xe9 }, { 0xa6, 0xea }, { 0xa6, 0xeb }, { 0xa6, 0xec },
    { 0xa6, 0xed }, { 0xa6, 0xee }, { 0xa6, 0xef }, { 0xa6, 0xf1 }, { 0xa6, 0xf2 }, { 0xa6, 0xf3 },
    { 0xa6, 0xf4 }, { 0xa6, 0xf5 }, { 0xa6, 0xf6 }, { 0xa6, 0xf7 }, { 0xa6, 0xf8 }, { 0xa6, 0xf9 },
    { 0xa6, 0xfa }, { 0xa6, 0xfb }, { 0xa6, 0xfc }, { 0xa7, 0x7f }, { 0xa7, 0xc2 }, { 0xa7, 0xc3 },
    { 0xa7, 0xc4 }, { 0xa7, 0xc5 }, { 0xa7, 0xc6 }, { 0xa7, 0xc7 }, { 0xa7, 0xc8 }, { 0xa7, 0xc9 },
    { 0xa7, 0xca }, { 0xa7, 0xcb }, { 0xa7, 0xcc }, { 0xa7, 0xcd }, { 0xa7, 0xf3 }, { 0xa7, 0xf4 },
    { 0xa7, 0xf5 }, { 0xa7, 0xf6 }, { 0xa7, 0xf7 }, { 0xa7, 0xf8 }, { 0xa7, 0xf9 }, { 0xa7, 0xfa },
    { 0xa9, 0xfd }, { 0xa9, 0xfe },
};

unsigned short new_gb[92] = {
    0xf20c, 0xf20d, 0xf20e, 0xf20f, 0xf210, 0xf211, 0xf212, 0xf213, 0xf214, 0xf215,
    0xf216, 0xf217, 0xf218, 0xf219, 0xf21a, 0xf21b, 0xf21c, 0xf21d, 0xf21e, 0xf21f,
    0xf220, 0xf221, 0xf222, 0xf223, 0xf224, 0xf225, 0xf226, 0xf227, 0xf228, 0xf229,
    0xf22a, 0xf22b, 0xf22c, 0xf22d, 0xf22e, 0xf22f, 0xf230, 0xf231, 0xf232, 0xf233,
    0xf234, 0xf235, 0xf236, 0xf237, 0xf238, 0xf239, 0xf23a, 0xf23b, 0xf23c, 0xf23d,
    0xf23e, 0xf23f, 0xf240, 0xf241, 0xf242, 0xf243, 0xf244, 0xf245, 0xf246, 0xf247,
    0xf248, 0xf249, 0xf24a, 0xf24b, 0xf24c, 0xf24d, 0xf24e, 0xf24f, 0xf250, 0xf251,
    0xf252, 0xf253, 0xf254, 0xf255, 0xf256, 0xf257, 0xf258, 0xf259, 0xf25a, 0xf25b,
    0xf25c, 0xf25d, 0xf25e, 0xf25f, 0xf260, 0xf261, 0xf262, 0xf263, 0xf264, 0xf265,
    0xf266, 0xf267,
};

/* widths of the characters below 128 at 24, 16 and 12 points; the first is a Chinese one */
static unsigned char charWidth24[128] = {
    24, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12,
    7, 7, 9, 17, 13, 23, 17, 5, 9, 9, 13, 17, 7, 8, 7, 9,
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 8, 8, 17, 17, 14, 11,
    21, 15, 14, 15, 16, 13, 12, 16, 16, 9, 10, 15, 13, 18, 16, 16,
    14, 16, 16, 13, 14, 15, 14, 21, 13, 14, 13, 9, 9, 9, 17, 14,
    13, 12, 14, 11, 13, 12, 10, 13, 13, 5, 7, 14, 5, 20, 13, 13,
    13, 13, 8, 10, 9, 13, 12, 18, 11, 12, 10, 11, 9, 11, 17, 12,
};

static unsigned char charWidth16[128] = {
    16, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10,
    6, 6, 8, 14, 10, 19, 14, 4, 7, 7, 10, 14, 6, 7, 6, 7,
    10, 10, 10, 10, 11, 10, 10, 10, 10, 10, 7, 7, 14, 14, 11, 9,
    18, 12, 12, 12, 13, 11, 10, 13, 13, 7, 8, 13, 10, 15, 13, 14,
    11, 14, 13, 11, 12, 13, 12, 18, 11, 11, 11, 7, 7, 7, 14, 11,
    10, 10, 11, 9, 11, 10, 8, 11, 11, 4, 6, 12, 4, 16, 11, 10,
    11, 11, 7, 8, 7, 11, 10, 15, 9, 10, 8, 9, 7, 9, 14, 10,
};

static unsigned char charWidth12[128] = {
    12, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    5, 5, 6, 11, 8, 15, 11, 3, 6, 6, 8, 11, 4, 5, 4, 6,
    8, 8, 8, 8, 9, 8, 8, 8, 8, 8, 5, 5, 11, 11, 9, 7,
    14, 10, 9, 10, 10, 8, 8, 10, 10, 6, 7, 10, 8, 12, 10, 11,
    9, 11, 11, 8, 9, 10, 9, 14, 9, 9, 8, 6, 6, 6, 11, 9,
    8, 8, 9, 7, 8, 8, 6, 9, 8, 3, 5, 9, 3, 13, 8, 8,
    9, 8, 5, 7, 6, 8, 8, 12, 7, 8, 7, 7, 6, 7, 11, 8,
};

int EB_GetTopLeftWordOffSet(T_TextRead *read)
{
    if (!read)
        return -1;
    return read->first;
}

/* NM_GetTextExtentPoint with the widths of the vendor's fonts in tables. */
int EB_GetTextExtentPoint(QPainter *dc, const char *text, int len, int maxWidth, int *fit, int *index,
                          int *pos, NM_SIZE *size)
{
    int unit;
    int left = len;
    int n = 0;
    int w = 0;
    unsigned char *widths = 0;

    switch (dc->font().pointSize()) {
    case 16:
        widths = charWidth16;
        break;
    case 24:
        widths = charWidth24;
        break;
    default:
        widths = charWidth12;
        break;
    }
    size->cy = 0;
    size->cx = 0;
    while (left) {
        if (index && pos) {
            index[n] = len - left;
            pos[n] = size->cx;
        }
        NM_GetTextFirstUnitLen((const unsigned char *)text, len, &unit);
        if (unit == 1)
            w = widths[*text];
        else
            w = widths[0];
        if (maxWidth > 0 && size->cx + w > maxWidth)
            break;
        size->cx += w;
        left -= unit;
        n++;
        text += unit;
    }
    if (fit)
        *fit = n;
    return len - left;
}

unsigned char *EB_GetBookmarkName(T_TextRead *read, int pos)
{
    int offset = 0;

    if (!read)
        return 0;
    offset = pos - read->bufPos - read->offset;
    if (offset < 0 || offset > read->len)
        return 0;
    return read->buf + offset;
}

int EB_GetCurPage(T_TextRead *read)
{
    return read->first / read->pageRows + 1;
}

EB_STATUS EB_InitTextReadVariable(T_TextRead *read)
{
    read->memDC = 0;
    read->unused2c = 0;
    read->logFont = 0;
    read->text = 0;
    read->buf = 0;
    read->counts = 0;
    read->rows = 0;
    read->dc = 0;
    return EB_SUCCESS;
}

/* Is text in the row or after it? */
int EB_BeyondLine(T_TextRead *read, const unsigned char *text, int row)
{
    unsigned char *p = 0;

    if (!read || !text)
        return 0;
    if (read->rows[row] < read->bufPos)
        return 0;
    p = EB_ROW(read, row);
    if (!*p)
        return 0;
    return text >= p;
}

/* The whole file is in the buffer. */
EB_STATUS EB_ReadBuf(T_TextRead *read, int pos)
{
    read->bufPos = pos;
    read->bufLen = read->len;
    return EB_SUCCESS;
}

char *EB_LoadFile(const char *name)
{
    long size = 0;
    char *buf = 0;
    FILE *fp = fopen(name, "rb");

    if (!fp)
        return 0;
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    buf = (char *)malloc(size);
    if (buf) {
        fread(buf, 1, size, fp);
        fclose(fp);
        return buf;
    }
    fclose(fp);
    return 0;
}

int EB_LocateLineNofromCoordinate(T_TextRead *read, int y)
{
    if (!read)
        return -1;
    return y / read->rowH + read->first;
}

int EB_LocateLineNofromText(T_TextRead *read, const unsigned char *text)
{
    int i = 0;
    int row = -1;

    if (!read || !text)
        return -1;
    for (i = 0; read->rows[i] < read->bufPos + read->bufLen; i++) {
        if (text < EB_ROW(read, i))
            continue;
        if (text >= EB_ROW(read, i + 1))
            continue;
        row = i;
        break;
    }
    return row;
}

/* vendor: goes on in front of the first row if the text has empty rows only */
EB_STATUS EB_DealTailEmptyLine(T_TextRead *read)
{
    int i = 0;
    unsigned char c = 0;

    if (!read)
        return EB_FAIL;
    if (read->rowCount <= 0)
        return EB_SUCCESS;
    for (i = read->rowCount - 1;; i--) {
#ifndef __mips__
        if (i < 0)
            break;
#endif
        c = *EB_ROW(read, i);
        if (c == '\r')
            read->rowCount--;
        else if (c == '\n')
            read->rowCount--;
        else if (c == 0)
            read->rowCount--;
        else
            break;
    }
    return EB_SUCCESS;
}

EB_STATUS EB_CheckTextRead(T_TextRead *read)
{
    if (read)
        return EB_SUCCESS;
    return EB_FAIL;
}

EB_STATUS EB_GetLastPage(T_TextRead *read, int *first, int *last)
{
    int pages = 0;
    int left = 0;

    *first = 0;
    *last = 0;
    pages = read->rowCount / read->pageRows;
    left = read->rowCount % read->pageRows;
    if (left) {
        *first = read->pageRows * pages;
        *last = left + *first - 1;
    } else if (pages > 1) {
        *first = read->pageRows * (pages - 1);
        *last = *first - 1;             /* vendor: the row before it */
    } else {
        *first = 0;
        *last = -1;
    }
    return EB_SUCCESS;
}

int EB_GetFileNUM(T_FileInfo **list)
{
    int n = 0;
    T_FileInfo *info = *list;

    while (info) {
        n++;
        info = info->next;
    }
    return n;
}

EB_STATUS EB_GetTextWidth(QPainter *dc, const unsigned char *text, int len, int *width)
{
    int fit;
    NM_SIZE size = { 0, 0 };
    int i = 0;
    int w = 0;
    const unsigned char *p = 0;
    int unit = 0;
    int left = 0;
    EB_STATUS status = 0;

    *width = 0;
    fit = 0;
    while (i < len) {
        p = text + i;
        left = len - i;
        status = NM_GetTextFirstUnitLen(p, left, &unit);
        if (status)
            return status;
        if (left < unit)
            return EB_BAD_PARAM;
        if (unit == 1 && (*p == '\r' || *p == '\n' || *p == 0))
            size.cx = 0;
        else
            NM_GetTextExtentPoint(dc, (const char *)p, unit, 0x7fffffff, &fit, 0, 0, &size);
        i += unit;
        w += size.cx;
        *width = w;
    }
    return EB_SUCCESS;
}

EB_STATUS EB_GetUnUsedTextFileId(T_FileInfo *list, unsigned int *id)
{
    unsigned int max = 1;
    T_FileInfo *info = 0;
    T_FileInfo *next = 0;

    if (!list) {
        *id = 1;
        return EB_SUCCESS;
    }
    info = list;
    while (info) {
        next = info->next;
        if (info->id > max)
            max = info->id;
        info = next;
    }
    *id = max + 1;
    return EB_SUCCESS;
}

void EB_Empty()
{
}

EB_STATUS EB_CheckFileInfo(T_FileInfo *info)
{
    if (!info)
        return EB_FAIL;
    return EB_SUCCESS;
}

T_FileInfo *EB_GetFileInfobyTextFileId(T_FileInfo *list, unsigned int id)
{
    T_FileInfo *info = 0;
    T_FileInfo *next = 0;

    if (!id)
        return 0;
    if (!list)
        return 0;
    info = list;
    do {
        next = info->next;
        if (info->id == id)
            break;
        info = next;
    } while (info);
    return info;
}

T_FileInfo *EB_AddFileInfo(T_FileInfo **list, T_FileInfo *info)
{
    T_FileInfo *head = 0;

    if (!info)
        return *list;
    head = *list;
    if (head) {
        info->next = head;
        head = info;
    } else
        head = info;
    return head;
}

int EB_GetWordType(const char *text)
{
    int unit = 0;
    const unsigned char *p = (const unsigned char *)text;

    if (!*text)
        return EB_OTHER;
    NM_GetTextFirstUnitLen(p, 1, &unit);
    if (unit == 1) {
        if (EB_ISALPHA(*p))
            return EB_LETTER;
        else if (EB_ISDIGIT(*p))
            return EB_DIGIT;
        else if (*p == ' ')
            return EB_SPACE;
    } else if (unit == 2) {
        unsigned char hi = p[0];
        unsigned char lo = p[1];
        if (((hi >= 0x81 && hi <= 0xa0 && lo >= 0x40 && lo <= 0xfe)
             || (hi >= 0xaa && hi <= 0xaf && lo >= 0x40 && lo <= 0xa0)
             || (hi >= 0xb0 && hi <= 0xf7 && lo >= 0x40 && lo <= 0xfe)
             || (hi >= 0xf8 && hi <= 0xfd && lo >= 0x40 && lo <= 0xa0))
            && lo != 0x7f)
            return EB_CHINESE;
        else if ((hi == 0xfe && lo >= 0x40 && lo <= 0x4f) || (hi == 0xfe && lo >= 0x50 && lo <= 0x5d)
                 || (hi == 0xfe && lo >= 0x60 && lo <= 0x6d) || (hi == 0xfe && lo >= 0x70 && lo <= 0x7c)
                 || (hi == 0xfe && lo >= 0x80 && lo <= 0x8d) || (hi == 0xfe && lo >= 0x90 && lo <= 0x9d)
                 || (hi == 0xfe && lo == 0xa0) || (hi == 0xa1 && lo == 0xa1))
            return EB_CHINESE;
    }
    return EB_OTHER;
}

/* English words, numbers and Chinese characters */
EB_STATUS EB_CoutWords(const unsigned char *from, const unsigned char *to, int *count)
{
    int unit;
    int type = 0;
    int n = 0;
    const unsigned char *p = from;

    while (p >= from && p <= to) {
        type = EB_GetWordType((const char *)p);
        NM_GetTextFirstUnitLen(p, 1, &unit);
        if (unit == 1) {
            if (type == EB_LETTER) {
                n++;
                while (EB_ISALPHA(p[unit]))
                    unit++;
            } else if (type == EB_DIGIT) {
                n++;
                while (EB_ISDIGIT(p[unit]))
                    unit++;
            }
        } else if (unit == 2) {
            if (type == EB_CHINESE)
                n++;
        }
        p += unit;
    }
    *count = n;
    return EB_SUCCESS;
}

EB_STATUS EB_CountTimerInterval(T_TextRead *read)
{
    int words = 0;
    int interval = 0;

    if (!read)
        return EB_FAIL;
    if (!read->rows)
        return EB_FAIL;
    switch (read->cfg.mode) {
    case EB_READ_SCROLL: {
        int first = EB_MIN(read->first, read->rowCount);
        int last = EB_MIN(first + read->pageRows, read->rowCount);
        EB_CoutWords(EB_ROW(read, first), EB_ROW(read, last), &words);
        interval = words / read->cfg.speed * 60 * 1000;
        if (!interval)
            interval = 10000;
        read->interval = interval;
        break;
    }
    case EB_READ_JUMP:
        interval = 60 * 1000 / read->cfg.speed * read->cfg.words;
        if (!interval)
            interval = 1000;
        read->interval = interval;
        break;
    case EB_READ_OPEN_CURTAIN:
        read->interval = 1000;
        break;
    case EB_READ_CLOSE_CURTAIN:
        read->interval = 1000;
        break;
    }
    return EB_SUCCESS;
}

/* Moves the end of what is shown on by the number of words set; rows counts from the
   first row of the page. */
EB_STATUS EB_MoveCurtainWords(T_TextRead *read, unsigned char **text, int *rows)
{
    int unit;
    int row = 0;
    int n = 0;
    unsigned char *p = 0;
    unsigned char *start = 0;

    if (!text)
        return EB_FAIL;
    if (!rows)
        return EB_FAIL;
    start = *text;
    row = *rows - 1;
    row += read->first;
    p = start;
    while (p >= EB_ROW(read, row)) {
        if (EB_BeyondLine(read, p, row + 1)) {
            row++;
            p = EB_ROW(read, row);
            continue;
        }
        NM_GetTextFirstUnitLen(p, 1, &unit);
        if (unit == 1) {
            if (*p == '\r') {
                p++;
                if (*p == '\n') {
                    row++;
                    p = EB_ROW(read, row);
                    continue;
                }
                if (EB_BeyondLine(read, p, row + 1)) {
                    row++;
                    p = EB_ROW(read, row);
                    continue;
                }
            } else if (*p == '\n') {
                row++;
                p = EB_ROW(read, row);
                continue;
            } else if (*p == 0) {
                p++;
                if (EB_BeyondLine(read, p, row + 1)) {
                    row++;
                    p = EB_ROW(read, row);
                    continue;
                }
            } else if (EB_ISALPHA(*p)) {
                n++;
                while (EB_ISALPHA(p[unit])) {
                    if (EB_BeyondLine(read, p + unit, row + 1)) {
                        row++;
                        p = EB_ROW(read, row);
                        n--;
                        continue;
                    }
                    unit++;
                }
                p += unit;
                if (EB_BeyondLine(read, p, row + 1)) {
                    row++;
                    p = EB_ROW(read, row);
                    continue;
                }
            } else if (EB_ISDIGIT(*p)) {
                n++;
                while (EB_ISDIGIT(p[unit])) {
                    if (EB_BeyondLine(read, p + unit, row + 1)) {
                        row++;
                        p = EB_ROW(read, row);
                        n--;
                        continue;
                    }
                    unit++;
                }
                p += unit;
                if (EB_BeyondLine(read, p, row + 1)) {
                    row++;
                    p = EB_ROW(read, row);
                    continue;
                }
            } else
                p++;
        } else if (unit == 2) {
            if (EB_BeyondLine(read, p + 2, row + 1)) {
                row++;
                p = EB_ROW(read, row);
                continue;
            }
            if (EB_GetWordType((const char *)p) == EB_CHINESE)
                n++;
            p += unit;
        } else {
            p += unit;
            if (EB_BeyondLine(read, p, row + 1)) {
                row++;
                p = EB_ROW(read, row);
                continue;
            }
        }
        if (n == read->cfg.words)
            break;
    }
    if (p == start || !n)
        return EB_BAD_PARAM;
    *text = p;
    row++;
    *rows = row - read->first;
    return EB_SUCCESS;
}

/* vendor: the names are not freed */
T_FileInfo *EB_RemoveFileInfobyTextFileId(T_FileInfo *list, unsigned int id)
{
    T_FileInfo *info = 0;
    T_FileInfo *next = 0;

    if (!list || !id)
        return list;
    next = list->next;
    if (list->id == id) {
        free(list);
        return next;
    }
    info = list;
    while (info->next) {
        next = info->next->next;
        if (info->next->id == id) {
            free(info->next);
            info->next = next;
            break;
        }
        info = info->next;
    }
    return list;
}

void EB_SetFont(T_TextRead *read, E_FontType size)
{
    QFont font;

    read->cfg.fontSize = size;
    font = NM_GetCurFont(read->memDC);
    NM_SetFontSize(&font, size);
    read->logFont = NM_CreateLogFontIndirect(&font);
    NM_SelectFont(read->memDC, read->logFont);
}

EB_STATUS EB_DestroyTextRead(T_TextRead *read)
{
    if (!read)
        return EB_FAIL;
    free(read->rows);
    read->rows = 0;
    if (read->memDC) {
        NM_DeleteMemDC(read->memDC);
        read->memDC = 0;
    }
    if (read->dc) {
        NM_ReleaseDC(read->dc);
        read->dc = 0;
    }
    if (read->logFont) {
        NM_DestroyLogFont(read->logFont);
        read->logFont = 0;
    }
    memset(read, 0, sizeof(T_TextRead));
    return EB_SUCCESS;
}

EB_STATUS EB_ReleaseFileInfoList(T_FileInfo **list)
{
    T_FileInfo *info = 0;
    T_FileInfo *next = 0;

    info = *list;
    while (info) {
        next = info->next;
        if (info->name) {
            free(info->name);
            info->name = 0;
        }
        if (info->path) {
            free(info->path);
            info->path = 0;
        }
        free(info);
        info = next;
    }
    *list = 0;
    return EB_SUCCESS;
}

EB_STATUS EB_ModifyTextFileIdofBoormark(FILE *fp, unsigned int id, int offset)
{
    int i = 0;

    if (!fp)
        return EB_FAIL;
    for (i = 0; i < EB_BOOKMARKS; i++) {
        NM_FileSeek(fp, offset + i * sizeof(T_Bookmark), SEEK_SET);
        NM_FileWrite(&id, sizeof(id), 1, fp);
    }
    return EB_SUCCESS;
}

EB_STATUS EB_AddEmptyBoormarkofOneFile(FILE *fp)
{
    int i = 0;
    T_Bookmark mark;

    if (!fp)
        return EB_FAIL;
    for (i = 1; i <= EB_BOOKMARKS; i++) {
        memset(&mark, 0, sizeof(T_Bookmark));
        mark.index = i;
        NM_FileWrite(&mark, sizeof(T_Bookmark), 1, fp);
    }
    return EB_SUCCESS;
}

int EB_InsertIntoFile(FILE *fp, int pos, const void *data, int len)
{
    int size = 0;
    int n = 0;
    char *rest = 0;

    if (!fp || !data || !len)
        return 0;
    size = NM_GetFileLen(fp);
    NM_FileSeek(fp, 0, SEEK_SET);
    if (!size || !pos) {
        NM_FileSeek(fp, 0, SEEK_SET);
        NM_FileWrite(data, 1, len, fp);
        return 0;
    }
    size -= pos;
    if (!size) {
        NM_FileSeek(fp, pos, SEEK_SET);
        NM_FileWrite(data, 1, len, fp);
        return 0;
    }
    rest = (char *)Malloc(size);
    if (!rest) {
        NM_FileClose(fp);
        return 0;
    }
    memset(rest, 0, size);
    NM_FileSeek(fp, pos, SEEK_SET);
    fread(rest, 1, size, fp);
    NM_FileSeek(fp, pos, SEEK_SET);
    NM_FileWrite(data, 1, len, fp);
    NM_FileWrite(rest, 1, size, fp);
    free(rest);
    n = len;
    return n;
}

int EB_ReadFile(FILE *fp, void *buf, int *len)
{
    if (fp) {
        *len = fread(buf, 1, *len, fp);
        return EB_SUCCESS;
    }
    *len = 0;
    return 0xffff;
}

T_FileInfo *EB_FindFileInfo(T_FileInfo **list, const char *name)
{
    char full[256];
    T_FileInfo *info = 0;
    T_FileInfo *next = 0;

    if (!list || !name)
        return 0;
    memset(full, 0, 255);
    info = *list;
    if (!info)
        return 0;
    memset(full, 0, 255);
    EB_GetFullFileName(info, full);
    if (strcmp(full, name) == 0)
        return info;
    info = info->next;
    while (info) {
        next = info->next;
        memset(full, 0, 255);
        EB_GetFullFileName(info, full);
        if (strcmp(full, name) == 0)
            return info;
        info = next;
    }
    return 0;
}

int EB_IsExistFileInfo(T_FileInfo **list, const char *name)
{
    char full[256];
    T_FileInfo *info = 0;
    T_FileInfo *next = 0;

    if (!list || !name)
        return 1;
    memset(full, 0, 256);
    info = *list;
    if (!info)
        return 0;
    memset(full, 0, 256);
    EB_GetFullFileName(info, full);
    if (strcmp(full, name) == 0)
        return 1;
    info = info->next;
    while (info) {
        next = info->next;
        memset(full, 0, 256);
        EB_GetFullFileName(info, full);
        if (strcmp(full, name) == 0)
            return 1;
        info = next;
    }
    return 0;
}

T_FileInfo *EB_TakeFileInfo(T_FileInfo **list, const char *name)
{
    char full[256];
    T_FileInfo *info = 0;
    T_FileInfo *next = 0;
    T_FileInfo *before = 0;

    if (!list || !name)
        return 0;
    memset(full, 0, 255);
    info = *list;
    if (!info)
        return 0;
    memset(full, 0, 255);
    EB_GetFullFileName(info, full);
    if (strcmp(full, name) != 0) {
        before = info;
        info = info->next;
        while (info) {
            next = info->next;
            memset(full, 0, 255);
            EB_GetFullFileName(info, full);
            if (strcmp(full, name) == 0) {
                before->next = next;
                return info;
            }
            before = info;
            info = next;
        }
        return 0;
    }
    *list = info->next;
    return info;
}

/* Removes the blanks at both ends (s keeps the room it has). */
static inline void trimWords(char *s)
{
    int len = 0;
    int i = 0;
    int j = 0;
    char *buf = 0;

    len = strlen(s);
    if (len <= 0)
        return;
    buf = (char *)Malloc(len + 5);
    memset(buf, 0, len + 5);
    for (i = 0; i < len; i++) {
        if (s[i] != ' ' && s[i] != '\t')
            break;
    }
    if (i >= len) {
        memset(s, 0, len);
        if (buf)
            free(buf);
        return;
    }
    for (j = 0; i < len; i++, j++)
        buf[j] = s[i];
    memset(s, 0, len);
    strcpy(s, buf);
    memset(buf, 0, len + 5);
    len = strlen(s);
    for (i = len - 1; i >= 0; i--) {
        if (s[i] != ' ' && s[i] != '\t')
            break;
    }
    if (i < 0) {
        memset(s, 0, len);
        if (buf)
            free(buf);
        return;
    }
    for (j = 0; j <= i; j++)
        buf[j] = s[j];
    memset(s, 0, len);
    strcpy(s, buf);
    if (buf)
        free(buf);
}

/* The first words of a text, without the blanks around them: a name for a bookmark. */
EB_STATUS EB_GetFirstWords(unsigned char *text, char *words, int len)
{
    int unit = 0;
    int type = 0;
    int n = 0;
    unsigned char *from = 0;
    int size = 0;
    unsigned char *p = 0;

    if (!text || !words)
        return EB_FAIL;
    if (len <= 0)
        return EB_BAD_PARAM;
    p = text;
    while (*p && n <= len) {
        type = EB_GetWordType((const char *)p);
        NM_GetTextFirstUnitLen(p, 1, &unit);
        if (unit == 1) {
            if (type == EB_LETTER || type == EB_SPACE || type == EB_DIGIT) {
                if (!from)
                    from = p;
                size++;
                p++;
                n++;
                continue;
            }
        } else if (unit == 2) {
            if (type == EB_CHINESE) {
                if (!from)
                    from = p;
                size += 2;
                p += 2;
                n += 2;
                continue;
            }
        }
        if (from) {
            size -= unit;           /* vendor: one unit too few */
            break;
        }
        p += unit;
    }
    EB_STATUS status = 0;
    if (n > 0 && from) {
        memmove(words, from, size);
        words[size] = 0;
        trimWords(words);
    } else {
        *words = 0;
        status = EB_BAD_PARAM;
    }
    return status;
}

/* A .noh file is a text XORed with its first byte: writes it back as text under the
   name .wzz and removes the original. */
EB_STATUS EB_DecryptNohFile(char *name)
{
    unsigned char key = 0;
    FILE *fp = 0;
    int len = 0;
    int i = 0;
    unsigned char *buf = 0;
    unsigned char *q = 0;
    char *p = 0;

    fp = fopen(name, "rb");
    if (!fp)
        return EB_FAIL;
    NM_FileSeek(fp, 0, SEEK_END);
    len = NM_FileTell(fp);
    if (len < 2) {
#ifndef __mips__
        fclose(fp);                     /* vendor: left open */
#endif
        return EB_TOO_SHORT;
    }
    NM_FileSeek(fp, 0, SEEK_SET);
    fread(&key, 1, 1, fp);
    buf = (unsigned char *)Malloc(len - 1);
    if (!buf) {
        fclose(fp);
        return EB_FAIL;
    }
    fread(buf, 1, len - 1, fp);
    fclose(fp);

    /* vendor: one byte too many */
    q = buf;
#ifdef __mips__
    for (i = 0; i < len; i++)
#else
    for (i = 0; i < len - 1; i++)
#endif
        *q++ ^= key;
    p = name + strlen(name);
    p -= 3;
    *p++ = 'w';
    *p++ = 'z';
    *p = 'z';
    NM_DeleteFile(name);                /* vendor: the new name */
    fp = fopen(name, "wb");
    if (!fp) {
        free(buf);
        return EB_FAIL;
    }
    fwrite(buf, 1, len - 1, fp);
    fclose(fp);                         /* vendor: buf is not freed */
#ifndef __mips__
    free(buf);
#endif
    return EB_SUCCESS;
}

int EB_GetTickCount()
{
    struct timeval tv;

    tv.tv_sec = 0;
    tv.tv_usec = 0;
    if (gettimeofday(&tv, 0))
        return 0;
    return (tv.tv_sec * 1000000 + tv.tv_usec) / 1000;
}

void EB_BitBlt(QPainter *src, int x, int y, int w, int h, QPainter *dst, int dx, int dy, int rop)
{
    bitBlt(dst->device(), dx, dy, src->device(), x, y, w, h, (Qt::RasterOp)rop, FALSE);
}

int EB_FileExists(const char *name)
{
    return access(name, F_OK) == 0;
}

void EB_InvertRect(QPainter *dc, int left, int top, int right, int bottom)
{
    int rop = 0;
    QRgb brush = 0;

    if (right < left || bottom < top)
        return;
    rop = NM_SetRasterOperation(dc, 2);
    brush = NM_SetBrushColor(dc, 0xffffff);
    NM_FillBox(dc, left, top, right - left, bottom - top);
    NM_SetBrushColor(dc, brush);
    NM_SetRasterOperation(dc, rop);
}

EB_STATUS EB_InitTextRead(T_TextRead *read)
{
    QPainter *dc = 0;

#ifdef NOAH_HOST_PORT
    NM_DestroyLogFont(read->logFont);
    read->logFont = 0;
    read->w = read->fullScreen == 1 ? ebWidth : ebWidth - 16;
    read->h = read->fullScreen == 1 ? ebHeight : ebHeight - 20;
#else
    if (read->fullScreen == 1) {
        read->w = 320;
        read->h = 240;
    } else {
        read->w = 304;
        read->h = 194;
    }
#endif
    if (read->memDC) {
        NM_DeleteMemDC(read->memDC);
        read->memDC = 0;
    }
    dc = NM_CreateCompatibleDCEx(read->dc, read->w, read->h);
    read->memDC = dc;
    if (!dc)
        return EB_BAD_PARAM;
    EB_SetFont(read, read->cfg.fontSize);
    read->rowH = NM_GetFontHeight(dc) + 1;
    if (!read->h || !read->rowH)
        read->pageRows = 1;
    else
        read->pageRows = read->h / read->rowH;
#ifndef __mips__
    if (read->pageRows < 1)
        read->pageRows = 1;
#endif
    read->page = 1;
    read->pages = 1;
    return EB_SUCCESS;
}

EB_STATUS EB_CreateTextRead(T_TextRead *read, char *name, QWidget *w)
{
    FILE *fp = 0;
    char *p = 0;

    if (!read || !name)
        return EB_FAIL;
    QFont font;
    EB_DestroyTextRead(read);
    read->dc = NM_GetDC(w);
    p = name + strlen(name);
    if (strncmp("noh", p - 3, 3) == 0) {
        if (EB_DecryptNohFile(name) != EB_SUCCESS)
            return EB_BAD_PARAM;
        p[-1] = 'z';
        p[-2] = 'z';
        p[-3] = 'w';
    }
    fp = NM_FileOpen(name, "rb");
    if (!fp)
        return EB_BAD_PARAM;
    read->offset = 0;
    read->len = NM_GetFileLen(fp);
    NM_FileClose(fp);
    return EB_SUCCESS;
}

/* Finds the rows up to the end of the page shown; for the ways of reading that count
   words the words of each row too. */
EB_STATUS EB_CheckBuf(T_TextRead *read)
{
    int first = 0;
    int *rows = 0;
    unsigned char *buf = 0;
    EB_STATUS status = 0;
    int last = 0;

    if (!read)
        return EB_FAIL;
    if (!read->buf)
        return EB_FAIL;
    if (!read->rows)
        return EB_FAIL;
    buf = read->buf;
    rows = read->rows;
    first = read->first;
    last = first + read->pageRows - 1;
    if (read->cfg.mode == EB_READ_JUMP || read->cfg.mode == EB_READ_OPEN_CURTAIN
        || read->cfg.mode == EB_READ_CLOSE_CURTAIN) {
        while (!read->end) {
            int from = 0;
            if (first < read->rowCount && last < read->rowCount)
                break;
            if (first >= read->rowCount)
                from = read->rowCount;
            else
                from = first;
            if (from < 0)
                from = 0;
            if (read->checked == 1)
                read->checked = 0;
            else {
                status = EB_ReadBuf(read, rows[from]);
                if (status)
                    return status;
            }
            int more = 0;
            int i = from;
            while (1) {
                int fit = 0;
                int words = 0;
                if ( rows[i] < read->bufPos )
                    break;
                if ( rows[i] >= read->bufPos + read->bufLen )
                    break;
                status = EB_TypeSet(read->memDC, read->w - 2, buf + (rows[i] - read->bufPos),
                                    read->bufPos + read->bufLen - rows[i], 0, &fit);
                if (status)
                    break;
                rows[i + 1] = rows[i] + (short)fit;
                EB_CoutWords(buf + (rows[i] - read->bufPos), buf + (rows[i + 1] - read->bufPos), &words);
                read->counts[i] = words;
                if (i >= read->rowCount) {
                    read->rowCount++;
                    more = 1;
                }
                i++;
            }
            if (read->bufPos + read->bufLen >= read->len)
                read->end = 1;
            else if (more == 1)
                read->rowCount--;               /* the last one may have been cut */
            EB_DealTailEmptyLine(read);
        }
    } else {
        while (!read->end) {
            int from = 0;
            if (first < read->rowCount && last < read->rowCount)
                break;
            if (first >= read->rowCount)
                from = read->rowCount;
            else
                from = first;
            if (from < 0)
                from = 0;
            if (read->checked == 1)
                read->checked = 0;
            else {
                status = EB_ReadBuf(read, rows[from]);
                if (status)
                    return status;
            }
            int more = 0;
            int i = from;
            while (1) {
                int fit = 0;
                if (rows[i] < read->bufPos || rows[i] >= read->bufPos + read->bufLen)
                    break;
                status = EB_TypeSet(read->memDC, read->w - 2, buf + (rows[i] - read->bufPos),
                                    read->bufPos + read->bufLen - rows[i], 0, &fit);
                if (status)
                    break;
                rows[i + 1] = rows[i] + (short)fit;
                if (i >= read->rowCount) {
                    read->rowCount++;
                    more = 1;
                }
                i++;
            }
            if (read->bufPos + read->bufLen >= read->len)
                read->end = 1;
            else if (more == 1)
                read->rowCount--;
            EB_DealTailEmptyLine(read);
        }
    }
    return EB_SUCCESS;
}

/* The end of the word at text, on the paper too. */
EB_STATUS EB_GetOneWordfromScreen(QPainter *dc, unsigned char *text, unsigned char **end, int type, int rowH, int *x, int *y)
{
    int w = 0;
    int unit = 0;
    int right = 0;
    int bottom = 0;
    unsigned char *p = 0;

    *end = 0;
    if (!text)
        return EB_BAD_PARAM;
    right = *x;
    bottom = *y;
    NM_GetTextFirstUnitLen((const unsigned char *)text, 1, &unit);
    if (type == EB_LETTER) {
        if (unit != 1)
            return EB_BAD_PARAM;
        p = text;
        while (EB_ISALPHA(*p)) {
            EB_GetTextWidth(dc, p, 1, &w);
            right += w;
            p++;
        }
        bottom += rowH;
    } else if (type == EB_CHINESE) {
        EB_GetTextWidth(dc, text, 2, &w);
        right += w;
        p = text + unit;
        bottom += rowH;
    } else
        return EB_BAD_PARAM;
    if (p == text)
        return EB_BAD_PARAM;
    if (!p)
        return EB_BAD_PARAM;
    *x = right;
    *end = p;
    *y = bottom;
    return EB_SUCCESS;
}

/* Draws the words selected in another colour. bottom: of the last row */
EB_STATUS EB_SetColorforWordSelected(T_TextRead *read, int x, int y, int right, int bottom, QRgb color,
                               const unsigned char *word, int len)
{
    int lastRow = 0;
    int wd = 0;
    int row = 0;
    int rows = 0;
    int next = 0;
    int n = 0;
    QPainter *dc = 0;
    int rowCount = 0;
    int top = 0;
    QRgb old = 0;
    QPainter *window = 0;
    int h = 0;
    int height = 0;

    if (!read || !word)
        return EB_FAIL;
    if (!len)
        return EB_BAD_PARAM;
    dc = read->memDC;
    h = read->rowH;
    if (!dc)
        return EB_FAIL;
    old = NM_GetTextColor(dc);
    window = read->dc;
    if (!window)
        return EB_FAIL;
    rowCount = read->rowCount;
    if (!rowCount)
        return EB_BAD_ROW;
    row = EB_LocateLineNofromCoordinate(read, y);
    if (row == -1 || row >= rowCount)
        return EB_BAD_ROW;
    int w = 0;
    if (row == rowCount - 1) {
        y += 3;
        right = right - x;
        NM_FillBox(dc, x, y, right, h);
        NM_SetTextColor(dc, color);
        NM_TextOutLen(dc, x, y, (const char *)word, len);
        EB_BitBlt(dc, x, y, right, h, window, x, y, 0);
        NM_SetTextColor(dc, old);
        return EB_SUCCESS;
    }
    next = row + 1;
    n = read->rows[next] - read->rows[row] - (word - EB_ROW(read, row));
    top = y + 3;
    if (n >= len) {
        right = right - x;
        NM_FillBox(dc, x, top, right, h);
        NM_SetTextColor(dc, color);
        NM_TextOutLen(dc, x, top, (const char *)word, len);
        EB_BitBlt(dc, x, top, right, h, window, x, top, 0);
        NM_SetTextColor(dc, old);
        return EB_SUCCESS;
    }
    lastRow = EB_LocateLineNofromCoordinate(read, bottom);
    lastRow--;
    if (lastRow == -1 || lastRow < row)
        return EB_BAD_ROW;
    int i = 0;
    int left = 0;
    int width;
    const unsigned char *p = 0;
    const unsigned char *end = 0;

    rows = lastRow - row;
    height = (rows + 1) * read->rowH;
    NM_FillBox(dc, 0, top, EB_WIDTH, height);
    p = EB_ROW(read, row);
    left = word - p;
    NM_TextOutLen(dc, 0, top, (const char *)p, left);
    NM_SetTextColor(dc, color);
    EB_GetTextWidth(dc, p, left, &w);
    NM_TextOutLen(dc, w, top, (const char *)word, n);
    if (rows > 1) {
        for (i = next; i <= lastRow - 1; i++)
            NM_TextOutLen(dc, 0, y + (i - row) * read->rowH, (const char *)EB_ROW(read, i),
                          read->rows[i + 1] - read->rows[i]);
    }
    p = EB_ROW(read, lastRow);
    end = word + len;
    left = end - p;
    NM_TextOutLen(dc, 0, y + rows * read->rowH, (const char *)p, left);
    NM_SetTextColor(dc, old);
    EB_GetTextWidth(dc, p, left, &width);
    if (lastRow >= read->rowCount - 1)
        n = read->buf + read->bufLen - end;
    else
        n = read->rows[lastRow + 1] - read->rows[lastRow] - left;
    NM_TextOutLen(dc, width, y + rows * read->rowH, (const char *)end, n);
    EB_BitBlt(dc, 0, top, EB_WIDTH, height, window, 0, top, 0);
    return EB_SUCCESS;
}

/* Leaves out what the fonts have no picture for: the symbols of GBK. */
EB_STATUS EB_TextOutWithoutSymbols(QPainter *dc, int x, int y, const unsigned char *text, int len)
{
    int i = 0;
    int sum = 0;
    const unsigned char *p = 0;
    int unit = 0;
    int w = 0;
    int left = 0;
    EB_STATUS status = 0;

    while (i < len) {
        unit = 0;
        w = 0;
        p = text + i;
        left = len - i;
        status = NM_GetTextFirstUnitLen(p, left, &unit);
        if (status) {
            i++;
            if (status == 6)
                continue;
            return status;
        }
        if (left < unit)
            return EB_CUT_TEXT;
        status = EB_GetTextWidth(dc, p, unit, &w);
        if (status)
            return status;
        if (unit == 2) {
#define hi p[0]
#define lo p[1]
            if ((hi == 0xa1 && lo >= 0x40 && lo <= 0x90) || (hi == 0xa2 && lo >= 0x40 && lo <= 0xaf)
                || (hi == 0xa3 && lo >= 0x40 && lo <= 0x89) || (hi == 0xa4 && lo >= 0x40 && lo <= 0xfe)
                || (hi == 0xa5 && lo >= 0x40 && lo <= 0xfe) || (hi == 0xa6 && lo >= 0x40 && lo <= 0xfc)
                || (hi == 0xa7 && lo >= 0xc2 && lo <= 0xfa) || (hi == 0xa9 && lo >= 0xfd && lo <= 0xfe)
                || (hi == 0xaa && lo >= 0xa1 && lo <= 0xfe) || (hi == 0xab && lo >= 0xa1 && lo <= 0xfe)
                || (hi == 0xac && lo >= 0xa1 && lo <= 0xfe) || (hi == 0xad && lo >= 0xa1 && lo <= 0xfe)
                || (hi == 0xae && lo >= 0xa1 && lo <= 0xfe) || (hi == 0xaf && lo >= 0xa1 && lo <= 0xfe)
                || (hi == 0xf8 && lo >= 0xa1 && lo <= 0xfe) || (hi == 0xf9 && lo >= 0xa1 && lo <= 0xfe)
                || (hi == 0xfa && lo >= 0xa1 && lo <= 0xfe) || (hi == 0xfb && lo >= 0xa1 && lo <= 0xfe)
                || (hi == 0xfc && lo >= 0xa1 && lo <= 0xfe) || (hi == 0xfd && lo >= 0xa1 && lo <= 0xe7)
                || (hi == 0xfe && lo >= 0xa1 && lo <= 0xdf)) {
                i += 2;
                sum += w;
                continue;
            }
        }
        NM_TextOutLen(dc, x + sum, y, (const char *)p, unit);
        i += unit;
        sum += w;
    }
    return EB_SUCCESS;
}

void EB_GetFullFileName(T_FileInfo *info, char *name)
{
    if (!name || !info)
        return;
    strcpy(name, info->path);
    if (name[strlen(name) - 1] != '/')
        strcat(name, "/");
    strcat(name, info->name);
}

/* The letter or word at the point; x and y become its top left corner in r. */
char *EB_ScreenPoint2DispUnit(char *text, QPainter *dc, NM_RECT *r, int rowH, int *x, int *y)
{
    int row = 0;
    int left = r->left;
    int i = 0;
    int top = 0;
    int bottom = 0;
    unsigned char *p = 0;
    if (!text || !dc)
        return 0;
    int w = 0;
    int unit = 0;
    int next = 0;
    if (*x < r->left || *x > r->right || *y < r->top || *y > r->bottom)
        return 0;
    row = (*y - r->top) / rowH;
    top = rowH * row;
    bottom = rowH * (row + 1);
    left++;
    while (1) {
        p = (unsigned char *)text + i;
        if (!text[i] || top >= bottom || left >= *x)
            break;
        NM_GetTextFirstUnitLen(p, 1, &unit);
        EB_GetWordType((const char *)p);
        EB_GetTextWidth(dc, p, unit, &w);
        if (unit == 1) {
            if (*p == '\r') {
                top += rowH;
                left = 0;
            } else if (EB_ISALPHA(*p)) {
                int word = w;
                while (EB_ISALPHA(p[unit])) {
                    EB_GetTextWidth(dc, p + unit, 1, &next);
                    unit++;
                    word += next;
                }
                w = word;
            }
        }
        left += w;
        i += unit;
        if (left <= r->right)
            continue;
        top += rowH;
        left = w;
    }
    if (top >= bottom + r->top)
        return 0;
    if (i > 0 && text[i]) {
        p = (unsigned char *)&text[i - unit];
        *x = left - w;
        *y = top;
    }
    return (char *)p;
}

EB_STATUS EB_SaveFileInfoList(T_FileInfo **list)
{
    FILE *fp = 0;
    T_FileInfo *info = 0;

    info = *list;
    if (!info)
        return EB_NO_LIST;
    fp = NM_FileOpen(QString(EB_FILEINFO_FILE).latin1(), "wb");
    if (!fp)
        return EB_OPEN_ERROR;
    NM_FileSeek(fp, 0, SEEK_SET);
    while (info) {
        NM_FileWrite(&info->nameLen, 1, 2, fp);
        NM_FileWrite(&info->pathLen, 1, 2, fp);
        NM_FileWrite(&info->id, 1, 4, fp);
        NM_FileWrite(&info->flag, 1, 1, fp);
        NM_FileWrite(info->name, 1, info->nameLen, fp);
        NM_FileWrite(info->path, 1, info->pathLen, fp);
        info = info->next;
    }
    NM_FileClose(fp);
    return EB_SUCCESS;
}

EB_STATUS EB_RemoveBoormark(unsigned int id, unsigned char index)
{
    FILE *fp = 0;
    unsigned int len = 0;
    unsigned int n = 0;
    unsigned int i = 0;
    EB_STATUS status = 0;
    unsigned char marks[EB_BOOK_SIZE];
    unsigned char empty[77];            /* the members after the id up to the index */

    if (!id)
        return EB_BAD_PARAM;
    if (!index)
        return EB_BAD_PARAM;
    fp = NM_FileOpen(QString(EB_BOOKMARK_FILE).latin1(), "r+b");
    if (!fp)
        return EB_OPEN_ERROR;
    len = NM_GetFileLen(fp);
    if (!len) {
        NM_FileClose(fp);
        return EB_EMPTY_FILE;
    }
    NM_FileSeek(fp, 0, SEEK_SET);
    n = len / EB_BOOK_SIZE;
    if ( !n ) {
        NM_FileClose(fp);
        return EB_BAD_FILE;
    }
    if ( len != n * EB_BOOK_SIZE ) {
        NM_FileClose(fp);
        return EB_BAD_FILE;
    }
    status = EB_BAD_PARAM;
    for (i = 0; i < n; i++) {
        NM_FileSeek(fp, i * EB_BOOK_SIZE, SEEK_SET);
        memset(marks, 0, EB_BOOK_SIZE);
        fread(marks, 1, EB_BOOK_SIZE, fp);
        unsigned int book = EB_GETDWORD(marks);
        if ( id == book && book ) {
            NM_FileSeek(fp, i * EB_BOOK_SIZE + (index - 1) * sizeof(T_Bookmark) + 4, SEEK_SET);
            memset(empty, 0, sizeof(empty));
            memset(empty, 0, sizeof(empty));
            NM_FileWrite(empty, sizeof(empty), 1, fp);
            status = EB_SUCCESS;
            break;
        }
    }
    NM_FileClose(fp);
    return status;
}

EB_STATUS EB_AddBoormark(unsigned int id, T_Bookmark *mark)
{
    FILE *fp = 0;
    unsigned int len = 0;
    unsigned int n = 0;
    unsigned int freeOffset = 0;
    int found = 0;
    unsigned int i = 0;
    unsigned char marks[EB_BOOK_SIZE];

    if (!id || !mark || !mark->id || !mark->index)
        return EB_BAD_PARAM;
    if (!EB_FileExists(QString(EB_BOOKMARK_FILE).ascii())) {
        fp = NM_FileOpen(QString(EB_BOOKMARK_FILE).ascii(), "wb");
        if (!fp)
            return EB_OPEN_ERROR;
        EB_AddEmptyBoormarkofOneFile(fp);
        NM_FileClose(fp);
    }
    fp = NM_FileOpen(QString(EB_BOOKMARK_FILE).ascii(), "r+b");
    if (!fp)
        return EB_OPEN_ERROR;
    len = NM_GetFileLen(fp);
    if (!len) {
        NM_FileClose(fp);
        return EB_EMPTY_FILE;
    }
    NM_FileSeek(fp, 0, SEEK_SET);
    n = len / EB_BOOK_SIZE;
    if (!n || len != n * EB_BOOK_SIZE) {
        NM_FileClose(fp);
        return EB_BAD_FILE;
    }
    for (i = 0; i < n; i++) {
        NM_FileSeek(fp, i * EB_BOOK_SIZE, SEEK_SET);
        memset(marks, 0, EB_BOOK_SIZE);
        fread(marks, 1, EB_BOOK_SIZE, fp);
        unsigned int book = EB_GETDWORD(marks);
        if (id == book) {
            NM_FileSeek(fp, i * EB_BOOK_SIZE + (mark->index - 1) * sizeof(T_Bookmark), SEEK_SET);
            NM_FileWrite(mark, sizeof(T_Bookmark), 1, fp);
            NM_FileClose(fp);
            return EB_SUCCESS;
        }
        if (!book && !found) {
            found = 1;
            freeOffset = i * EB_BOOK_SIZE;
        }
    }
    if (found) {
        EB_ModifyTextFileIdofBoormark(fp, id, freeOffset);
        NM_FileSeek(fp, (mark->index - 1) * sizeof(T_Bookmark) + freeOffset, SEEK_SET);
        NM_FileWrite(mark, sizeof(T_Bookmark), 1, fp);
        NM_FileClose(fp);
        return EB_SUCCESS;
    } else {
        NM_FileSeek(fp, 0, SEEK_END);
        EB_AddEmptyBoormarkofOneFile(fp);
        EB_ModifyTextFileIdofBoormark(fp, id, len);
        NM_FileSeek(fp, len + (mark->index - 1) * sizeof(T_Bookmark), SEEK_SET);
        NM_FileWrite(mark, sizeof(T_Bookmark), 1, fp);
    }
    NM_FileClose(fp);
    return EB_SUCCESS;
}

EB_STATUS EB_RenameBoormark(unsigned int id, T_Bookmark *mark)
{
    return EB_AddBoormark(id, mark);
}

EB_STATUS EB_DrawScreen(T_TextRead *read)
{
    QPainter *dc = 0;
    QPainter *window = 0;

    if (!read)
        return EB_FAIL;
    dc = read->memDC;
    window = read->dc;
    if (!dc)
        return EB_BAD_PARAM;
    NM_SetBrushColor(dc, read->cfg.backColor);
    NM_FillBox(dc, 0, 0, read->w + 1, read->h + 1);
    NM_SetTextColor(dc, read->cfg.color);
    if (read->cfg.background >= 1 && read->cfg.background <= 10) {
        char name[256];
        memset(name, 0, sizeof(name));
        if (read->cfg.background < 10)
            sprintf(name, "bg_0%d.png", (char)read->cfg.background);
        else
            sprintf(name, "bg_%d.png", (char)read->cfg.background);
#ifdef NOAH_HOST_PORT
        // over the whole window; the picture has the size of the screen, with the title
        static QPixmap picture;
        static QString shown;
        const int h = read->fullScreen == 1 ? QMAX(ebHeight, 240) : ebHeight * 240 / 214;
        const QString key = QString("%1 %2 %3").arg(name).arg(ebWidth).arg(h);
        if (shown != key) {
            QImage image(QString(EB_PICTURES) + name);
            if (ebWidth != 320 || h != 240)
                image = image.convertDepth(32).smoothScale(ebWidth, h);
            picture.convertFromImage(image);
            shown = key;
        }
        bitBlt(dc->device(), 0, 0, &picture, 0, 0, read->w, read->h);
#else
        QPixmap screen(QSize(320, 240));
        QPainter p(&screen);
        p.translate(0, 0);
        QPixmap picture;
        picture.convertFromImage(QImage(QString(EB_PICTURES) + name));
        p.drawPixmap(0, 0, picture);
        EB_BitBlt(&p, 0, 0, 320, 240, dc, 0, 0, 0);
#endif
    }
    NM_SetBkMode(dc, 0);
    EB_DrawPage(read, dc);
    if (dc != window) {
        if (read->fullScreen == 1)
            EB_BitBlt(dc, 0, 0, read->w, read->h, window, 0, 0, 0);
        else
            EB_BitBlt(dc, 0, 0, read->w, read->h, window, 0, 0, 0);
    }
    return EB_SUCCESS;
}

EB_STATUS EB_ClearBookmark(unsigned int id)
{
    FILE *fp = 0;
    unsigned int len = 0;
    unsigned int n = 0;
    unsigned int i = 0;
    int j = 0;
    EB_STATUS status = 0;
    unsigned char marks[EB_BOOK_SIZE];
    unsigned char empty[77];

    memset(marks, 0, EB_BOOK_SIZE);
    fp = NM_FileOpen(QString(EB_BOOKMARK_FILE).latin1(), "r+b");
    if (!fp)
        return EB_OPEN_ERROR;
    len = NM_GetFileLen(fp);
    if (!len) {
        NM_FileClose(fp);
        return EB_EMPTY_FILE;
    }
    NM_FileSeek(fp, 0, SEEK_SET);
    n = len / EB_BOOK_SIZE;
    if (!n || len != n * EB_BOOK_SIZE) {
        NM_FileClose(fp);
        return EB_BAD_FILE;
    }
    status = EB_NOT_FOUND;
    for (i = 0; i < n; i++) {
        NM_FileSeek(fp, i * EB_BOOK_SIZE, SEEK_SET);
        fread(marks, 1, EB_BOOK_SIZE, fp);
        if ((unsigned int)EB_GETDWORD(marks) == id) {
            for (j = 0; j < EB_BOOKMARKS; j++) {
                NM_FileSeek(fp, i * EB_BOOK_SIZE + j * sizeof(T_Bookmark) + 4, SEEK_SET);
                memset(empty, 0, sizeof(empty));
                memset(empty, 0, sizeof(empty));
                NM_FileWrite(empty, 1, sizeof(empty), fp);
            }
            status = EB_SUCCESS;
            break;
        }
    }
    NM_FileClose(fp);
    return status;
}

/* id 0: those of the book with the full name file */
EB_STATUS EB_GetBookmarkList(unsigned int id, T_Bookmark *marks, const char *file)
{
    FILE *fp = 0;
    unsigned int len = 0;
    unsigned int n = 0;
    unsigned int i = 0;
    EB_STATUS status = 0;
    unsigned char buf[EB_BOOK_SIZE];

    if (!id) {
        if (!file)
            return EB_BAD_PARAM;
        if (!EB_FileExists(QString(EB_BOOKMARK_FILE).ascii()))
            return EB_BAD_PARAM;
        fp = NM_FileOpen(QString(EB_BOOKMARK_FILE).latin1(), "rb");
        if (!fp)
            return EB_OPEN_ERROR;
        len = NM_GetFileLen(fp);
        if (!len) {
            NM_FileClose(fp);
            return EB_EMPTY_FILE;
        }
        NM_FileSeek(fp, 0, SEEK_SET);
        n = len / EB_BOOK_SIZE;
        if (!n || len != n * EB_BOOK_SIZE) {
            NM_FileClose(fp);
            return EB_BAD_FILE;
        }
        status = EB_NOT_FOUND;
        for (i = 0; i < n; ++i) {
            NM_FileSeek(fp, i * EB_BOOK_SIZE, SEEK_SET);
            memset(buf, 0, EB_BOOK_SIZE);
            fread(buf, 1, EB_BOOK_SIZE, fp);
            memmove(marks, buf, EB_BOOK_SIZE);
            if (strcmp(marks->file, file) != 0)
                continue;
            status = EB_SUCCESS;
            break;
        }
    } else {
        if (!EB_FileExists(QString(EB_BOOKMARK_FILE).ascii())) {
            fp = NM_FileOpen(QString(EB_BOOKMARK_FILE).latin1(), "wb");
            if (!fp)
                return EB_NO_BOOKMARKS;
            EB_AddEmptyBoormarkofOneFile(fp);
            NM_FileClose(fp);
            return EB_NO_BOOKMARKS;
        }
        fp = NM_FileOpen(QString(EB_BOOKMARK_FILE).latin1(), "rb");
        if (!fp)
            return EB_OPEN_ERROR;
        len = NM_GetFileLen(fp);
        if (!len) {
            NM_FileClose(fp);
            return EB_EMPTY_FILE;
        }
        NM_FileSeek(fp, 0, SEEK_SET);
        n = len / EB_BOOK_SIZE;
        if (!n || len != n * EB_BOOK_SIZE) {
            NM_FileClose(fp);
            return EB_BAD_FILE;
        }
        status = EB_NOT_FOUND;
        do {
            NM_FileSeek(fp, i * EB_BOOK_SIZE, SEEK_SET);
            memset(buf, 0, EB_BOOK_SIZE);
            fread(buf, 1, EB_BOOK_SIZE, fp);
            if (id == (unsigned int)EB_GETDWORD(buf)) {
                memmove(marks, buf, EB_BOOK_SIZE);
                status = EB_SUCCESS;
                break;
            }
            i++;
        } while (i < n);
    }
    NM_FileClose(fp);
    return status;
}

EB_STATUS EB_LoadFileInfoList(T_FileInfo **list)
{
    FILE *fp = 0;
    unsigned int len = 0;
    T_FileInfo *info = 0;
    T_FileInfo *before = 0;
    unsigned int pos = 0;

    if (!list)
        return EB_NO_LIST;
    fp = NM_FileOpen(QString(EB_FILEINFO_FILE).latin1(), "rb");
    if (!fp)
        return EB_OPEN_ERROR;
    len = NM_GetFileLen(fp);
    if (!len) {
        fclose(fp);
        return EB_EMPTY_FILE;
    }
    NM_FileSeek(fp, 0, SEEK_SET);
    while (pos <= len - 1) {
        NM_FileSeek(fp, pos, SEEK_SET);
        NM_FileTell(fp);
        info = (T_FileInfo *)Malloc(sizeof(T_FileInfo));
        if (!info) {
            NM_FileClose(fp);
            return EB_FAIL;
        }
        memset(info, 0, sizeof(T_FileInfo));
        info->next = 0;
        info->path = 0;
        info->name = 0;
        fread(&info->nameLen, 1, 2, fp);
        if (!info->nameLen) {
            free(info);
            break;
        }
        pos += 2;
        NM_FileSeek(fp, pos, SEEK_SET);
        NM_FileTell(fp);
        fread(&info->pathLen, 1, 2, fp);
        if (!info->pathLen) {
            free(info);
            break;
        }
        pos += 2;
        NM_FileSeek(fp, pos, SEEK_SET);
        NM_FileTell(fp);
        fread(&info->id, 1, 4, fp);
        if (!info->id) {
            free(info);
            break;
        }
        pos += 4;
        NM_FileSeek(fp, pos, SEEK_SET);
        NM_FileTell(fp);
        fread(&info->flag, 1, 1, fp);
        pos++;
        NM_FileSeek(fp, pos, SEEK_SET);
        NM_FileTell(fp);
        info->name = (char *)Malloc(info->nameLen);
        if (!info->name) {
            NM_FileClose(fp);
            return EB_FAIL;
        }
        memset(info->name, 0, info->nameLen);
        fread(info->name, 1, info->nameLen, fp);
        pos += info->nameLen;
        NM_FileSeek(fp, pos, SEEK_SET);
        NM_FileTell(fp);
        info->path = (char *)Malloc(info->pathLen);
        if (!info->path) {
            NM_FileClose(fp);
            return EB_FAIL;
        }
        memset(info->path, 0, info->pathLen);
        fread(info->path, 1, info->pathLen, fp);
        pos += info->pathLen;
        if (!before)
            *list = info;
        else
            before->next = info;
        info->next = 0;
        before = info;
    }
    NM_FileClose(fp);
    return EB_SUCCESS;
}

/* How much of the text fits into a row? whole: a word that is wider than the row may be cut. */
EB_STATUS EB_TypeSet(QPainter *dc, int width, const unsigned char *text, int len, int whole, int *fit)
{
    int unit;
    EB_STATUS status = 0;
    int sum = 0;
    int full = 0;
    int w;
    const unsigned char *p = 0;
    int i = 0;

    *fit = 0;
    while (i < len && !full) {
        p = text + i;
        if (EB_ISALPHA(*p)) {
            int n = 0;
            int to = 0;
            w = 0;
            while (n + i < len) {
                if (!EB_ISALPHA(p[n]))
                    break;
                n++;
            }
            to = n + i;
            status = EB_GetTextWidth(dc, p, n, &w);
            if (status)
                return status;
            if (sum + w > width) {
                if (!whole || i)
                    break;
                unit = 0;
                while (i < n) {
                    status = EB_GetTextWidth(dc, p + i, 1, &unit);
                    if (status)
                        return status;
                    if (sum + unit > width) {
                        full = 1;
                        break;
                    }
                    i++;
                    sum += unit;
                }
            } else {
                sum += w;
                i = to;
            }
        } else if (*p == '\r') {
            if (p[1] == '\n')
                i += 2;
            else
                i++;
            break;
        } else if (*p == '\n') {
            i++;
            break;
        } else if (*p == 0) {
            i++;
        } else {
            int left = len - i;
            unit = 0;
            w = 0;
            status = NM_GetTextFirstUnitLen(p, left, &unit);
            if (status) {
                i++;
                if (status == 6)
                    continue;
                return status;
            }
            if (left < unit)
                return EB_CUT_CHAR;
            status = EB_GetTextWidth(dc, p, unit, &w);
            if (status)
                return status;
            sum += w;
            if (sum > width) {
                if (i == 0 && whole)
                    i = unit;
                break;
            }
            i += unit;
        }
    }
    *fit = i;
    return EB_SUCCESS;
}

char *EB_GetTimeString()
{
    static char text[80];
    time_t t;
    struct tm *tm = 0;

    t = time(0);
    tm = gmtime(&t);
    memset(text, 0, sizeof(text));
    if (!strftime(text, sizeof(text), "%Y/%m/%d %H:%M ", tm))
        return 0;
    return text;
}

void *Malloc(size_t size)
{
    return malloc(size);
}

EB_STATUS EB_DrawPage(T_TextRead *read, QPainter *dc)
{
    if (!dc)
        return EB_BAD_PARAM;
    unsigned char ch[3] = {0};
    int last = 0;
    int *rows = 0;
    unsigned char *buf = 0;
    int y = 0;
    int i = 0;
    int first = 0;
#ifdef NOAH_HOST_RESIZE
    unsigned char line[EB_ROW_BYTES + 1];
#else
    unsigned char line[80];
#endif
    unsigned char *p = 0;
    rows = read->rows;
    buf = read->buf;
    switch (read->cfg.mode) {
    case EB_READ_COMMON:
        first = read->first;
        last = first + read->pageRows - 1;
        y = 3;
        break;
    case EB_READ_SCROLL:
        first = read->first;
        last = first + read->pageRows - 1;
        y = 3;
        break;
    case EB_READ_JUMP:
        first = read->first;
        last = first + read->curtain - 1;
        y = 3;
        break;
    case EB_READ_OPEN_CURTAIN:
        if (read->curtain == 0) {
            y = 3;
            first = 0;
        } else {
            first = read->curtain + read->first - 1;
            y = (read->curtain - 1) * read->rowH + 3;
        }
        last = read->last;
        break;
    case EB_READ_CLOSE_CURTAIN:
        first = read->first;
        if (read->curtain == 0) {
            y = 3;
            last = 0;
        } else {
            last = first + read->curtain - 1;
            y = 3;
        }
        break;
    }
    memset(line, 0, sizeof(line));
    for (i = first; i <= last; i++, y += read->rowH) {
        if (i < read->rowCount) {
            if (read->cfg.mode == EB_READ_JUMP && i == last)
                break;
            int pos = rows[i];
            int len = rows[i + 1] - pos;
            QString text = 0;
            QString symbol = 0;
            QString out = 0;
            int from = 0;
            memset(line, 0, sizeof(line));
#ifndef __mips__
            if (len > (int)sizeof(line) - 1)    /* vendor: a row of narrow letters runs over line */
                len = sizeof(line) - 1;
#endif
            memmove(line, buf + pos, len);
            int j = 0;
            while (j < len) {
                p = line + j;
                if (*p >= 0x81 && *p <= 0xfe) {
                    memcpy(ch, p, 2);
                    for (int k = 0; k < 92; k++) {
                        if (old_gb[k][0] == ch[0] && old_gb[k][1] == ch[1]) {
                            text = QTextCodec::codecForName("gbk")->toUnicode((const char *)line + from, j - from);
                            symbol = QString(QChar(new_gb[k]));
                            out += text + symbol;
                            from = j + 2;
                            break;
                        }
                    }
                    j++;
                }
                j++;
            }
            if (j > from) {
                text = QTextCodec::codecForName("gbk")->toUnicode((const char *)line + from, j - from);
                out += text;
            }
            if (symbol == (const char *)0)
                NM_TextOutLen(dc, 1, y, (const char *)line, len);
            else
                dc->drawText(1, dc->fontMetrics().ascent() + y - 2, out);
        }
    }
    if (read->cfg.mode == EB_READ_JUMP && i == last) {
        /* the row that is only shown up to read->text */
        int n = read->curtain - 1;
        int y = n * read->rowH;
        unsigned char *p = buf + (rows[n + read->first] - read->bufPos);
        int pos = rows[last];
        int len = read->text - p;
        if (pos + len - 1 < read->len && pos >= read->bufPos)
            NM_TextOutLen(dc, 1, y, (const char *)p, len);
    }
    return EB_SUCCESS;
}

void EB_ReturnCommonRead(T_TextRead *read)
{
    if (read->cfg.mode == EB_READ_COMMON)
        return;
    read->cfg.mode = EB_READ_COMMON;
    read->first = 0;
    read->last = read->pageRows - 1;
    read->bufPos = 0;
    EB_DrawScreen(read);
}

EB_STATUS EB_ChangeCase(char *text, int lower)
{
    char *p = 0;

    if (!lower) {
        while (*text) {
            p = text++;
            *p = toupper(*p);
        }
    } else {
        while (*text) {
            p = text++;
            *p = tolower(*p);
        }
    }
    return EB_SUCCESS;
}

#define EB_CHECK_READ \
    if (!read) \
        return EB_FAIL; \
    if (!read->buf) \
        return EB_FAIL; \
    if (!read->rows) \
        return EB_FAIL;
EB_STATUS EB_ForwardPage(T_TextRead *read)
{
    int first = 0;
    int last = 0;
    int pageRows = 0;

    EB_CHECK_READ
    first = read->first;
    pageRows = read->pageRows;
    first += pageRows;

    if (read->end && first - 1 >= read->rowCount - 1) {
        read->running = 0;
        return EB_BAD_PARAM;
    }
    read->first = first;
    read->last = read->first + read->pageRows - 1;
    EB_DrawScreen(read);
    return EB_SUCCESS;
}


EB_STATUS EB_CloseCurtainReadDeal(T_TextRead *read)
{
    int first = 0;
    int last = 0;
    int pageRows = 0;

    EB_CHECK_READ
    first = read->first;
    pageRows = read->pageRows;
    if (read->end && first + read->curtain > read->rowCount - 1) {
        read->running = 0;
        return EB_BAD_PARAM;
    }
    if (read->curtain) {
        if (read->curtain % pageRows) {
            read->curtain++;
            EB_DrawScreen(read);
            return EB_SUCCESS;
        }
        read->first += read->pageRows;
        read->curtain = 1;
        read->last = read->first + read->pageRows - 1;
    } else
        read->curtain = 1;
    EB_DrawScreen(read);
    return EB_SUCCESS;
}

EB_STATUS EB_OpenCurtainReadDeal(T_TextRead *read)
{
    int first = 0;
    int last = 0;
    int pageRows = 0;

    EB_CHECK_READ
    first = read->first;
    pageRows = read->pageRows;
    if (read->end && first + read->curtain > read->rowCount - 1) {
        read->running = 0;
        return EB_BAD_PARAM;
    }
    if (read->curtain) {
        if (read->curtain % pageRows) {
            read->curtain++;
            EB_DrawScreen(read);
            return EB_SUCCESS;
        }
        read->first += read->pageRows;
        read->curtain = 1;
        read->last = read->first + read->pageRows - 1;
    } else
        read->curtain = 1;
    EB_DrawScreen(read);
    return EB_SUCCESS;
}

EB_STATUS EB_JumpReadDeal(T_TextRead *read)
{
    int first = 0;
    int pageRows = 0;

    EB_CHECK_READ
    first = read->first;
    pageRows = read->pageRows;
    if (read->end && first + read->curtain - 1 >= read->rowCount - 1) {
        read->running = 0;
        return EB_BAD_PARAM;
    }
    if (read->curtain % pageRows == 1 && read->curtain != 1) {
        read->first += read->pageRows;
        read->last = read->first + read->pageRows - 1;
        read->curtain = 1;
    }
    if (EB_MoveCurtainWords(read, &read->text, &read->curtain))
        return EB_BAD_PARAM;
    if (read->end && first + read->curtain - 1 >= read->rowCount - 1) {
        read->running = 0;
        return EB_BAD_PARAM;
    }
    EB_DrawScreen(read);
    return EB_SUCCESS;
}

EB_STATUS EB_ScrollReadDeal(T_TextRead *read)
{
    return EB_ForwardPage(read);
}

void EB_OnScrollTimer(T_TextRead *read)
{
    EB_STATUS status = 0;

    switch (read->cfg.mode) {
    case EB_READ_SCROLL:
        status = EB_ScrollReadDeal(read);
        break;
    case EB_READ_JUMP:
        status = EB_JumpReadDeal(read);
        break;
    case EB_READ_OPEN_CURTAIN:
        status = EB_OpenCurtainReadDeal(read);
        break;
    case EB_READ_CLOSE_CURTAIN:
        status = EB_CloseCurtainReadDeal(read);
        break;
    }
    if (status)
        read->running = 0;
}
