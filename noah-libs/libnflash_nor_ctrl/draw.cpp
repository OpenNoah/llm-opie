/*
 * draw.cpp: the instructions that draw.
 *
 * They draw on env->memDC and say with env->draw what has changed; RealizePaint()
 * brings it to the window, together with the moving picture behind.
 */
#include <qlist.h>
#include <string.h>
#include "norctrl.h"

/* A text in an instruction: two zero bytes and the id of a resource, or the text itself.
 * (vendor: read as a number of 16 bits at an odd address; the kernel mends that) */
#define NM_TEXT_IS_ID(p) (*(unsigned short *)(p) == 0)

static NM_LONG BlitDIB(NM_DWORD id, unsigned short x, unsigned short y, unsigned short nx, unsigned short ny,
                       unsigned short mode, unsigned short delay);
static NM_LONG DrawDIBEx(NM_DWORD id, NM_DWORD x, NM_DWORD y, NM_DWORD sx, NM_DWORD sy, NM_DWORD alpha,
                         NM_DWORD colorKey);
static NM_LONG MoveDIB(unsigned short id, unsigned short x, unsigned short y, unsigned short sx, unsigned short sy,
                       unsigned char dir, unsigned short step, unsigned short delay, unsigned short len, unsigned char alpha,
                       NM_DWORD colorKey);
static NM_LONG TrackDIB(NM_DWORD id, NM_DWORD delay, NM_DWORD alpha, NM_DWORD colorKey, unsigned char *points,
                        NM_DWORD len);
static void SetPenStyle(QPainter *dc, unsigned char style);
static NM_LONG BackupSrc(QPainter *dc, BGBackup_Info_Tag *backup, unsigned short left, unsigned short top,
                         unsigned short right, unsigned short bottom, NorCtrlData_info_Tag *env);

char *getstr_fromid(NM_LONG id)
{
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_DWORD len = 0;
    char *text = 0;

    if (NM_GetResourcePtr(NM_RES_4, id, &fp, &offset, &len) != 0)
        return 0;
    if ((NM_LONG)len <= 0 || NM_FileSeek(fp, offset, SEEK_SET))
        return 0;
    if ((text = (char *)NM_Malloc(len + 1)) == 0)
        return 0;
    memset(text, 0, len);           /* vendor: without the byte for the end */
    if (NM_FileRead(text, len, 1, fp) != len) {
        NM_SAFE_FREE(text);
        return 0;
    }
    return text;
}

void NM_PDrawText(unsigned char *para)
{
    unsigned short x = 0, y = 0, right = 0, bottom = 0;
    unsigned char *text = 0;
    NorCtrlData_info_Tag *env = 0;

    if (!para)
        return;
    env = NM_NOR_ENV();
    if (!env)
        return;
    x = NM_GETHLWORD(para);
    y = NM_GETHLWORD(para + 2);
    right = NM_GETHLWORD(para + 4) + 1;
    bottom = NM_GETHLWORD(para + 6);
    if (!NM_TEXT_IS_ID(para + 8)) {
        text = para + 8;
    } else {
        if ((text = (unsigned char *)getstr_fromid(NM_GETWORD(para + 10))) == 0)
            return;
    }
    MyDrawText(x, y, &right, &bottom, text, 0);
    NM_SetRect(&env->draw.rc, x, y, right, bottom);
    env->draw.on = 1;
    RealizePaint(env);
    env->draw.on = 0;
    if (NM_TEXT_IS_ID(para + 8))
        NM_SAFE_FREE(text);
}

NM_LONG NM_PDrawTextEX(unsigned char *para)
{
    unsigned char pos = 0;
    unsigned short x = 0, y = 0, right = 0, bottom = 0;
    unsigned char size = 0;
    NM_LONG color = 0, reserved = 0, bkColor = 0;
    unsigned char align = 0, mode = 0;
    unsigned char *text = 0;
    NorCtrlData_info_Tag *env = 0;
    NM_LONG fontSize = 16, status = 0;
    QRgb oldColor = 0, oldBkColor = 0;
    QFont oldFont;
    QFont *font = 0;

    if (!para)
        return NOR_FAIL;
    x = NM_GETHLWORD(para);
    y = NM_GETHLWORD(para + 2);
    right = NM_GETHLWORD(para + 4) + 1;
    bottom = NM_GETHLWORD(para + 6);
    pos = 8;
    size = para[pos];
    pos++;
    color = para[pos];
    pos++;
    reserved = 0;
    bkColor = para[pos];
    pos++;
    align = para[pos];
    pos++;
    mode = para[pos];
    pos++;
    if (!NM_TEXT_IS_ID(&para[pos])) {
        text = &para[pos];
    } else {
        if ((text = (unsigned char *)getstr_fromid(NM_GETWORD(&para[pos] + 2))) == 0)
            return NOR_BAD_DATA;
    }
    env = NM_NOR_ENV();
    if (!env)
        return NOR_FAIL;
    oldColor = NM_GetTextColor(env->memDC);
    oldFont = NM_GetCurFont(env->memDC);
    font = NM_CreateLogFontIndirect(&oldFont);
    switch (size) {
    default:
        fontSize = 16;
        break;
    case 1:
        fontSize = 12;
        break;
    case 16:
        fontSize = 24;
        break;
    }
    NM_SetFontSize(font, fontSize);
    oldColor = NM_SetTextColor(env->memDC, NM_GetColorByIndex(color));
    if (bkColor == 0 || bkColor == 1) {
        oldBkColor = NM_SetBkColor(env->memDC, 0xffffff);
        bkColor = -1;
    } else {
        NM_LONG index = bkColor - 1;
        NM_SetBkMode(env->memDC, 1);
        oldBkColor = NM_SetBkColor(env->memDC, NM_GetColorByIndex(index));
    }
    NM_SelectFont(env->memDC, font);
    if (right - x + 1 < NM_FontSize(font) || bottom - y + 1 < NM_FontSize(font)) {
        if (NM_TEXT_IS_ID(&para[pos]))
            NM_SAFE_FREE(text);
        return NOR_BAD_DATA;
    }
    env->draw.on = 1;
    env->busy = 1;
    NM_SetRect(&env->draw.rc, x, y, 0, 0);
    switch (mode) {
    default:
        MyDrawText(x, y, &right, &bottom, text, align);
        RealizePaint(env);
        break;
    case 1:
    case 2:
        DRAW_TEXT_GROUP1(x, y, right, bottom, text, align, mode);
        break;
    case 3:
        status = DRAW_TEXT_Line1(x, y, right, bottom, text, align);
        break;
    case 4:
    case 5:
        DRAW_TEXT_GROUP2(x, y, right, bottom, text, align, mode);
        break;
    case 6:
        status = DRAW_TEXT_Area1(x, y, right, bottom, text, align);
        break;
    case 7:
        status = DRAW_TEXT_Area2(x, y, right, bottom, text, align);
        break;
    case 8:
        status = DRAW_TEXT_Area3(x, y, right, bottom, text, align);
        break;
    case 9:
        status = DRAW_TEXT_Area4(x, y, right, bottom, text, align);
        break;
    }
    env->busy = 0;
    env->draw.on = 0;
    NM_SetBkMode(env->memDC, 0);
    NM_SetBkColor(env->memDC, oldBkColor);
    NM_SetTextColor(env->memDC, oldColor);
    NM_SelectFont(env->memDC, &oldFont);
    NM_SetFontWeight(font, 50);     /* vendor: font is never freed */
    if (NM_TEXT_IS_ID(&para[pos]))
        NM_SAFE_FREE(text);
    return NOR_SUCCESS;
}

NM_LONG NM_PBitBlt(unsigned char *para)
{
    unsigned short id = 0, x = 0, y = 0;
    unsigned char nx = 0, ny = 0, mode = 0;
    unsigned short delay = 0;

    if (!para)
        return NOR_FAIL;
    id = NM_GETWORD(para);
    x = NM_GETHLWORD(para + 2);
    y = NM_GETHLWORD(para + 4);
    nx = para[6] ? para[6] : 1;
    ny = para[7] ? para[7] : 1;
    mode = para[8];
    delay = para[9] & 0x7f;
    nx = ((nx + 1) >> 1) * 2;
    ny = ((ny + 1) >> 1) * 2;
    return BlitDIB(id, x, y, nx, ny, mode, delay);
}

static NM_LONG BlitDIB(NM_DWORD id, unsigned short x, unsigned short y, unsigned short nx, unsigned short ny,
                       unsigned short mode, unsigned short delay)
{
    NM_LONG status = 0;
    NorCtrlData_info_Tag *env = 0;
    QPainter *dc = 0;
    QPixmap bitmap;

    env = NM_NOR_ENV();
    if (!env)
        return NOR_FAIL;
    if (DecodeDIB(id, &dc, &bitmap) != 0)
        return NOR_BAD_DATA;
    env->draw.on = 1;
    env->busy = 1;
    switch (mode) {
    case 0:
        status = BIT_BLIT_ALL(&dc, &bitmap, x, y, nx, ny, delay);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        BIT_BLIT_GROUP1(&dc, &bitmap, x, y, nx, ny, delay, mode);
        break;
    case 5:
    case 8:
        BIT_BLIT_GROUP2(&dc, &bitmap, x, y, nx, ny, delay, mode);
        break;
    case 6:
    case 7:
        BIT_BLIT_GROUP3(&dc, &bitmap, x, y, nx, ny, delay, mode);
        break;
    case 9:
    case 10:
        BIT_BLIT_GROUP4(&dc, &bitmap, x, y, nx, ny, delay, mode);
        break;
    case 11:
    case 14:
        BIT_BLIT_GROUP5(&dc, &bitmap, x, y, nx, ny, delay, mode);
        break;
    case 12:
    case 13:
        BIT_BLIT_GROUP6(&dc, &bitmap, x, y, nx, ny, delay, mode);
        break;
    case 15:
    case 16:
    case 17:
    case 18:
        BIT_BLIT_GROUP7(&dc, &bitmap, x, y, nx, ny, delay, mode);
        break;
    case 19:
        status = BIT_BLIT_BRANDOM(&dc, &bitmap, x, y, nx, ny, delay);
        break;
    /* vendor: 20 and 21 were a circle in and out (BIT_BLIT_GROUP8), now they are rectangles */
    case 20:
        status = BIT_BLIT_RECT_IN(&dc, &bitmap, x, y, nx, ny, delay);
        break;
    case 21:
        status = BIT_BLIT_RECT_OUT(&dc, &bitmap, x, y, nx, ny, delay);
        break;
    case 22:
        status = BIT_BLIT_RECT_IN(&dc, &bitmap, x, y, nx, ny, delay);
        break;
    case 23:
        status = BIT_BLIT_RECT_OUT(&dc, &bitmap, x, y, nx, ny, delay);
        break;
    case 24:
    case 25:
        BIT_BLIT_GROUP9(&dc, &bitmap, x, y, nx, ny, delay, mode);
        break;
    case 26:
    case 27:
        BIT_BLIT_GROUP10(&dc, &bitmap, x, y, nx, ny, delay, mode);
        break;
    default:
        status = NOR_BAD_DATA;
        break;
    }
    env->busy = 0;
    env->draw.on = 0;
    NM_DeletePrivateDC(dc);
    NM_UnloadBitmap(&bitmap);
    return status;
}

NM_LONG NM_Track_DIB(unsigned char *para)
{
    unsigned short id = 0;
    NM_DWORD delay = 0;
    unsigned char alpha = 0;
    NM_DWORD colorKey = 0;
    unsigned char *points = 0;
    NM_DWORD len = 0;

    if (!para)
        return NOR_FAIL;
    id = NM_GETWORD(para);
    delay = NM_TIME_MS(para[2]);
    alpha = para[3];
    colorKey = NM_Get3ByteToDWord(para + 4);
    points = para + 7;
    len = NM_GetCurCmdBufLen() - 11;
    return TrackDIB(id, delay, alpha, colorKey, points, len);
}

NM_LONG NM_BG_Scroll(unsigned char *para)
{
    unsigned short id = 0, way = 0;
    NorCtrlData_info_Tag *env = 0;

    if (!para)
        return NOR_FAIL;
    id = NM_GETWORD(para + 1);
    NM_Break_BG_DIB(0);
    env = NM_NOR_ENV();
    if (!env)
        return NOR_FAIL;
    if (!env->scroll)
        env->scroll = new BG_Scroll_Info_Tag;
    if (DecodeDIB(id, &env->scroll->dc, &env->scroll->bitmap) != 0) {
        delete env->scroll;         /* vendor: env->scroll keeps its value */
        return NOR_BAD_DATA;
    }
    env->scroll->x = NM_GETHLWORD(para + 3);
    env->scroll->y = NM_GETHLWORD(para + 5);
    env->scroll->dir = para[7];
    env->scroll->step = NM_GETHLWORD(para + 8) ? NM_GETHLWORD(para + 8) : 1;
    env->scroll->delay = NM_TIME_MS(para[10]);
    env->scroll->wrap = para[11];
    env->scroll->last = 0;
    env->scroll->now = 0;
    if (!env->scroll->wrap) {
        env->scroll->curX = env->scroll->x;
        env->scroll->curY = env->scroll->y;
    } else {
        env->scroll->curX = 0;
        env->scroll->curY = 0;
    }
    if (env->scroll->dir == 0)
        way = env->scroll->x + env->scroll->bitmap.width();
    else if (env->scroll->dir == 1)
        way = NM_SCREEN_W + 1 - env->scroll->x;
    else if (env->scroll->dir == 2)
        way = env->scroll->y + env->scroll->bitmap.height();
    else
        way = NM_SCREEN_H + 1 - env->scroll->y;
    env->scroll->count = (way + env->scroll->step - 1) / env->scroll->step + 1;
    env->scroll->done = 0;
    env->bgType = 1;
    env->bgType2 = 1;
    env->ctrl = NOR_CTRL_RUN;
    NM_OnMsg_GDICtrl(0, 0, 0, 0);
    return NOR_SUCCESS;
}

NM_LONG NM_DrawDIBEx(unsigned char *para)
{
    unsigned short id = 0, x = 0, y = 0, sx = 0, sy = 0;
    unsigned char alpha = 0;
    NM_DWORD colorKey = 0;

    if (!para)
        return NOR_FAIL;
    id = NM_GETWORD(para);
    x = NM_GETHLWORD(para + 2);
    y = NM_GETHLWORD(para + 4);
    sx = NM_GETHLWORD(para + 6);
    sy = NM_GETHLWORD(para + 8);
    alpha = para[10];
    colorKey = NM_Get3ByteToDWord(para + 11);
    return DrawDIBEx(id, x, y, sx, sy, alpha, colorKey);
}

static NM_LONG DrawDIBEx(NM_DWORD id, NM_DWORD x, NM_DWORD y, NM_DWORD sx, NM_DWORD sy, NM_DWORD alpha,
                         NM_DWORD colorKey)
{
    QPainter *dc = 0;
    QPixmap bitmap;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return NOR_FAIL;
    if (DecodeDIB(id, &dc, &bitmap) != 0)
        return NOR_BAD_DATA;
    env->draw.on = 1;
    MyPaintFromMemDC(&dc, &bitmap, env, &env->memDC, x, y, 0, 0, sx, sy, 0, 0, alpha & 0x7f, colorKey);
    RealizePaint(env);
    env->draw.on = 0;
    NM_DeletePrivateDC(dc);
    NM_UnloadBitmap(&bitmap);
    return NOR_SUCCESS;
}

NM_LONG NM_Move_DIB(unsigned char *para)
{
    unsigned short id = 0, x = 0, y = 0, sx = 0, sy = 0;
    unsigned char dir = 0;
    unsigned short step = 0, delay = 0, len = 0;
    unsigned char alpha = 0;
    NM_DWORD colorKey = 0;

    if (!para)
        return NOR_FAIL;
    id = NM_GETWORD(para);
    x = NM_GETHLWORD(para + 2);
    y = NM_GETHLWORD(para + 4);
    sx = NM_GETHLWORD(para + 6);
    sy = NM_GETHLWORD(para + 8);
    dir = para[10];
    step = NM_GETHLWORD(para + 11);
    delay = (para[13] & 0x7) * (!(para[13] & 0x80) ? 100 : 1);
    len = NM_GETHLWORD(para + 14);
    alpha = para[16];
    colorKey = NM_Get3ByteToDWord(para + 17);
    return MoveDIB(id, x, y, sx, sy, dir, step, delay, len, alpha, colorKey);
}

NM_LONG NM_DrawDIB(unsigned char *para)
{
    unsigned short id = 0, x = 0, y = 0;
    QPainter *dc = 0;
    QPixmap bitmap;
    NorCtrlData_info_Tag *env = 0;

    if (!para)
        return NOR_FAIL;
    id = NM_GETWORD(para);
    x = NM_GETHLWORD(para + 2);
    y = NM_GETHLWORD(para + 4);
    env = NM_NOR_ENV();
    if (!para)                      /* vendor: meant env */
        return NOR_FAIL;
#ifndef __mips__
    if (!env)
        return NOR_FAIL;
#endif
    if (DecodeDIB(id, &dc, &bitmap) != 0)
        return NOR_BAD_DATA;
    env->draw.on = 1;
    MyPaintFromMemDC(&dc, &bitmap, env, &env->memDC, x, y, 0, 0, 0, 0, 0, 0, 0, 0);
    RealizePaint(env);
    env->draw.on = 0;
    NM_DeletePrivateDC(dc);
    NM_UnloadBitmap(&bitmap);
    return NOR_SUCCESS;
}

/* The picture moves by len. dir: 0 left, 1 right, 2 up, 3 down */
static NM_LONG MoveDIB(unsigned short id, unsigned short x, unsigned short y, unsigned short sx, unsigned short sy,
                       unsigned char dir, unsigned short step, unsigned short delay, unsigned short len, unsigned char alpha,
                       NM_DWORD colorKey)
{
    QPainter *dc = 0;
    QPixmap bitmap;
    NM_DWORD way = len, last = 0, now = 0, i = 0, count = 0;
    NM_DWORD curX = x, curY = y, oldX = curX, oldY = curY;
    NM_LONG w = 0, h = 0;
    QRgb brush = 0;
    NM_LONG dx = 0, dy = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return NOR_FAIL;
    if (DecodeDIB(id, &dc, &bitmap) != 0)
        return NOR_BAD_DATA;
    w = bitmap.width() - sx;
    h = bitmap.height() - sy;
    if (dir == 0) {
        dx = -step;
        way = NM_MIN(way, x + w);
    } else if (dir == 1) {
        dx = step;
        way = NM_MIN(way, NM_SCREEN_W - x);
    } else if (dir == 2) {
        dy = -step;
        way = NM_MIN(way, y + h);
    } else {
        dy = step;
        way = NM_MIN(way, NM_SCREEN_H - y);
    }
    count = (way + step) / step + 1;
    env->busy = 1;
    last = 0;
    now = NM_time(0);
    brush = NM_GetBrushColor(env->memDC);
    i = 0;
    while (i < count) {
        if (now - last > delay) {
            if (alpha & 0x80) {
                MyPaintFromMemDC(&dc, &bitmap, env, &env->paintDC, curX, curY, 0, 0, sx, sy, 0, 0, alpha & 0x7f,
                                 colorKey);
                if (i == count - 1)
                    MyPaintFromMemDC(&dc, &bitmap, env, &env->memDC, curX, curY, 0, 0, sx, sy, 0, 0, alpha & 0x7f,
                                     colorKey);
                if (i) {
                    if (dx > 0)
                        env->paint.left -= dx;
                    else
                        env->paint.right -= dx;
                    if (dy > 0)
                        env->paint.top -= dy;
                    else
                        env->paint.bottom -= dy;
                }
                NM_PAINT(env)
            } else {
                env->draw.on = 1;
                PrivateClearHDC(env, env->memDC, oldX, oldY, bitmap.width() + oldX - sx,
                                bitmap.height() + oldY - sy, brush, brush);
                MyPaintFromMemDC(&dc, &bitmap, env, &env->memDC, curX, curY, 0, 0, sx, sy, 0, 0, alpha & 0x7f,
                                 colorKey);
                if (i) {
                    if (dx > 0)
                        env->draw.rc.left -= dx;
                    else
                        env->draw.rc.right -= dx;
                    if (dy > 0)
                        env->draw.rc.top -= dy;
                    else
                        env->draw.rc.bottom -= dy;
                }
                RealizePaint(env);
                env->draw.on = 0;
            }
            oldX = curX;
            oldY = curY;
            switch (dir) {
            case 0:
                curX -= step;
                break;
            case 1:
                curX += step;
                break;
            case 2:
                curY -= step;
                break;
            case 3:
                curY += step;
                break;
            }
            last = now;
            i++;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    env->busy = 0;
    NM_DeletePrivateDC(dc);
    NM_UnloadBitmap(&bitmap);
    return NOR_SUCCESS;
}

/* The picture goes along points, 4 bytes each. Bit 7 of alpha: nothing of it stays. */
static NM_LONG TrackDIB(NM_DWORD id, NM_DWORD delay, NM_DWORD alpha, NM_DWORD colorKey, unsigned char *points,
                        NM_DWORD len)
{
    QPainter *dc = 0;
    QPixmap bitmap;
    NM_DWORD last = 0, now = 0;
    NM_DWORD x = 0, y = 0, oldX = 0, oldY = 0, i = 0, count = 0;
    QRgb brush = 0;
    NorCtrlData_info_Tag *env = 0;

    x = NM_GETHLWORD(points);
    y = NM_GETHLWORD(points + 2);
    oldX = x;
    oldY = y;
    count = len / 4;
    env = NM_NOR_ENV();
    if (!env)
        return NOR_FAIL;
    if (DecodeDIB(id, &dc, &bitmap) != 0)
        return NOR_BAD_DATA;
    env->draw.on = 1;
    env->busy = 1;
    now = NM_time(0);
    brush = NM_GetBrushColor(env->memDC);
    i = 0;
    while (i < count) {
        x = NM_GETHLWORD(&points[i * 4]);
        y = NM_GETHLWORD(&points[i * 4] + 2);
        if (now - last > delay) {
            if (alpha & 0x80) {
                NM_COMPOSE(env)
                MyPaintFromMemDC(&dc, &bitmap, env, &env->paintDC, x, y, 0, 0, 0, 0, 0, 0, alpha & 0x7f, colorKey);
                NM_PAINT(env)
            } else {
                PrivateClearHDC(env, env->memDC, oldX, oldY, bitmap.width() + oldX, bitmap.height() + oldY,
                                brush, brush);
                RealizePaint(env);
                MyPaintFromMemDC(&dc, &bitmap, env, &env->memDC, x, y, 0, 0, 0, 0, 0, 0, alpha & 0x7f, colorKey);
                RealizePaint(env);
            }
            oldX = x;
            oldY = y;
            last = now;
            i++;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    env->busy = 0;
    env->draw.on = 0;
    NM_DeletePrivateDC(dc);
    NM_UnloadBitmap(&bitmap);
    return NOR_SUCCESS;
}

NM_LONG NM_BG_Carton(unsigned char *para)
{
    NM_DWORD i = 0, id = 0;
    NM_LONG pos = 3;
    unsigned char count = 0;
    NM_LONG status = 0;
    NorCtrlData_info_Tag *env = 0;

    if (!para)
        return NOR_FAIL;
    count = para[1];
    NM_Stop_BG_DIB(0);
    env = NM_NOR_ENV();
    if (!env)
        return NOR_FAIL;
    if (!env->carton) {
        env->carton = (BG_Carton_Info *)NM_Malloc(sizeof(BG_Carton_Info));
        if (!env->carton)
            return NOR_NO_MEMORY;
        memset(env->carton, 0, sizeof(BG_Carton_Info));
    }
    env->carton->count = count;
    env->carton->loop = para[2];
    env->carton->frames = (BG_Frame *)NM_Malloc(count * sizeof(BG_Frame));
    if (!env->carton->frames) {
        NM_SAFE_FREE(env->carton);
        return NOR_NO_MEMORY;
    }
    env->carton->ids = (NM_LONG *)NM_Malloc(count * sizeof(NM_LONG));
    if (!env->carton->ids) {
        NM_SAFE_FREE(env->carton->frames);
        NM_SAFE_FREE(env->carton);
        return NOR_NO_MEMORY;
    }
    env->cacheCount = NOR_CACHE;
    if (env->cacheCount > count)
        env->cacheCount = count;
    env->carton->mem = new BG_Mem_Tag[env->cacheCount];
    if (!env->carton->mem) {
        NM_SAFE_FREE(env->carton->ids);
        NM_SAFE_FREE(env->carton->frames);
        NM_SAFE_FREE(env->carton);
        return NOR_NO_MEMORY;
    }
    env->carton->cur = 0;
    for (i = 0; i < count; i++) {
        id = NM_GETWORD(&para[pos]);
        pos += 2;
        env->carton->frames[i].x = NM_GETHLWORD(&para[pos]);
        pos += 2;
        env->carton->frames[i].y = NM_GETHLWORD(&para[pos]);
        pos += 2;
        env->carton->frames[i].alpha = para[pos];
        pos++;
        env->carton->frames[i].colorKey = NM_Get3ByteToDWord(&para[pos]);
        pos += 3;
        env->carton->frames[i].delay = NM_TIME_MS(para[pos]);
        pos++;
        env->carton->ids[i] = id;
        if (i < env->cacheCount) {
            if (DecodeDIB(id, &env->carton->mem[i].dc, &env->carton->mem[i].bitmap) != 0) {
                NM_SAFE_FREE(env->carton->frames);
                NM_SAFE_FREE(env->carton->ids);
                delete[] env->carton->mem;
                NM_SAFE_FREE(env->carton);
                return NOR_NO_MEMORY;
            }
            env->carton->mem[i].empty = 0;
            env->carton->reload = -1;
        }
    }
    env->ctrl = NOR_CTRL_RUN;
    env->bgType = 2;
    env->bgType2 = 2;
    NM_OnMsg_GDICtrl(0, 0, 0, 0);
    return NOR_SUCCESS;
}

void NM_ClearScr()
{
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return;
    while (NM_GetEngineStatus() == NM_ENGINE_PAUSED)
        NM_NeplayerProcess();
    env->draw.on = 1;
    PrivateClearScr(env, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->clearColor, env->clearColor);
    env->draw.on = 0;
    env->clipCount = 0;
}

void NM_ClearScrExt(unsigned char *para)
{
    unsigned short left = 0, top = 0, right = 0, bottom = 0, step = 0;
    unsigned char delay = 0;
    NM_LONG color = 0;
    QRgb rgb = 0;
    unsigned char mode = 0;
    NorCtrlData_info_Tag *env = 0;
    QRgb brush = 0, reserved = 0, paintBrush = 0;

    if (!para)
        return;
    left = NM_GETHLWORD(para);
    top = NM_GETHLWORD(para + 2);
    right = NM_GETHLWORD(para + 4) + 1;
    bottom = NM_GETHLWORD(para + 6) + 1;
    step = NM_GETHLWORD(para + 8);
    delay = NM_TIME_MS(para[10]);   /* vendor: one byte is too small for it */
    color = para[11];
    mode = para[12];
    env = NM_NOR_ENV();
    if (!env)
        return;
    rgb = NM_GetColorByIndex(color);
    env->draw.on = 1;
    env->busy = 1;
    if (!step)
        step = 1;
    paintBrush = NM_SetBrushColor(env->paintDC, rgb);
    switch (mode) {
    case 0:
        CLR_LCD_ALL(left, top, right, bottom, step, delay, rgb);
        break;
    case 1:
    case 2:
        CLR_LCD_GROUP1(left, top, right, bottom, step, delay, rgb, mode);
        break;
    case 3:
    case 4:
        CLR_LCD_GROUP2(left, top, right, bottom, step, delay, rgb, mode);
        break;
    case 5:
    case 7:
        CLR_LCD_GROUP3(left, top, right, bottom, step, delay, rgb, mode);
        break;
    case 6:
    case 8:
        CLR_LCD_GROUP4(left, top, right, bottom, step, delay, rgb, mode);
        break;
    case 9:
    case 10:
        CLR_LCD_GROUP5(left, top, right, bottom, step, delay, rgb, mode);
        break;
    case 11:
    case 12:
        CLR_LCD_GROUP6(left, top, right, bottom, step, delay, rgb, mode);
        break;
    default:
        CLR_LCD_ALL(left, top, right, bottom, step, delay, rgb);
        break;
    }
    NM_SetBrushColor(env->paintDC, paintBrush);
    brush = NM_SetBrushColor(env->memDC, rgb);
    NM_FillBox(env->memDC, left, top, right - left, bottom - top);
    NM_SetRect(&env->draw.rc, left, top, right, bottom);
    NM_SetBrushColor(env->memDC, brush);
    env->busy = 0;
    env->draw.on = 0;
}

void NM_BlinkBlink(unsigned char *para)
{
    unsigned char count = 0;
    unsigned short x = 0, y = 0, w = 0, h = 0;
    NM_DWORD delay = 0, last = 0, now = NM_time(0);
    NorCtrlData_info_Tag *env = 0;
    NM_LONG i = 0;
    int rop = 0;
    QRgb brush = 0;

    if (!para)
        return;
    count = para[0] * 2;
    x = NM_GETHLWORD(para + 1);
    y = NM_GETHLWORD(para + 3);
    w = NM_GETHLWORD(para + 5);
    h = NM_GETHLWORD(para + 7);
    delay = NM_TIME_MS(para[9]);
    env = NM_NOR_ENV();
    if (!env)
        return;
    env->draw.on = 1;
    NM_SetRect(&env->draw.rc, x, y, x + w, y + h);
    env->busy = 1;
    rop = NM_SetRasterOperation(env->memDC, 2);
    brush = NM_SetBrushColor(env->memDC, 0xffffff);
    i = 0;
    while (i < count) {
        if (now - last > delay) {
            NM_BitBlt(env->paintDC, x, y, w, h, env->memDC, x, y, 0);
            NM_FillBox(env->memDC, x, y, w, h);
            RealizePaint(env);
            last = now;
            i++;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    NM_SetBrushColor(env->memDC, brush);
    NM_SetRasterOperation(env->memDC, rop);
    env->busy = 0;
    env->draw.on = 0;
}

void NM_Reverse(unsigned char *para)
{
    unsigned short x = 0, y = 0, w = 0, h = 0;
    int rop;
    QRgb brush;
    NorCtrlData_info_Tag *env = 0;

    if (!para)
        return;
    x = NM_GETHLWORD(para);
    y = NM_GETHLWORD(para + 2);
    w = NM_GETHLWORD(para + 4);
    h = NM_GETHLWORD(para + 6);
    env = NM_NOR_ENV();
    if (!env)
        return;
    env->draw.on = 1;
    NM_SetRect(&env->draw.rc, x, y, x + w, y + h);
    NM_BitBlt(env->paintDC, x, y, w, h, env->memDC, x, y, 0);
    rop = NM_SetRasterOperation(env->memDC, 2);
    brush = NM_SetBrushColor(env->memDC, 0xffffff);
    NM_FillBox(env->memDC, x, y, w, h);
    NM_SetBrushColor(env->memDC, brush);
    NM_SetRasterOperation(env->memDC, rop);
    RealizePaint(env);
    env->draw.on = 0;
}

void NM_LineDraw(unsigned char *para)
{
    unsigned short left = 0, top = 0, right = 0, bottom = 0;
    NM_DWORD delay = 0;
    NM_LONG color = 0;
    unsigned char style = 0, width = 0;
    NorCtrlData_info_Tag *env = 0;
    NM_DWORD oldWidth = 0;
    QRgb oldColor = 0;
    unsigned short t = 0;

    if (!para)
        return;
    left = NM_GETHLWORD(para);
    top = NM_GETHLWORD(para + 2);
    right = NM_GETHLWORD(para + 4);
    bottom = NM_GETHLWORD(para + 6);
    delay = NM_TIME_MS(para[8]);
    color = para[9];
    style = (para[10] & 0x60) >> 5;
    width = (para[10] & 0x7) ? (para[10] & 0x7) : 1;
    env = NM_NOR_ENV();
    if (!env)
        return;
    SetPenStyle(env->memDC, style);
    oldColor = NM_GetPenColor(env->memDC);
    NM_SetPenColor(env->memDC, NM_GetColorByIndex(color));
    oldWidth = NM_GetPenWidth(env->memDC);
    NM_SetPenWidth(env->memDC, width);
    NM_LineEx(env->memDC, left, top, right, bottom);
    NM_SetPenType(env->memDC, 1);
    NM_SetPenColor(env->memDC, oldColor);
    NM_SetPenWidth(env->memDC, oldWidth);
    env->draw.on = 1;
    if (left > right) {
        t = left;
        left = right;
        right = t;
    }
    if (top > bottom) {
        t = top;
        top = bottom;
        bottom = t;
    }
    if (delay > 10) {               /* bit by bit; vendor: but without waiting */
        NM_LONG wide = right - left > bottom - top ? 1 : 0;
        unsigned short len = wide ? right - left : bottom - top;
        NM_LONG i, n = delay / 10 - 1, wait = 10;
        unsigned short step = len / n;

        if (!step) {
            step = 1;
            n = len - 1;
            wait = delay / n;
        }
        for (i = 1; i <= n; i++) {
            if (wide)
                NM_SetRect(&env->draw.rc, left, top - (width + 1) / 2, left + i * step, bottom + (width + 1) / 2);
            else
                NM_SetRect(&env->draw.rc, left - (width + 1) / 2, top, right + (width + 1) / 2, top + i * step);
            RealizePaint(env);
        }
    }
    NM_SetRect(&env->draw.rc, left - (width + 1) / 2, top - (width + 1) / 2, right + (width + 1) / 2,
               bottom + (width + 1) / 2);
    RealizePaint(env);
    env->draw.on = 0;
}

void NM_SqureDraw(unsigned char *para)
{
    unsigned short x = 0, y = 0, w = 0, h = 0;
    NM_LONG color = 0;
    QRgb rgb = 0;
    NM_LONG fill = 0;
    unsigned char style = 0, width = 0;
    unsigned short right = 0, bottom = 0;
    NM_DWORD oldWidth = 0;
    QRgb oldColor = 0;
    NorCtrlData_info_Tag *env = 0;

    if (!para)
        return;
    x = NM_GETHLWORD(para);
    y = NM_GETHLWORD(para + 2);
    w = NM_GETHLWORD(para + 4);
    h = NM_GETHLWORD(para + 6);
    color = para[8];
    fill = para[9] & 0x10;
    style = (para[9] & 0x60) >> 5;
    width = (para[9] & 0x7) ? (para[9] & 0x7) : 1;
    right = x + w;
    bottom = y + h;
    env = NM_NOR_ENV();
    if (!env)
        return;
    SetPenStyle(env->memDC, style);
    oldColor = NM_GetPenColor(env->memDC);
    rgb = NM_GetColorByIndex(color);
    NM_SetPenColor(env->memDC, NM_RGB(env->memDC, rgb));
    oldWidth = NM_GetPenWidth(env->memDC);
    NM_SetPenWidth(env->memDC, width);
    NM_LineEx(env->memDC, x, y, x, bottom);
    NM_LineEx(env->memDC, x, y, right, y);
    NM_LineEx(env->memDC, right, y, right, bottom);
    NM_LineEx(env->memDC, x, bottom, right, bottom);
    NM_SetPenType(env->memDC, 1);
    NM_SetPenColor(env->memDC, oldColor);
    NM_SetPenWidth(env->memDC, oldWidth);
    env->draw.on = 1;
    NM_SetRect(&env->draw.rc, x, y, right, bottom);     /* vendor: the lines are wider than that */
    if (fill) {
        QRgb brush = NM_GetBrushColor(env->memDC);
        NM_SetBrushColor(env->memDC, NM_RGB(env->memDC, rgb));
        NM_FillBox(env->memDC, x + 1, y + 1, w - 1, h - 1);
        NM_SetBrushColor(env->memDC, brush);
    }
    RealizePaint(env);
    env->draw.on = 0;
}

NM_LONG NM_Scroll_Text(unsigned char *para)
{
    NM_LONG pos = 0;
    unsigned short x = 0, y = 0, right = 0, bottom = 0;
    unsigned char dir = 0, start = 0;
    unsigned short step = 0;
    NM_DWORD delay = 0;
    NM_LONG color = 0;
    QRgb textColor = 0;
    NM_DWORD bk = 0;
    unsigned char *text = 0;
    NM_DWORD len = 0;
    NM_DWORD *rows = 0;         /* start and end of each */
    NM_LONG run = 1, i = 0;
    NM_LONG dx = 0, dy = 0, stepX = 0, stepY = 0;
    unsigned char symbols = 0;
    NM_LONG minX = 0, maxX = 0, minY = 0, maxY = 0;
    NM_LONG fit = 0;
    NM_DWORD done = 0;
    NorCtrlData_info_Tag *env = 0;
    NM_DWORD last = 0, now = 0;
    QPainter *dc = 0;
    QRgb bkColor = 0;
    unsigned char rowH = 0;
    NM_LONG width = 0, rowCount = 0, used = 0, count = 0;
    NM_LONG *widths = 0;

    if (!para)
        return NOR_FAIL;
    x = NM_GETHLWORD(para);
    y = NM_GETHLWORD(para + 2);
    right = NM_GETHLWORD(para + 4);
    bottom = NM_GETHLWORD(para + 6);
    pos = 8;
    dir = para[pos];
    pos++;
    start = para[pos];
    pos++;
    step = NM_GETHLWORD(&para[pos]);
    pos += 2;
    delay = NM_TIME_MS(para[pos]);
    pos++;
    color = para[pos];
    pos++;
    bk = para[pos];
    pos++;
    if (!NM_TEXT_IS_ID(&para[pos])) {
        text = &para[pos];
    } else {
        if ((text = (unsigned char *)getstr_fromid(NM_GETWORD(&para[pos] + 2))) == 0)
            return NOR_BAD_DATA;
    }
    len = strlen((char *)text);
    now = NM_time(0);
    env = NM_NOR_ENV();
    if (!env)
        return NOR_FAIL;
    widths = (NM_LONG *)NM_Malloc(1024);
    if (!widths)
        return NOR_FAIL;
    dc = NM_CreateCompatibleDCEx(env->dc, right - x, bottom - y);
    if (!dc) {
        if (NM_TEXT_IS_ID(&para[pos]))
            NM_SAFE_FREE(text);
        NM_Free(widths);
        return NOR_NO_MEMORY;
    }
    NM_SetBrushColor(dc, env->bkColor);
    NM_FillBox(dc, 0, 0, right - x, bottom - y);
    NM_SelectFont(dc, env->font16);
    rowH = NM_GetFontHeight(dc);
    textColor = NM_GetColorByIndex(color);
    if (bk == 0) {
        bkColor = 0xffffff;
        NM_SetBkColor(dc, bkColor);
    } else {
        NM_LONG index = bk - 1;
        NM_SetBkMode(dc, 1);
        bk = NM_GetColorByIndex(index);
        NM_SetBkColor(dc, bk);
    }
    NM_SetTextColor(dc, textColor);
    /* vendor: 4 bytes for a row that needs 8, and more rows than fit are possible */
#ifdef __mips__
    rows = (NM_DWORD *)NM_Malloc((bottom - y) / rowH * 4 + 32);
#else
    rows = (NM_DWORD *)NM_Malloc((len + 1) * 2 * sizeof(NM_DWORD));
#endif
    if (!rows) {
        if (NM_TEXT_IS_ID(&para[pos]))
            NM_SAFE_FREE(text);
        NM_Free(widths);
        return NOR_NO_MEMORY;
    }
    rowCount = 0;
    while (done < len) {
        count = 0;
        rows[rowCount << 1] = done;
        rows[(rowCount << 1) + 1] = done;
        TX_TypeSet(dc, right - x, &text[done], len - done, &fit, &used, &count, widths, &symbols);
#ifndef __mips__
        if (fit < 1)            /* else it would never end */
            fit = 1;
#endif
        rows[(rowCount << 1) + 1] += fit;
        width += used;
        done += fit;
        rowCount++;
    }
    minX = -width - step;
    maxX = right - x + step;
    minY = rowH * -(rowCount + 1) - step;
    maxY = bottom - y + step;
    switch (start) {
    case 0:                     /* from outside */
        switch (dir) {
        case 0:
            stepX = -step;
            dx = right;
            break;
        case 1:
            stepX = step;
            dx = -width;
            break;
        case 2:
            stepY = -step;
            dy = bottom;
            break;
        default:
            stepY = step;
            dy = -(rowCount * rowH);
            break;
        }
        break;
    case 1:                     /* from the edge */
        switch (dir) {
        case 0:
            stepX = -step;
            dx = 0;
            break;
        case 1:
            stepX = step;
            dx = right - x - width;
            break;
        case 2:
            stepY = -step;
            dy = 0;
            break;
        default:
            stepY = step;
            dy = bottom - y - rowCount * rowH;
            break;
        }
        break;
    default:                    /* from the middle */
        switch (dir) {
        case 0:
            stepX = -step;
            dx = (right - x) / 2;
            break;
        case 1:
            stepX = step;
            dx = (right - x) / 2 - width;
            break;
        case 2:
            stepY = -step;
            dy = (bottom - y) / 2;
            break;
        default:
            stepY = step;
            dy = (bottom - y) / 2 - rowCount * rowH;
            break;
        }
        break;
    }
    env->draw.on = 1;
    env->busy = 1;
    while (run) {
        if (now - last > delay) {
            PrivateClearHDC(env, dc, 0, 0, right - x, bottom - y, bkColor, bkColor);
            switch (dir) {
            case 0:
                NM_RowTextOut(dc, dx, 0, text, len, (NM_BOOL)symbols);
                NM_SetRect(&env->draw.rc, x + dx, y + dy, x + dx + width, y + dy + rowH);
                dx -= step;
                if (dx < minX)
                    run = 0;
                break;
            case 1:
                NM_RowTextOut(dc, dx, 0, text, len, (NM_BOOL)symbols);
                NM_SetRect(&env->draw.rc, x + dx, y + dy, x + dx + width, y + dy + rowH);
                dx += step;
                if (dx > maxX)
                    run = 0;
                break;
            case 2:
                for (i = 0; i < rowCount; i++)
                    NM_RowTextOut(dc, dx, dy + i * rowH, text + rows[i << 1],
                                  rows[(i << 1) + 1] - rows[i << 1], (NM_BOOL)symbols);
                NM_SetRect(&env->draw.rc, x + dx, y + dy, right, dy + i * rowH);
                dy -= step;
                if (dy < minY)
                    run = 0;
                break;
            default:
                for (i = 0; i < rowCount; i++)
                    NM_RowTextOut(dc, dx, dy + i * rowH, text + rows[i << 1],
                                  rows[(i << 1) + 1] - rows[i << 1], (NM_BOOL)symbols);
                NM_SetRect(&env->draw.rc, x + dx, y + dy, right, dy + i * rowH);
                dy += step;
                if (dy > maxY)
                    run = 0;
                break;
            }
            NM_BitBlt(dc, 0, 0, right - x, bottom - y, env->memDC, x, y, 0);
            if (last) {
                if (stepX > 0)
                    env->draw.rc.left -= stepX;
                else
                    env->draw.rc.right -= stepX;
                if (stepY > 0)
                    env->draw.rc.top -= stepY;
                else
                    env->draw.rc.bottom -= stepY;
            }
            RealizePaint(env);
            last = now;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        now = NM_time(0);
    }
    env->busy = 0;
    env->draw.on = 0;
    NM_DeleteCompatibleDC(dc);
    NM_SetBkMode(dc, 0);            /* vendor: dc has just been deleted */
    NM_Free(widths);
    NM_Free(rows);
    if (NM_TEXT_IS_ID(&para[pos]))
        NM_SAFE_FREE(text);
    return NOR_SUCCESS;
}

void NM_CircleDraw(unsigned char *para)
{
    unsigned short x = 0, y = 0, r = 0;
    NM_LONG color = 0, fill = 0;
    unsigned char style = 0, width = 0;
    NorCtrlData_info_Tag *env = 0;
    NM_DWORD oldWidth = 0;
    QRgb oldColor = 0;

    if (!para)
        return;
    x = NM_GETHLWORD(para);
    y = NM_GETHLWORD(para + 2);
    r = NM_GETHLWORD(para + 4);
    color = para[6];
    fill = para[7] & 0x10;
    style = (para[7] & 0x60) >> 5;
    width = (para[7] & 0x7) ? (para[7] & 0x7) : 1;
    env = NM_NOR_ENV();
    if (!env)
        return;
    SetPenStyle(env->memDC, style);
    oldWidth = NM_GetPenWidth(env->memDC);
    NM_SetPenWidth(env->memDC, width);
    oldColor = NM_GetPenColor(env->memDC);
    NM_SetPenColor(env->memDC, NM_GetColorByIndex(color));
    if (fill) {
        QRgb brush = NM_GetBrushColor(env->memDC);
        NM_SetBrushColor(env->memDC, NM_GetColorByIndex(color));
        NM_FillArcEx(env->memDC, x - r, y - r, r * 2, r * 2, 64, 361 * 64);
        NM_SetBrushColor(env->memDC, brush);
    } else {
        NM_ArcEx(env->memDC, x - r, y - r, r * 2, r * 2, 64, 361 * 64);
    }
    NM_SetPenType(env->memDC, 1);
    NM_SetPenWidth(env->memDC, oldWidth);
    NM_SetPenColor(env->memDC, oldColor);
    env->draw.on = 1;
    NM_SetRect(&env->draw.rc, x - r - 2, y - r - 2, x + r + 2, y + r + 2);
    RealizePaint(env);
    env->draw.on = 0;
}

static void SetPenStyle(QPainter *dc, unsigned char style)
{
    if (style == 1) {
        NM_SetPenType(dc, 3);
        NM_SetPenDashes(dc, 0, (const unsigned char *)"\1\1", 2);
        return;
    }
    if (style == 2) {
        NM_SetPenType(dc, 3);
        NM_SetPenDashes(dc, 0, (const unsigned char *)"\6\1", 2);
        return;
    }
    if (style == 3) {
        NM_SetPenType(dc, 3);
        NM_SetPenDashes(dc, 0, (const unsigned char *)"\6\1\1\1", 4);
        return;
    }
    NM_SetPenType(dc, 1);
}

NM_LONG NM_WaitBgFinish(unsigned char what)
{
    NM_LONG done = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return NOR_FAIL;
    while (1) {
        if (what == 0) {
            if (IsBgSoundIdle(env))
                done = 1;
        } else if (what == 1) {
            if (IsBgDIBIdle(env))
                done = 1;
        } else if (what == 2) {
            if (IsBgSoundIdle(env) && IsBgDIBIdle(env))
                done = 1;
        }
        NM_NeplayerProcess();
        NM_CTRL_PROCESS(env, break)
        if (done)
            break;
    }
    return NOR_SUCCESS;
}

NM_LONG NM_Restore_Src(unsigned char *para)
{
    NM_LONG status = 0;
    unsigned char n = 0;
    NorCtrlData_info_Tag *env = 0;

    if (!para)
        return NOR_FAIL;
    status = NOR_BAD_DATA;
    n = para[0];
    env = NM_NOR_ENV();
    if (!para)                      /* vendor: meant env */
        return NOR_FAIL;
#ifndef __mips__
    if (!env)
        return NOR_FAIL;
#endif
    if (n >= NOR_BACKUPS)
        return NOR_NO_DC;
    if (!env->backup)
        return NOR_FAIL;
    if (env->backup[n].dc)
        status = PrivateRestoreSrc(&env->backup[n], -1, -1, -1, -1);
    env->draw.on = 1;
    RealizePaint(env);
    env->draw.on = 0;
    return status;
}

NM_LONG NM_Restore_SrcEx(unsigned char *para)
{
    unsigned char n = 0;
    NM_LONG left = 0, top = 0, right = 0, bottom = 0, status = 0;
    NorCtrlData_info_Tag *env = 0;

    if (!para)
        return NOR_FAIL;
    n = para[0];
    left = NM_GETHLWORD(para + 1);
    top = NM_GETHLWORD(para + 3);
    right = NM_GETHLWORD(para + 5);
    bottom = NM_GETHLWORD(para + 7);
    status = NOR_BAD_DATA;
    env = NM_NOR_ENV();
    if (!env)
        return NOR_FAIL;
    if (!env->backup)
        return NOR_FAIL;
#ifndef __mips__
    if (n >= NOR_BACKUPS)
        return NOR_FAIL;
#endif
    if (env->backup[n].dc)          /* vendor: n unchecked */
        status = PrivateRestoreSrc(&env->backup[n], left, top, right - left, bottom - top);
    env->draw.on = 1;
    RealizePaint(env);
    env->draw.on = 0;
    return status;
}

/* -1: as it was saved */
NM_LONG PrivateRestoreSrc(BGBackup_Info_Tag *backup, NM_LONG x, NM_LONG y, NM_LONG w, NM_LONG h)
{
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return NOR_FAIL;
    if (!backup)
        return NOR_NO_MEMORY;
    if (x == -1)
        x = backup->left;
    if (y == -1)
        y = backup->top;
    if (w == -1)
        w = backup->right - backup->left;
    if (h == -1)
        h = backup->bottom - backup->top;
    NM_BitBlt(backup->dc, 0, 0, w, h, env->memDC, x, y, 0);
    NM_SetRect(&env->draw.rc, x, y, x + w, y + h);
    return NOR_SUCCESS;
}

NM_LONG NM_Backup_Src(unsigned char *para)
{
    unsigned char n = 0;
    unsigned short left = 0, top = 0, right = 0, bottom = 0;
    NorCtrlData_info_Tag *env = 0;

    if (!para)
        return NOR_FAIL;
    n = para[0];
    left = NM_GETHLWORD(para + 1);
    top = NM_GETHLWORD(para + 3);
    right = NM_GETHLWORD(para + 5);
    bottom = NM_GETHLWORD(para + 7);
    env = NM_NOR_ENV();
    if (!env)
        return NOR_FAIL;
    if (n >= NOR_BACKUPS)
        return NOR_NO_DC;
    return BackupSrc(env->paintDC, &env->backup[n], left, top, right, bottom, env);
}

/* vendor: a copy that is there already is not freed */
static NM_LONG BackupSrc(QPainter *dc, BGBackup_Info_Tag *backup, unsigned short left, unsigned short top,
                         unsigned short right, unsigned short bottom, NorCtrlData_info_Tag *env)
{
    if (!backup)
        return NOR_NO_MEMORY;
    backup->dc = NM_CreateCompatibleDCEx(env->dc, right - left + 1, bottom - top + 1);
    if (!backup->dc)
        return NOR_BAD_DATA;
    NM_BitBlt(dc, left, top, right - left + 1, bottom - top + 1, backup->dc, 0, 0, 0);
    backup->left = left;
    backup->top = top;
    backup->right = right;
    backup->bottom = bottom;
    return NOR_SUCCESS;
}

/* A message, and between instructions with message 0: the next step of the picture in the
 * background, and the background sound again when it is over. */
extern "C" NM_LONG NM_OnMsg_GDICtrl(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return NOR_FAIL;
    NM_OnMsg_CasDms(hwnd, message, wParam, lParam);
    NM_OnMsg_Flash(hwnd, message, wParam, lParam);
    switch (message) {
    case NM_MSG_KEYDOWN: {
        NM_LONG key = wParam;
        switch (key) {
        case 142:
            env->ctrl = NOR_CTRL_STOP;
            PrivateStopSound(env->bgSound);
            break;
        }
        break;
    }
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_CONTINUE:
            env->ctrl = NOR_CTRL_RUN;
            PrivateContinueSound(env->bgSound);
            break;
        case NM_CMD_PAUSE:
            env->ctrl = NOR_CTRL_PAUSE;
            PrivatePauseSound(env->bgSound);
            break;
        case NM_CMD_REPLAY_TAG:
            env->ctrl = NOR_CTRL_REPLAY;
            break;
        case NM_CMD_PREV_TAG:
            env->ctrl = NOR_CTRL_BACKWARD;
            break;
        case NM_CMD_NEXT_TAG:
            env->ctrl = NOR_CTRL_FORWARD;
            break;
        case 1008:
            env->ctrl = NOR_CTRL_NEXT;
            break;
        case NM_CMD_STOP:
            env->ctrl = NOR_CTRL_STOP;
            env->bgType = 0;
            break;
        }
        break;
    }
    default:
        env->ctrl = NOR_CTRL_RUN;
        break;
    }
    if (env->bgType == 1) {
        if (!env->ctrl) {
            BG_Scroll_Info_Tag *s = env->scroll;

            if (!s)
                return NOR_NO_MEMORY;
            s->now = NM_time(0);
            if (s->now - s->last > s->delay) {
                NM_LONG dx[4] = { 0 };
                dx[0] = -s->step;
                dx[1] = s->step;
                NM_LONG dy[4] = { 0 };
                dy[2] = -s->step;
                dy[3] = s->step;
                if (!s->wrap) {
                    NM_LONG x = 0, y = 0, w = 0, h = 0;

                    /* the strip the picture leaves; vendor: with dir 3 it is not at the top */
                    switch (s->dir) {
                    case 0:
                    case 1:
                        x = s->dir == 0 ? env->bg.rc.right - s->step : env->bg.rc.left;
                        y = env->bg.rc.top;
                        w = s->step;
                        h = env->bg.rc.bottom - env->bg.rc.top;
                        break;
                    default:
                        x = env->bg.rc.left;
                        y = s->dir == 2 ? env->bg.rc.bottom - s->step : s->step;
                        w = env->bg.rc.right - env->bg.rc.left;
                        h = s->step;
                        break;
                    }
                    NM_BitBlt(env->memDC, x, y, w, h, env->paintDC, x, y, 0);
                    NM_BitBlt(env->memDC, x, y, w, h, env->dc, x, y, 0);
                    s->curX += dx[s->dir];
                    s->curY += dy[s->dir];
                    env->bg.rc.left = s->curX;
                    env->bg.rc.right = env->bg.rc.left + s->bitmap.width();
                    env->bg.rc.top = s->curY;
                    env->bg.rc.bottom = env->bg.rc.top + s->bitmap.height();
                    env->bg.on = 1;
                    NM_FillBoxWithBitmap(env->paintDC, env->bg.rc.left, env->bg.rc.top, 0, 0, &s->bitmap);
                    NM_PAINT(env)
                    env->bg.on = 0;
                    s->done++;
                } else {
                    NM_LONG w = s->bitmap.width(), h = s->bitmap.height();

                    s->curX += dx[s->dir];
                    s->curY += dy[s->dir];
                    if (s->curX >= w)
                        s->curX -= w;
                    else if (s->curX <= -w)
                        s->curX += w;
                    if (s->curY >= h)
                        s->curY -= h;
                    else if (s->curY <= -h)
                        s->curY += h;
                    if (s->curY == 0) {
                        if (s->curX >= 0) {
                            NM_FillBoxWithBitmapPart(env->paintDC, s->x, s->y, 0, 0, &s->bitmap, w - s->curX, 0,
                                                     s->curX, h);
                            NM_FillBoxWithBitmapPart(env->paintDC, s->x + s->curX, s->y, 0, 0, &s->bitmap, 0, 0,
                                                     w - s->curX, h);
                        } else {
                            NM_FillBoxWithBitmapPart(env->paintDC, s->x, s->y, 0, 0, &s->bitmap, -s->curX, 0,
                                                     w + s->curX, h);
                            NM_FillBoxWithBitmapPart(env->paintDC, s->x - s->curX, s->y, 0, 0, &s->bitmap, 0, 0,
                                                     -s->curX, h);
                        }
                    } else {
                        if (s->curY >= 0) {
                            NM_FillBoxWithBitmapPart(env->paintDC, s->x, s->y, 0, 0, &s->bitmap, 0, h - s->curY,
                                                     w, s->curY);
                            NM_FillBoxWithBitmapPart(env->paintDC, s->x, s->y + s->curY, 0, 0, &s->bitmap, 0, 0,
                                                     w, h - s->curY);
                        } else {
                            NM_FillBoxWithBitmapPart(env->paintDC, s->x, s->y, 0, 0, &s->bitmap, 0, -s->curY,
                                                     w, h + s->curY);
                            NM_FillBoxWithBitmapPart(env->paintDC, s->x, s->y - s->curY, 0, 0, &s->bitmap, 0, 0,
                                                     w, -s->curY);
                        }
                    }
                    env->bg.rc.left = s->x;
                    env->bg.rc.right = env->bg.rc.left + s->bitmap.width();
                    env->bg.rc.top = s->y;
                    env->bg.rc.bottom = env->bg.rc.top + s->bitmap.height();
                    env->bg.on = 1;
                    NM_PAINT(env)
                    env->bg.on = 0;
                }
                if (s->done > s->count - 1)
                    env->bgType = 0;
                s->last = s->now;
            }
        }
        if (!env->bgType)
            DeleteBGScrollInfo(env);
    } else if (env->bgType == 2) {
        if (!env->ctrl) {
            NM_LONG frame = 0, slot = 0;
            BG_Carton_Info *c = env->carton;

            if (!c)
                return NOR_NO_MEMORY;
            slot = c->cur % env->cacheCount;
            frame = c->cur % c->count;
            c->now = NM_time(0);
            if (c->now - c->last > c->frames[frame].delay) {
                if (c->mem[slot].empty == 1) {
                    NM_LONG status = 0;
                    DecodeDIB(c->ids[frame], &c->mem[slot].dc, &c->mem[slot].bitmap);
                    c->mem[slot].empty = 0;
                }
                MyPaintFromMemDC(&c->mem[slot].dc, &c->mem[slot].bitmap, env, 0, c->frames[frame].x,
                                 c->frames[frame].y, 0, 0, 0, 0, 0, 0, c->frames[frame].alpha,
                                 c->frames[frame].colorKey);
                if (!env->busy || env->paintAlways == 1) {
                    env->bg.on = 1;
                    RealizePaint(env);
                    env->bg.on = 0;
                }
                if (slot + env->cacheCount < c->count) {
                    NM_DeletePrivateDC(c->mem[slot].dc);
                    c->mem[slot].dc = 0;
                    NM_UnloadBitmap(&c->mem[slot].bitmap);
                    c->mem[slot].empty = 1;
                    c->reload = slot;
                }
                if (c->cur + 1 > c->count - 1 && !c->loop)
                    env->bgType = 0;
                c->cur++;
                slot = c->cur % env->cacheCount;
                c->last = c->now;
            } else if (c->reload > -1) {
                NM_LONG status = 0;
                slot = c->reload;
                DecodeDIB(c->ids[c->cur % c->count], &c->mem[slot].dc, &c->mem[slot].bitmap);
                c->mem[slot].empty = 0;
                c->reload = -1;
            }
        }
        if (!env->bgType)
            DeleteBGCartonInfo(env);
    }
    if (!env->bgSound->playing)
        return 0;
    if (env->ctrl)
        return 0;
    if (PrivateIsSoundOver(env->bgSound) != 0) {
        if (env->bgSound->repeat) {
            PrivateStopSound(env->bgSound);
            env->bgSound->played++;
            if (env->bgSound->played < env->bgSound->repeat)
                PrivatePlaySound(env->bgSound);
            else
                memset(env->bgSound, 0, sizeof(Sound_Info_Tag));
        } else {
            PrivateStopSound(env->bgSound);
            PrivatePlaySound(env->bgSound);
        }
    }
    return message;
}

void NM_Break_BG_DIB(unsigned char *para)
{
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return;
    if (env->bgType == 1 || env->bgType == 2) {
        NM_BitBlt(env->memDC, env->bg.rc.left, env->bg.rc.top, env->bg.rc.right - env->bg.rc.left,
                  env->bg.rc.bottom - env->bg.rc.top, env->paintDC, env->bg.rc.left, env->bg.rc.top, 0);
        NM_BitBlt(env->memDC, env->bg.rc.left, env->bg.rc.top, env->bg.rc.right - env->bg.rc.left,
                  env->bg.rc.bottom - env->bg.rc.top, env->dc, env->bg.rc.left, env->bg.rc.top, 0);
    }
    NM_Stop_BG_DIB(para);
}

void NM_Stop_BG_DIB(unsigned char *)
{
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return;
    if (env->bgType == 1)
        DeleteBGScrollInfo(env);
    else if (env->bgType == 2)
        DeleteBGCartonInfo(env);
    env->bgType2 = 0;
    env->bgType = 0;
    env->clipCount = 0;
}

extern "C" NM_LONG NM_IsBgSoundIdle()
{
    NorCtrlData_info_Tag *env = NM_NOR_ENV();

    if (!env)
        return NOR_FAIL;
    return IsBgSoundIdle(env);
}

NM_LONG IsBgSoundIdle(NorCtrlData_info_Tag *env)
{
    return env->bgSound->playing == 0;
}

NM_LONG IsBgDIBIdle(NorCtrlData_info_Tag *env)
{
    return env->bgType == 0;
}

NM_LONG NM_SoftGray_DIB(unsigned char *para)
{
    if (!para)
        return NOR_FAIL;
    return NOR_SUCCESS;
}
