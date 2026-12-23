/*
 * text.cpp: texts in rows, gaps and marks in them.
 */
#include <ctype.h>
#include "exam.h"

/* Off MIPS the tables have a row for each byte of the text. */
#ifdef __mips__
#define TABLE_SIZE(text) 300
#else
#define TABLE_SIZE(text) ((strlen((char *)(text)) + 75) * sizeof(NM_LONG))   // never fewer than there
#endif

/* A text at (x, y), from the row topic on; what is before the first choice, "[A]", in red, the
 * rest in blue. Vendor bug: the three tables have 300 bytes, 75 rows, and a longer text writes
 * behind them. */
NM_LONG EX_ExamTextOut(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG w, NM_LONG h,
                       unsigned char *text, NM_LONG topic, NM_LONG *rows, NM_LONG *start,
                           NM_LONG *selRow)
{
    NM_LONG row = 0;
    NM_LONG i = 0;
    NM_LONG fit = 0;
    NM_LONG pos = 0;
    NM_LONG len = 0;
    NM_LONG n = 0;
    NM_LONG left = 0;
    unsigned char rowH = 0;
    unsigned char pageRows = 0;
    NM_LONG *starts = 0;
    NM_LONG *lens = 0;
    NM_LONG *customs = 0;
    NM_LONG first = 0;
    NM_BOOL custom = NM_FALSE;
    NM_DWORD oldColor = 0;
    unsigned char ret = 0;
    if (!rows)
        return 1;
    if (!text)
        return 1;
    if (!selRow)
        return 1;
    rowH = (unsigned char)NM_GetFontHeight(dc) + 2;
    pageRows = h / rowH;
    if (topic < 0)
        return 1;
    starts = (NM_LONG *)NM_Malloc(TABLE_SIZE(text));
    if (!starts) {
        ret = 1;
    } else {
        memset(starts, 0, TABLE_SIZE(text));
        lens = (NM_LONG *)NM_Malloc(TABLE_SIZE(text));
        if (!lens) {
            ret = 1;
        } else {
            memset(lens, 0, TABLE_SIZE(text));
            customs = (NM_LONG *)NM_Malloc(TABLE_SIZE(text));
            if (!customs) {
                ret = 1;
            } else {
                memset(customs, 0, TABLE_SIZE(text));
                len = strlen((char *)text);
                pos = 0;
                while (pos < len) {
                    NM_TypeSet(dc, w, text + pos, len - pos, 0, &fit, &custom);
                    starts[row] = pos;
                    lens[row] = fit;
                    customs[row] = custom;
                    pos += fit;
                    if (text[starts[row] + 1] == 65) {
                        *selRow = row;
                        first = row;
                    }
                    row++;
                }
                *rows = row;
                if (topic > row) {
                    ret = 1;
                } else {
                    *start = starts[topic];
                    left = row - topic;
                    n = left < pageRows ? left : pageRows;
                    oldColor = NM_GetTextColor(dc);
                    for (i = 0; i < n; i++) {
                        if (topic + i < first) {
                            NM_SetTextColor(dc, 0xff0000);
                        } else {
                            NM_SetTextColor(dc, 0x0000ff);
                        }
                        NM_RowTextOut(dc, x, rowH * i + y, text + starts[topic + i],
                            lens[topic + i], (NM_BOOL)customs[topic + i]);
                    }
                    NM_SetTextColor(dc, oldColor);
                }
            }
        }
    }
    EX_FREE(starts)
    EX_FREE(lens)
    EX_FREE(customs)
    return ret;
}

/* The same in one colour, with the same bug. */
NM_LONG EX_ExamTextOutEx(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG w, NM_LONG h,
                         unsigned char *text, NM_LONG topic, NM_LONG *rows, NM_LONG *start)
{
    NM_LONG row = 0;
    NM_LONG i = 0;
    NM_LONG fit = 0;
    NM_LONG pos = 0;
    NM_LONG len = 0;
    NM_LONG n = 0;
    NM_LONG left = 0;
    unsigned char rowH = 0;
    unsigned char pageRows = 0;
    NM_LONG *starts = 0;
    NM_LONG *lens = 0;
    NM_LONG *customs = 0;
    NM_BOOL custom = NM_FALSE;
    unsigned char ret = 0;
    if (!rows)
        return 1;
    if (!text)
        return 1;
    rowH = (unsigned char)NM_GetFontHeight(dc) + 2;
    pageRows = h / rowH;
    if (topic < 0)
        return 1;
    starts = (NM_LONG *)NM_Malloc(TABLE_SIZE(text));
    if (!starts) {
        ret = 1;
    } else {
        memset(starts, 0, TABLE_SIZE(text));
        lens = (NM_LONG *)NM_Malloc(TABLE_SIZE(text));
        if (!lens) {
            ret = 1;
        } else {
            memset(lens, 0, TABLE_SIZE(text));
            customs = (NM_LONG *)NM_Malloc(TABLE_SIZE(text));
            if (!customs) {
                ret = 1;
            } else {
                memset(customs, 0, TABLE_SIZE(text));
                len = strlen((char *)text);
                pos = 0;
                while (pos < len) {
                    NM_TypeSet(dc, w, text + pos, len - pos, 0, &fit, &custom);
                    starts[row] = pos;
                    lens[row] = fit;
                    customs[row] = custom;
                    pos += fit;
                    row++;
                }
                *rows = row;
                if (topic > row) {
                    ret = 1;
                } else {
                    *start = starts[topic];
                    left = row - topic;
                    n = left < pageRows ? left : pageRows;
                    for (i = 0; i < n; i++)
                        NM_RowTextOut(dc, x, rowH * i + y, text + starts[topic + i],
                            lens[topic + i], (NM_BOOL)customs[topic + i]);
                }
            }
        }
    }
    EX_FREE(starts)
    EX_FREE(lens)
    EX_FREE(customs)
    return ret;
}

NM_LONG EX_DrawText(QPainter *dc, const unsigned char *text, NM_LONG len, NM_RECT *r,
                    NM_DWORD flags)
{
    NM_LONG ret = 0;
    NM_LONG len2 = 0;
    unsigned char *buf = 0;
    if (!text)
        return 1;
    len2 = strlen((char *)text);
    len2 *= 2;
    buf = (unsigned char *)NM_Malloc(len2 + 1);
    memset(buf, 0, len2 + 1);
    NM_gb2312_conv_to_utf8(text, buf);
    ret = NM_DrawText(dc, (char *)buf, len, r, flags);
    EX_FREE(buf)
    return ret;
}

/* How much of text fits in a row of the width: *fit bytes. It also finds the marks "[1]"
 * (holeX[*hole] is where one begins, *hole counts them) or a gap "___" (holeX and hole are its
 * place and width). */
NM_LONG EX_TypeSetEx(QPainter *dc, NM_LONG width, unsigned char *text, NM_LONG len, NM_LONG *fit,
                     NM_LONG *holeX, NM_LONG *hole, NM_BOOL *custom)
{
    NM_LONG i = 0;
    NM_LONG x = 0;
    unsigned char *p = 0;
    unsigned char reserved = 0;
    unsigned char ret = 0;
    NM_LONG full = 0;
    if (!text)
        return 1;
    if (!fit)
        return 1;
    *fit = 0;
    while (i < len && !full) {
        p = text + i;
        if (*custom) {
            NM_LONG charW = 0;
            if (p[0] == 7) {
                i++;
                *custom = NM_FALSE;
                continue;
            }
            charW = NM_GetCustomCharWidth(1);
            if (width < x + charW) {
                if (!i) {
                    i++;
                    x += charW;
                    full = 1;
                    break;
                }
                full = 1;
                break;
            }
            i++;
            x += charW;
            continue;
        }
        if (p[0] == 7) {
            *custom = NM_TRUE;
            i++;
            continue;
        }
        if (p[0] == 6 || p[0] == 8) {
            NM_LONG charW2 = NM_GetCustomCharWidth(p[0] - 6);
            if (width < x + charW2) {
                if (!i) {
                    i += 2;
                    x += charW2;
                    full = 1;
                    break;
                }
                full = 1;
                break;
            }
            i += 2;
            x += charW2;
            continue;
        }
        if (isalpha(p[0])) {
            NM_LONG n = 0;
            NM_LONG w3 = 0;
            while (i + n < len && isalpha(p[n])) {
                n++;
            }
            ret = NM_GetTextWidth(dc, p, n, &w3, 0);
            if (ret)
                return ret;
            if (width < x + w3) {
                if (!i) {
                    NM_LONG j = 0;
                    NM_LONG w = 0;
                    j = 0;
                    while (j < n) {
                        ret = NM_GetTextWidth(dc, p + j, 1, &w, 0);
                        if (ret)
                            return ret;
                        if (width >= x + w) {
                            i++;
                            x += w;
                            j++;
                            continue;
                        }
                        full = 1;
                        break;
                    }
                    continue;
                }
                full = 1;
                break;
            }
            i += n;
            x += w3;
            continue;
        }
        if (p[0] == '\r') {
            if (p[1] == '\n') {
                i += 2;
                full = 1;
                break;
            }
            i++;
            full = 1;
            break;
        }
        if (p[0] == '\n') {
            i++;
            full = 1;
            break;
        } else {
            NM_LONG n2 = 0;
            NM_LONG w3 = 0;
            if (p[0] == '\t') {
                unsigned char space = ' ';
                NM_LONG w = 0;
                ret = NM_GetTextWidth(dc, &space, 1, &w, 0);
                if (ret)
                    return ret;
                n2 = 1;
                w3 = w * 4;
            } else {
                NM_LONG rest = 0;
                rest = len - i;
                ret = NM_GetTextFirstUnitLen(p, rest, (int *)&n2);
                if (ret) {
                    if (ret == 6) {
                        i++;
                        continue;
                    }
                    return ret;
                }
                if (rest < n2)
                    return 7;
                ret = NM_GetTextWidth(dc, p, n2, &w3, 0);
                if (ret)
                    return ret;
            }
            if (width < x + w3) {
                if (!i) {
                    i += n2;
                    x += w3;
                    full = 1;
                    break;
                }
                full = 1;
                break;
            }
            if (holeX && p[0] == '[') {
                NM_LONG n3 = 0;
                NM_LONG w = 0;
                unsigned char closing = ']';
                NM_LONG reserved2 = 0;
                while (closing != p[n3]) {
                    n3++;
                }
                n3++;
                ret = NM_GetTextWidth(dc, p, n3, &w, 0);
                if (ret)
                    return ret;
                if (width < x + w) {
                    full = 1;
                    break;
                }
                holeX[*hole] = x;
                (*hole)++;
            } else if (holeX && p[0] == '_') {
                NM_LONG n4 = 0;
                NM_LONG w = 0;
                unsigned char gap = '_';
                NM_LONG reserved3 = 0;
                while (gap == p[n4]) {
                    n4++;
                }
                ret = NM_GetTextWidth(dc, p, n4, &w, 0);
                if (ret)
                    return ret;
                if (width < x + w) {
                    full = 1;
                    break;
                }
                *holeX = x;
                *hole = w;
                x += w;
                i += n4;
                continue;
            }
            i += n2;
            x += w3;
        }
    }
    *fit = i;
    return 0;
}

void EX_Reverse(QPainter *dc, NM_DWORD x, NM_DWORD y, NM_DWORD w, NM_DWORD h)
{
    NM_DWORD i = 0;
    NM_DWORD j = 0;
    for (i = 0; i < w; i++) {
        for (j = 0; j < h; j++)
            NM_SetPixel(dc, x + i, y + j, ~NM_GetPixel(dc, x + i, y + j));
    }
}

NM_LONG EX_ER_TypeSet(QPainter *dc, NM_LONG width, unsigned char *text, NM_LONG *lens,
                      NM_LONG *starts, NM_BOOL *customs, NM_LONG *rows)
{
    NM_LONG row = 0;
    NM_LONG fit = 0;
    NM_LONG pos = 0;
    NM_LONG len = 0;
    NM_BOOL custom = NM_FALSE;
    if (!rows)
        return 1;
    if (!text)
        return 1;
    len = strlen((char *)text);
    pos = 0;
    while (pos < len) {
        NM_TypeSet(dc, width, text + pos, len - pos, 0, &fit, &custom);
        lens[row] = fit;
        starts[row] = pos;
        customs[row + 1] = custom;
        pos += fit;
        row++;
    }
    *rows = row;
    return 0;
}
