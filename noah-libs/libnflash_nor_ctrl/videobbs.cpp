/*
 * videobbs.cpp: a video with its sentences: at the left the video and a list of the
 * sentences below it, at the right the text of the one being spoken.
 *
 * The resource with the texts: 0c 10, the number of sentences, one byte; then for each
 * 0c 12, hours, minutes and seconds (one byte each, when the sentence begins), 3 bytes
 * length of the title and what is around it, 0c, the title, 0c 13 0c, the text, 0c 15 0c.
 */
#include <qevent.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qscrollbar.h>
#include <qstring.h>
#include <string.h>
#include "norctrl.h"

typedef struct {
    NM_DWORD start;             /* seconds */
    NM_DWORD titleOffset;       /* in the resource */
    NM_DWORD textOffset;
    unsigned short textLen;
    T_RowInfo *title;
} VideoItem;

struct videoBBS {
    FILE *fp;
    NM_LONG offset;
    NM_DWORD len;
    QPainter *memDC;            /* the list of titles, NOR_TITLES_W wide */
    NM_LONG running;
    NM_LONG id;                 /* of the video */
    NM_LONG status;             /* 0 at the end, 1 playing, 2 paused */
    NM_SEMAPHORE sem;
    unsigned char type;
    unsigned short reserved;
    unsigned char count;        /* sentences */
    unsigned char shown;        /* titles in the list */
    unsigned char top;          /* the first of them */
    unsigned char cur;
    NM_RECT rects[10];          /* of the titles shown; vendor: the number is not checked */
    VideoItem **items;
    T_RowInfo **texts;          /* made when first shown */
    T_RowInfo *first;           /* the rows of the text shown */
    T_RowInfo *last;
    QScrollBar *hbar;
    QScrollBar *vbar;
    QButton *play;
    QButton *stop;
    QButton *previous;
    QButton *next;
};

#define NOR_LIST_Y 132
#define NOR_LIST_W 128
#define NOR_LIST_H 91
#define NOR_TITLES_W 640
#define NOR_TEXT_X 144
#define NOR_TEXT_W 175
#define NOR_HSTEP 12            /* pixels for one step of the horizontal bar */

#define NOR_PIC(name) QPixmap(QString("/opt/QtPalmtop/pics/np1000/neplayer/videobbs/" name ".png"))

/* messages of the program: calls a function at the events of a widget, or no longer */
#define NOR_MSG_ADD_HANDLER 1014
#define NOR_MSG_REMOVE_HANDLER 1015
typedef NM_LONG (*NOR_HANDLER)(QEvent *);

static videoBBS *g_bbs;

void changButtonStatus(videoBBS *);

static unsigned char showTitles(unsigned short top);
static void showText();
static NM_LONG onPlay(QEvent *e);
static NM_LONG onStop(QEvent *e);
static NM_LONG onPrevious(QEvent *e);
static NM_LONG onNext(QEvent *e);
static NM_LONG onVBar(QEvent *e);

#define NOR_WINDOW_DC(dc) \
    QPainter dc(NM_GetWindow()); \
    dc.setBackgroundColor(QColor(0xffffff));

/* The text of the current sentence, and the video goes there. */
#define NOR_SHOW_TEXT \
    g_bbs->first = g_bbs->texts[g_bbs->cur]; \
    showText();
#define NOR_GO_TO_TEXT \
    NOR_SHOW_TEXT \
    Set3GPPos(g_bbs->items[g_bbs->cur]->start * 10); \
    Pause3GPMedia(); \
    Continue3GPMediaPlay();

/* vendor: never ends if there is a byte 0c that does not begin the mark */
#ifdef __mips__
#define NOR_FIND(mark, n) \
    while (memcmp(p, mark, n)) { \
        while (*p != mark[0]) \
            p++; \
    }
#else
#define NOR_FIND(mark, n) \
    while (memcmp(p, mark, n)) \
        p++;
#endif

#define NOR_BAR(bar, x, y, w, h, dir) \
    bar = new QScrollBar(window); \
    bar->setGeometry(x, y, w, h); \
    bar->setOrientation(dir);
#define NOR_BUTTON(button, x, name, handler) \
    button = new QPushButton(window); \
    button->setGeometry(x, 113, 30, 18); \
    button->setPixmap(NOR_PIC(name)); \
    button->show(); \
    NM_SendMessage(window, NOR_MSG_ADD_HANDLER, (NM_WPARAM)button, (NM_LPARAM)handler);

/* After g_bbs->cur has changed: the list, if the title is not in it. */
#define NOR_SCROLL_IF(outside) \
    if (outside) { \
        g_bbs->top = g_bbs->cur; \
        g_bbs->vbar->setValue(g_bbs->top); \
    } \
    showTitles(g_bbs->top);

#define NOR_FREE_ROWS(rows) \
    row = rows; \
    while (row) { \
        next = row->next; \
        freeRtRow(row); \
        row = next; \
    }

#define NOR_REMOVE_HANDLER(w, handler) \
    NM_SendMessage(NM_GetWindow(), NOR_MSG_REMOVE_HANDLER, (NM_WPARAM)g_bbs->w, (NM_LPARAM)handler);

/* The text from the row that move gives */
#define NOR_MOVE(move, size) \
    row = move(g_bbs->first, g_bbs->last, size); \
    if (row) { \
        g_bbs->first = row; \
        showText(); \
    } \
    break;

static NM_LONG closeBBS();
static void onTouch(unsigned short x, unsigned short y);
static unsigned char openBBS(unsigned char *para);
static NM_LONG createWidgets();
static NM_LONG playVideo(NM_LONG id);
static unsigned char readItems();
static NM_LONG onHBar(QEvent *e);
static void scrollTitles(unsigned short x);

extern "C" NM_LONG NM_OnMsg_VBBS(QWidget *, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_RowInfo *row = 0;

    if (!g_bbs)
        return NOR_SUCCESS;
    switch (message) {
    case NM_MSG_SETCURSOR:
        showTitles(g_bbs->top);
        showText();
        break;
    case NM_MSG_KEYDOWN: {
        NM_LONG key = wParam;
        switch (key) {
        case 142:
            Stop3GPMedia();
            g_bbs->running = 0;
            break;
        case 130:
            NOR_MOVE(backwardRow, NM_SCREEN_H)
        case 131:
            NOR_MOVE(forwardRow, NM_SCREEN_H)
        case 128:
            NOR_MOVE(leftMove, NOR_TEXT_W)
        case 129:
            NOR_MOVE(rightMove, NOR_TEXT_W)
        }
    }                           /* vendor: goes on as if the screen were touched */
    case NM_MSG_LBUTTONUP: {
        unsigned short x = (short)lParam;
        unsigned short y = lParam >> 16;
        onTouch(x, y);
        changButtonStatus(g_bbs);
        break;
    }
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case 1003:
            NOR_MOVE(backwardPage, NM_SCREEN_H)
        case 1004:
            NOR_MOVE(forwardPage, NM_SCREEN_H)
        case NM_CMD_PAUSE:
            if (g_bbs->status == 1) {
                Pause3GPMedia();
                g_bbs->status = 2;
                g_bbs->play->setPixmap(NOR_PIC("play"));
            }
            break;
        case NM_CMD_CONTINUE:
            if (g_bbs->status == 2) {
                Continue3GPMediaPlay();
                g_bbs->status = 1;
                g_bbs->play->setPixmap(NOR_PIC("pause"));
            }
            break;
        case NM_CMD_PREV_TAG:
            QuickBackword3GP();
            break;
        case NM_CMD_NEXT_TAG:
            QuickForword3GP();
            break;
        }
        break;
    }
    }
#ifndef __mips__
    return NOR_SUCCESS;
#endif
}

NM_LONG NM_VedioBBS(unsigned char *para)
{
    NM_DWORD pos = 0;

    if (openBBS(para) != 0)
        return NOR_BAD_DATA;
    g_bbs->running = 1;
    while (g_bbs->running) {
        NM_NeplayerProcess();
        if (Is3GPOnIdle() != 0) {
            if (g_bbs->status) {
                g_bbs->status = 0;
                g_bbs->play->setPixmap(NOR_PIC("play"));
            }
            continue;
        }
        NM_Semaphore_Get(g_bbs->sem);
        if ((pos = Get3GPPosition()) == (NM_DWORD)-1) {
            NM_Semaphore_Release(g_bbs->sem, 1, 0);
            continue;
        }
        pos /= 10;
        if (g_bbs->cur < g_bbs->count - 1 && pos > g_bbs->items[g_bbs->cur + 1]->start) {
            g_bbs->cur++;
            NOR_SCROLL_IF(g_bbs->cur >= g_bbs->top + g_bbs->shown)
            NOR_SHOW_TEXT
            changButtonStatus(g_bbs);
        }
        NM_Semaphore_Release(g_bbs->sem, 1, 0);
    }
    closeBBS();
    NM_ClearScreen();
    return NOR_SUCCESS;
}

static NM_LONG closeBBS()
{
    T_RowInfo *row = 0;
    T_RowInfo *next;
    NM_LONG i;

    NM_Semaphore_Close(g_bbs->sem);
    for (i = 0; i < g_bbs->count; i++) {
        NOR_FREE_ROWS(g_bbs->texts[i])
        NOR_FREE_ROWS(g_bbs->items[i] ? g_bbs->items[i]->title : 0)
        NM_Free(g_bbs->items[i]);
    }
    NM_DeleteMemDC(g_bbs->memDC);
    NM_Free(g_bbs->items);
    NM_Free(g_bbs->texts);
    NOR_REMOVE_HANDLER(vbar, onVBar)
    NOR_REMOVE_HANDLER(hbar, onHBar)
    NOR_REMOVE_HANDLER(play, onPlay)
    NOR_REMOVE_HANDLER(stop, onStop)
    NOR_REMOVE_HANDLER(previous, onPrevious)
    NOR_REMOVE_HANDLER(next, onNext)
    delete g_bbs->hbar;
    delete g_bbs->vbar;
    delete g_bbs->play;
    delete g_bbs->stop;
    delete g_bbs->previous;
    delete g_bbs->next;
    NM_Free(g_bbs);
    g_bbs = 0;
    return NOR_SUCCESS;
}

/* The user has touched the screen: another title? */
static void onTouch(unsigned short x, unsigned short y)
{
    short px = x;
    short py = y - NOR_LIST_Y;
    unsigned short i;
    unsigned char n = 0;
    unsigned short barX = 0, widest = 0;
    NM_LONG rop;
    NM_DWORD color;
    NM_RECT *old, *r;

#ifdef NOAH_HOST_PORT
    if (y < NOR_LIST_Y)         /* py would be a large number */
        return;
#endif
    for (i = 0; i < g_bbs->shown; i++) {
        if (px < NOR_LIST_W && py >= g_bbs->rects[i].top && py < g_bbs->rects[i].bottom)
            break;
    }
    n = i;
    if (n >= g_bbs->shown || n == g_bbs->cur - g_bbs->top)
        return;
    barX = g_bbs->hbar->value() * NOR_HSTEP;
    i = 0;
    widest = 0;
#ifdef __mips__
    while (g_bbs->rects[i].right > 0) {
#else
    while (i < 10 && g_bbs->rects[i].right > 0) {
#endif
        if (g_bbs->rects[i].right - g_bbs->rects[i].left > widest)
            widest = g_bbs->rects[i].right - g_bbs->rects[i].left;
        i++;
    }
    old = &g_bbs->rects[g_bbs->cur - g_bbs->top];
    r = &g_bbs->rects[n];
    rop = NM_SetRasterOperation(g_bbs->memDC, 2);
    color = NM_SetBrushColor(g_bbs->memDC, 0xffffff);
    NM_FillBox(g_bbs->memDC, old->left, old->top, widest, old->bottom - old->top);
    NM_FillBox(g_bbs->memDC, r->left, r->top, widest, r->bottom - r->top);
    NM_SetBrushColor(g_bbs->memDC, color);
    NM_SetRasterOperation(g_bbs->memDC, rop);
    NOR_WINDOW_DC(dc)
    NM_BitBlt(g_bbs->memDC, barX, 0, NOR_LIST_W, NOR_LIST_H, &dc, 0, NOR_LIST_Y, 0);
    g_bbs->cur = g_bbs->top + n;
    NOR_GO_TO_TEXT
}

static NM_LONG onVBar(QEvent *e)
{
    switch (e->type()) {
    default:
        return 0;
    case QEvent::MouseButtonRelease:
        break;
    }
    NM_Semaphore_Get(g_bbs->sem);
    if (g_bbs->vbar->value() != g_bbs->top) {
        NM_LONG old = g_bbs->cur;

        showTitles(g_bbs->vbar->value());
        if (g_bbs->cur != old) {
            NOR_GO_TO_TEXT
        }
    }
    changButtonStatus(g_bbs);
    NM_Semaphore_Release(g_bbs->sem, 1, 0);
    return 0;
}

static NM_LONG onPlay(QEvent *e)
{
    switch (e->type()) {
    default:
        return 0;
    case QEvent::MouseButtonRelease:
        break;
    }
    NM_Semaphore_Get(g_bbs->sem);
    if (Is3GPOnIdle() != 0) {
        playVideo(g_bbs->id);
        if (g_bbs->cur) {
            g_bbs->cur = 0;
            g_bbs->vbar->setValue(0);
            showTitles(0);
            NOR_SHOW_TEXT
        }
        g_bbs->status = 1;
        changButtonStatus(g_bbs);
    } else if (g_bbs->status == 2) {
        Continue3GPMediaPlay();
        g_bbs->status = 1;
    } else {
        Pause3GPMedia();
        g_bbs->status = 2;
    }
    if (g_bbs->status == 1)
        g_bbs->play->setPixmap(NOR_PIC("pause"));
    else
        g_bbs->play->setPixmap(NOR_PIC("play"));
    NM_Semaphore_Release(g_bbs->sem, 1, 0);
    return 1;
}

static NM_LONG onPrevious(QEvent *e)
{
    switch (e->type()) {
    default:
        return 0;
    case QEvent::MouseButtonRelease:
        break;
    }
    NM_Semaphore_Get(g_bbs->sem);
    if (g_bbs->cur) {
        g_bbs->cur--;
        NOR_SCROLL_IF(g_bbs->cur < g_bbs->top)
        NOR_GO_TO_TEXT
    }
    changButtonStatus(g_bbs);
    NM_Semaphore_Release(g_bbs->sem, 1, 0);
    return 1;
}

static NM_LONG onNext(QEvent *e)
{
    switch (e->type()) {
    default:
        return 0;
    case QEvent::MouseButtonRelease:
        break;
    }
    NM_Semaphore_Get(g_bbs->sem);
    if (g_bbs->cur < g_bbs->count - 1) {
        g_bbs->cur++;
        NOR_SCROLL_IF(g_bbs->cur >= g_bbs->top + g_bbs->shown)
        NOR_GO_TO_TEXT
    }
    changButtonStatus(g_bbs);
    NM_Semaphore_Release(g_bbs->sem, 1, 0);
    return 1;
}

static unsigned char openBBS(unsigned char *para)
{
    g_bbs = (videoBBS *)NM_Malloc(sizeof(videoBBS));
    memset(g_bbs, 0, sizeof(videoBBS));
    if (NM_Semaphore_Create(&g_bbs->sem, 1, 1) != 0) {
        NM_Free(g_bbs);
        g_bbs = 0;
        return NOR_BAD_DATA;
    }
    g_bbs->id = NM_GETWORD(para);
    g_bbs->type = para[2];
    g_bbs->reserved = NM_Get4ByteToDWord(para + 5);
    if (NM_GetResourcePtr(NM_RES_4, NM_GETWORD(para + 3), &g_bbs->fp, &g_bbs->offset, &g_bbs->len) != 0)
        return NOR_BAD_DATA;
    createWidgets();
    readItems();
    g_bbs->vbar->setRange(0, g_bbs->count - 1);
    g_bbs->hbar->setMinValue(0);
    showTitles(0);
    g_bbs->first = g_bbs->texts[0];
    showText();
    playVideo(g_bbs->id);
    g_bbs->status = 1;
    g_bbs->play->setPixmap(NOR_PIC("pause"));
    changButtonStatus(g_bbs);
    return NOR_SUCCESS;
}

/* The text of the current sentence from g_bbs->first on */
static void showText()
{
    VideoItem *item = g_bbs->items[g_bbs->cur];
    unsigned short w = 0, h = 0;
    NM_RECT rc = { 0, 0, 0, 0 };
    unsigned short left, top;
    unsigned char *text = 0;
    NM_DWORD len;
    NM_DWORD done;
    unsigned char status = 0;
    NM_LONG width = 0;
    QPainter *memDC;
    T_RowInfo *p = 0;

    NOR_WINDOW_DC(dc)
    memDC = NM_CreateCompatibleDCEx(&dc, NOR_TEXT_W, NM_SCREEN_H);
    if (!memDC)
        return;
    NM_SetBrushColor(memDC, 0xffffff);
    NM_FillBox(memDC, 0, 0, NOR_TEXT_W, NM_SCREEN_H);
    if (NM_FileSeek(g_bbs->fp, g_bbs->offset + item->textOffset, SEEK_SET) != 0) {
        NM_DeleteCompatibleDC(memDC);
        return;
    }
    len = item->textLen;
    text = (unsigned char *)NM_Malloc(len + 1);
    if (NM_FileRead(text, len, 1, g_bbs->fp) != len) {
        NM_Free(text);
        return;                 /* vendor: memDC stays */
    }
    text[len] = 0;
    if (!g_bbs->texts[g_bbs->cur]) {
        T_RowInfo *row = 0;
        NM_LONG fit;

        done = 0;
        while (done < len) {
            width = NOR_TEXT_W - 1;
            status = NM_RichText_Typeset(memDC, width, text + done, len - done, 1, &row, &fit);
            if (status)
                break;
            done += fit;
            if (!g_bbs->texts[g_bbs->cur]) {
                g_bbs->texts[g_bbs->cur] = row;
                g_bbs->first = row;
            } else if (row->next) {
                row = row->next;
            }
        }
    }
    left = top = 0;
    p = g_bbs->first;
    while (p) {
        NM_SetRect(&rc, left, top, NOR_TEXT_W, NM_SCREEN_H);
        NM_RichText_Textout(memDC, &rc, text + p->offset, p->len, p, &w, &h);
        if (!h || !p->next)
            break;
        top += h;
        p = p->next;
    }
    g_bbs->last = p;
    NM_BitBlt(memDC, 0, 0, NOR_TEXT_W, NM_SCREEN_H, &dc, NOR_TEXT_X, 0, 0);
    NM_DeleteCompatibleDC(memDC);
    NM_Free(text);
}

/* The titles from top on, the current one inverted */
static unsigned char showTitles(unsigned short top)
{
    unsigned short left = 0, y = 0;
    unsigned char *text = 0;
    NM_DWORD len;
    unsigned short w = 0, h = 0, widest = 0;
    NM_RECT rc = { 0, 0, 0, 0 };
    VideoItem *item = 0;
    short i;
    NM_LONG rop;
    NM_DWORD color;
    NM_RECT *r;

    NOR_WINDOW_DC(dc)
    if (g_bbs->memDC)
        NM_DeleteMemDC(g_bbs->memDC);
    g_bbs->memDC = NM_CreateCompatibleDCEx(&dc, NOR_TITLES_W, NOR_LIST_H);
    if (!g_bbs->memDC)
        return NOR_NO_MEMDC;
    NM_SetBrushColor(g_bbs->memDC, 0xffffff);
    NM_FillBox(g_bbs->memDC, 0, 0, NOR_TITLES_W, NOR_LIST_H);
    memset(g_bbs->rects, 0, sizeof(g_bbs->rects));
    g_bbs->shown = 0;
    for (i = top; i < g_bbs->count && y < NOR_LIST_H; i++) {
        item = g_bbs->items[i];
        if (NM_FileSeek(g_bbs->fp, g_bbs->offset + item->titleOffset, SEEK_SET) != 0)
            return NOR_FAIL;
        len = item->title->len;
        if (text)
            NM_Free(text);
        text = (unsigned char *)NM_Malloc(len + 1);
        if (NM_FileRead(text, len, 1, g_bbs->fp) != len) {
            NM_Free(text);
            return NOR_FAIL;
        }
        text[len] = 0;
        NM_SetRect(&rc, left, y, NOR_TITLES_W - 1, NOR_LIST_H - 1);
        NM_RichText_Textout(g_bbs->memDC, &rc, text, len, item->title, &w, &h);
        if (!h)
            break;
#ifndef __mips__
        if (i - top >= 10)
            break;
#endif
        NM_SetRect(&g_bbs->rects[i - top], left, y, left + w, y + h);
        g_bbs->shown++;
        widest = widest < w ? w : widest;
        y += h;
    }
    NM_Free(text);
    g_bbs->hbar->setMaxValue((widest - NOR_LIST_W) / NOR_HSTEP + 1);
    g_bbs->top = top;
    if (g_bbs->cur < g_bbs->top || g_bbs->cur > g_bbs->top + g_bbs->shown - 1)
        g_bbs->cur = g_bbs->top;
    r = &g_bbs->rects[g_bbs->cur - top];
    rop = NM_SetRasterOperation(g_bbs->memDC, 2);
    color = NM_SetBrushColor(g_bbs->memDC, 0xffffff);
    NM_FillBox(g_bbs->memDC, r->left, r->top, widest, r->bottom - r->top);
    NM_SetBrushColor(g_bbs->memDC, color);
    NM_SetRasterOperation(g_bbs->memDC, rop);
    NM_BitBlt(g_bbs->memDC, g_bbs->hbar->value() * NOR_HSTEP, 0, NOR_LIST_W, NOR_LIST_H, &dc, 0, NOR_LIST_Y, 0);
#ifndef __mips__
    return NOR_SUCCESS;
#endif
}

static NM_LONG onStop(QEvent *e)
{
    switch (e->type()) {
    default:
        return 0;
    case QEvent::MouseButtonRelease:
        break;
    }
    NM_Semaphore_Get(g_bbs->sem);
    Stop3GPMedia();
    changButtonStatus(g_bbs);
    g_bbs->play->setPixmap(NOR_PIC("play"));
    NM_Semaphore_Release(g_bbs->sem, 1, 0);
    return 1;
}

static NM_LONG createWidgets()
{
    QWidget *window = NM_GetWindow();
    QPixmap reserved;
    QScrollBar *hbar;
    QScrollBar *vbar;
    QPushButton *play, *stop, *previous, *next;

    NOR_BAR(vbar, 127, 130, 16, 91, QScrollBar::Vertical)
    NM_SendMessage(window, NOR_MSG_ADD_HANDLER, (NM_WPARAM)vbar, (NM_LPARAM)onVBar);
    vbar->show();
    NOR_BAR(hbar, 0, 223, 128, 16, QScrollBar::Horizontal)
    hbar->show();
    NM_SendMessage(window, NOR_MSG_ADD_HANDLER, (NM_WPARAM)hbar, (NM_LPARAM)onHBar);
    NOR_BUTTON(play, 10, "play", onPlay)
    NOR_BUTTON(stop, 41, "stop", onStop)
    NOR_BUTTON(previous, 72, "previous", onPrevious)
    NOR_BUTTON(next, 103, "next", onNext)
    g_bbs->hbar = hbar;
    g_bbs->vbar = vbar;
    g_bbs->play = play;
    g_bbs->stop = stop;
    g_bbs->previous = previous;
    g_bbs->next = next;
    play->setFocusPolicy(QWidget::NoFocus);
    stop->setFocusPolicy(QWidget::NoFocus);
    previous->setFocusPolicy(QWidget::NoFocus);
    next->setFocusPolicy(QWidget::NoFocus);
    return 1;
}

static NM_LONG playVideo(NM_LONG id)
{
    unsigned char key = 0;
    FILE *fp;
    NM_LONG offset;
    NM_DWORD len;
    NM_RECT rc = { 0, 0, 143, 111 };

    if (NM_GetResourcePtr(NM_RES_5, id, &fp, &offset, &len) != 0)
        return 0;
    if (Init3GPMedia((void (*)(int, int, char *))NM_GetWindow()) != 0) {
        key = offset ? NM_GetXORCode() : 0;
        Set3GPVolume(NM_GetVolume());
        if (Play3GPMediaFile(NM_GetFileName(), offset, len, &rc, key) != 0)
            return 0;
    }
    return 1;
}

static unsigned char readItems()
{
    unsigned char status = 0;
    unsigned char *data = 0;
    unsigned char *p = 0;
    NM_LONG reserved1 = 0;
    NM_LONG i, reserved2, reserved3;
    NM_LONG fit = 0;
    unsigned char *q = 0;
    unsigned short reserved4 = 0;
    unsigned char markCount[4] = { 0x0c, 0x10, 0x00, 0x10 };
    unsigned char markItem[9] = { 0x0c, 0x12, 0, 0, 0, 0, 0, 0, 0x0c };
    unsigned char markTitleEnd[3] = { 0x0c, 0x13, 0x0c };
    unsigned char mark14[3] = { 0x0c, 0x14, 0x0c };
    unsigned char markEnd[3] = { 0x0c, 0x15, 0x0c };

    data = (unsigned char *)NM_Malloc(g_bbs->len + 1);
    if (NM_FileSeek(g_bbs->fp, g_bbs->offset, SEEK_SET) != 0 ||
        g_bbs->len != NM_FileRead(data, g_bbs->len, 1, g_bbs->fp)) {
        NM_Free(data);
        return NOR_FAIL;
    }
    data[g_bbs->len] = 0;
    q = (unsigned char *)strstr((char *)data, (char *)markCount);
    if (!q) {
        NM_Free(data);
        return NOR_FAIL;
    }
    g_bbs->count = q[2];
    g_bbs->items = (VideoItem **)NM_Malloc(g_bbs->count * sizeof(VideoItem *));
    g_bbs->texts = (T_RowInfo **)NM_Malloc(g_bbs->count * sizeof(T_RowInfo *));
    memset(g_bbs->items, 0, g_bbs->count * sizeof(VideoItem *));
    memset(g_bbs->texts, 0, g_bbs->count * sizeof(T_RowInfo *));
    p = q + 4;
    for (i = 0; i < g_bbs->count; i++) {
        QPixmap bitmap(1, 1);
        QPainter dc(&bitmap);

        dc.setBackgroundColor(QColor(0xffffff));
        g_bbs->items[i] = (VideoItem *)NM_Malloc(sizeof(VideoItem));
        memset(g_bbs->items[i], 0, sizeof(VideoItem));
        NOR_FIND(markItem, 2)
        q = p;
        g_bbs->items[i]->start = q[2] * 3600 + q[3] * 60 + q[4];
        g_bbs->items[i]->titleOffset = q - data + sizeof(markItem);
        g_bbs->items[i]->textOffset = NM_Get3ByteToDWord(q + 5) + 3;
        p = data + g_bbs->items[i]->textOffset;
        NOR_FIND(markEnd, 3)
        g_bbs->items[i]->textLen = p - data - g_bbs->items[i]->textOffset;
        p = q + sizeof(markItem);
        NOR_FIND(markTitleEnd, 3)
        status = NM_RichText_Typeset(&dc, 0x7fffffff, q + sizeof(markItem), p - q - sizeof(markItem), 1,
                                     &g_bbs->items[i]->title, &fit);
        if (status)
            break;
        p += 3;
    }
    NM_Free(data);
    return status;
}

static NM_LONG onHBar(QEvent *e)
{
    switch (e->type()) {
    default:
        return 0;
    case QEvent::MouseButtonRelease:
        break;
    }
    scrollTitles(g_bbs->hbar->value() * NOR_HSTEP);
    return 0;
}

static void scrollTitles(unsigned short x)
{
    NOR_WINDOW_DC(dc)
    NM_BitBlt(g_bbs->memDC, x, 0, NOR_LIST_W, NOR_LIST_H, &dc, 0, NOR_LIST_Y, 0);
}

void changButtonStatus(videoBBS *)
{
}
