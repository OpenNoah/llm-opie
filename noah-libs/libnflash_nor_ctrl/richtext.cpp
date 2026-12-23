/*
 * richtext.cpp: a page of rich text the user can scroll.
 */
#include <string.h>
#include "norctrl.h"

typedef struct {
    FILE *fp;
    NM_LONG offset;            /* the text in the file */
    NM_DWORD len;
    QPainter *dc;
    QPainter *memDC;
    NM_DWORD x : 8;
    NM_DWORD y : 10;
    NM_DWORD running : 1;
    NM_DWORD end : 1;           /* all rows are in the list */
    T_RowInfo *first;           /* shown */
    T_RowInfo *last;
    T_RowInfo *rows;
} RichTextInfo;

static RichTextInfo *g_richText;

/* Shows from the row that move gives. */
#define NOR_MOVE(move, size) \
    row = move(g_richText->first, g_richText->last, size); \
    if (row) { \
        g_richText->first = row; \
        showRichText(); \
    } \
    break;

static NM_LONG closeRichText();
static unsigned char showRichText();
static unsigned char readRows();
static unsigned char openRichText(unsigned char *para);

extern "C" NM_LONG NM_OnMsg_RichText(QWidget *, NM_LONG message, NM_WPARAM wParam, NM_LPARAM)
{
    T_RowInfo *row = 0;

    if (!g_richText)
        return NOR_SUCCESS;
    switch (message) {
    case NM_MSG_SETCURSOR:
        showRichText();
        break;
    case NM_MSG_KEYDOWN: {
        NM_LONG key = wParam;
        switch (key) {
        case 130:
            NOR_MOVE(backwardRow, NM_SCREEN_H - 1 - g_richText->y)
        case 131:
            NOR_MOVE(forwardRow, NM_SCREEN_H - 1 - g_richText->y)
        case 128:
            NOR_MOVE(leftMove, NM_SCREEN_H - 1 - g_richText->x)     /* vendor: the height */
        case 129:
            NOR_MOVE(rightMove, NM_SCREEN_W - 1 - g_richText->x)
        case 142:
            g_richText->running = 0;
            break;
        }
        break;
    }
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case 1008:
        case NM_CMD_STOP:
            g_richText->running = 0;
            break;
        case 1003:
            NOR_MOVE(backwardPage, NM_SCREEN_H - 1 - g_richText->y)
        case 1004:
            NOR_MOVE(forwardPage, NM_SCREEN_H - 1 - g_richText->y)
        }
        break;
    }
    }
    return NOR_SUCCESS;
}

unsigned char NM_RichText(unsigned char *para)
{
    if (openRichText(para) != 0)
        return NOR_BAD_DATA;
    g_richText->running = 1;
    showRichText();
    while (g_richText->running)
        NM_NeplayerProcess();
    closeRichText();
    NM_ClearScreen();
    return NOR_SUCCESS;
}

static NM_LONG closeRichText()
{
    T_RowInfo *row = g_richText->rows;
    T_RowInfo *next;

    while (row) {
        next = row->next;
        freeRtRow(row);
        row = next;
    }
    NM_DeleteMemDC(g_richText->memDC);
    NM_ReleaseDC(g_richText->dc);
    NM_Free(g_richText);
    g_richText = 0;
    return NOR_SUCCESS;
}

static unsigned char showRichText()
{
    unsigned short left, top;
    unsigned char *text = 0;
    unsigned short w = 0, h = 0;
    NM_LONG offset;
    NM_DWORD len;
    NM_RECT rc = { 0, 0, 0, 0 };

    if (!g_richText->first)
        readRows();
    NM_FillBox(g_richText->memDC, g_richText->x, g_richText->y, NM_SCREEN_W - g_richText->x,
               NM_SCREEN_H - g_richText->y);
    g_richText->last = g_richText->first;
    left = g_richText->x;
    top = g_richText->y;
    while (top < NM_SCREEN_H && g_richText->last) {
        offset = g_richText->offset + g_richText->last->offset;
        len = g_richText->last->len;
        if (NM_FileSeek(g_richText->fp, offset, SEEK_SET) != 0)
            return NOR_FAIL;
        if (text)
            NM_Free(text);
        text = (unsigned char *)NM_Malloc(len + 1);
        if (NM_FileRead(text, len, 1, g_richText->fp) != len) {
            NM_Free(text);
            return NOR_FAIL;
        }
        text[len] = 0;
        NM_SetRect(&rc, left, top, NM_SCREEN_W - 1, NM_SCREEN_H - 1);
        NM_RichText_Textout(g_richText->memDC, &rc, text, len, g_richText->last, &w, &h);
        if (!h)
            break;
        top += h;
        if (!g_richText->last->next) {
            if (g_richText->end)
                break;
            readRows();
        }
        if (!g_richText->last->next)
            break;
        g_richText->last = g_richText->last->next;
    }
    NM_Free(text);
    NM_BitBlt(g_richText->memDC, g_richText->x, g_richText->y, 0, 0, g_richText->dc, g_richText->x, g_richText->y, 0);
    if (!g_richText->last->next && !g_richText->end)
        readRows();
    return NOR_SUCCESS;
}

/* Sets the next 511 bytes in rows. */
static unsigned char readRows()
{
    NM_LONG offset = g_richText->offset;
    NM_DWORD len;
    NM_DWORD done;
    unsigned char status = 0;
    T_RowInfo *row = g_richText->rows ? g_richText->last : 0;
    NM_LONG fit;
    unsigned char buf[512];
    NM_LONG width = 0;

    if (row)
        offset = row->offset + row->len + offset;
    if (NM_FileSeek(g_richText->fp, offset, SEEK_SET) != 0)
        return NOR_FAIL;
    len = NM_MIN(g_richText->offset + g_richText->len - offset, sizeof(buf) - 1);
    if (NM_FileRead(buf, len, 1, g_richText->fp) != len)
        return NOR_FAIL;
    buf[len] = 0;
    if (len < sizeof(buf) - 1)
        g_richText->end = 1;
    done = 0;
    while (done < len) {
        width = NM_SCREEN_W - 2 - g_richText->x;
        status = NM_RichText_Typeset(g_richText->memDC, width, buf + done, len - done, 1, &row,
                                     &fit);
        if (status) {
            g_richText->end = 0;
            return NOR_SUCCESS;
        }
        done += fit;
        if (!g_richText->rows)
            g_richText->rows = g_richText->first = row;
        else if (row->next)
            row = row->next;
    }
    if (!g_richText->end)
        freeRtRow(row);         /* it may have been cut */
    return NOR_SUCCESS;
}

static unsigned char openRichText(unsigned char *para)
{
    g_richText = (RichTextInfo *)NM_Malloc(sizeof(RichTextInfo));
    memset(g_richText, 0, sizeof(RichTextInfo));
    g_richText->x = NM_GETHLWORD(para);
    g_richText->y = NM_GETHLWORD(para + 2);
    if (NM_GetResourcePtr(NM_RES_4, NM_GETWORD(para + 4), &g_richText->fp, &g_richText->offset,
                          &g_richText->len) != 0)
        return NOR_BAD_DATA;
    g_richText->dc = NM_GetDC(NM_GetWindow());
    g_richText->memDC = NM_CreateCompatibleDCEx(g_richText->dc, NM_SCREEN_W, NM_SCREEN_H);
    if (!g_richText->memDC)
        return NOR_NO_MEMDC;
    NM_SetBrushColor(g_richText->memDC, 0xffffff);
    NM_FillBox(g_richText->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    return NOR_SUCCESS;
}
