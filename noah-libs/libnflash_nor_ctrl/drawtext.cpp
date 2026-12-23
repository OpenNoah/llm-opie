/*
 * drawtext.cpp: text shown with effects.
 *
 * In the text a byte 06 or 08 is followed by a letter of the vendor's own characters, and
 * 07 begins and ends a run of phonetic symbols.
 */
#include <ctype.h>
#include <string.h>
#include "norctrl.h"

/* result of TX_TypeSet: the row is full, the text goes on */
#define NOR_ROW_FULL 49

#define NOR_TEXT_DELAY 100      /* ms between two steps */

#define NOR_ALIGN(dx, right) \
    switch (align) { \
    case 1: \
        dx = (right - x - used + 1) >> 1; \
        break; \
    case 2: \
        dx = right - x - used; \
        break; \
    default: \
        dx = 0; \
        break; \
    }

#define NOR_AREA_SIZE \
    w = env->draw.rc.right - env->draw.rc.left + 1; \
    h = env->draw.rc.bottom - env->draw.rc.top + 1; \
    halfW = (w + 1) >> 1; \
    halfH = (h + 1) >> 1; \
    b = NM_MIN(env->draw.rc.bottom, NM_SCREEN_H); \
    r = NM_MIN(env->draw.rc.right, NM_SCREEN_W); \
    l = env->draw.rc.left; \
    t = env->draw.rc.top; \
    turns = halfW < halfH ? (halfW + 1) / 2 : (halfH + 1) / 2;

#define NOR_SHOW(left_, top_, right_, bottom_) \
    rc.left = left_; \
    rc.top = top_; \
    rc.right = right_; \
    rc.bottom = bottom_; \
    NM_CopyRect(&env->draw.rc, &rc); \
    RealizePaint(env);

static NM_LONG typeSetFixed(QPainter *dc, NM_LONG width, const unsigned char *text, NM_LONG len, NM_LONG *fit,
                         unsigned char *symbols);

#define NOR_ADD_WIDTH(w) \
    widths[(*count)++] = w;

#define NOR_HALF_WIDTH(dc) (dc->font().pointSize() / 2)

NM_LONG TX_TypeSet(QPainter *dc, NM_LONG width, unsigned char *text, NM_LONG len, NM_LONG *fit,
                   NM_LONG *used, NM_LONG *count, NM_LONG *widths, unsigned char *symbols)
{
    unsigned char result = 0;
    NM_LONG i = 0, sum = 0;
    unsigned char *p = 0;
    unsigned char status = 0;
    NM_LONG end = 0;

    if (!text)
        return NOR_FAIL;
    if (!fit)
        return NOR_FAIL;
    if (!used)
        return NOR_FAIL;
    *fit = 0;
    while (i < len && !end) {
        p = text + i;
        if (*p == 7 || *symbols == 7) {
            NM_LONG w = 0;
            NOR_ADD_WIDTH(0)
            while (1) {
                p = &text[i + 1];
                if (*p == 7) {
                    i++;
                    NOR_ADD_WIDTH(0)
                    i++;
                    break;
                }
                if (*symbols == 1) {
                    *symbols = 0;
                    break;
                }
                if (i > len) {
                    end = 1;
                    break;
                }
                w = NM_GetCustomCharWidth(1);
                if (sum + w > width) {
                    if (!i) {
                        i++;
                        sum += w;
                        NOR_ADD_WIDTH(w)
                        end = 1;
                        break;
                    }
                    result = NOR_ROW_FULL;
                    end = 1;
                    break;
                }
                i++;
                sum += w;
                NOR_ADD_WIDTH(w)
            }
            if (end)
                break;
        } else if (*p == 6 || *p == 8) {
            NM_LONG w = NM_GetCustomCharWidth(*p - 6);
            if (sum + w > width) {
                if (!i) {
                    i += 2;
                    sum += w;
                    NOR_ADD_WIDTH(0)
                    NOR_ADD_WIDTH(w)
                    end = 1;
                    break;
                }
                end = 1;
                break;
            }
            i += 2;
            sum += w;
            NOR_ADD_WIDTH(0)
            NOR_ADD_WIDTH(w)
        } else if (isalpha(*p)) {
            NM_LONG n = 0, wordW = 0, before = *count, w = 0;
            char one[2] = { 0 };

            one[1] = 0;
            while (i + n < len && isalpha(p[n])) {
                one[0] = p[n];
                NM_GetTextWidth(dc, (unsigned char *)one, 1, &w, 0);
                NOR_ADD_WIDTH(w)
                n++;
                if (n >= 256)
                    break;
            }
            status = NM_GetTextWidth(dc, p, n, &wordW, 0);
            if (status) {
                *count = before;
                return status;
            }
            if (sum + wordW > width) {
                if (!i) {
                    NM_LONG k = 0, cw = 0;
                    for (k = 0; k < n; k++) {
                        status = NM_GetTextWidth(dc, p + k, 1, &cw, 0);
                        if (status) {
                            *count = before;
                            return status;
                        }
                        if (sum + cw <= width) {
                            i++;
                            sum += cw;
                        } else {
                            *count = before;
                            end = 1;
                            break;
                        }
                    }
                    *count = before;
                    continue;
                }
                result = NOR_ROW_FULL;
                *count = before;
                end = 1;
                break;
            }
            i += n;
            sum += wordW;
        } else if (*p == '\r') {
            if (p[1] == '\n') {
                i += 2;
                end = 1;
                break;
            }
            i++;
            end = 1;
            break;
        } else if (*p == '\n') {
            i++;
            end = 1;
            break;
        } else {
            int unit = 0;
            NM_LONG w = 0;
            if (*p == '\t') {
                unsigned char space = ' ';
                NM_LONG cw = 0;
                status = NM_GetTextWidth(dc, &space, 1, &cw, 0);
                if (status)
                    return status;
                unit = 1;
                w = cw * 4;
            } else {
                NM_LONG left = 0;
                left = len - i;
                status = NM_GetTextFirstUnitLen(p, left, &unit);
                if (status) {
                    if (status == 6) {
                        i++;
                        continue;
                    }
                    return status;
                }
                if (left < unit)
                    return 7;
                status = NM_GetTextWidth(dc, p, unit, &w, 0);
                if (status)
                    return status;
            }
            if (sum + w > width) {
                if (!i) {
                    i += unit;
                    sum += w;
                    end = 1;
                    break;
                }
                result = NOR_ROW_FULL;
                end = 1;
                break;
            }
            i += unit;
            sum += w;
            NOR_ADD_WIDTH(w)
        }
    }
    *fit = i;
    *used = sum;
    return result;
}

/* The text appears from left to right and from right to left at once. */
NOR_TEXT(DRAW_TEXT_Area1)
{
    NM_RECT rc;
    NM_LONG from = 0, to = 0;
    NM_DWORD step = 6;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    MyDrawText(x, y, &right, &bottom, text, align);
    NM_CopyRect(&rc, &env->draw.rc);
    from = rc.left;
    to = rc.right;
    while (1) {
        if (now - last > NOR_TEXT_DELAY) {
            from += step;
            to -= step << 1;
            if (to < 0)
                to = 0;
            NM_COMPOSE(env)
            NM_CopyRect(&env->draw.rc, &rc);
            env->draw.rc.right = from;
            NM_PAINT(env)
            NM_COMPOSE(env)
            NM_CopyRect(&env->draw.rc, &rc);
            env->draw.rc.left = to;
            NM_PAINT(env)
            if (to <= 0)
                break;
            last = now;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    return NOR_SUCCESS;
}

/* The same from above and below. */
NOR_TEXT(DRAW_TEXT_Area2)
{
    NM_RECT rc;
    NM_LONG from = 0, to = 0;
    NM_DWORD step = 6;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    MyDrawText(x, y, &right, &bottom, text, align);
    NM_CopyRect(&rc, &env->draw.rc);
    from = rc.top;
    to = rc.bottom;
    while (1) {
        if (now - last > NOR_TEXT_DELAY) {
            from += step;
            to -= step << 1;
            if (to < 0)
                to = 0;
            NM_COMPOSE(env)
            NM_CopyRect(&env->draw.rc, &rc);
            env->draw.rc.bottom = from;
            NM_PAINT(env)
            NM_COMPOSE(env)
            NM_CopyRect(&env->draw.rc, &rc);
            env->draw.rc.top = to;
            NM_PAINT(env)
            if (to <= 0)
                break;
            last = now;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    return NOR_SUCCESS;
}

/* From the edge to the middle. */
NOR_TEXT(DRAW_TEXT_Area3)
{
    short turns = 0, r = 0, b = 0, l = 0, t = 0, w = 0, h = 0, halfW = 0, halfH = 0, i = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    NM_RECT rc;

    MyDrawText(x, y, &right, &bottom, text, align);
    NOR_AREA_SIZE
    i = 0;
    while (i < turns) {
        if (now - last > NOR_TEXT_DELAY) {
            NOR_SHOW(l, t + (i << 1), r, t + ((i + 1) << 1))
            NOR_SHOW(r - ((i + 1) << 1), t, r - (i << 1), b)
            NOR_SHOW(l, b - ((i + 1) << 1), r, b - (i << 1))
            NOR_SHOW(l + (i << 1), t, l + ((i + 1) << 1), b)
            i++;
            last = now;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    return NOR_SUCCESS;
}

/* From the middle to the edge. */
NOR_TEXT(DRAW_TEXT_Area4)
{
    short turns = 0, r = 0, b = 0, l = 0, t = 0, w = 0, h = 0, halfW = 0, halfH = 0, i = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    NM_RECT rc;

    MyDrawText(x, y, &right, &bottom, text, align);
    NOR_AREA_SIZE
    i = turns;
    while (i) {
        if (now - last > NOR_TEXT_DELAY) {
            NOR_SHOW(l + ((i - 1) << 1), t + ((i - 1) << 1), r - ((i - 1) << 1), b - ((i - 1) << 1))
            i--;
            last = now;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    return NOR_SUCCESS;
}

void MyDrawText(unsigned short x, unsigned short y, unsigned short *right, unsigned short *bottom,
                unsigned char *text, unsigned char align)
{
    unsigned char status = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    unsigned char rowH = NM_GetFontHeight(env->memDC);
    unsigned char symbols = 0;
    NM_LONG edge = 0;
    short dx = 0;
    unsigned short row = 0;
    NM_DWORD fit = 0;
    unsigned short done = 0;
    NM_DWORD len = strlen((char *)text);
    unsigned short curY = y;
    NM_LONG used = 0, count = 0;
    NM_LONG *widths = (NM_LONG *)NM_Malloc(1024);
    NM_LONG widest = 0;

    if (!widths)
        return;
    for (row = 0; done < len; row++) {
        count = 0;
        status = typeSetFixed(env->memDC, *right - x, text + done, len - done, (NM_LONG *)&fit, &symbols);
        status = TX_TypeSet(env->memDC, NM_SCREEN_W, text + done, fit, (NM_LONG *)&fit, &used, &count, widths, &symbols);
        if (used > widest)
            widest = used;
        NOR_ALIGN(dx, *right)
        NM_RowTextOut(env->memDC, dx + x, curY, text + done, fit, (NM_BOOL)symbols);
        done += fit;
        edge = dx + x;
        if (env->draw.rc.left > edge)
            env->draw.rc.left = edge;
        edge += used;
        if (env->draw.rc.right < edge)
            env->draw.rc.right = edge;
        edge = curY + rowH;
        if (env->draw.rc.bottom < edge)
            env->draw.rc.bottom = edge;
        curY += rowH;
        if (curY >= *bottom)
            break;
    }
    *bottom = curY;
    *right = widest + x;
    NM_Free(widths);
}

/* character by character; 2: with a caret */
NM_LONG DRAW_TEXT_GROUP1(unsigned short x, unsigned short y, unsigned short right, unsigned short bottom,
                         unsigned char *text, unsigned char align, unsigned char mode)
{
    unsigned char status = 0, symbols = 0;
    unsigned short row = 0;
    NM_DWORD fit = 0;
    unsigned short done = 0;
    NM_DWORD len = strlen((char *)text);
    unsigned short curY = y;
    short dx = 0;
    NM_LONG i = 0;
    NM_DWORD last = 0, reserved = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    unsigned short rowH = NM_GetFontHeight(env->memDC);
    NM_LONG bkMode = NM_GetBkMode(env->memDC);
    NM_RECT rc;
    NM_LONG used = 0, count = 0;
    NM_LONG *widths = (NM_LONG *)NM_Malloc(1024);

    if (!widths)
        return NOR_NO_MEMORY;
    if (mode == 2) {
        NM_CreateCaret(NM_GetWindow(), 0, 1, rowH);
        NM_ShowCaret(NM_GetWindow());
    }
    for (row = 0; done < len; row++) {
        count = 0;
        status = TX_TypeSet(env->memDC, right - x, text + done, len - done, (NM_LONG *)&fit, &used, &count, widths, &symbols);
        NOR_ALIGN(dx, right)
        if (status == NOR_ROW_FULL && bkMode == 1)
            NM_FillBox(env->memDC, dx + x, curY, used, rowH);
        NM_RowTextOut(env->memDC, x + dx, curY, text + done, fit, (NM_BOOL)symbols);
        done += fit;
        rc.left = x + dx;
        rc.top = curY;
        rc.bottom = rc.top + rowH;
        i = 0;
        while (i < count) {
            if (now - last > NOR_TEXT_DELAY) {
                if (i)
                    rc.left += widths[i - 1];
                rc.right = rc.left + widths[i];
                env->draw.rc = rc;
                RealizePaint(env);
                if (mode == 2)
                    NM_SetCaretPos(NM_GetWindow(), rc.left, rc.top);
                last = now;
                i++;
            }
            NM_NeplayerProcess();
            NM_CTRL_PROCESS(env, break)
            now = NM_time(0);
        }
        curY += rowH;
        if (curY > bottom)
            break;
    }
    if (mode == 2) {
        NM_HideCaret(NM_GetWindow());
        NM_DestroyCaret(NM_GetWindow());
    }
    NM_Free(widths);
    return NOR_SUCCESS;
}

/* row by row */
NOR_TEXT(DRAW_TEXT_Line1)
{
    unsigned char status = 0, symbols = 0;
    unsigned short row = 0;
    NM_LONG fit = 0;
    unsigned short done = 0;
    NM_DWORD len = strlen((char *)text);
    unsigned short curY = y;
    short dx = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    unsigned short rowH = NM_GetFontHeight(env->memDC);
    NM_LONG bkMode = NM_GetBkMode(env->memDC);
    NM_LONG used = 0, count = 0;
    NM_LONG *widths = (NM_LONG *)NM_Malloc(1024);

    if (!widths)
        return NOR_NO_MEMORY;
    row = 0;
    while (done < len) {
        if (now - last > NOR_TEXT_DELAY) {
            count = 0;
            status = TX_TypeSet(env->memDC, right - x, text + done, len - done, &fit, &used, &count, widths,
                                &symbols);
            NOR_ALIGN(dx, right)
            if (status == NOR_ROW_FULL && bkMode == 1)
                NM_FillBox(env->memDC, dx + x + used, curY, right - x - used, rowH);
            NM_RowTextOut(env->memDC, x + dx, curY, text + done, fit, (NM_BOOL)symbols);
            done += fit;
            env->draw.rc.right = env->draw.rc.left + used;
            env->draw.rc.bottom = curY + rowH;
            RealizePaint(env);
            last = now;
            row++;
            curY += rowH;
            if (curY > bottom)
                break;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    NM_Free(widths);
    return NOR_SUCCESS;
}

/* Each row from both ends to the middle: 4 sideways, 5 from above and below */
NM_LONG DRAW_TEXT_GROUP2(unsigned short x, unsigned short y, unsigned short right, unsigned short bottom,
                         unsigned char *text, unsigned char align, unsigned char mode)
{
    unsigned char status = 0, symbols = 0;
    unsigned short row = 0;
    NM_LONG fit = 0;
    unsigned short done = 0;
    NM_DWORD len = strlen((char *)text);
    unsigned short curY = y;
    short dx = 0;
    NM_LONG i = 0, k = 0;
    NM_DWORD step = 3;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    unsigned short rowH = NM_GetFontHeight(env->memDC);
    NM_LONG bkMode = NM_GetBkMode(env->memDC);
    NM_RECT rc;                 /* right and bottom: the size of what is still to be shown */
    NM_LONG used = 0, count = 0;
    NM_LONG *widths = (NM_LONG *)NM_Malloc(1024);

    if (!widths)
        return NOR_NO_MEMORY;
    for (row = 0; done < len; row++) {
        count = 0;
        status = TX_TypeSet(env->memDC, right - x, text + done, len - done, &fit, &used, &count, widths, &symbols);
        NOR_ALIGN(dx, right)
        rc.left = x + dx;
        rc.top = curY;
        rc.right = used;
        rc.bottom = rowH;
        if (status == NOR_ROW_FULL && bkMode == 1)
            NM_FillBox(env->memDC, dx + x + used, curY, right - x - used, rowH);
        NM_RowTextOut(env->memDC, x + dx, curY, text + done, fit, (NM_BOOL)symbols);
        done += fit;
        if (mode == 4) {
            k = 0;
            i = 0;
            while (i < count) {
                if (now - last > NOR_TEXT_DELAY) {
                    rc.left += widths[i];
                    k = count - i - 1;
                    if (i > k)
                        break;
                    rc.right -= widths[i] + widths[k];
                    if (rc.right < 0)
                        rc.right = 0;
                    NM_COMPOSE(env)
                    NM_SetRect(&env->draw.rc, x + dx, rc.top, rc.left, rc.top + rc.bottom);
                    NM_PAINT(env)
                    NM_COMPOSE(env)
                    NM_SetRect(&env->draw.rc, x + dx + rc.right, rc.top, x + dx + used, rc.top + rc.bottom);
                    NM_PAINT(env)
                    last = now;
                    i++;
                }
                NM_NeplayerProcess();
                NM_CTRL_PROCESS(env, break)
                now = NM_time(0);
            }
        } else {
            while (1) {
                if (now - last > NOR_TEXT_DELAY) {
                    rc.top += step;
                    rc.bottom -= step << 1;
                    if (rc.bottom < 0)
                        rc.bottom = 0;
                    NM_COMPOSE(env)
                    NM_SetRect(&env->draw.rc, x + dx, curY, x + dx + rc.right, rc.top);
                    NM_PAINT(env)
                    NM_COMPOSE(env)
                    NM_SetRect(&env->draw.rc, x + dx, curY + rc.bottom, x + dx + rc.right, curY + rowH);
                    NM_PAINT(env)
                    if (rc.bottom <= 0)
                        break;
                    last = now;
                }
                NM_NeplayerProcess();
                NM_CTRL_PROCESS(env, break)
                now = NM_time(0);
            }
        }
        curY += rowH;
        if (curY > bottom)
            break;
    }
    NM_Free(widths);
    return NOR_SUCCESS;
}

/* The same with the widths of a font whose characters are all alike. */
static NM_LONG typeSetFixed(QPainter *dc, NM_LONG width, const unsigned char *text, NM_LONG len, NM_LONG *fit,
                         unsigned char *symbols)
{
    unsigned char result = 0;
    NM_LONG i = 0, sum = 0;
    const unsigned char *p = 0;
    unsigned char status = 0;
    NM_LONG end = 0;

    if (!text)
        return NOR_FAIL;
    if (!fit)
        return NOR_FAIL;
    *fit = 0;
    while (i < len && !end) {
        p = text + i;
        if (*p == 7 || *symbols == 7) {
            NM_LONG w = 0;
            while (1) {
                p = &text[i + 1];
                if (*p == 7) {
                    i++;
                    i++;
                    break;
                }
                if (*symbols == 1) {
                    *symbols = 0;
                    break;
                }
                if (i > len) {
                    end = 1;
                    break;
                }
                w = NM_GetCustomCharWidth(1);
                if (sum + w > width) {
                    if (!i) {
                        i++;
                        sum += w;
                    } else {
                        result = NOR_ROW_FULL;
                    }
                    end = 1;
                    break;
                }
                i++;
                sum += w;
            }
            if (end)
                break;
        } else if (*p == 6 || *p == 8) {
            NM_LONG w = NM_GetCustomCharWidth(*p - 6);
            if (sum + w > width) {
                if (!i) {
                    i += 2;
                    sum += w;
                }
                end = 1;
                break;
            }
            i += 2;
            sum += w;
        } else if (isalpha(*p)) {
            NM_LONG n = 0, wordW = 0, w = 0;
            char one[2] = { 0 };

            one[1] = 0;
            wordW = 0;
            while (i + n < len && isalpha(p[n])) {
                one[0] = p[n];
                w = NOR_HALF_WIDTH(dc);
                n++;
                if (n >= 256)
                    break;
                wordW += w;
            }
            if (sum + wordW > width) {
                if (!i) {
                    NM_LONG k = 0, cw = 0;
                    for (k = 0; k < n; k++) {
                        cw = NOR_HALF_WIDTH(dc);
                        if (sum + cw <= width) {
                            i++;
                            sum += cw;
                        } else {
                            end = 1;
                            break;
                        }
                    }
                    continue;
                }
                result = NOR_ROW_FULL;
                end = 1;
                break;
            }
            i += n;
            sum += wordW;
        } else if (*p == '\r') {
            i++;
            if (p[1] == '\n')
                i++;
            end = 1;
            break;
        } else if (*p == '\n') {
            i++;
            end = 1;
            break;
        } else {
            int unit = 0;
            NM_LONG w = 0;
            if (*p == '\t') {
                NM_LONG half = 0;
                half = NOR_HALF_WIDTH(dc);
                unit = 1;
                w = half * 4;
            } else {
                NM_LONG left = 0;
                left = len - i;
                status = NM_GetTextFirstUnitLen(p, left, &unit);
                if (status) {
                    if (status == 6) {
                        i++;
                        continue;
                    }
                    return status;
                }
                if (left < unit)
                    return 7;
                w = unit == 1 ? NOR_HALF_WIDTH(dc) : dc->font().pointSize();
            }
            if (sum + w > width) {
                if (!i) {
                    i += unit;
                    sum += w;
                } else {
                    result = NOR_ROW_FULL;
                }
                end = 1;
                break;
            }
            i += unit;
            sum += w;
        }
    }
    *fit = i;
    return result;
}
