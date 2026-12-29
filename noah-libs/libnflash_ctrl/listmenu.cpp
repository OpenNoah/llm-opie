/*
 * listmenu.cpp: a menu in rows and columns with pictures, and if the movie wants with a
 * line to type what is searched. An entry goes to its address, from where
 * NM_InstMentryReturn comes back.
 */
#include <qfont.h>
#include <qobject.h>
#include <qtextcodec.h>
#include <string.h>
#include "ctrl.h"

#define LM_NONE 0xffff

/* ListMenu.flags */
enum {
    LM_INVERT_TEXT = 2,
    LM_INVERT_PICTURE = 4,
    LM_ROUND = 8,               /* from the last entry to the first */
    LM_SEARCH = 16
};

/* the line to type in, a widget of the program */
enum {
    LM_EDIT = 1014,             /* its id, and the message that it is to get the events */
    LM_EDIT_GONE = 1015,
    LM_EDIT_MADE = 1010,
    LM_EDIT_CHANGED = 2154
};

typedef struct {
    NM_DWORD addr : 24;
    NM_DWORD reserved : 24;     /* a second address in the data; not used */
    unsigned char title[31];
    unsigned short picture;
} ListMenuItem;

typedef struct {
    NM_DWORD addr;              /* of the instruction */
    QPainter *dc;
    QPainter *memDC;
    NM_DWORD running : 1;
    unsigned short count;
    unsigned short first;       /* shown */
    unsigned short cur;
    unsigned short last;
    short flags;
    unsigned char rows;
    unsigned char cols;
    unsigned char gap;          /* between rows */
    unsigned char soundType;    /* these two not used */
    unsigned short sound;
    ListMenuItem **items;
} ListMenu;

static ListMenu *g_listMenu;

#define LM_FLAG(flag) ((unsigned short)g_listMenu->flags & (flag))

/* the row of the current entry becomes the last one shown */
#define LM_SCROLL_DOWN \
    g_listMenu->first = g_listMenu->cur - g_listMenu->cur % g_listMenu->cols; \
    for (i = 1; i < g_listMenu->rows && g_listMenu->first >= g_listMenu->cols; i++) \
        g_listMenu->first -= g_listMenu->cols;

/* what the rows are drawn in */
#define LM_AREA(rc) \
    if (LM_FLAG(LM_SEARCH)) \
        NM_SetRect(&rc, 1, rowH + 1, NM_SCREEN_W - 1, NM_SCREEN_H - 1); \
    else \
        NM_SetRect(&rc, 1, 1, NM_SCREEN_W - 1, NM_SCREEN_H - 1);

static void goToText(const unsigned char *text);
static void closeListMenu();
static unsigned short itemAt(QPainter *dc, unsigned short x, unsigned short y);
static void goDown();
static void goUp();
static void goRight();
static void goLeft();
static NM_LONG showListMenu();
static void drawItems(QPainter *dc);
static void showSearch(QPainter *dc);
static NM_LONG openListMenu(unsigned short id);

NM_LONG NM_OnMsg_ListMenu(QWidget *, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short unused = 0;

    if (!g_listMenu || !g_listMenu->running)
        return CTRL_SUCCESS;
    switch (message) {
    case NM_MSG_SETCURSOR:
        drawItems(g_listMenu->memDC);
        break;
    case NM_MSG_KEYDOWN: {
        NM_LONG key = wParam;
        switch (key) {
        case CTRL_KEY_LEFT:
            goLeft();
            break;
        case CTRL_KEY_RIGHT:
            goRight();
            break;
        case CTRL_KEY_UP:
            goUp();
            break;
        case CTRL_KEY_DOWN:
            goDown();
            break;
        case CTRL_KEY_NO:
            g_listMenu->running = 0;
            break;
        }
    }                           /* vendor: goes on below */
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        NM_LONG code = CTRL_Y(wParam);
        switch (cmd) {
        case 1008:
        case NM_CMD_STOP:
            g_listMenu->running = 0;
            break;
        case LM_EDIT:
            if (code == LM_EDIT_CHANGED) {
                QWidget *edit = (QWidget *)lParam;
                char text[32];
                NM_GetWindowText(edit, text, sizeof(text) - 1);
                goToText((unsigned char *)text);
            }
            break;
        }
        break;
    }
    }
    return CTRL_SUCCESS;
}

/* Makes the first entry that begins with text (or is the beginning of it) the current one. */
static void goToText(const unsigned char *text)
{
    unsigned short i;
    unsigned short found = LM_NONE;
    NM_DWORD len = 0;

    for (i = 0; i < g_listMenu->count; i++) {
        len = NM_MIN(strlen((char *)text), strlen((char *)g_listMenu->items[i]->title));
        if (memcmp(text, g_listMenu->items[i]->title, len) == 0) {
            found = i;
            break;
        }
    }
    if (found != LM_NONE) {
        if (found == g_listMenu->cur) {
            return;
            return;             /* vendor: something never reached */
        }
        g_listMenu->cur = found;
        if (g_listMenu->cur < g_listMenu->first)
            g_listMenu->first = g_listMenu->cur - g_listMenu->cur % g_listMenu->cols;
        else if (g_listMenu->cur > g_listMenu->last) {
            LM_SCROLL_DOWN
        }
        drawItems(g_listMenu->memDC);
    }
}

/* leaves the menu with its line to type in */
#define LM_LEAVE \
    if (edit) { \
        edit->close(); \
        NM_ClearScreen(); \
    } \
    g_listMenu->running = 0;

NM_LONG SC_ListMenu(unsigned char *para)
{
    unsigned short item = 0;
    QWidget *edit = 0;

    if (!g_listMenu && openListMenu(NM_GETWORD(para)))
        return CTRL_NO_MENU;
    NM_GetCurCmdAddr(&g_listMenu->addr);
    g_listMenu->running = 1;
    showListMenu();
    edit = NM_GetDlgItem(NM_GetWindow(), LM_EDIT);
    while (g_listMenu->running) {
        T_MSG msg;
        msg.message = NM_MSG_KEYDOWN;
        msg.wParam = CTRL_KEY_OK;
        if (!NM_PeekAndGetMsg(&msg) && !NM_SetCurCmdAddr(g_listMenu->items[g_listMenu->cur]->addr)) {
            LM_LEAVE
            return CTRL_SUCCESS;
        }
        msg.message = NM_MSG_LBUTTONUP;
        msg.wParam = 0;
        if (!NM_PeekAndGetMsg(&msg)
            && (item = itemAt(g_listMenu->memDC, CTRL_X(msg.lParam), CTRL_Y(msg.lParam))) != LM_NONE
            && !NM_SetCurCmdAddr(g_listMenu->items[item]->addr)) {
            LM_LEAVE
            g_listMenu->cur = item;
            return CTRL_SUCCESS;
        }
        msg.message = NM_MSG_KEYDOWN;
        msg.wParam = CTRL_KEY_NO;
        if (NM_PeekAndGetMsg(&msg) == 0)
            g_listMenu->running = 0;
        NM_NeplayerProcess();
    }
    closeListMenu();
    NM_ClearScreen();
    return CTRL_SUCCESS;
}

static void closeListMenu()
{
    short i;
    QWidget *edit;

    edit = NM_GetDlgItem(NM_GetWindow(), LM_EDIT);
    if (edit) {
        NM_DestroyWindow(edit);
        NM_SendMessage(NM_GetWindow(), LM_EDIT_GONE, (NM_WPARAM)edit, 0);
    }
    for (i = 0; i < g_listMenu->count; i++)
        NM_Free(g_listMenu->items[i]);
    NM_Free(g_listMenu->items);
    NM_DeleteMemDC(g_listMenu->memDC);
    NM_ReleaseDC(g_listMenu->dc);
    NM_Free(g_listMenu);
    g_listMenu = 0;
}

static unsigned short itemAt(QPainter *dc, unsigned short x, unsigned short y)
{
    unsigned short rowH = NM_GetFontHeight(dc);
    unsigned short colW = 0;
    NM_RECT rc = { 0, 0, 0, 0 };
    NM_RECT r = { 0, 0, 0, 0 };
    unsigned short i = 0;
    unsigned short left = 0;
    unsigned short top = 0;

    LM_AREA(rc)
    colW = (rc.right - rc.left + 1) / g_listMenu->cols;
    left = rc.left;
    top = rc.top;
    for (i = g_listMenu->first; i <= g_listMenu->last; i++) {
        if (top + rowH > rc.bottom)
            break;
        NM_SetRect(&r, left, top, left + colW - 5, top + rowH + g_listMenu->gap);
        if (NM_PtInRect(&r, x, y))
            return i;
        left += colW;
        if (g_listMenu->cols - 1 == i % g_listMenu->cols) {
            left = rc.left;
            top += rowH + g_listMenu->gap;
        }
    }
    return LM_NONE;
}

static void goDown()
{
    if (g_listMenu->cur + g_listMenu->cols >= g_listMenu->count && !(LM_FLAG(LM_ROUND)))
        return;
    else
        g_listMenu->cur += g_listMenu->cols;
    if (g_listMenu->cur >= g_listMenu->count)
        g_listMenu->cur = g_listMenu->cur % g_listMenu->cols;
    if (g_listMenu->cur < g_listMenu->first)
        g_listMenu->first = g_listMenu->cur - g_listMenu->cur % g_listMenu->cols;
    else if (g_listMenu->cur > g_listMenu->last)
        g_listMenu->first += g_listMenu->cols;
    drawItems(g_listMenu->memDC);
}

static void goUp()
{
    unsigned short i;

    if (g_listMenu->cur < g_listMenu->cols && !(LM_FLAG(LM_ROUND)))
        return;
    else if (g_listMenu->cur < g_listMenu->cols) {
        g_listMenu->cur += g_listMenu->count / g_listMenu->cols * g_listMenu->cols;
        if (g_listMenu->cur >= g_listMenu->count)
            g_listMenu->cur = g_listMenu->count - 1;
    } else
        g_listMenu->cur -= g_listMenu->cols;
    if (g_listMenu->cur < g_listMenu->first)
        g_listMenu->first -= g_listMenu->cols;
    else if (g_listMenu->cur > g_listMenu->last) {
        LM_SCROLL_DOWN
    }
    drawItems(g_listMenu->memDC);
}

static void goRight()
{
    if (g_listMenu->cur + 1 >= g_listMenu->count && !(LM_FLAG(LM_ROUND)))
        return;
    else
        g_listMenu->cur = (g_listMenu->cur + 1) % g_listMenu->count;
    if (g_listMenu->cur < g_listMenu->first)
        g_listMenu->first = g_listMenu->cur;
    else if (g_listMenu->cur > g_listMenu->last)
        g_listMenu->first += g_listMenu->cols;
    drawItems(g_listMenu->memDC);
}

static void goLeft()
{
    unsigned short i;

    if (!g_listMenu->cur && !(LM_FLAG(LM_ROUND)))
        return;
    else
        g_listMenu->cur = (g_listMenu->cur + g_listMenu->count - 1) % g_listMenu->count;
    if (g_listMenu->cur < g_listMenu->first)
        g_listMenu->first -= g_listMenu->cols;
    else if (g_listMenu->cur > g_listMenu->last) {
        LM_SCROLL_DOWN
    }
    drawItems(g_listMenu->memDC);
}

static NM_LONG showListMenu()
{
    NM_FillBox(g_listMenu->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    if (LM_FLAG(LM_SEARCH))
        showSearch(g_listMenu->memDC);
    drawItems(g_listMenu->memDC);
    return 1;
}

static void drawItems(QPainter *dc)
{
    unsigned short rowH = NM_GetFontHeight(dc);
    unsigned short colW = 0;
    NM_RECT rc = { 0, 0, 0, 0 };
    QPixmap picture;
    NM_RECT r = { 0, 0, 0, 0 };
    unsigned short left = 0;
    unsigned short top = 0;
    NM_LONG rop = 0;
    QRgb brush = 0;
    unsigned char i;

    LM_AREA(rc)
    colW = (rc.right - rc.left + 1) / g_listMenu->cols;
    left = rc.left;
    top = rc.top;
    NM_FillBox(g_listMenu->memDC, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top);
    g_listMenu->last = g_listMenu->first;
    rop = NM_SetRasterOperation(dc, 2);
    brush = NM_SetBrushColor(dc, 0xffffff);
    for (i = 0; g_listMenu->last < g_listMenu->count; i++) {
        if (top + rowH > rc.bottom)
            break;
        if ((g_listMenu->flags & 0xffff) == LM_NONE)       /* vendor: the picture's number is meant */
            NM_SetRect(&r, left, top, left + colW - 5, top + rowH);
        else {
            NM_GetImageByID(g_listMenu->items[g_listMenu->last]->picture, &picture);
            NM_FillBoxWithBitmapPart(dc, left, top, rowH < picture.width() ? rowH : picture.width(),
                                     rowH < picture.height() ? rowH : picture.height(), &picture, 0, 0, 0, 0);
            if (g_listMenu->last == g_listMenu->cur && (LM_FLAG(LM_INVERT_PICTURE)))
                NM_FillBox(dc, left, top, rowH, rowH);
            NM_SetRect(&r, left + rowH, top, left + colW - 5, top + rowH);
        }
        NM_DrawText(dc, (char *)g_listMenu->items[g_listMenu->last]->title, -1, &r, 0x10);
        if (g_listMenu->last == g_listMenu->cur && (LM_FLAG(LM_INVERT_TEXT)))
            NM_FillBox(dc, r.left, r.top, r.right - r.left, r.bottom - r.top);
        left += colW;
        if (g_listMenu->cols - 1 == i % g_listMenu->cols) {
            left = rc.left;
            top += rowH + g_listMenu->gap;
        }
        if (g_listMenu->last + 1 >= g_listMenu->count || top + rowH > rc.bottom)
            break;
        g_listMenu->last++;
    }
    NM_SetBrushColor(dc, brush);
    NM_SetRasterOperation(dc, rop);
    NM_BitBlt(g_listMenu->memDC, 0, 0, 0, 0, g_listMenu->dc, 0, 0, 0);
}

static void showSearch(QPainter *dc)
{
    unsigned char text[30];
    NM_LONG w = 0;
    NM_RECT rc = { 0 };
    QWidget *edit;

    rc.left = 1;
    rc.top = 1;
    rc.right = NM_SCREEN_W - 1;
    rc.bottom = NM_GetFontHeight(dc);
    edit = NM_GetDlgItem(NM_GetWindow(), LM_EDIT);
    CTRL_TR(text, "search")
    NM_DrawText(dc, (char *)text, -1, &rc, 0x10);
    NM_GetTextWidth(dc, text, strlen((char *)text), &w, 0);
    if (!edit) {
        edit = NM_CreateWindowEx("iacmedit", "", NM_WINDOW_SHOW, 0, LM_EDIT, rc.left + w, rc.top, 315 - w,
                                 NM_GetFontHeight(dc) + 2, NM_GetWindow(), 0);
        NM_SendMessage(NM_GetWindow(), LM_EDIT_MADE, (NM_WPARAM)edit, 0);
    }
    edit->show();
    NM_SendMessage(NM_GetWindow(), LM_EDIT, (NM_WPARAM)edit, 0);
}

/* The data: number of entries, flags, font size, colours of the text and the background,
 * columns, gap, sound; then of all entries the address, the picture, a second address and the
 * title. Returns 0 or an error. */
static NM_LONG openListMenu(unsigned short id)
{
    unsigned char status = 0;
    unsigned short i = 0;
    unsigned char *p = 0;
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_LONG len = 0;
    QFont font;
    unsigned short fontH = 0;

    g_listMenu = (ListMenu *)NM_Malloc(sizeof(ListMenu));
    memset(g_listMenu, 0, sizeof(ListMenu));
    g_listMenu->dc = NM_GetDC(NM_GetWindow());
    g_listMenu->memDC = NM_CreateCompatibleDCEx(g_listMenu->dc, NM_SCREEN_W, NM_SCREEN_H);
    if (!g_listMenu->memDC)
        return CTRL_NO_MEMDC;
    NM_SetBrushColor(g_listMenu->memDC, 0xffffff);
    NM_FillBox(g_listMenu->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    status = NM_GetResourcePtr(NM_RES_4, id, &fp, &offset, (NM_DWORD *)&len);
    if (status)
        return status;
    p = (unsigned char *)NM_Malloc(len);        /* vendor: never freed */
    memset(p, 0, len);
    if (NM_ReadNepFile(fp, offset, p, len) != len) {
        NM_SAFE_FREE(p)
        return CTRL_BAD_STACK;
    }
    g_listMenu->count = NM_GETWORD(p);
    p += 2;
    memcpy(&g_listMenu->flags, p, 2);
    p += 2;
    font = NM_GetCurFont(g_listMenu->memDC);
    NM_SetFontSize(&font, *p++);
    NM_SelectFont(g_listMenu->memDC, &font);
    NM_SetTextColor(g_listMenu->memDC, NM_GetColorByIndex(*p++));
    NM_SetBkColor(g_listMenu->memDC, NM_GetColorByIndex(*p));
    NM_SetBrushColor(g_listMenu->memDC, NM_GetColorByIndex(*p++));
    g_listMenu->cols = *p;
    p++;
    g_listMenu->gap = *p;
    p++;
    g_listMenu->soundType = *p;
    p++;
    g_listMenu->sound = NM_GETWORD(p);
    p += 2;
    g_listMenu->items = (ListMenuItem **)NM_Malloc(g_listMenu->count * sizeof(ListMenuItem *));
    memset(g_listMenu->items, 0, g_listMenu->count * sizeof(ListMenuItem *));
    for (i = 0; i < g_listMenu->count; i++) {
        g_listMenu->items[i] = (ListMenuItem *)NM_Malloc(sizeof(ListMenuItem));
        memset(g_listMenu->items[i], 0, sizeof(ListMenuItem));
    }
    for (i = 0; i < g_listMenu->count; i++) {
        g_listMenu->items[i]->addr = NM_Get3ByteToDWord(p);
        p += 3;
    }
    for (i = 0; i < g_listMenu->count; i++) {
        g_listMenu->items[i]->picture = NM_GETWORD(p);
        p += 2;
    }
    for (i = 0; i < g_listMenu->count; i++) {
        g_listMenu->items[i]->reserved = NM_Get3ByteToDWord(p);
        p += 3;
    }
    for (i = 0; i < g_listMenu->count; i++) {
#ifdef __mips__
        strcpy((char *)g_listMenu->items[i]->title, (char *)p);        /* vendor: 31 bytes, not checked */
#else
        strncat((char *)g_listMenu->items[i]->title, (char *)p, sizeof(g_listMenu->items[i]->title) - 1);
#endif
        p += strlen((char *)p) + 1;
    }
    fontH = NM_GetFontHeight(g_listMenu->memDC);
    if (LM_FLAG(LM_SEARCH))
        g_listMenu->rows = (NM_SCREEN_H - fontH) / (fontH + g_listMenu->gap);
    else
        g_listMenu->rows = NM_SCREEN_H / (fontH + g_listMenu->gap);
    return CTRL_SUCCESS;
}

NM_LONG SC_ReturnListMenu()
{
    if (!g_listMenu)
        return CTRL_NO_MENU;
    return NM_SetCurCmdAddr(g_listMenu->addr);
}
