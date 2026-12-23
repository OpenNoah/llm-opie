/*
 * paint.cpp: pictures shown, and the screen cleared, with effects; what has been drawn
 * brought to the window.
 *
 * Each function here is one effect or a few alike. They all wait with NM_NeplayerProcess()
 * between two steps and end early if the user wants something else.
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "norctrl.h"

/* ---- pictures ---- */

/* What all the BIT_BLIT_ functions begin with: the part of the screen that nx by ny
 * pictures cover, and how many of them are on it. */
#define NOR_BLIT_VARS \
    unsigned short right = 0, bottom = 0, left = 0, top = 0, w = 0, h = 0, totalW = 0, totalH = 0, cols = 0, \
                   rows = 0;

#define NOR_BLIT_SIZE(lastX, lastY) \
    w = bitmap->width(); \
    h = bitmap->height(); \
    totalW = w * nx; \
    totalH = h * ny; \
    left = x; \
    top = y; \
    right = lastX; \
    bottom = lastY; \
    cols = (right - left + w) / w; \
    rows = (bottom - top + h) / h;

#define NOR_BLIT_START \
    NOR_BLIT_SIZE(NM_MIN(x + totalW, NM_SCREEN_W - 1), NM_MIN(y + totalH, NM_SCREEN_H - 1))

#define NOR_PUT(x, y) MyPaintFromMemDC(dc, bitmap, env, &env->memDC, x, y, 0, 0, 0, 0, 0, 0, 0, 0);

/* The next place of the spiral */
#define NOR_SPIRAL(place) \
    if (n >= total) \
        break; \
    order[n] = place; \
    n++;

/* Two sides of a rectangle, count pictures each, that begin at xa, ya and xb, yb and go on
 * with next. rc[n] gets the places of both. */
#define NOR_TWO_SIDES(n, count, xa, ya, xb, yb, next) \
    for (i = 0; i < count; i++) { \
        NOR_PUT(xa, ya) \
        rc[n + 2] = env->draw.rc.right; \
        rc[n + 3] = env->draw.rc.bottom; \
        NOR_PUT(xb, yb) \
        rc[n + 6] = env->draw.rc.right; \
        rc[n + 7] = env->draw.rc.bottom; \
        next; \
    }

/* ---- clearing ---- */

#define NOR_CLEAR_EDGES \
    b = NM_MIN(bottom, NM_SCREEN_H - 1); \
    r = NM_MIN(right, NM_SCREEN_W - 1); \
    l = left; \
    t = top;

#define NOR_FILL(rc) \
    NM_FillBox(env->paintDC, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top); \
    NM_BitBlt(env->paintDC, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, env->dc, rc.left, rc.top, 0);

NM_LONG DecodeDIB(NM_DWORD id, QPainter **dc, QPixmap *bitmap)
{
    NM_LONG status = 0;
    char ext[4] = { 0 };
    FILE *fp = 0;
    NM_DWORD offset = 0;
    NM_DWORD len = 0;
    char *data = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    status = NM_GetResourcePtr(NM_RES_IMAGE, id, &fp, (NM_LONG *)&offset, &len);
    if (status || !len)
        return NOR_BAD_DATA;
    data = (char *)NM_Malloc(len);
    if (!data)
        return NOR_NO_MEMORY;
    memset(ext, 0, sizeof(ext));
    NM_FileSeek(fp, offset, SEEK_SET);
    if (NM_FileRead(data, 1, len, fp) < len || !NM_GetBitmapExt(data[0], ext)) {
        NM_SAFE_FREE(data);
        return NOR_BAD_DATA;
    }
    status = NM_LoadBitmapFromMem(env->dc, bitmap, data + 6, len - 6, ext);
    if (status == 0) {
        *dc = NM_CreateMemDCFromBitmap(env->dc, bitmap);
        if (!*dc) {
            NM_SAFE_FREE(data);
            NM_UnloadBitmap(bitmap);
            status = NOR_BAD_DATA;
        } else {
            status = NOR_SUCCESS;
        }
    } else {
        status = NOR_BAD_DATA;
    }
    NM_SAFE_FREE(data);
    return status;
}

void MyPaintFromMemDC(QPainter **dc, QPixmap *bitmap, NorCtrlData_info_Tag *env, QPainter **to, NM_DWORD x,
                      NM_DWORD y, NM_DWORD w, NM_DWORD h, NM_DWORD sx, NM_DWORD sy, NM_DWORD sw, NM_DWORD sh,
                      NM_DWORD alpha, NM_DWORD colorKey)
{
    if (!sw)
        sw = bitmap->width() - sx;
    if (!sh)
        sh = bitmap->height() - sy;
    if (!w)
        w = sw;
    if (!h)
        h = sh;
    if (!to) {
        NM_SetRect(&env->bg.rc, x, y, x + w, y + h);
        *env->bgImage = *bitmap;
        return;
    }
    if (env->memDC == *to) {
        NM_SetRect(&env->draw.rc, x, y, x + w, y + h);
        env->alpha = alpha;
        env->colorKey = colorKey;
        NM_StretchBlt(*dc, sx, sy, sw, sh, *to, x, y, w, h, 0);
        return;
    }
    NM_SetRect(&env->paint, x, y, x + w, y + h);
    NM_StretchBlt(*dc, sx, sy, sw, sh, *to, x, y, w, h, 0);
}

NM_LONG BIT_BLIT_ALL(QPainter **dc, QPixmap *bitmap, unsigned short x, unsigned short y, unsigned short nx,
                     unsigned short ny, unsigned short delay)
{
    NOR_BLIT_VARS
    unsigned short i = 0, j = 0, curX = 0, curY = 0;
    NM_DWORD last = 0, now = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_SIZE(x + totalW <= NM_SCREEN_W ? x + totalW - 1 : NM_SCREEN_W,
                  y + totalH <= NM_SCREEN_H ? y + totalH - 1 : NM_SCREEN_H)
    curX = left;
    curY = top;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            NOR_PUT(curX, curY)
            curX += w;
        }
        curX = left;
        curY += h;
    }
    env->draw.rc.left = x;
    env->draw.rc.top = y;
    RealizePaint(env);
    last = 0;
    while (1) {
        now = NM_time(0);
        if (now - last > delay)
            break;
        last = now;                 /* vendor: so it waits only if the clock jumps */
    }
    return NOR_SUCCESS;
}

/* 1 row by row downwards, 2 upwards, 3 column by column to the right, 4 to the left */
NOR_BLIT(BIT_BLIT_GROUP1)
{
    NOR_BLIT_VARS
    unsigned short i = 0, j = 0, curX = 0, curY = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    NM_DWORD startX = 0, startY = 0;

    NOR_BLIT_START
    switch (mode) {
    case 1:
    case 3:
        curX = left;
        curY = top;
        break;
    case 2:
        curX = left;
        curY = (rows - 1) * h + top;
        break;
    case 4:
        curX = (cols - 1) * w + left;
        curY = top;
        break;
    }
    switch (mode) {
    case 1:
    case 2:
        i = 0;
        while (i < rows) {
            if (now - last > delay) {
                startX = curX;
                startY = curY;
                for (j = 0; j < cols; j++) {
                    NOR_PUT(curX, curY)
                    curX += w;
                }
                curX = left;
                if (mode == 1)
                    curY += h;
                else
                    curY -= h;
                last = now;
                i++;
            }
            NM_NeplayerProcess();
            env->draw.rc.left = startX;
            env->draw.rc.top = startY;
            RealizePaint(env);
            NM_CTRL_PROCESS(env, break)
            now = NM_time(0);
        }
        break;
    case 3:
    case 4:
        i = mode != 3 ? cols : 0;
        while (mode == 3 ? i < cols : i > 0) {
            if (now - last > delay) {
                startX = curX;
                startY = curY;
                for (j = 0; j < rows; j++) {
                    NOR_PUT(curX, curY)
                    curY += h;
                }
                curY = top;
                if (mode == 3) {
                    i++;
                    curX += w;
                } else {
                    i--;
                    curX -= w;
                }
                last = now;
            }
            NM_NeplayerProcess();
            env->draw.rc.left = startX;
            env->draw.rc.top = startY;
            RealizePaint(env);
            NM_CTRL_PROCESS(env, break)
            now = NM_time(0);
        }
        break;
    }
    return NOR_SUCCESS;
}

/* 5 columns from both sides to the middle, 8 from the middle */
NOR_BLIT(BIT_BLIT_GROUP2)
{
    NOR_BLIT_VARS
    unsigned short i = 0, j = 0, x1 = 0, x2 = 0, curY = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    NM_DWORD startX1 = 0, startX2 = 0, startY = 0;

    NOR_BLIT_START
    if (mode == 5) {
        x1 = left;
        x2 = (cols - 1) * w + left;
    } else {
        if (cols % 2) {
            x1 = (cols >> 1) * w + left;
            x2 = x1;
        } else {
            x1 = ((cols - 1) >> 1) * w + left;
            x2 = (cols >> 1) * w + left;
        }
    }
    curY = top;
    i = 0;
    while (i < (cols + 1) / 2) {
        if (now - last > delay) {
            startX1 = x1;
            startX2 = x2;
            startY = curY;
            for (j = 0; j < rows; j++) {
                NOR_PUT(x1, curY)
                NOR_PUT(x2, curY)
                curY += h;
            }
            if (mode == 5) {
                x1 += w;
                x2 -= w;
            } else {
                x1 -= w;
                x2 += w;
            }
            curY = top;
            last = now;
            i++;
        }
        NM_NeplayerProcess();
        env->draw.rc.left = startX1;
        env->draw.rc.top = startY;
        RealizePaint(env);
        env->draw.rc.left = startX2;
        RealizePaint(env);
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    return NOR_SUCCESS;
}

/* 6 rows from above and below to the middle, 7 from the middle */
NOR_BLIT(BIT_BLIT_GROUP3)
{
    NOR_BLIT_VARS
    unsigned short i = 0, j = 0, curX, y1, y2;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    NM_DWORD startX = 0, startY1 = 0, startY2 = 0;

    NOR_BLIT_START
    curX = left;
    if (mode == 6) {
        y1 = top;
        y2 = (rows - 1) * h + top;
    } else {
        if (rows % 2) {
            y1 = (rows >> 1) * h + top;
            y2 = y1;
        } else {
            y1 = ((rows - 1) >> 1) * h + top;
            y2 = (rows >> 1) * h + top;
        }
    }
    i = mode != 6 ? (rows + 1) / 2 : 0;
    while (mode == 6 ? i < (rows + 1) / 2 : i > 0) {
        if (now - last > delay) {
            startX = curX;
            startY1 = y1;
            startY2 = y2;
            for (j = 0; j < cols; j++) {
                NOR_PUT(curX, y1)
                NOR_PUT(curX, y2)
                curX += w;
            }
            curX = left;
            if (mode == 6) {
                y1 += h;
                y2 -= h;
                i++;
            } else {
                y1 -= h;
                y2 += h;
                i--;
            }
            last = now;
        }
        NM_NeplayerProcess();
        env->draw.rc.left = startX;
        env->draw.rc.top = startY1;
        RealizePaint(env);
        env->draw.rc.top = startY2;
        RealizePaint(env);
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    return NOR_SUCCESS;
}

/* one by one from the left top corner: 9 in columns, 10 in rows */
NOR_BLIT(BIT_BLIT_GROUP4)
{
    NOR_BLIT_VARS
    unsigned short i = 0, j = 0, curX = 0, curY = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_START
    curX = left;
    curY = top;
    for (i = 0; i < (mode == 9 ? cols : rows); i++) {
        j = 0;
        while (j < (mode == 9 ? rows : cols)) {
            if (now - last > delay) {
                NOR_PUT(curX, curY)
                if (mode == 9)
                    curY += h;
                else
                    curX += w;
                last = now;
                j++;
            }
            NM_NeplayerProcess();
            RealizePaint(env);
            NM_CTRL_PROCESS(env, break)
            now = NM_time(0);
        }
        if (mode == 9) {
            curX += w;
            curY = top;
        } else {
            curX = left;
            curY += h;
        }
    }
    return NOR_SUCCESS;
}

/* one by one, each row the other way: 11 from the left top corner, 14 from the right bottom one */
NOR_BLIT(BIT_BLIT_GROUP5)
{
    NOR_BLIT_VARS
    unsigned short i = 0, j = 0, curX = 0, curY = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_START
    if (mode == 11)
        curY = top;
    else
        curY = (rows - 1) * h + top;
    for (i = 0; i < rows; i++) {
        if (i % 2) {
            if (mode == 11)
                curX = (cols - 1) * w + left;
            else
                curX = left;
        } else {
            if (mode == 11)
                curX = left;
            else
                curX = (cols - 1) * w + left;
        }
        j = 0;
        while (j < cols) {
            if (now - last > delay) {
                NOR_PUT(curX, curY)
                if (i % 2) {
                    if (mode == 11)
                        curX -= w;
                    else
                        curX += w;
                } else {
                    if (mode == 11)
                        curX += w;
                    else
                        curX -= w;
                }
                last = now;
                j++;
            }
            NM_NeplayerProcess();
            RealizePaint(env);
            NM_CTRL_PROCESS(env, break)
            now = NM_time(0);
        }
        if (mode == 11)
            curY += h;
        else
            curY -= h;
    }
    return NOR_SUCCESS;
}

/* one by one from the right bottom corner: 12 in columns, 13 in rows */
NOR_BLIT(BIT_BLIT_GROUP6)
{
    NOR_BLIT_VARS
    unsigned short i = 0, j = 0, curX = 0, curY = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_START
    if (mode == 12)
        curX = (cols - 1) * w + left;
    else
        curY = (rows - 1) * h + top;
    for (i = mode == 12 ? cols : rows; i > 0; i--) {
        if (mode == 12)
            curY = (rows - 1) * h + top;
        else
            curX = (cols - 1) * w + left;
        j = 0;
        while (j < (mode == 12 ? rows : cols)) {
            if (now - last > delay) {
                NOR_PUT(curX, curY)
                if (mode == 12)
                    curY -= h;
                else
                    curX -= w;
                last = now;
                j++;
            }
            NM_NeplayerProcess();
            RealizePaint(env);
            NM_CTRL_PROCESS(env, break)
            now = NM_time(0);
        }
        if (mode == 12)
            curX -= w;
        else
            curY -= h;
    }
    return NOR_SUCCESS;
}

/* one by one in a spiral to the middle: 15 from the left top corner clockwise, 16
 * the other way, 17 from the right bottom corner clockwise, 18 the other way.
 * vendor: the places are bytes, more than 256 pictures don't work */
NOR_BLIT(BIT_BLIT_GROUP7)
{
    NOR_BLIT_VARS
    unsigned short j = 0, i = 0, n = 0, curX = 0, curY = 0, total = 0, turns = 0;
    unsigned char *order = 0;
    NM_DWORD last = 0, now = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_START
    total = cols * rows;
    turns = cols < rows ? (cols + 1) >> 1 : (rows + 1) >> 1;
    order = (unsigned char *)NM_Malloc(total + 10);
    if (!order)
        return NOR_NO_MEMORY;
    for (i = 0, n = 0; i < turns; i++) {
        switch (mode) {
        case 15:
            for (j = i; j < cols - i; j++) {
                NOR_SPIRAL(i * cols + j)
            }
            for (j = i + 1; j < rows - i; j++) {
                NOR_SPIRAL((j + 1) * cols - i - 1)
            }
            for (j = cols - i - 1; j != i; j--) {
                NOR_SPIRAL((rows - i - 1) * cols + j - 1)
            }
            for (j = rows - i - 1; j != i + 1; j--) {
                NOR_SPIRAL((j - 1) * cols + i)
            }
            break;
        case 16:
            for (j = i; j < rows - i; j++) {
                NOR_SPIRAL(j * cols + i)
            }
            for (j = i + 1; j < cols - i; j++) {
                NOR_SPIRAL((rows - i - 1) * cols + j)
            }
            for (j = rows - i - 1; j != i; j--) {
                NOR_SPIRAL(j * cols - i - 1)
            }
            for (j = cols - i - 1; j != i + 1; j--) {
                NOR_SPIRAL(i * cols + j - 1)
            }
            break;
        case 17:
            for (j = cols - i; j != i; j--) {
                NOR_SPIRAL((rows - i - 1) * cols + j - 1)
            }
            for (j = rows - i - 1; j != i; j--) {
                NOR_SPIRAL((j - 1) * cols + i)
            }
            for (j = i + 1; j < cols - i; j++) {
                NOR_SPIRAL(i * cols + j)
            }
            for (j = i + 1; j < rows - i - 1; j++) {
                NOR_SPIRAL((j + 1) * cols - i - 1)
            }
            break;
        case 18:
            for (j = rows - i; j != i; j--) {
                NOR_SPIRAL(j * cols - i - 1)
            }
            for (j = cols - i - 1; j != i; j--) {
                NOR_SPIRAL(i * cols + j - 1)
            }
            for (j = i + 1; j < rows - i; j++) {
                NOR_SPIRAL(j * cols + i)
            }
            for (j = i + 1; j < cols - i - 1; j++) {
                NOR_SPIRAL((rows - i - 1) * cols + j)
            }
            break;
        }
    }
    last = 0;
    now = NM_time(0);
    j = 0;
    while (j < total) {
        if (now - last > delay) {
            i = order[j] % cols;
            n = order[j] / cols;
            curX = i * w + left;
            curY = n * h + top;
            NOR_PUT(curX, curY)
            last = now;
            j++;
        }
        NM_NeplayerProcess();
        RealizePaint(env);
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    NM_Free(order);
    return NOR_SUCCESS;
}

/* one by one at random */
NM_LONG BIT_BLIT_BRANDOM(QPainter **dc, QPixmap *bitmap, unsigned short x, unsigned short y,
                         unsigned short nx, unsigned short ny, unsigned short delay)
{
    NOR_BLIT_VARS
    unsigned short i = 0, col = 0, row = 0, curX = 0, curY = 0, total = 0, n = 0;
    unsigned short *order = 0, *used = 0;
    NM_DWORD last = 0, now = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_START
    total = cols * rows;
    order = (unsigned short *)NM_Malloc(total * 2 * sizeof(unsigned short) + 20);
    if (!order)
        return NOR_NO_MEMORY;
    used = order + total + 5;
    for (i = 0; i < total; i++)
        used[i] = 0xffff;
    for (i = 0; i < total; i++) {
        do {
            n = (short)rand() & 0x1fff;
        } while (n >= total || n == used[n]);
        order[i] = n;
        used[n] = n;
    }
    last = 0;
    now = NM_time(0);
    i = 0;
    while (i < total) {
        if (now - last > delay) {
            col = order[i] % cols;
            row = order[i] / cols;
            curX = col * w + left;
            curY = row * h + top;
            NOR_PUT(curX, curY)
            last = now;
            i++;
        }
        NM_NeplayerProcess();
        RealizePaint(env);
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    NM_Free(order);
    return NOR_SUCCESS;
}

/* 20 a circle that becomes smaller, 21 larger. Not used, see BlitDIB() */
NOR_BLIT(BIT_BLIT_GROUP8)
{
    NOR_BLIT_VARS
    unsigned short radius, size, i = 0, j = 0, curX, curY, r, dist, midX, midY, total = 0, steps;
    unsigned char *done = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_SIZE(x + totalW <= NM_SCREEN_W ? x + totalW - 1 : NM_SCREEN_W,
                  y + totalH <= NM_SCREEN_H ? y + totalH - 1 : NM_SCREEN_H)
    total = cols * rows;
#define NOR_DISTANCE(dx, dy) (unsigned short)sqrt((dx) * (dx) + (dy) * (dy))
    radius = NOR_DISTANCE(right - left + 1, bottom - top + 1) >> 1;
    size = w < h ? w : h;
    steps = (radius + size - 1) / size;
    midX = (right + left + 1) >> 1;
    midY = (bottom + top + 1) >> 1;
    done = (unsigned char *)NM_Malloc(total + 10);
    if (!done)
        return NOR_NO_MEMORY;
    if (mode == 20)
        r = radius > size ? radius - size : 0;
    else
        r = size;
    for (i = 0; i < total; i++)
        done[i] = 0;
    i = 0;
    while (i < steps) {
        if (now - last > delay) {
            for (j = 0; j < total; j++) {
                if (!done[j]) {
                    curX = (j % cols) * w + left;
                    curY = (j / cols) * h + top;
                    if (curX <= midX && curY <= midY)
                        dist = NOR_DISTANCE(midX - curX + 1, midY - curY + 1);
                    else if (curX <= midX && curY > midY)
                        dist = NOR_DISTANCE(midX - curX + 1, curY - midY + 1);
                    else if (curX > midX && curY <= midY)
                        dist = NOR_DISTANCE(curX - midX + 1, midY - curY + 1);
                    else
                        dist = NOR_DISTANCE(curX - midX + 1, curY - midY + 1);
                    if (mode == 20 ? dist >= r : dist <= r) {
                        done[j] = 0xff;
                        NOR_PUT(curX, curY)
                    }
                }
            }
            if (mode == 20)
                r = r > size ? r - size : 0;
            else
                r += size;
            i++;
            last = now;
        }
        NM_NeplayerProcess();
        RealizePaint(env);
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    NM_Free(done);
    return NOR_SUCCESS;
}

/* rectangles from the edge to the middle */
NM_LONG BIT_BLIT_RECT_IN(QPainter **dc, QPixmap *bitmap, unsigned short x, unsigned short y,
                         unsigned short nx, unsigned short ny, unsigned short delay)
{
    NOR_BLIT_VARS
    unsigned short turn = 0, i = 0, r = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    unsigned short rc[16] = { 0 };
    unsigned short turns = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_START
    turns = cols < rows ? (cols + 1) / 2 : (rows + 1) / 2;
    turn = 0;
    while (turn < turns) {
        if (now - last > delay) {
            x1 = turn * w + left;
            x2 = (cols - turn - 1) * w + left;
            y1 = turn * h + top;
            y2 = (rows - turn - 1) * h + top;
            rc[0] = x1;
            rc[1] = y1;
            rc[4] = x1;
            rc[5] = y2;
            NOR_TWO_SIDES(0, cols - turn * 2, x1, y1, x1, y2, x1 += w)
            x1 = turn * w + left;
            rc[8] = x1;
            rc[9] = y1;
            rc[12] = x2;
            rc[13] = y1;
            NOR_TWO_SIDES(8, rows - turn * 2, x1, y1, x2, y1, y1 += h)
            last = now;
            turn++;
        }
        for (r = 0; r < 4; r++) {
            NM_SetRect(&env->draw.rc, rc[r * 4], rc[r * 4 + 1], rc[r * 4 + 2], rc[r * 4 + 3]);
            RealizePaint(env);
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    return NOR_SUCCESS;
}

/* rectangles from the middle to the edge */
NM_LONG BIT_BLIT_RECT_OUT(QPainter **dc, QPixmap *bitmap, unsigned short x, unsigned short y,
                          unsigned short nx, unsigned short ny, unsigned short delay)
{
    NOR_BLIT_VARS
    unsigned short turn = 0, i = 0, r = 0, n = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    unsigned short rc[24] = { 0 };
    NM_LONG on[3] = { 0 };
    unsigned short turns = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_START
    turns = cols > rows ? (cols + 1) / 2 : (rows + 1) / 2;
    turn = 0;
#define NOR_FIRST(v, count, size, from) \
    if (count % 2) \
        v = ((count >> 1) - turn) * size + from; \
    else \
        v = (((count - 1) >> 1) - turn) * size + from;
#define NOR_BEGIN(n, xa, ya, xb, yb) \
    rc[n] = xa; \
    rc[n + 1] = ya; \
    rc[n + 4] = xb; \
    rc[n + 5] = yb;
    while (turn < turns) {
        if (now - last > delay) {
            NOR_FIRST(x1, cols, w, left)
            NOR_FIRST(y1, rows, h, top)
            x2 = ((cols >> 1) + turn) * w + left;
            y2 = ((rows >> 1) + turn) * h + top;
            /* above and below */
            if (cols % 2 == 1 && (x1 <= x2 || y1 <= y2)) {
                NOR_BEGIN(0, x1, y1, x1, y2)
                on[0] = 1;
                NOR_TWO_SIDES(0, turn * 2 + 1, x1, y1, x1, y2, x1 += w)
            } else if (x1 < x2 || y1 < y2) {
                NOR_BEGIN(0, x1, y1, x1, y2)
                on[0] = 1;
                NOR_TWO_SIDES(0, turn * 2 + 2, x1, y1, x1, y2, x1 += w)
            }
            NOR_FIRST(x1, cols, w, left)
            /* left and right */
            if (rows % 2 == 1 && (x1 <= x2 || y1 <= y2)) {
                NOR_BEGIN(8, x1, y1, x2, y1)
                on[1] = 1;
                NOR_TWO_SIDES(8, turn * 2 + 1, x1, y1, x2, y1, y1 += h)
            } else if (x1 < x2 || y1 < y2) {
                NOR_BEGIN(8, x1, y1, x2, y1)
                on[1] = 1;
                NOR_TWO_SIDES(8, turn * 2 + 2, x1, y1, x2, y1, y1 += h)
            }
            NOR_FIRST(y1, rows, h, top)
            /* one direction has reached the edge */
            if (x1 > x2) {
                on[2] = 1;
                x1 = left;
                NOR_BEGIN(16, x1, y1, x1, y2)
                NOR_TWO_SIDES(16, cols, x1, y1, x1, y2, x1 += w)
            } else if (y1 > y2) {
                on[2] = 1;
                y1 = top;
                NOR_BEGIN(16, x1, y1, x2, y1)
                NOR_TWO_SIDES(16, rows, x1, y1, x2, y1, y1 += h)
            }
            last = now;
            turn++;
        }
        NM_NeplayerProcess();
        for (r = 0; r < 3; r++) {
            if (on[r]) {
                n = r * 2;
                NM_SetRect(&env->draw.rc, rc[n * 4], rc[n * 4 + 1], rc[n * 4 + 2], rc[n * 4 + 3]);
                RealizePaint(env);
                NM_SetRect(&env->draw.rc, rc[n * 4 + 4], rc[n * 4 + 5], rc[n * 4 + 6], rc[n * 4 + 7]);
                RealizePaint(env);
            }
            on[r] = 0;
        }
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    return NOR_SUCCESS;
}

/* A clock hand, two at a time: 24 outwards in, 25 from the middle */
NOR_BLIT(BIT_BLIT_GROUP9)
{
    NOR_BLIT_VARS
    unsigned short i = 0, j = 0;
    NM_LONG found = 0;
    unsigned short midCol1 = 0, midRow1 = 0, midCol2 = 0, midRow2 = 0, n = 0, end = 0, curX = 0, curY = 0, y1 = 0,
                   y2 = 0, x1 = 0, x2 = 0;
    unsigned short rc[8] = { 0 };
    unsigned short total = 0, halfCols = 0, halfRows = 0;
    unsigned char *done = 0;
    double slope = 0, d = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_START
    total = cols * rows;
    halfCols = (cols + 1) >> 1;
    halfRows = (rows + 1) >> 1;
    slope = ((double)bottom - (double)top + 1.0) / ((double)right - (double)left + 1.0);
    done = (unsigned char *)NM_Malloc(total + 10);
    if (!done)
        return NOR_NO_MEMORY;
    for (i = 0; i < total; i++)
        done[i] = 0;
    if (mode == 25) {
        if (cols % 2)
            midCol1 = cols >> 1;
        else
            midCol1 = (cols - 1) >> 1;
        if (rows % 2)
            midRow1 = rows >> 1;
        else
            midRow1 = (rows - 1) >> 1;
        midCol2 = cols >> 1;
        midRow2 = rows >> 1;
    }
/* Picture n if it touches the triangle: the place of the first one goes to rc[r]. */
#define NOR_WEDGE(n, r, size, op, a, b, from, to, pos, extent) \
    if (!done[n]) { \
        curX = (n % cols) * w + left; \
        curY = (n / cols) * h + top; \
        d = (double)(size) op slope; \
        a = to - (unsigned short)d + 1; \
        b = (unsigned short)d + from - 1; \
        if (pos + extent >= a && pos <= b) { \
            if (!found) { \
                found = 1; \
                rc[r] = curX; \
                rc[r + 1] = curY; \
            } \
            done[n] = 0xff; \
            NOR_PUT(curX, curY) \
        } \
    }
#define NOR_WEDGE_END(r) \
    rc[r + 2] = env->draw.rc.right; \
    rc[r + 3] = env->draw.rc.bottom;
#define NOR_WEDGES_SHOW \
    NM_NeplayerProcess(); \
    NM_SetRect(&env->draw.rc, rc[0], rc[1], rc[2], rc[3]); \
    RealizePaint(env); \
    NM_SetRect(&env->draw.rc, rc[4], rc[5], rc[6], rc[7]); \
    RealizePaint(env);
    i = 0;
    while (i < halfCols) {
        found = 0;
        if (now - last > delay) {
            for (j = 0; j < total; j += cols) {
                if (mode == 24)
                    n = j + i;
                else
                    n = j + midCol1 - i;
                NOR_WEDGE(n, 0, right - curX + 1, *, y1, y2, top, bottom, curY, h)
            }
            NOR_WEDGE_END(0)
            found = 0;
            for (j = 0; j < total; j += cols) {
                if (mode == 24)
                    n = j + cols - i - 1;
                else
                    n = j + midCol2 + i;
                NOR_WEDGE(n, 4, curX - left + 1, *, y1, y2, top, bottom, curY, h)
            }
            NOR_WEDGE_END(4)
            last = now;
            i++;
        }
        NOR_WEDGES_SHOW
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    i = 0;
    while (i < halfRows) {
        found = 0;
        if (now - last > delay) {
            if (mode == 24) {
                n = i * cols;
                end = (i + 1) * cols;
            } else {
                n = (midRow1 - i) * cols;
                end = (midRow1 - i + 1) * cols;
            }
            for (j = n; j < end; j++) {
                NOR_WEDGE(j, 0, bottom - curY + 1, /, x1, x2, left, right, curX, w)
            }
            NOR_WEDGE_END(0)
            if (mode == 24) {
                n = (rows - i - 1) * cols;
                end = (rows - i) * cols;
            } else {
                n = (midRow2 + i) * cols;
                end = (midRow2 + i + 1) * cols;
            }
            found = 0;
            for (j = n; j < end; j++) {
                NOR_WEDGE(j, 4, curY - top + 1, /, x1, x2, left, right, curX, w)
            }
            NOR_WEDGE_END(4)
            last = now;
            i++;
        }
        NOR_WEDGES_SHOW
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    NM_Free(done);
    return NOR_SUCCESS;
}

/* 26 four corners grow to the middle, 27 a cross grows from it */
NOR_BLIT(BIT_BLIT_GROUP10)
{
    NOR_BLIT_VARS
    unsigned short i = 0, j = 0;
    unsigned short rc[16] = { 0 };
    NM_LONG on[4] = { 0 };
    unsigned short curX = 0, curY = 0, y1 = 0, y2 = 0, x1 = 0, x2 = 0, total = 0, steps = 0, halfCols = 0,
                   halfRows = 0;
    unsigned char *done = 0;
    NM_DWORD last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    NOR_BLIT_START
    total = cols * rows;
    halfCols = (cols + 1) >> 1;
    halfRows = (rows + 1) >> 1;
    steps = halfCols > halfRows ? halfCols : halfRows;
    done = (unsigned char *)NM_Malloc(total + 10);
    if (!done)
        return NOR_NO_MEMORY;
    for (i = 0; i < total; i++)
        done[i] = 0;
#define NOR_CORNER(r) \
    on[r / 4] = 1; \
    rc[r] = rc[r] <= curX ? rc[r] : curX; \
    rc[r + 1] = rc[r + 1] <= curY ? rc[r + 1] : curY; \
    done[j] = 0xff; \
    NOR_PUT(curX, curY) \
    if (rc[r + 2] < env->draw.rc.right) \
        rc[r + 2] = env->draw.rc.right; \
    if (rc[r + 3] < env->draw.rc.bottom) \
        rc[r + 3] = env->draw.rc.bottom;
    i = 0;
    while (i < steps) {
        if (now - last > delay) {
            if (mode == 26) {
                x1 = i * w + left;
                x2 = (cols - i - 1) * w + left;
                y1 = i * h + top;
                y2 = (rows - i - 1) * h + top;
            } else {
                if (cols % 2)
                    x1 = ((cols >> 1) - i) * w + left;
                else
                    x1 = (((cols - 1) >> 1) - i) * w + left;
                x2 = ((cols >> 1) + i) * w + left;
                if (rows % 2)
                    y1 = ((rows >> 1) - i) * h + top;
                else
                    y1 = (((rows - 1) >> 1) - i) * h + top;
                y2 = ((rows >> 1) + i) * h + top;
            }
            for (j = 0; j < total; j++) {
                if (!done[j]) {
                    curX = (j % cols) * w + left;
                    curY = (j / cols) * h + top;
                    if (mode == 26) {
                        if (curX <= x1 && curY <= y1) {
                            NOR_CORNER(0)
                        } else if (curX + w >= x2 && curY + h >= y2) {
                            NOR_CORNER(4)
                        } else if (curX <= x1 && curY + h >= y2) {
                            NOR_CORNER(8)
                        } else if (curX + w >= x2 && curY <= y1) {
                            NOR_CORNER(12)
                        }
                    } else {
                        if ((curX >= x1 && curX <= x2) || (curY >= y1 && curY <= y2)) {
                            done[j] = 0xff;
                            NOR_PUT(curX, curY)
                        }
                    }
                }
            }
            last = now;
            i++;
        }
        NM_NeplayerProcess();
        if (mode == 26) {
            for (short r = 0; r < 4; r++) {
                if (on[r]) {
                    NM_SetRect(&env->draw.rc, rc[r * 4], rc[r * 4 + 1], rc[r * 4 + 2], rc[r * 4 + 3]);
                    RealizePaint(env);
                }
                rc[r * 4] = 1000;
                rc[r * 4 + 1] = 1000;
                rc[r * 4 + 2] = 0;
                rc[r * 4 + 3] = 0;
                on[r] = 0;
            }
        } else {
            NM_SetRect(&env->draw.rc, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
            RealizePaint(env);
        }
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    NM_Free(done);
    return NOR_SUCCESS;
}

void CLR_LCD_ALL(NM_DWORD left, NM_DWORD top, NM_DWORD right, NM_DWORD bottom, NM_DWORD, NM_DWORD, NM_DWORD color)
{
    NM_DWORD r = 0, b = 0, l = 0, t = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    NM_RECT rc;

    NOR_CLEAR_EDGES
    rc.left = l;
    rc.top = t;
    rc.right = r;
    rc.bottom = b;
    PrivateClearScr(env, rc.left, rc.top, rc.right, rc.bottom, color, env->clearColor);
}

/* vendor: color is not used, env->bkColor is */
void PrivateClearScr(NorCtrlData_info_Tag *env, NM_DWORD left, NM_DWORD top, NM_DWORD right, NM_DWORD bottom,
                     NM_DWORD, NM_DWORD)
{
    PrivateClearHDC(env, env->memDC, left, top, right, bottom, env->bkColor, env->bkColor);
    env->draw.on = 1;
    RealizePaint(env);
    env->draw.on = 0;
}

void RealizePaint(NorCtrlData_info_Tag *env)
{
    NM_COMPOSE(env)
    NM_PAINT(env)
}

void PrivateClearHDC(NorCtrlData_info_Tag *env, QPainter *dc, NM_DWORD left, NM_DWORD top, NM_DWORD right,
                     NM_DWORD bottom, NM_DWORD color, NM_DWORD oldColor)
{
    if (color != oldColor)
        NM_SetBrushColor(dc, color);
    NM_FillBox(dc, left, top, right - left, bottom - top);
    if (dc == env->memDC)
        NM_SetRect(&env->draw.rc, left, top, right, bottom);
    if (color != oldColor)
        NM_SetBrushColor(dc, oldColor);
}

/* rows: 1 from above, 2 from below */
NOR_CLEAR(CLR_LCD_GROUP1)
{
    NM_DWORD r = 0, b = 0, l = 0, t = 0, w = 0, h = 0, count = 0, i = 0, last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    NM_RECT rc;

    w = right - left + 1;
    h = bottom - top + 1;
    count = (h + step - 1) / step;
    NOR_CLEAR_EDGES
    memset(&rc, 0, sizeof(rc));
    rc.left = left;
    rc.right = r;
    i = 0;
    while (i < count) {
        if (now - last > delay) {
            if (mode == 1) {
                rc.top = i * step + t - 1;
                rc.bottom = NM_MIN(b, (i + 1) * step + t - 1);
            } else {
                if (b + 1 >= (i + 1) * step)
                    rc.top = NM_MAX(t, b - (i + 1) * step + 1);
                else
                    rc.top = t;
                rc.bottom = b - i * step + 1;
            }
            NOR_FILL(rc)
            last = now;
            i++;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, return)
        now = NM_time(0);
    }
}

/* columns: 3 from the left, 4 from the right */
NOR_CLEAR(CLR_LCD_GROUP2)
{
    NM_DWORD r = 0, b = 0, l = 0, t = 0, w = 0, h = 0, count = 0, i = 0, last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    NM_RECT rc;

    w = right - left + 1;
    h = bottom - top + 1;
    count = (w + step - 1) / step;
    NOR_CLEAR_EDGES
    rc.top = t;
    rc.bottom = b;
    i = 0;
    while (i < count) {
        if (now - last > delay) {
            if (mode == 3) {
                rc.left = i * step + l - 1;
                rc.right = NM_MIN(r, (i + 1) * step + l - 1);
            } else {
                if (r + 1 >= (i + 1) * step)
                    rc.left = NM_MAX(l, r - (i + 1) * step + 1);
                else
                    rc.left = l;
                rc.right = r - i * step + 1;
            }
            NOR_FILL(rc)
            last = now;
            i++;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, return)
        now = NM_time(0);
    }
}

/* rows: 5 from above and below to the middle, 7 from the middle */
NOR_CLEAR(CLR_LCD_GROUP3)
{
    NM_DWORD r = 0, b = 0, l = 0, t = 0, w = 0, h = 0, count = 0, i = 0, last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    NM_RECT rc;

    w = right - left + 1;
    h = bottom - top + 1;
    count = (h + step - 1) / step;
    NOR_CLEAR_EDGES
    i = mode != 5 ? (count + 1) / 2 : 0;
    while (mode == 5 ? i < (count + 1) / 2 : i > 0) {
        if (now - last > delay) {
            if (mode == 5) {
                rc.left = l;
                rc.top = i * step + t - 1;
                rc.right = r;
                rc.bottom = (i + 1) * step + t - 1;
                NOR_FILL(rc)
                rc.left = l;
                rc.top = b - (i + 1) * step;
                rc.right = r;
                rc.bottom = b - i * step + 1;
                NOR_FILL(rc)
                i++;
            } else {
                rc.left = l;
                rc.top = (i - 1) * step + t;
                rc.right = r;
                rc.bottom = b - (i - 1) * step;
                NOR_FILL(rc)
                i--;
            }
            last = now;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, return)
        now = NM_time(0);
    }
}

/* columns: 6 from both sides to the middle, 8 from the middle */
NOR_CLEAR(CLR_LCD_GROUP4)
{
    NM_DWORD r = 0, b = 0, l = 0, t = 0, w = 0, h = 0, count = 0, i = 0, last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    QRgb pixel = NM_RGB(env->memDC, color);
    NM_RECT rc;

    w = right - left + 1;
    h = bottom - top + 1;
    count = (w + step - 1) / step;
    NOR_CLEAR_EDGES
    i = mode != 6 ? (count + 1) / 2 : 0;
    while (mode == 6 ? i < (count + 1) / 2 : i > 0) {
        if (now - last > delay) {
            if (mode == 6) {
                rc.left = i * step + l - 1;
                rc.top = t;
                rc.right = (i + 1) * step + l;
                rc.bottom = b;
                NOR_FILL(rc)
                rc.left = r - (i + 1) * step;
                rc.top = t;
                rc.right = r - i * step + 1;
                rc.bottom = b;
                NOR_FILL(rc)
                i++;
            } else {
                rc.left = (i - 1) * step + l;
                rc.top = t;
                rc.right = r - (i - 1) * step;
                rc.bottom = b;
                NOR_FILL(rc)
                i--;
            }
            last = now;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, return)
        now = NM_time(0);
    }
}

/* rectangles: 9 from the edge to the middle, 10 from the middle */
NOR_CLEAR(CLR_LCD_GROUP5)
{
    NM_DWORD turns = 0, r = 0, b = 0, l = 0, t = 0, w = 0, h = 0, cols = 0, rows = 0, i = 0, last = 0,
             now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    NM_RECT rc;

    w = right - left + 1;
    h = bottom - top + 1;
    cols = (w + step - 1) / step;
    rows = (h + step - 1) / step;
    NOR_CLEAR_EDGES
    turns = cols < rows ? (cols + 1) / 2 : (rows + 1) / 2;
    i = mode != 9 ? turns : 0;
    while (mode == 9 ? i < turns : i > 0) {
        if (now - last > delay) {
            if (mode == 9) {
                rc.left = l;
                rc.top = i * step + t - 1;
                rc.right = r;
                rc.bottom = (i + 1) * step + t - 1;
                NOR_FILL(rc)
                rc.left = r - (i + 1) * step + 1;
                rc.top = t;
                rc.right = r - i * step + 1;
                rc.bottom = b;
                NOR_FILL(rc)
                rc.left = l;
                rc.top = b - (i + 1) * step;
                rc.right = r;
                rc.bottom = b - i * step;
                NOR_FILL(rc)
                rc.left = i * step + l;
                rc.top = t;
                rc.right = (i + 1) * step + l;
                rc.bottom = b;
                NOR_FILL(rc)
                i++;
            } else {
                rc.left = (i - 1) * step + l;
                rc.top = (i - 1) * step + t;
                rc.right = r - (i - 1) * step;
                rc.bottom = b - (i - 1) * step;
                NOR_FILL(rc)
                i--;
            }
            last = now;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, return)
        now = NM_time(0);
    }
}

/* strips one after the other at random: 11 rows, 12 columns */
NOR_CLEAR(CLR_LCD_GROUP6)
{
    NM_DWORD columns = mode != 11;
    NM_DWORD i = 0, n = 0, r = 0, b = 0, l = 0, t = 0, w = 0, h = 0;
    NM_DWORD count[2] = { 0 };
    NM_DWORD *order = 0, *used = 0;
    NM_DWORD k = 0, last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = NM_NOR_ENV();
    QRgb pixel = NM_RGB(env->memDC, color);
    NM_RECT rc;

    w = right - left + 1;
    h = bottom - top + 1;
    count[0] = (h + step - 1) / step;
    count[1] = (w + step - 1) / step;
    NOR_CLEAR_EDGES
    order = (NM_DWORD *)NM_Malloc(count[columns] * 2 * sizeof(NM_DWORD) + 40);
    if (!order)
        return;
    used = (NM_DWORD *)NM_Malloc(count[columns] * 2 * sizeof(NM_DWORD) + 40);
    if (!used) {
        NM_Free(order);
        return;
    }
    for (i = 0; i < count[columns]; i++)
        used[i] = 0xffff;
    for (i = 0; i < count[columns]; i++) {
        do {
            k = (unsigned char)rand();
        } while (k >= count[columns] || used[k] == k);
        order[i] = k;
        used[k] = k;
    }
    i = 0;
    while (i < count[columns]) {
        if (now - last > delay) {
            n = order[i];
            if (mode == 11) {
                rc.left = l;
                rc.top = n * step + t;
                rc.right = r;
                rc.bottom = NM_MIN(b, (n + 1) * step + t);
            } else {
                rc.left = n * step + l;
                rc.top = t;
                rc.right = NM_MIN(r, (n + 1) * step + l);
                rc.bottom = b;
            }
            PrivateClearScr(env, rc.left, rc.top, rc.right, rc.bottom, pixel, env->clearColor);
            last = now;
            i++;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    NM_Free(used);
    NM_Free(order);
}
