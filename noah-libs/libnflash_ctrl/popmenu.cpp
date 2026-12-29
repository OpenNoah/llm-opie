/*
 * popmenu.cpp: a menu of texts and pictures at places the movie gives. An entry
 * goes to its address, from where NM_InstMentryReturn comes back.
 */
#include <string.h>
#include "ctrl.h"

#define PM_CHECK \
    if (!menu) \
        return CTRL_FAIL;

/* items, or the function ends */
#define PM_ITEMS \
    items = menu->items; \
    if (!items) \
        return CTRL_FAIL;

/* from the menu's coordinates to the screen's */
#define PM_TO_SCREEN(r) \
    NM_OffsetRect(&r, -menu->scrollX, -menu->scrollY); \
    NM_OffsetRect(&r, menu->view.left, menu->view.top);

/* leaves the menu until NM_InstMentryReturn; status: of PM_CallMentry() */
#define PM_LEAVE \
    if (!status) { \
        T_SubCtrlEnv *env = 0; \
        CTRL_ENV \
        env->menuRunning = 0; \
    }

/* Is an edge of r in the view? vendor: || where && is meant */
#define PM_VISIBLE(r) \
    ((r.left >= menu->view.left && r.left <= menu->view.right) \
     || (r.right >= menu->view.left && r.right <= menu->view.right) \
     || (r.top >= menu->view.top && r.top <= menu->view.bottom) \
     || (r.bottom >= menu->view.top && r.bottom <= menu->view.bottom))

/* inverts an area */
#define PM_INVERT(x, y, w, h) \
    { \
        NM_LONG rop = 0; \
        QRgb brush = 0; \
        rop = NM_SetRasterOperation(dc, 2); \
        brush = NM_SetBrushColor(dc, 0xffffff); \
        NM_FillBox(dc, x, y, w, h); \
        NM_SetBrushColor(dc, brush); \
        NM_SetRasterOperation(dc, rop); \
    }

NM_LONG PM_PopMenu(unsigned char *para, unsigned char *version)
{
    T_SubCtrlEnv *env = 0;
    T_PopMenu *menu = 0;
    T_MSG msg;
    NM_BOOL used = NM_FALSE;
    NM_DWORD addr = 0;
    unsigned char status = 0;

    if (!para)
        return CTRL_FAIL;
    CTRL_ENV
    menu = &env->menu;
    NM_GetCurCmdAddr(&addr);
    if (!env->menuMade || menu->addr != addr) {
        status = PM_CreatePopMenu(menu, para, version);
        if (status)
            return status;
        env->menuMade = 1;
    }
    menu->addr = addr;
    env->menuRunning = 1;
    PM_DrawScreen(menu);
    while (1) {
        CTRL_WAIT(env->menuRunning)
        CTRL_IF_KEY(msg, CTRL_KEY_NO) {
            env->menuRunning = 0;
            env->menuMade = 0;
            continue;
        }
        used = NM_FALSE;
        status = PM_OnKeyDown(menu, &used);
        if (used) {
            NM_GetMessage(&msg);
            continue;
        }
        used = NM_FALSE;
        status = PM_OnMouseClick(menu, &used);
        if (used) {
            NM_GetMessage(&msg);
            continue;
        }
        NM_NeplayerProcess();
    }
    PM_StopSound(menu);
    if (!env->menuMade)
        status = PM_DestroyPopMenu(menu);
    return CTRL_SUCCESS;
}

NM_LONG PM_CreatePopMenu(T_PopMenu *menu, unsigned char *para, unsigned char *version)
{
    unsigned char status = 0;
    NM_LONG id = 0;
    unsigned char *p = 0;
    NM_LONG i = 0;
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_LONG len = 0;
    void *buf = 0;
    T_PopMenuItem *items = 0;
    QFont font;

    PM_CHECK
    if (!para)
        return CTRL_FAIL;
    status = PM_DestroyPopMenu(menu);
    menu->dc = NM_GetDC(NM_GetWindow());
    menu->memDC = NM_CreateCompatibleDCEx(menu->dc, NM_SCREEN_W, NM_SCREEN_H);
    if (!menu->memDC)
        return CTRL_NO_MEMDC;
    font = NM_GetCurFont(menu->memDC);
    NM_SetFontSize(&font, 16);
    menu->logFont = NM_CreateLogFontIndirect(&font);
    NM_SelectFont(menu->memDC, menu->logFont);
    id = NM_GETWORD(para);
    status = NM_GetResourcePtr(NM_RES_4, id, &fp, &offset, (NM_DWORD *)&len);
    if (status)
        return status;
    if (len <= 0)
        return CTRL_SUCCESS;
    buf = NM_Malloc(len);
    if (!buf)
        return CTRL_FAIL;
    memset(buf, 0, len);
    if (NM_ReadNepFile(fp, offset, (unsigned char *)buf, len) != len) {
        NM_SAFE_FREE(buf)
        return CTRL_READ_ERROR;
    }
    p = (unsigned char *)buf;
    menu->count = *p;
    p++;
    menu->flags = *p;
    p += 2;
    menu->font = *p;
    p++;
    menu->textColor = *p;
    p++;
    menu->textColor = NM_GetColorByIndex(menu->textColor);
    menu->bkColor = *p;
    p++;
    menu->bkColor = NM_GetColorByIndex(menu->bkColor);
    menu->soundType = *p;
    p++;
    menu->sound = NM_GETWORD(p);
    p += 2;
    menu->keys = *p;
    p++;
    if (!menu->count) {
        NM_SAFE_FREE(buf)
        return CTRL_SUCCESS;
    }
    menu->items = new T_PopMenuItem[menu->count];
    items = menu->items;
    if (menu->keys == 0) {
        for (i = 0; i < menu->count; i++)
            items[i].key = '1' + i;
    } else if (menu->keys == 1) {
        for (i = 0; i < menu->count; i++)
            items[i].key = '1' + i;
    } else if (menu->keys == 2) {
        for (i = 0; i < menu->count; i++) {
            items[i].key = *p;
            p++;
        }
    } else {
        for (i = 0; i < menu->count; i++)
            items[i].key = -1;
    }
    for (i = 0; i < menu->count; i++) {
        items[i].addr = NM_Get3ByteToDWord(p);
        p += 3;
    }
    for (i = 0; i < menu->count; i++) {
        if (strcmp("V0.99", (char *)version) == 0) {
            items[i].text.left = p[0];
            items[i].text.top = p[1];
            items[i].text.right = p[2];
            items[i].text.bottom = p[3];
            p += 4;
        } else {
            items[i].text.left = NM_GETHLWORD(p);
            items[i].text.top = NM_GETHLWORD(p + 2);
            items[i].text.right = NM_GETHLWORD(p + 4);
            items[i].text.bottom = NM_GETHLWORD(p + 6);
            p += 8;
        }
    }
    for (i = 0; i < menu->count; i++) {
        items[i].picture = NM_GETWORD(p);
        p += 2;
    }
    for (i = 0; i < menu->count; i++) {
        if (strcmp("V0.99", (char *)version) == 0) {
            items[i].image.left = p[0];
            items[i].image.top = p[1];
            p += 2;
        } else {
            items[i].image.left = NM_GETHLWORD(p);
            items[i].image.top = NM_GETHLWORD(p + 2);
            p += 4;
        }
    }
    for (i = 0; i < menu->count; i++) {
        NM_DWORD n = 0;
        n = strlen((char *)p);
        if (n > sizeof(items[i].title) - 1)
            n = sizeof(items[i].title) - 1;
        memset(items[i].title, 0, sizeof(items[i].title));
        memcpy(items[i].title, p, n);
        p += n + 1;             /* vendor: a longer title is not skipped */
    }
    if (menu->soundType == 4 || menu->soundType == 7) {
        menu->mp3 = NM_GetMp3IntHandle();
        status = NM_GetResourcePtr(NM_RES_5, menu->sound, &menu->fp, (NM_LONG *)&menu->soundStart, &menu->soundLen);
        if (status) {
            NM_SAFE_FREE(buf)
            return status;
        }
    }
    for (i = 0; i < menu->count; i++) {
        NM_LONG w = 0;
        NM_LONG h = 0;
        if (items[i].addr == CTRL_NO_ADDR) {
            items[i].line = 1;
            continue;
        }
        items[i].line = 0;
        if (items[i].picture != CTRL_NO_PICTURE) {
            FILE *picFp = 0;
            NM_LONG picOffset = 0;
            NM_LONG picLen = 0;
            unsigned char picStatus = 0;
            w = 0;
            h = 0;
            picStatus = NM_GetResourcePtr(NM_RES_IMAGE, items[i].picture, &picFp, &picOffset,
                                          (NM_DWORD *)&picLen);
            if (!picStatus && picLen > 0) {
                unsigned char *data = 0;
                data = (unsigned char *)NM_Malloc(picLen);
                if (data) {
                    NM_LONG failed = 0;
                    NM_LONG n = 0;
                    n = NM_ReadNepFile(picFp, picOffset, data, picLen);
                    if (n == picLen) {
                        char ext[10] = { 0 };
                        if (NM_GetBitmapExt(data[0], ext)) {
                            failed = NM_LoadBitmapFromMem(menu->memDC, &items[i].bitmap, data + 6, picLen - 6, ext);
                            if (!failed) {
                                w = items[i].bitmap.width();
                                h = items[i].bitmap.height();
                                goto loaded;
                            }
                        }
                    }
                }
                items[i].picture = CTRL_NO_PICTURE;
            loaded:
                NM_SAFE_FREE(data)
            }
        } else {
            items[i].image.left = items[i].text.left;
            items[i].image.top = items[i].text.top;
        }
        items[i].image.right = items[i].image.left + w - 1;
        items[i].image.bottom = items[i].image.top + h - 1;
        items[i].all.left = items[i].text.left;
        items[i].all.right = items[i].text.right;
        items[i].all.top = items[i].text.top;
        items[i].all.bottom = items[i].text.bottom;
        if (items[i].picture != CTRL_NO_PICTURE) {
            items[i].all.left = NM_MIN(items[i].all.left, items[i].image.left);
            items[i].all.top = NM_MIN(items[i].all.top, items[i].image.top);
            items[i].all.right = NM_MAX(items[i].all.right, items[i].image.right);
            items[i].all.bottom = NM_MAX(items[i].all.bottom, items[i].image.bottom);
        }
    }
    NM_SAFE_FREE(buf)
    status = PM_InitPopMenu(menu);
    return CTRL_SUCCESS;
}

NM_LONG PM_DestroyPopMenu(T_PopMenu *menu)
{
    NM_LONG i = 0;

    PM_CHECK
    PM_StopSound(menu);
    for (i = 0; i < menu->count; i++) {
        if (menu->items[i].picture != CTRL_NO_PICTURE)
            NM_UnloadBitmap(&menu->items[i].bitmap);
    }
    delete[] menu->items;
    menu->items = 0;
    if (menu->memDC) {
        NM_DeleteMemDC(menu->memDC);
        menu->memDC = 0;
    }
    if (menu->dc) {
        NM_ReleaseDC(menu->dc);
        menu->dc = 0;
    }
    if (menu->logFont) {
        NM_DestroyLogFont(menu->logFont);
        menu->logFont = 0;
    }
    memset(menu, 0, sizeof(T_PopMenu));
    return CTRL_SUCCESS;
}

NM_LONG PM_OnMsg(QWidget *, NM_LONG message, NM_WPARAM wParam, NM_LPARAM)
{
    T_SubCtrlEnv *env = 0;
    T_PopMenu *menu = 0;

    CTRL_ENV
    if (!env->menuRunning)
        return CTRL_SUCCESS;
    menu = &env->menu;
    switch (message) {
    case NM_MSG_SETCURSOR:
        PM_DrawScreen(menu);
        break;
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_REPLAY_TAG:
        case NM_CMD_PREV_TAG:
        case NM_CMD_NEXT_TAG:
        case 1008:
        case NM_CMD_STOP:
            env->menuRunning = 0;
            env->menuMade = 0;
            break;
        }
        break;
    }
    }
    return CTRL_SUCCESS;
}

NM_LONG PM_DrawScreen(T_PopMenu *menu)
{
    QPainter *dc = 0;
#ifdef __mips__
    QPainter *window = menu->dc;        /* vendor: before the check of menu */
#else
    QPainter *window = menu ? menu->dc : 0;
#endif

    PM_CHECK
    if (menu->memDC)
        dc = menu->memDC;
    else
        dc = window;
    NM_SetBrushColor(dc, 0xffffff);
    NM_FillBox(dc, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    PM_DrawPopMenu(menu, dc);
    if (dc != window)
        NM_BitBlt(dc, menu->view.left, menu->view.top, menu->view.right - menu->view.left + 1,
                  menu->view.bottom - menu->view.top + 1, window, menu->view.left, menu->view.top, 0);
    return CTRL_SUCCESS;
}

NM_LONG PM_DrawPopMenu(T_PopMenu *menu, QPainter *dc)
{
    NM_LONG i = 0;
    NM_LONG left = 0;
    NM_LONG right = 0;
    NM_LONG top = 0;
    NM_LONG bottom = 0;
    T_PopMenuItem *items = 0;

    PM_CHECK
    PM_ITEMS
    if (!dc)
        return CTRL_NO_DC;
    left = menu->view.left;
    right = menu->view.right;
    top = menu->view.top;
    bottom = menu->view.bottom;
    NM_SetBrushColor(dc, menu->bkColor);
    NM_FillBox(dc, left, top, right - left + 1, bottom - top + 1);
    for (i = 0; i < menu->count; i++) {
        NM_RECT text;
        NM_RECT image;
        NM_RECT all;
        text = items[i].text;
        image = items[i].image;
        all = items[i].all;
        PM_TO_SCREEN(text)
        PM_TO_SCREEN(image)
        PM_TO_SCREEN(all)
        if (items[i].line) {
            NM_LONG y = 0;
            left = all.left + 4;
            right = all.right - 4;
            top = all.top;
            bottom = all.bottom;
            y = top + (bottom - top + 1) / 2;
            NM_SetPenColor(dc, 0x808080);
            NM_MoveTo(dc, left, y);
            NM_LineTo(dc, right, y);
            NM_SetPenColor(dc, 0xffffff);
            NM_MoveTo(dc, left, y + 1);
            NM_LineTo(dc, right, y + 1);
        } else {
            if (items[i].picture != CTRL_NO_PICTURE && PM_VISIBLE(image)) {
                left = image.left;
                top = image.top;
                right = image.right;
                bottom = image.bottom;
                NM_FillBoxWithBitmap(dc, left, top, right - left + 1, bottom - top + 1, &items[i].bitmap);
                if (menu->cur == i && (menu->flags & 4))
                    PM_INVERT(left, top, right - left, bottom - top)
            }
            if (PM_VISIBLE(text)) {
                NM_LONG h, fontH;
                NM_RECT r;
                NM_SetTextColor(dc, menu->textColor);
                NM_SetBkColor(dc, menu->textColor);
                h = text.bottom - text.top + 1;
                fontH = NM_GetFontHeight(dc);
                r = text;
                if (h > fontH) {
                    r.top += (h - fontH) / 2;
                    r.bottom = r.top + fontH;
                }
                NM_DrawText(dc, (char *)items[i].title, -1, &r, 0x21);
                if (menu->cur == i && (menu->flags & 2))
                    PM_INVERT(text.left, text.top, text.right - text.left + 1, text.bottom - text.top + 1)
            }
        }
    }
    return CTRL_SUCCESS;
}

NM_LONG PM_OnKeyDown(T_PopMenu *menu, NM_BOOL *used)
{
    NM_LONG i = 0;
    NM_LONG key = -1;
    unsigned char status = 0;
    T_PopMenuItem *items = 0;
    T_MSG msg;

    *used = NM_FALSE;
    PM_CHECK
    PM_ITEMS
    status = NM_PeekMessage(&msg);
    if (status)
        return status;
    if (msg.message != NM_MSG_KEYDOWN && msg.message != NM_MSG_COMMAND)
        return CTRL_SUCCESS;
    if (msg.message == NM_MSG_COMMAND) {
        NM_DWORD cmd = 0;
        NM_DWORD cmdKey = 0;
        cmd = (short)msg.wParam;
        if (NM_Command2Key(cmd, &cmdKey) == 0)
            key = cmdKey;
    } else
        key = msg.wParam;
    if (key == -1)
        return CTRL_SUCCESS;
    if (menu->flags & 1) {
        PM_StopSound(menu);
        if (menu->soundType == 4) {
            if (InitMp3()) {
                mp3_set_volume(NM_GetVolume());
                NM_InitVolume(1);
                menu->playing = 1;
                PlayMp3File(NM_GetFileName(), menu->soundStart, menu->soundLen, NM_GetXORCode());
            }
        } else if (menu->soundType == 7) {
            if (InitPlayWAV() == 0) {
                setVolume(NM_GetVolume());
                NM_InitVolume(2);
                menu->playing = 1;
                /* vendor: the MP3 player, for WAV */
                PlayMp3File(NM_GetFileName(), menu->soundStart, menu->soundLen, NM_GetXORCode());
            }
        }
    }
    if (menu->flags & 1) {
        for (i = 0; i < menu->count; i++) {
            if (items[i].key == key) {
                PM_JumpTo(menu, i);
                PM_DrawScreen(menu);
                status = PM_CallMentry(menu, items[i].addr);
                PM_LEAVE
                *used = NM_TRUE;
                return CTRL_SUCCESS;
            }
        }
    }
    if (key == CTRL_KEY_OK) {
        *used = NM_TRUE;
        if (menu->cur < 0 || menu->cur >= menu->count)
            return CTRL_BAD_INDEX;
        status = PM_CallMentry(menu, items[menu->cur].addr);
        PM_LEAVE
        return CTRL_SUCCESS;
    }
    if (key == CTRL_KEY_UP || key == CTRL_KEY_LEFT || key == CTRL_KEY_DOWN || key == CTRL_KEY_RIGHT) {
        *used = NM_TRUE;
        if (key == CTRL_KEY_UP || key == CTRL_KEY_LEFT) {
            do {
                if (menu->cur > 0)
                    menu->cur--;
                else if (menu->flags & 8)
                    menu->cur = menu->count - 1;
                else
                    return CTRL_SUCCESS;
            } while (items[menu->cur].line);
            PM_JumpTo(menu, menu->cur);
            PM_DrawScreen(menu);
        } else {
            do {
                if (menu->cur < menu->count - 1)
                    menu->cur++;
                else if (menu->flags & 8)
                    menu->cur = 0;
                else
                    return CTRL_SUCCESS;
            } while (items[menu->cur].line);
            PM_JumpTo(menu, menu->cur);
            PM_DrawScreen(menu);
        }
    }
    return CTRL_SUCCESS;
}

NM_LONG PM_OnMouseClick(T_PopMenu *menu, NM_BOOL *used)
{
    unsigned char status = 0;
    NM_LONG i = 0;
    NM_LONG x = 0;
    NM_LONG y = 0;
    T_PopMenuItem *items = 0;
    T_MSG msg;

    *used = NM_FALSE;
    PM_CHECK
    PM_ITEMS
    status = NM_PeekMessage(&msg);
    if (status)
        return status;
    if (msg.message != NM_MSG_LBUTTONDOWN)
        return CTRL_SUCCESS;
    x = CTRL_X(msg.lParam);
    y = CTRL_Y(msg.lParam);
    if (!NM_PtInRect(&menu->view, x, y))
        return CTRL_SUCCESS;
    for (i = 0; i < menu->count; i++) {
        NM_RECT text;
        NM_RECT image;
        text = items[i].text;
        image = items[i].image;
        PM_TO_SCREEN(text)
        PM_TO_SCREEN(image)
        if (NM_PtInRect(&text, x, y) || NM_PtInRect(&image, x, y)) {
            menu->cur = i;
            PM_JumpTo(menu, menu->cur);
            PM_DrawScreen(menu);
            status = PM_CallMentry(menu, items[i].addr);
            PM_LEAVE
            *used = NM_TRUE;
            return CTRL_SUCCESS;
        }
    }
    return CTRL_SUCCESS;
}

/* Scrolls until the entry is in the view. */
NM_LONG PM_JumpTo(T_PopMenu *menu, NM_LONG item)
{
    T_PopMenuItem *items = 0;
    NM_RECT r;

    PM_CHECK
    PM_ITEMS
    if (item < 0 || item >= menu->count)
        return CTRL_BAD_INDEX;
    r = items[item].all;
    PM_TO_SCREEN(r)
    if (r.left < menu->view.left)
        menu->scrollX = 0;
    else if (r.right > menu->view.right)
        menu->scrollX = 0;
    if (r.top < menu->view.top)
        menu->scrollY -= menu->view.top - r.top;
    else if (r.bottom > menu->view.bottom)
        menu->scrollY += r.bottom - menu->view.bottom;
    return CTRL_SUCCESS;
}

NM_LONG PM_CallMentry(T_PopMenu *menu, NM_DWORD addr)
{
    PM_CHECK
    if (addr == CTRL_NO_ADDR)
        return CTRL_NO_ENTRY;
    PM_StopSound(menu);
    return NM_SetCurCmdAddr(addr);
}

NM_LONG PM_StopSound(T_PopMenu *menu)
{
    PM_CHECK
    if (menu->playing) {
        if (menu->soundType == 4) {
            NM_TerminataVolume();
            StopMp3();
            DestroyMp3();
        } else if (menu->soundType == 7) {
            NM_TerminataVolume();
            StopPlayWAV();
            DestroyPlayWAV();
        }
        menu->playing = 0;
    }
    return CTRL_SUCCESS;
}

/* The end of an entry: the menu again. */
NM_LONG PM_MentryEnd()
{
    T_SubCtrlEnv *env = 0;
    T_PopMenu *menu = 0;

    CTRL_ENV
    menu = &env->menu;
    return NM_SetCurCmdAddr(menu->addr);
}

/* Room for the lines, the menu to 0, 0, and it in the middle of the screen. */
NM_LONG PM_InitPopMenu(T_PopMenu *menu)
{
    NM_RECT screen;
    NM_LONG screenW = 0;
    NM_LONG w = 0;
    NM_LONG screenH = 0;
    NM_LONG h = 0;
    NM_RECT all;
    NM_LONG i = 0;
    NM_LONG moved = 0;
    T_PopMenuItem *items = 0;

    PM_CHECK
    PM_ITEMS
    menu->scrollX = 0;
    menu->scrollY = 0;
    menu->maxX = 0;
    menu->maxY = 0;
    menu->cur = 0;
    screen.left = 0;
    screen.top = 0;
    screen.right = NM_SCREEN_W - 1;
    screen.bottom = NM_SCREEN_H - 1;
    moved = 0;
    for (i = 0; i < menu->count; i++) {
        if (!items[i].line) {
            items[i].text.top += moved;
            items[i].text.bottom += moved;
            items[i].image.top += moved;
            items[i].image.bottom += moved;
            items[i].all.top += moved;
            items[i].all.bottom += moved;
        } else {
            if (i == 0)
                items[i].all.top = 0;
            else
                items[i].all.top = items[i - 1].all.bottom + 1;
            items[i].all.bottom = items[i].all.top + 4;
            moved = items[i].all.bottom + 1;    /* vendor: the entries below are already below */
        }
    }
    all.left = 0xfffffff;
    all.top = 0xfffffff;
    all.right = -0xfffffff;
    all.bottom = -0xfffffff;
    for (i = 0; i < menu->count; i++) {
        if (!items[i].line) {
            if (items[i].all.left < all.left)
                all.left = items[i].all.left;
            if (items[i].all.right > all.right)
                all.right = items[i].all.right;
        }
        if (items[i].all.top < all.top)
            all.top = items[i].all.top;
        if (items[i].all.bottom > all.bottom)
            all.bottom = items[i].all.bottom;
    }
    if (all.left) {
        NM_LONG dx = -all.left;
        for (i = 0; i < menu->count; i++) {
            items[i].image.left += dx;
            items[i].image.right += dx;
            items[i].text.left += dx;
            items[i].text.right += dx;
            items[i].all.left += dx;
            items[i].all.right += dx;
        }
        all.left += dx;
        all.right += dx;
    }
    if (all.top) {
        NM_LONG dy = -all.top;
        for (i = 0; i < menu->count; i++) {
            items[i].image.top += dy;
            items[i].image.bottom += dy;
            items[i].text.top += dy;
            items[i].text.bottom += dy;
            items[i].all.top += dy;
            items[i].all.bottom += dy;
        }
        all.top += dy;
        all.bottom += dy;
    }
    screenW = screen.right - screen.left + 1;
    w = all.right - all.left + 1;
    screenH = screen.bottom - screen.top + 1;
    h = all.bottom - all.top + 1;
    if (w < screenW) {
        screen.left = (screenW - w) / 2;
        screen.right = screen.left + w - 1;
    } else {
        w = screenW;
        all.right = all.left + screenW - 1;
    }
    if (h < screenH) {
        screen.top = (screenH - h) / 2;
        screen.bottom = screen.top + h - 1;
    }
    menu->maxX = w - screenW;
    if (menu->maxX < 0)
        menu->maxX = 0;
    menu->maxY = h - screenH;
    if (menu->maxY < 0)
        menu->maxY = 0;
    menu->view = screen;
    for (i = 0; i < menu->count; i++) {
        if (items[i].line) {
            items[i].all.left = 0;
            items[i].all.right = screen.right - screen.left;
        }
    }
    return CTRL_SUCCESS;
}
