/*
 * textread.cpp: a text to read, which scrolls line by line by itself if the user wants.
 */
#include <qobject.h>
#include <qtextcodec.h>
#include <string.h>
#include "ctrl.h"

#define RT_ROWS 2000
#define RT_BUF 700
#ifdef NOAH_HOST_PORT
#define RT_BUF_SIZE (RT_BUF + 1)        /* words are looked at up to a zero */
#define RT_ROWS_OF(read) (RT_ROWS + (read)->len)
#else
#define RT_BUF_SIZE RT_BUF
#define RT_ROWS_OF(read) RT_ROWS
#endif

#define RT_CHECK \
    if (!read) \
        return CTRL_FAIL;
#define RT_CHECK_TEXT \
    RT_CHECK \
    if (!read->buf) \
        return CTRL_FAIL; \
    if (!read->rows) \
        return CTRL_FAIL;

/* first, last: the rows on the screen */
#define RT_ROWS_SHOWN \
    NM_LONG first = 0; \
    NM_LONG last = 0; \
    RT_CHECK_TEXT \
    first = read->first; \
    last = first + read->pageRows - 1;

#define RT_IS_END (read->end && last >= read->rowCount - 1)

#define RT_COLORS(color) \
    NM_SetBrushColor(dc, 0xffffff); \
    NM_SetPenColor(dc, color); \
    NM_SetTextColor(dc, color); \
    NM_SetBkMode(dc, 0);

/* inverts a word, on the screen too */
#define RT_INVERT(r) \
    NM_FillBox(read->memDC, r.left, r.top, r.right - r.left, r.bottom - r.top); \
    NM_BitBlt(read->memDC, r.left, r.top, r.right - r.left, r.bottom - r.top, read->dc, r.left, r.top, 0);

NM_LONG RT_OnMsg(QWidget *, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_EBookEnv *env = 0;
    T_TextRead *read = 0;

    env = EB_GetEnvPtr();
    if (!env)
        return CTRL_FAIL;
    read = &env->text;
    if (!read->running)
        return CTRL_SUCCESS;
    switch (message) {
    case NM_MSG_SETCURSOR:
        RT_DrawScreen(read);
        break;
    case NM_MSG_KEYDOWN: {
        NM_LONG key = wParam;
        switch (key) {
        case CTRL_KEY_LEFT:
            RT_OnKeyLeft(read);
            break;
        case CTRL_KEY_RIGHT:
            RT_OnKeyRight(read);
            break;
        case CTRL_KEY_UP:
            RT_OnKeyUp(read);
            break;
        case CTRL_KEY_DOWN:
            RT_OnKeyDown(read);
            break;
        }
        break;
    }
    case RT_MSG_SCROLL:
        RT_ForwardLine(read);
        break;
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case 1003:
            RT_OnKeyPageup(read);
            break;
        case 1004:
            RT_OnKeyPagedown(read);
            break;
        case NM_CMD_REPLAY_TAG:
        case NM_CMD_PREV_TAG:
        case NM_CMD_NEXT_TAG:
        case 1008:
        case NM_CMD_STOP:
            RT_SkipTextRead(read);
            break;
        case NM_CMD_CONTINUE:
            RT_PlayTextRead(read);
            break;
        case NM_CMD_PAUSE:
            RT_PauseTextRead(read);
            break;
        }
        break;
    }
    case NM_MSG_LBUTTONUP:      /* a word to look up */
        memset(read->word, 0, sizeof(read->word));
        memset(&read->rect, 0, sizeof(NM_RECT));
        read->rect.left = 1;
        read->rect.top = 1;
        read->rect.right = NM_SCREEN_W - 1;
        read->rect.bottom = NM_SCREEN_H - 2;
        if (CTRL_Y(lParam) < 0 || CTRL_Y(lParam) >= NM_SCREEN_H)
            break;
        get_words_from_screen((char *)(read->buf + (read->rows[read->first] - read->bufPos)), read->memDC, &read->rect,
                              read->rowH, CTRL_X(lParam), CTRL_Y(lParam), (char *)read->word, sizeof(read->word));
        if (*(char *)read->word) {
            printf("------word=%s-----------------\n", read->word);
            if (memcmp(&read->oldRect, &read->rect, sizeof(NM_RECT)) != 0)
                goto changed;
            break;
        } else
            return CTRL_SUCCESS;
    changed:
        {
            NM_LONG rop = 0;
            QRgb brush = 0;
            rop = NM_SetRasterOperation(read->memDC, 2);
            brush = NM_SetBrushColor(read->memDC, 0xffffff);
            if (read->oldRect.bottom != read->oldRect.top) {
                RT_INVERT(read->oldRect)
            }
            if (read->rect.bottom != read->rect.top) {
                RT_INVERT(read->rect)
                NM_SendMessage(NM_GetWindow(), 1016, (NM_WPARAM)read->word, (NM_LPARAM)&read->rect);
            }
            NM_SetBrushColor(read->memDC, brush);
            NM_SetRasterOperation(read->memDC, rop);
        }
        memcpy(&read->oldRect, &read->rect, sizeof(NM_RECT));
        break;
    }
    return CTRL_SUCCESS;
}

NM_LONG RT_ReadText(unsigned char *para)
{
    T_EBookEnv *env = 0;
    T_TextRead *read = 0;
    unsigned char status = 0;

    if (!para)
        return CTRL_FAIL;
    env = EB_GetEnvPtr();
    if (!env)
        return CTRL_FAIL;
    read = &env->text;
    status = RT_DestroyTextRead(read);
    status = RT_CreateTextRead(read, para);
    if (status)
        return status;
    status = RT_InitTextRead(read);
    if (status)
        return status;
    status = RT_CheckBuf(read);
    if (status)
        return status;
    status = RT_DrawScreen(read);
    if (status)
        return status;
    status = RT_SetScrollTimer(read);
    if (status)
        return status;
    read->running = 1;
    while (1) {
        T_MSG msg;
        CTRL_WAIT(read->running)
        CTRL_IF_KEY(msg, CTRL_KEY_NO) {
            RT_OnKeyNo(read);
            continue;
        }
        CTRL_IF_KEY(msg, CTRL_KEY_OK) {
            RT_OnKeyOk(read);
            continue;
        }
        NM_NeplayerProcess();
    }
    status = RT_DestroyTextRead(read);
    NM_ClearScreen();
    return CTRL_SUCCESS;
}

NM_LONG RT_CreateTextRead(T_TextRead *read, unsigned char *para)
{
    unsigned char status = 0;
    unsigned char *p = 0;
    NM_LONG id = 0;
    NM_LONG flags = 0;
    NM_LONG speed = 0;
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_DWORD len = 0;
    QFont font;

    RT_CHECK
    if (!para)
        return CTRL_FAIL;
    RT_DestroyTextRead(read);
    read->dc = NM_GetDC(NM_GetWindow());
    read->memDC = NM_CreateCompatibleDCEx(read->dc, NM_SCREEN_W, NM_SCREEN_H);
    if (!read->memDC)
        return CTRL_NO_MEMDC;
    font = NM_GetCurFont(read->memDC);
    NM_SetFontSize(&font, 16);
    read->logFont = NM_CreateLogFontIndirect(&font);
    NM_SelectFont(read->memDC, read->logFont);
    p = para;
    id = NM_GETWORD(p);
    p += 2;
    flags = *p;
    p++;
    status = NM_GetResourcePtr(NM_RES_4, id, &fp, &offset, &len);
    if (status)
        return status;
    read->fp = fp;
    read->offset = offset;
    read->len = len;
    if (flags & 0x80)
        read->autoScroll = 1;
    else
        read->autoScroll = 0;
    if (flags & 0x40)
        read->option = 1;
    else
        read->option = 0;
    speed = flags & 0x3f;
    speed = 63 - speed;
    read->speed = (NM_LONG)(speed / 64.0f) * 5;         /* vendor: always 0 */
    read->rows = (NM_LONG *)NM_Malloc(RT_ROWS_OF(read) * sizeof(NM_LONG));
    if (!read->rows)
        return CTRL_FAIL;
    memset(read->rows, 0, RT_ROWS_OF(read) * 2);                 /* vendor: half of it */
    read->customs = (char *)NM_Malloc(RT_ROWS_OF(read));
    if (!read->customs)
        return CTRL_FAIL;
    memset(read->customs, 0, RT_ROWS_OF(read));
    read->buf = (unsigned char *)NM_Malloc(RT_BUF_SIZE);
    if (!read->buf)
        return CTRL_FAIL;
    memset(read->buf, 0, RT_BUF_SIZE);
    return CTRL_SUCCESS;
}

NM_LONG RT_DestroyTextRead(T_TextRead *read)
{
    RT_CHECK
    NM_SAFE_FREE(read->rows)
    NM_SAFE_FREE(read->customs)
    NM_SAFE_FREE(read->buf)
    RT_DelScrollTimer(read);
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
    return CTRL_SUCCESS;
}

NM_LONG RT_InitTextRead(T_TextRead *read)
{
    NM_RECT rc;
    unsigned char status = 0;
    NM_LONG width = 0;
    unsigned char space = ' ';
    NM_DWORD n = 0;
    QPainter *dc = 0;

    RT_CHECK
    dc = read->memDC;
    rc.left = 0;
    rc.top = 0;
    rc.right = NM_SCREEN_W - 1;
    rc.bottom = NM_SCREEN_H - 1;
    read->w = rc.right - rc.left + 1;
    read->h = rc.bottom - rc.top + 1;
    read->rowH = NM_GetFontHeight(dc);
    read->rowH += 2;
    if (!read->h || !read->rowH)
        read->pageRows = 1;
    else
        read->pageRows = read->h / read->rowH;
    status = NM_GetTextWidth(dc, &space, 1, &width, 0);
    if (status)
        width = 8;
    n = read->w / width;
    read->period = n * 33;
    return CTRL_SUCCESS;
}

NM_LONG RT_PlayTextRead(T_TextRead *read)
{
    RT_CHECK
    if (read->timer)
        NM_Control_Timer(read->timer, 1);
    return CTRL_SUCCESS;
}

NM_LONG RT_PauseTextRead(T_TextRead *read)
{
    RT_CHECK
    if (read->timer)
        NM_Control_Timer(read->timer, 0);
    return CTRL_SUCCESS;
}

/* Shows the settings or accepts them. */
NM_LONG RT_OnKeyOk(T_TextRead *read)
{
    RT_CHECK
    if (read->setting) {
        read->setting = 0;
        RT_SetScrollTimer(read);
    } else {
        read->oldAuto = read->autoScroll;
        read->oldSpeed = read->speed;
        RT_DelScrollTimer(read);
        read->setting = 1;
    }
    RT_DrawScreen(read);
    return CTRL_SUCCESS;
}

NM_LONG RT_OnKeyNo(T_TextRead *read)
{
    RT_CHECK
    if (read->setting) {
        read->autoScroll = read->oldAuto;
        read->speed = read->oldSpeed;
        read->setting = 0;
        RT_SetScrollTimer(read);
    } else
        RT_SkipTextRead(read);
    RT_DrawScreen(read);
    return CTRL_SUCCESS;
}

NM_LONG RT_SetScrollTimer(T_TextRead *read)
{
    NM_LONG period = 0;
    NM_LONG step = 0;
    unsigned char status = 0;

    RT_CHECK
    RT_DelScrollTimer(read);
    if (read->autoScroll) {
        period = read->period;
        if (read->speed < 2) {
            step = read->period / 2;
            period += (2 - read->speed) * step;
        } else if (read->speed > 2) {
            step = read->period / 4;
            period -= (read->speed - 2) * step;
        }
        status = NM_Create_Timer(&read->timer, RT_OnScrollTimer, read, period, 1);
    }
    return status;
}

NM_LONG RT_DelScrollTimer(T_TextRead *read)
{
    unsigned char status = 0;

    RT_CHECK
    if (read->timer) {
        status = NM_Delete_Timer(read->timer);
        read->timer = 0;
    }
    return status;
}

void RT_OnScrollTimer(void *)
{
    T_MSG msg = { 0, 0, 0, 0 };

    msg.message = RT_MSG_SCROLL;
    NM_PutMessage(msg);
}

NM_LONG RT_OnKeyDown(T_TextRead *read)
{
    RT_CHECK
    if (read->setting) {
        read->autoScroll = !read->autoScroll;
        RT_DrawScreen(read);
        return CTRL_SUCCESS;
    }
    return RT_ForwardLine(read);
}

NM_LONG RT_ForwardLine(T_TextRead *read)
{
    RT_ROWS_SHOWN
    if (RT_IS_END)
        return CTRL_SUCCESS;
    read->first++;
    RT_CheckBuf(read);
    RT_DrawScreen(read);
    return CTRL_SUCCESS;
}

NM_LONG RT_OnKeyUp(T_TextRead *read)
{
    RT_CHECK
    if (read->setting) {
        read->autoScroll = !read->autoScroll;
        RT_DrawScreen(read);
        return CTRL_SUCCESS;
    }
    return RT_BackLine(read);
}

NM_LONG RT_BackLine(T_TextRead *read)
{
    RT_ROWS_SHOWN
    if (first <= 0)
        return CTRL_SUCCESS;
    read->first--;
    RT_CheckBuf(read);
    RT_DrawScreen(read);
    return CTRL_SUCCESS;
}

NM_LONG RT_OnKeyRight(T_TextRead *read)
{
    RT_CHECK
    if (read->setting) {
        if (read->speed < 4) {
            read->speed++;
            RT_DrawScreen(read);
        }
    } else
        RT_OnKeyPagedown(read);
    return CTRL_SUCCESS;
}

NM_LONG RT_OnKeyPagedown(T_TextRead *read)
{
    RT_CHECK
    if (!read->setting)
        return RT_ForwardPage(read);
    return CTRL_SUCCESS;
}

NM_LONG RT_ForwardPage(T_TextRead *read)
{
    RT_ROWS_SHOWN
    if (RT_IS_END)
        return CTRL_SUCCESS;
    read->first += read->pageRows;
    RT_CheckBuf(read);
    RT_DrawScreen(read);
    return CTRL_SUCCESS;
}

NM_LONG RT_OnKeyLeft(T_TextRead *read)
{
    RT_CHECK
    if (read->setting) {
        if (read->speed > 0) {
            read->speed--;
            RT_DrawScreen(read);
        }
    } else
        RT_OnKeyPageup(read);
    return CTRL_SUCCESS;
}

NM_LONG RT_OnKeyPageup(T_TextRead *read)
{
    RT_CHECK
    if (!read->setting)
        return RT_BackPage(read);
    return CTRL_SUCCESS;
}

NM_LONG RT_BackPage(T_TextRead *read)
{
    RT_ROWS_SHOWN
    if (first <= 0)
        return CTRL_SUCCESS;
    read->first -= read->pageRows;
    if (read->first < 0)
        read->first = 0;
    RT_CheckBuf(read);
    RT_DrawScreen(read);
    return CTRL_SUCCESS;
}

NM_LONG RT_CheckBuf(T_TextRead *read)
{
    NM_LONG i = 0;
    NM_LONG first = 0;
    NM_LONG last = 0;
    NM_LONG *rows = 0;
    char *customs = 0;
    unsigned char *buf = 0;
    unsigned char status = 0;

    RT_CHECK
    if (!read->fp)
        return CTRL_FAIL;
    if (!read->buf)
        return CTRL_FAIL;
    if (!read->rows)
        return CTRL_FAIL;
    if (!read->customs)
        return CTRL_FAIL;
    rows = read->rows;
    customs = read->customs;
    buf = read->buf;
    first = read->first;
    last = first + read->pageRows - 1;
    while (1) {
        if (read->end)
            break;
        if (first < read->rowCount && last < read->rowCount)
            break;
        NM_LONG more = 0;
        NM_LONG from = 0;
        NM_LONG start = 0;
        if (first >= read->rowCount)
            from = read->rowCount;
        else
            from = first;
        if (from < 0)
            from = 0;
        start = rows[from];
        status = RT_ReadBuf(read, start);
        if (status)
            return status;
        i = from;
        while (1) {
            NM_LONG pos = 0;
            NM_LONG fit = 0;
            NM_BOOL custom = NM_FALSE;
            pos = rows[i];
            if (pos < read->bufPos || pos >= read->bufPos + read->bufLen)
                break;
            custom = (NM_BOOL)customs[i];
            status = NM_TypeSet(read->memDC, read->w - 2, pos - read->bufPos + buf, read->bufPos + read->bufLen - pos,
                                0, &fit, &custom);
            if (status)
                break;
            rows[i + 1] = rows[i] + (short)fit;
            customs[i + 1] = custom;
            if (i >= read->rowCount) {
                read->rowCount++;
                more = 1;
            }
            i++;
        }
        if (read->bufPos + read->bufLen >= read->len) {
            read->end = 1;
            continue;
        }
        if (more)
            read->rowCount--;           /* the last one may have been cut */
    }
    {
        NM_LONG from = 0;
        NM_LONG start = 0;
        if (rows[first] < read->bufPos || rows[last] < read->bufPos
            || rows[first + 1] >= read->bufPos + read->bufLen || rows[last + 1] >= read->bufPos + read->bufLen) {
            from = first;
            if (from < 0)
                from = 0;
            start = rows[from];
            status = RT_ReadBuf(read, start);
            if (status)
                return status;
        }
    }
    return CTRL_SUCCESS;
}

NM_LONG RT_ReadBuf(T_TextRead *read, NM_LONG pos)
{
    NM_DWORD len = 0;
    NM_LONG n = 0;
    unsigned char *buf = 0;

    RT_CHECK
    if (!read->buf)
        return CTRL_FAIL;
    buf = read->buf;
    len = read->len - pos;
    len = NM_MIN(len, RT_BUF);
    if (!len)
        return CTRL_BAD_INDEX;
    read->bufPos = pos;
    read->bufLen = 0;
    memset(buf, 0, RT_BUF_SIZE);
    n = NM_ReadNepFile(read->fp, read->offset + pos, buf, len);
    if (n < 0)
        return CTRL_READ_ERROR;
    read->bufLen = n;
    return CTRL_SUCCESS;
}

NM_LONG RT_DrawScreen(T_TextRead *read)
{
    QPainter *dc = 0;
#ifdef __mips__
    QPainter *window = read->dc;        /* vendor: before the check of read */
#else
    QPainter *window = read ? read->dc : 0;
#endif

    RT_CHECK
    if (read->memDC)
        dc = read->memDC;
    else
        dc = window;
    memset(&read->oldRect, 0, sizeof(NM_RECT));
    NM_SetBrushColor(dc, 0xffffff);
    NM_FillBox(dc, 0, 0, read->w + 1, read->h + 1);
    if (read->setting) {
        RT_COLORS(NM_RGB2Pixel(dc, 0xcc, 0xcc, 0xcc))
        RT_DrawPage(read, dc);
        RT_COLORS(0)
        RT_DrawSetting(read, dc);
    } else {
        RT_COLORS(0)
        RT_DrawPage(read, dc);
    }
    if (dc != window)
        NM_BitBlt(dc, 0, 0, read->w, read->h, window, 0, 0, 0);
    return CTRL_SUCCESS;
}

NM_LONG RT_DrawPage(T_TextRead *read, QPainter *dc)
{
    NM_LONG i = 0;
    NM_LONG x = 0;
    NM_LONG y = 0;
    NM_LONG first = 0;
    NM_LONG last = 0;
    NM_LONG *rows = 0;
    char *customs = 0;
    unsigned char *buf = 0;

    RT_CHECK
    if (!read->rows)
        return CTRL_FAIL;
    if (!read->customs)
        return CTRL_FAIL;
    if (!read->buf)
        return CTRL_FAIL;
    if (!dc)
        return CTRL_NO_DC;
    rows = read->rows;
    customs = read->customs;
    buf = read->buf;
    first = read->first;
    last = first + read->pageRows - 1;
    x = 0;
    y = 0;
    NM_FillBox(dc, x, y, read->w, read->h);
    for (i = first; i <= last; i++, y += read->rowH) {
        NM_LONG pos = 0;
        NM_LONG len = 0;
        if (i < read->rowCount) {
            pos = rows[i];
            len = rows[i + 1] - rows[i];
            if (pos + len - 1 > read->bufPos + read->bufLen || pos < read->bufPos)
                continue;
            NM_RowTextOut(dc, x + 1, y, pos - read->bufPos + buf, len, (NM_BOOL)customs[i]);
        }
    }
    return CTRL_SUCCESS;
}

NM_LONG RT_DrawSetting(T_TextRead *read, QPainter *dc)
{
    NM_LONG gap = 10;
    NM_LONG margin = 15;
    NM_LONG x = 0;
    NM_LONG y = 0;
    NM_LONG w = 0;
    NM_LONG h = 0;
    NM_LONG fontH = 0;
    NM_LONG modeX = 0;
    NM_LONG modeY = 0;
    NM_LONG speedX = 0;
    NM_LONG speedY = 0;
    NM_LONG numberX = 0;
    NM_LONG numberY = 0;
    unsigned char autoText[30] = { 0 };
    unsigned char manualText[30] = { 0 };
    unsigned char speedText[40] = { 0 };
    unsigned char number[10] = { 0 };
    NM_LONG modeW = 0;
    NM_LONG speedW = 0;

    RT_CHECK
    if (!dc)
        return CTRL_NO_DC;
    CTRL_TR(autoText, "auto scroll")
    CTRL_TR(manualText, "manual scroll")
    CTRL_TR(speedText, "scroll speed")
    fontH = read->rowH;
    NM_GetTextWidth(dc, speedText, strlen((char *)speedText), &speedW, 0);
    NM_GetTextWidth(dc, autoText, strlen((char *)autoText), &modeW, 0);
    w = speedW + margin * 2;
    h = (fontH + margin) * 2 + gap;
    x = (read->w - w) / 2;
    y = (read->h - h) / 2;
    modeY = y + margin;
    modeX = x + (w - modeW) / 2;
    speedY = modeY + fontH + gap;
    speedX = x + (w - speedW) / 2;
    numberY = speedY;
    numberX = speedX + speedW;
    NM_Draw3DUpFrame(dc, x, y, x + w, y + h, 0xc0c0c0);
    if (read->autoScroll)
        NM_RowTextOut(dc, modeX, modeY, autoText, strlen((char *)autoText), NM_FALSE);
    else
        NM_RowTextOut(dc, modeX, modeY, manualText, strlen((char *)manualText), NM_FALSE);
    NM_RowTextOut(dc, speedX, speedY, speedText, strlen((char *)speedText), NM_FALSE);
    sprintf((char *)number, "%d", read->speed + 1);
    NM_RowTextOut(dc, numberX, numberY, number, strlen((char *)number), NM_FALSE);
    return CTRL_SUCCESS;
}

NM_LONG RT_SkipTextRead(T_TextRead *read)
{
    RT_CHECK
    read->running = 0;
    return CTRL_SUCCESS;
}
