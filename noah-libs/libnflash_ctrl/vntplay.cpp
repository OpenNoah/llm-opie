/*
 * vntplay.cpp: dialogues ("VNT"): the text with a sentence marked, its translation and
 * its sound. In the vendor's "talkshow" the user reads after the speaker or speaks a
 * role, in "seehear" listens from A to B, backwards or in random order.
 */
#include <qapplication.h>
#include <qobject.h>
#include <qpalette.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "ctrl.h"
#include <qpe/noahrootfs.h>  /* NOAH_PATH_C: host builds */

#define VP_FL_FILE "/tmp/VP_RecordFL.wav"
#define VP_ACT_FILE "/tmp/VP_RecordAct%d.wav"

#define VP_CHECK \
    if (!vnt) \
        return CTRL_FAIL;

/* followed by a block: is the click on the button? */
#define VP_IF_BUTTON(n) if (NM_PtInRect(&vnt->buttons[n], x, y))

/* as if the button with that name was pressed */
#define VP_PRESS_PLAY \
    VP_LBUTTONUPPlay(vnt, vnt->buttons[VP_BTN_PLAY].left + 1, vnt->buttons[VP_BTN_PLAY].top + 1);

#define VP_STOP_RECORDING \
    StopRecordWAV(); \
    DestroyRecordWAV();
#define VP_STOP_WAV \
    StopPlayWAV(); \
    DestroyPlayWAV();

/* The window's copy; the window itself if there is none. */
#define VP_DC \
    if (vnt->memDC) \
        dc = vnt->memDC; \
    else \
        dc = window;

/* the first sentence of the role play: the user's or not */
#define VP_BEGIN_ACT \
    if (vnt->actor == vnt->cells[0].actor) { \
        vnt->mode = VP_ACT_RECORD; \
        vnt->recordStart = NM_GetTickCount(); \
        VP_RecordActVoice(vnt, 0); \
        VP_DrawScreen(vnt); \
    } else { \
        vnt->startSound = 1; \
        VP_PlayCell(vnt, 0); \
    }
#define VP_BEGIN_ACT_CMP \
    if (vnt->actor == vnt->cells[0].actor) { \
        vnt->startSound = 0; \
        vnt->mode = VP_ACT_CMP_RECORD; \
        VP_PlayActRecordVoice(vnt, 0); \
    } else \
        vnt->startSound = 1; \
    vnt->state = VP_PLAYING; \
    VP_PlayCell(vnt, 0);

/* the list of choices above the buttons: from 110 to 210, 18 high each */
#define VP_LIST_LEFT 110
#define VP_LIST_RIGHT 210
#define VP_LIST_BOTTOM 212
#define VP_LIST_ROW 18

/* places of the choices, from 0 on */
#define VP_LIST_RECTS(n) \
    for (i = 0; i < n; i++) { \
        rc[i].left = VP_LIST_LEFT; \
        rc[i].top = VP_LIST_BOTTOM - (n - i) * VP_LIST_ROW; \
        rc[i].right = VP_LIST_RIGHT; \
        rc[i].bottom = rc[i].top + VP_LIST_ROW; \
    }

/* the background: black for white text */
#define VP_SET_BACKGROUND \
    if (vnt->textColor == 0xffffffff) \
        NM_SetBrushColor(dc, 0); \
    else \
        NM_SetBrushColor(dc, 0xffffff);

#define VP_DRAW_BUTTON(button, pic) \
    NM_FillBoxWithBitmap(dc, vnt->buttons[VP_BTN_##button].left, 219, 36, 21, vnt->pics[VP_PIC_##pic]);

/* the text of the current sentence: where it begins and ends */
#define VP_CUT_TO_CELL(textLen, memoLen) \
    if (start + len < textLen) \
        textLen = start + len; \
    if (memoStart + memoLength < memoLen) \
        memoLen = memoStart + memoLength;
/* Has the user been recorded as long as the sentence takes, and half a second? vendor:
 * ticks (10 ms) are compared with ms */
#define VP_RECORD_TIME \
    vnt->recordNow = NM_GetTickCount(); \
    if (vnt->recordNow >= vnt->recordStart + vnt->cell.soundLen + vnt->pauseTime + 500)
/* shows vnt->page of a long sentence */
#define VP_SHOW_PAGE \
    status = VP_LayoutScreen(vnt, vnt->pageStarts[vnt->page], NM_TRUE, (NM_BOOL)vnt->pageCustoms[vnt->page]); \
    if (status) \
        return status; \
    status = VP_DrawScreen(vnt); \
    if (status) \
        return status; \
    return CTRL_SUCCESS;
#define VP_IS_LAST_CELL (vnt->curCell == vnt->cellCount - 1)
/* Does the user speak the sentence after the current one? */
#define VP_NEXT_IS_USERS (vnt->cells[vnt->curCell + 1].actor == vnt->actor)
/* after a word has been looked up: what was playing begins again */
#define VP_END_INTERRUPTION \
    vnt->interrupted = 0; \
    vnt->mp3On = 1; \
    VP_StopSound(vnt);
#define VP_CELL_INFO status = VP_GetCurCellTextInfo(vnt, &start, &len, &memoStart, &memoLen);
#define VP_CELL_ENDS \
    end = start + len - 1; \
    memoEnd = memoStart + memoLen - 1;
#define VP_RETURN_ERROR \
    if (status) \
        return status;
/* the text from the current cell on goes to the buffers */
#define VP_FILL \
    status = VP_FillTextBuf(vnt, vnt->cell.text); \
    VP_RETURN_ERROR \
    VP_CELL_INFO \
    VP_RETURN_ERROR \
    VP_CELL_ENDS
/* case from: the selection goes to to */
#define VP_SELECT(sel, from, to) \
    case from: \
        vnt->sel = to; \
        break;
#define VP_STATE_TEXT(text) NM_DrawText(dc, (char *)text, -1, &stateRect, 0x24);
/* the second text while the first is not paused */
#define VP_STATE(paused, playing) \
    if (vnt->state == VP_PAUSED) { \
        VP_STATE_TEXT(paused) \
    } else if (vnt->state == VP_PLAYING) { \
        VP_STATE_TEXT(playing) \
    }
#define VP_SET_FONT(size) \
    NM_SetFontSize(vnt->logFont, size); \
    NM_SelectFont(vnt->memDC, vnt->logFont);
/* The list of choices: rc[0] around it, rc[1] to rc[n] */
#define VP_LIST(n) \
    for (i = 1; i < n + 1; i++) { \
        rc[i].left = VP_LIST_LEFT; \
        rc[i].top = VP_LIST_BOTTOM - (n + 1 - i) * VP_LIST_ROW; \
        rc[i].right = VP_LIST_RIGHT; \
        rc[i].bottom = VP_LIST_BOTTOM - (n - i) * VP_LIST_ROW; \
    }
#define VP_LIST_FRAME \
    NM_Rectangle(dc, rc[0].left, rc[0].top, rc[0].right, rc[0].bottom); \
    VP_SET_BACKGROUND \
    NM_FillBox(dc, rc[0].left + 1, rc[0].top + 1, rc[0].right - rc[0].left - 1, rc[0].bottom - rc[0].top - 1); \
    NM_SetBrushColor(dc, NM_RGB(dc, vnt->selColor));
#define VP_LIST_SELECTED(sel, n) \
    case sel: \
        NM_FillBox(dc, rc[n].left + 1, rc[n].top + 1, rc[n].right - rc[n].left - 1, rc[n].bottom - rc[n].top); \
        break;
/* Does the user have to choose, so that nothing can be played? */
#define VP_IS_PROMPT (vnt->mode == VP_FL_PROMPT || vnt->mode == VP_ACT_SELECT || vnt->mode == VP_ACT_PROMPT)
/* a lighter background */
#define VP_TEXT_COLORS \
    NM_SetTextColor(dc, NM_RGB(dc, vnt->textColor)); \
    NM_SetBkColor(dc, NM_RGB2Pixel(dc, qRed(vnt->textColor) + 100, qGreen(vnt->textColor) + 100, \
                                   qBlue(vnt->textColor) + 100)); \
    NM_SetBkMode(dc, 0);
#define VP_CHECK_TEXT \
    VP_CHECK \
    if (!vnt->textSegs) \
        return CTRL_FAIL; \
    if (!vnt->buf) \
        return CTRL_FAIL; \
    if (!vnt->text) \
        return CTRL_FAIL; \
    if (!vnt->memo) \
        return CTRL_FAIL; \
    if (!dc) \
        return CTRL_NO_DC;
#define VP_MARK(left, top, right, bottom) \
    if (right > left) { \
        NM_SetBrushColor(dc, NM_RGB(dc, vnt->selColor)); \
        NM_FillBox(dc, left, top, right - left + 1, bottom - top + 1); \
    }
#define VP_PART(l, t, r, b) \
    vnt->parts[vnt->partCount].left = l; \
    vnt->parts[vnt->partCount].top = t; \
    vnt->parts[vnt->partCount].right = r; \
    vnt->parts[vnt->partCount].bottom = b; \
    vnt->partCount++;

short VP_GetActorNumber(T_VntPlay *vnt)
{
    short n = 0;

    VP_CHECK
    for (short i = 0; i < VP_ACTORS; i++) {
        if (strlen((char *)vnt->actors[i]) != 0)
            n++;
    }
    return n;
}

/* Leaves a question or the dialogue. */
NM_LONG VP_SkipVntPlay(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->mode == VP_ACT_SELECT || vnt->mode == VP_ACT_PROMPT) {
        vnt->mode = VP_NORMAL;
        vnt->startSound = 1;
        vnt->state = VP_PLAYING;
        VP_PlayCell(vnt, 0);
        return CTRL_SUCCESS;
    }
    if (vnt->mode == VP_FL_PROMPT && vnt->state == VP_PLAYING) {
        vnt->mode = VP_NORMAL;
        vnt->startSound = 1;
        VP_PlayNextCell(vnt);
        return CTRL_SUCCESS;
    }
    vnt->running = 0;
    return CTRL_SUCCESS;
}

NM_LONG VP_LBUTTONUPFLRead(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    VP_CHECK
    VP_IF_BUTTON(VP_BTN_FOLLOW) {
        if (vnt->mode == VP_NORMAL && vnt->state != VP_STOPPED && vnt->order == VP_IN_ORDER) {
            vnt->mode = VP_FL_LISTEN;
            vnt->state = VP_PLAYING;
            VP_PauseVntPlay(vnt);
            VP_PlayVntPlay(vnt);
        }
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}

NM_LONG VP_GetCurCellTextInfo(T_VntPlay *vnt, NM_LONG *text, NM_LONG *textLen, NM_LONG *memo, NM_LONG *memoLen)
{
    NM_LONG i = 0;

    VP_CHECK
    if (!vnt->buf)
        return CTRL_FAIL;
    if (!vnt->text)
        return CTRL_FAIL;
    if (!vnt->memo)
        return CTRL_FAIL;
    if ((NM_LONG)vnt->cells[vnt->curCell].text != vnt->bufPos)
        return CTRL_BAD_INDEX;
    *text = 0;
    *textLen = 0;
    *memo = 0;
    *memoLen = 0;
    for (i = vnt->curCell; i < vnt->cellCount; i++) {
        *text += *textLen;
        *memo += *memoLen;
        *textLen = vnt->cells[i].textLen;
        *memoLen = vnt->cells[i].memoLen;
        if (vnt->cell.text == vnt->cells[i].text) {
            if (*text + *textLen <= vnt->textLen && *memo + *memoLen <= vnt->memoLen)
                return CTRL_SUCCESS;
            return CTRL_BAD_INDEX;
        }
    }
    return CTRL_BAD_INDEX;
}

/* The places of the rows: with a hole two pieces beside it, or one above and below. */
NM_LONG VP_CalcDrawArea(T_VntPlay *vnt)
{
    NM_LONG i = 0;
    NM_LONG minW = 0;
    NM_LONG w = 0;
    NM_LONG margin = 0;
    NM_LONG y = 0;
    T_VntSegment *left = 0;
    T_VntSegment *right = 0;
    NM_RECT area;
    NM_RECT hole;

    VP_CHECK
    minW = vnt->rowH;
    w = vnt->area.right - vnt->area.left + 1;
    margin = 1;
    area = vnt->area;
    hole = vnt->hole;
    if (vnt->holeMode == 0
        || (vnt->holeMode == 1
            && (hole.left >= area.right || hole.right <= area.left || hole.top >= area.bottom
                || hole.bottom <= area.top))) {
        vnt->partCount = 1;
        vnt->parts[0] = area;
        y = vnt->area.top;
        for (i = 0; i < vnt->rows; i++, y += vnt->rowH) {
            left = &vnt->textSegs[i * 2];
            left->x = vnt->area.left;
            left->y = y;
            left->w = w;
            left->x++;
            left->w -= 2;
            right = &vnt->textSegs[i * 2 + 1];
            right->x = vnt->area.right;
            right->y = y;
            right->w = 0;
        }
    } else {
        NM_LONG leftX = 0;
        NM_LONG leftEnd = 0;
        NM_LONG rightX = 0;
        NM_LONG rightEnd = 0;
        NM_LONG topY = 0;
        NM_LONG topEnd = 0;
        NM_LONG bottomY = 0;
        NM_LONG bottomEnd = 0;
        NM_LONG n = 0;
        NM_LONG yEnd = 0;
        if (hole.left < area.left)
            hole.left = area.left;
        if (hole.right > area.right)
            hole.right = area.right;
        if (hole.top < area.top)
            hole.top = area.top;
        if (hole.bottom > area.bottom)
            hole.bottom = area.bottom;
        leftX = area.left;
        leftEnd = hole.left - 1;
        rightX = hole.right + 1;
        rightEnd = area.right;
        topY = area.top;
        topEnd = hole.top - 1;
        bottomY = hole.bottom + 1;
        bottomEnd = area.bottom;
        vnt->partCount = 0;
        if (leftEnd >= leftX) {
            VP_PART(leftX, topY, leftEnd, bottomEnd)
        }
        if (rightEnd >= rightX) {
            VP_PART(rightX, topY, rightEnd, bottomEnd)
        }
        if (topEnd >= topY) {
            VP_PART(leftEnd + 1, topY, rightX - 1, topEnd)
        }
        if (bottomEnd >= bottomY) {
            VP_PART(leftEnd + 1, bottomY, rightX - 1, bottomEnd)
        }
        for (i = 0; i < vnt->rows; i++, y += vnt->rowH) {       /* vendor: from 0, not area.top */
            yEnd = y + vnt->rowH - 1;
            left = &vnt->textSegs[n * 2];
            right = &vnt->textSegs[n * 2 + 1];
            if ((y >= hole.top && y <= hole.bottom) || (yEnd >= hole.top && yEnd <= hole.bottom)) {
                left->x = leftX;
                left->y = y;
                left->w = leftEnd - leftX + 1;
                right->x = rightX;
                right->y = y;
                right->w = rightEnd - rightX + 1;
            } else {
                left->x = vnt->area.left;
                left->y = y;
                left->w = w;
                right->x = vnt->area.right;
                right->y = y;
                right->w = 0;
            }
            left->x += margin;
            left->w -= margin * 2;
            right->x += margin;
            right->w -= margin * 2;
            if (left->w < minW)
                left->w = 0;
            if (right->w < minW)
                right->w = 0;
            if (left->w == 0 && right->w == 0)
                continue;
            else
                n++;
        }
        vnt->rows = n;
        /* only whole rows, all below the hole: up to it */
        NM_LONG move = 1;
        NM_LONG dy = 0;
        for (i = 0; i < vnt->rows; i++) {
            left = &vnt->textSegs[i * 2];
            right = &vnt->textSegs[i * 2 + 1];
            if (w - margin * 2 == left->w) {
                if (left->y >= hole.bottom + 1) {
                    dy = left->y - hole.bottom - 1;
                    break;
                }
            } else {
                move = 0;
                break;
            }
        }
        if (move && dy > 0) {
            for (; i < vnt->rows; i++) {
                left = &vnt->textSegs[i * 2];
                right = &vnt->textSegs[i * 2 + 1];
                left->y -= dy;
                right->y -= dy;
            }
        }
    }
    for (i = 0; i < VP_SEGMENTS; i++)
        vnt->memoSegs[i] = vnt->textSegs[i];
    return CTRL_SUCCESS;
}

/* What comes after the current sentence. */
NM_LONG VP_PlayNextCell(T_VntPlay *vnt)
{
    NM_DWORD addr = 0;
    NM_LONG again = 0;          /* the sound begins anew, it does not simply go on */
    unsigned char status = 0;

    VP_CHECK
    switch (vnt->mode) {
    case VP_REPEAT:
        addr = vnt->cell.addr;
        vnt->mode = VP_NORMAL;
        again = 1;
        break;
    case VP_REREAD:
        addr = vnt->cell.addr;
        again = 1;
        break;
    case VP_AB_PLAY:
        if (vnt->abState == 2) {
            if (vnt->cell.addr == vnt->abTo) {
                addr = vnt->abFrom;
                again = 1;
            } else
                addr = vnt->cell.next;
        } else if (vnt->abState == 1)
            addr = vnt->cell.next;
        break;
    case VP_FL_LISTEN:
        vnt->mode = VP_FL_RECORD;
        VP_PauseVntPlay(vnt);
        VP_RecordFLVoice(vnt);
        usleep(50000);
        vnt->recordStart = NM_GetTickCount();
        VP_DrawScreen(vnt);
        return status;
    case VP_FL_CMP_ORIGINAL:
        vnt->mode = VP_FL_CMP_RECORD;
        VP_PauseVntPlay(vnt);
        VP_DrawScreen(vnt);
        VP_PlayFLRecordVoice(vnt);
        return status;
    case VP_ACT_RECORD:
        addr = vnt->cell.next;
        if (VP_IS_LAST_CELL)
            break;
        if (VP_NEXT_IS_USERS) {
            vnt->startSound = 0;
            vnt->recordStart = NM_GetTickCount();
            VP_RecordActVoice(vnt, vnt->curCell + 1);
        } else {
            vnt->mode = VP_ACT_LISTEN;
            again = 1;
        }
        break;
    case VP_ACT_LISTEN:
    case VP_ACT_ORIGINAL:
        addr = vnt->cell.next;
        if (VP_IS_LAST_CELL)
            break;
        if (VP_NEXT_IS_USERS) {
            vnt->mode = VP_ACT_RECORD;
            VP_StopSound(vnt);
            vnt->startSound = 0;
            vnt->recordStart = NM_GetTickCount();
            VP_RecordActVoice(vnt, vnt->curCell + 1);
        } else
            vnt->mode = VP_ACT_LISTEN;
        break;
    case VP_ACT_REPEAT:
        addr = vnt->cell.addr;
        vnt->mode = VP_ACT_LISTEN;
        again = 1;
        break;
    case VP_ACT_CMP_RECORD:
        if (vnt->curCell == vnt->lastActCell) {
            VP_ActPlayRecordFinish(vnt);
            return status;
        }
        addr = vnt->cell.next;
        if (VP_IS_LAST_CELL)
            break;
        if (VP_NEXT_IS_USERS) {
            vnt->startSound = 0;
            VP_PlayActRecordVoice(vnt, vnt->curCell + 1);
        } else {
            vnt->mode = VP_ACT_CMP_ORIGINAL;
            again = 1;
        }
        break;
    case VP_ACT_CMP_ORIGINAL:
        if (vnt->curCell == vnt->lastActCell) {
            VP_ActPlayRecordFinish(vnt);
            return status;
        }
        addr = vnt->cell.next;
        if (VP_IS_LAST_CELL)
            break;
        if (VP_NEXT_IS_USERS) {
            vnt->mode = VP_ACT_CMP_RECORD;
            VP_StopSound(vnt);
            vnt->startSound = 0;
            VP_PlayActRecordVoice(vnt, vnt->curCell + 1);
        }
        break;
    case VP_NORMAL:
        switch (vnt->order) {
        case VP_IN_ORDER:
            addr = vnt->cell.next;
            break;
        case VP_THREE_TIMES:
            if (vnt->startSound == 1) {
                addr = vnt->cell.next;
                vnt->times = 1;
            } else if (vnt->times < 3) {
                vnt->times++;
                addr = vnt->cell.addr;
                again = 1;
            } else if (vnt->times >= 3) {
                addr = vnt->cell.next;
                vnt->times = 1;
            }
            break;
        case VP_BACKWARDS:
            addr = vnt->cell.prev;
            again = 1;
            break;
        case VP_AT_RANDOM:
            if (vnt->randomNext < vnt->cellCount) {
                addr = vnt->cells[vnt->randomCells[vnt->randomNext]].addr;
                again = 1;
                vnt->randomNext++;
            } else
                addr = CTRL_NO_ADDR;
            break;
        }
        break;
    }
    if (addr == CTRL_NO_ADDR) {
        if (!vnt->type)
            return VP_SkipVntPlay(vnt);
        return VP_PlayFinish(vnt);
    }
    if (again == 1) {
        VP_StopSound(vnt);
        if (vnt->abState == 2 && vnt->cell.addr == vnt->abTo) {
            puts("------VNT_AB_PLAY-------usleep(80000)-----------");
            usleep(80000);
        }
        vnt->startSound = 1;
        vnt->started = 1;
    }
    status = VP_PlayCell(vnt, addr);
    if (again == 1) {
        vnt->startSound = 0;
        vnt->started = 0;
    }
    return status;
}

NM_LONG VP_IsCharInCurScreen(T_VntPlay *vnt, NM_LONG pos)
{
    NM_LONG i = 0;
    NM_LONG start = 0;
    NM_LONG end = 0;
    T_VntSegment *seg = 0;

    if (!vnt)
        return 0;
    if (!vnt->textSegs)
        return 0;
    for (i = 0; i < vnt->textRows; i++) {
        seg = &vnt->textSegs[i * 2];
        if (seg->len > 0) {
            start = seg->start;
            end = start + seg->len - 1;
            if (pos >= start && pos <= end)
                return 1;
        }
        seg = &vnt->textSegs[i * 2 + 1];
        if (seg->len > 0) {
            start = seg->start;
            end = start + seg->len - 1;
            if (pos >= start && pos <= end)
                return 1;
        }
    }
    return 0;
}

NM_LONG VP_Repeat(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->mode == VP_NORMAL)
        vnt->mode = VP_REPEAT;
    return CTRL_SUCCESS;
}

NM_LONG VP_ReRead(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->mode == VP_NORMAL)
        vnt->mode = VP_REREAD;
    else if (vnt->mode == VP_REREAD)
        vnt->mode = VP_NORMAL;
    return CTRL_SUCCESS;
}

NM_LONG VP_PlayVnt(unsigned char *para, NM_BOOL extended)
{
    T_EBookEnv *env = 0;
    T_VntPlay *vnt = 0;
    unsigned char status = 0;
    T_MSG msg;

    memset(&msg, 0, sizeof(T_MSG));
    if (!para)
        return CTRL_FAIL;
    env = EB_GetEnvPtr();
    if (!env)
        return CTRL_FAIL;
    vnt = &env->vnt;
    status = VP_DestroyVntPlay(vnt);
    status = VP_CreateVntPlay(vnt, para, extended);
    if (status)
        return status;
    status = VP_InitVntPlay(vnt);
    if (status)
        return status;
    NM_SendMessage(NM_GetWindow(), 1017, 4, 0);
    vnt->startSound = 1;
    status = VP_PlayCell(vnt, 0);
    if (status) {
        vnt->startSound = 0;
        return status;
    }
    vnt->running = 1;
    while (1) {
        CTRL_WAIT(vnt->running)
        if (VP_CurrentUnitIsOver(vnt))
            VP_OnSoundIdle(vnt);
        VP_Record(vnt);
        if (NM_PeekMessage(&msg) == 0) {
            if (msg.message == NM_MSG_COMMAND) {
                NM_LONG cmd = 0;
                cmd = (short)msg.wParam;
            }
        }
        CTRL_IF_KEY(msg, CTRL_KEY_NO) {
            VP_SkipVntPlay(vnt);
            continue;
        }
        CTRL_IF_KEY(msg, CTRL_KEY_OK)
            VP_OnKeyOk(vnt);
        NM_NeplayerProcess();
    }
    if (IsMp3OnIdle() == 0) {
        StopMp3();
        DestroyMp3();
    }
    VP_STOP_RECORDING
    if (IsPlayWAVOnIdle() == 0) {
        VP_STOP_WAV
    }
    status = VP_DestroyVntPlay(vnt);
    NM_SendMessage(NM_GetWindow(), 1018, 0, 0);
    return CTRL_SUCCESS;
}

NM_LONG VP_OnMsg(QWidget *, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_EBookEnv *env = 0;
    T_VntPlay *vnt = 0;

    env = EB_GetEnvPtr();
    if (!env)
        return CTRL_FAIL;
    vnt = &env->vnt;
    if (!vnt->running)
        return CTRL_SUCCESS;
    switch (message) {
    case NM_MSG_SETCURSOR:
        VP_DrawScreen(vnt);
        break;
    case NM_MSG_KEYDOWN: {
        NM_LONG key = wParam;
        switch (key) {
        case CTRL_KEY_LEFT:
            VP_OnKeyLeft(vnt);
            break;
        case CTRL_KEY_RIGHT:
            VP_OnKeyRight(vnt);
            break;
        case CTRL_KEY_UP:
            VP_OnKeyUp(vnt);
            break;
        case CTRL_KEY_DOWN:
            VP_OnKeyDown(vnt);
            break;
        case '1':
            VP_Repeat(vnt);
            break;
        case 'A':
        case 'B':
            VP_AB(vnt);
            VP_DrawScreen(vnt);
            break;
        case '3':
            VP_ChangeDispMode(vnt);
            break;
        }
        break;
    }
    case NM_MSG_LBUTTONUP: {
        NM_LONG x = 0;
        NM_LONG y = 0;
        x = CTRL_X(lParam);
        y = CTRL_Y(lParam);
        if (vnt->type)
            VP_LBUTTONUP(vnt, x, y);
        break;
    }
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case 1003:
            VP_OnKeyPageup(vnt);
            break;
        case 1004:
            VP_OnKeyPagedown(vnt);
            break;
        case NM_CMD_STOP:
            puts("------EV_NEPSTOP--------");
            VP_SkipVntPlay(vnt);
            break;
        case NM_CMD_PAUSE:
            if (vnt->state == VP_PLAYING)
                VP_PRESS_PLAY
            break;
        case NM_CMD_CONTINUE:
            if (vnt->state)
                VP_PRESS_PLAY
            break;
        }
        break;
    }
    }
    return CTRL_SUCCESS;
}

NM_LONG VP_CreateVntPlay(T_VntPlay *vnt, unsigned char *para, NM_BOOL extended)
{
    unsigned char status = 0;
    unsigned char *p = 0;
    NM_LONG id = 0;
    NM_LONG color = 0;
    NM_LONG selColor = 0;
    NM_LONG hole = 0;
    NM_LONG left = 0;
    NM_LONG top = 0;
    NM_LONG right = 0;
    NM_LONG bottom = 0;
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_DWORD len = 0;
    T_VntHeadFormat head;
    QFont font;

    VP_CHECK
    if (!para)
        return CTRL_FAIL;
    VP_DestroyVntPlay(vnt);
    memset(&vnt->wordRect, 0, sizeof(NM_RECT));
    vnt->dc = NM_GetDC(NM_GetWindow());
    vnt->type = NM_GetVntPlayType();
    vnt->memDC = NM_CreateCompatibleDCEx(vnt->dc, NM_SCREEN_W, NM_SCREEN_H);
    if (!vnt->memDC)
        return CTRL_NO_MEMDC;
    if (vnt->type) {
        InitPicture(vnt);
        vnt->interrupted = 0;
    }
    font = NM_GetCurFont(vnt->memDC);
    NM_SetFontSize(&font, 16);
    vnt->logFont = NM_CreateLogFontIndirect(&font);
    NM_SelectFont(vnt->memDC, vnt->logFont);
    p = para;
    id = NM_GETWORD(p);
    p += 2;
    vnt->soundType = *p;
    p++;
    if (extended) {
        color = *p;
        p++;
        selColor = *p;
        p++;
        hole = *p;
        p++;
        left = NM_GETHLWORD(p);
        top = NM_GETHLWORD(p + 2);
        right = NM_GETHLWORD(p + 4);
        bottom = NM_GETHLWORD(p + 6);
        color = 255;            /* vendor: the movie's colours are not used */
        selColor = 4;
        vnt->type = VP_PLAIN;
        if (left == 0 && top == 0 && right == NM_SCREEN_W && bottom == NM_SCREEN_H && hole == 0)
            vnt->type = VP_SEEHEAR;
    } else {
        color = 255;
        selColor = 4;
        hole = 1;
        left = -1;
        top = -1;
        right = -1;
        bottom = -1;
    }
    status = NM_GetResourcePtr(NM_RES_4, id, &fp, &offset, &len);
    if (status)
        return status;
    vnt->fp = fp;
    vnt->offset = offset;
    vnt->len = len;
    status = VP_ReadHeadFormat(vnt, &head);
    if (status)
        return status;
    vnt->cellCount = NM_Get3ByteToDWord(head.count);
    vnt->cellsPos = NM_Get3ByteToDWord(head.cells);
    vnt->textPos = NM_Get3ByteToDWord(head.text);
    vnt->soundPos = NM_Get3ByteToDWord(head.sound);
    vnt->soundEnd = NM_Get3ByteToDWord(head.soundEnd);
    vnt->textColor = NM_GetWindow()->colorGroup().foreground().rgb();
    if (selColor == 0) {
        vnt->noSel = 1;
        vnt->selColor = 0;
    } else {
        vnt->noSel = 0;
        if (selColor == 255)
            vnt->selColor = 0;
        else
            vnt->selColor = NM_GetColorByIndex(selColor - 1);
    }
    if (!hole) {
        vnt->holeMode = 0;
        vnt->area.left = left;
        vnt->area.right = right;
        vnt->area.top = top;
        vnt->area.bottom = bottom;
        vnt->hole.left = 0;
        vnt->hole.right = 0;
        vnt->hole.top = 0;
        vnt->hole.bottom = 0;
    } else {
        vnt->holeMode = 1;
        vnt->hole.left = left;
        vnt->hole.right = right;
        vnt->hole.top = top;
        vnt->hole.bottom = bottom;
        vnt->area.left = 0;
        vnt->area.right = 0;
        vnt->area.top = 0;
        vnt->area.bottom = 0;
    }
#define VP_ALLOC(p, type, size) \
    p = (type *)NM_Malloc(size); \
    if (!p) \
        return CTRL_FAIL; \
    memset(p, 0, size);
    VP_ALLOC(vnt->pageStarts, NM_DWORD, VP_PAGES * sizeof(NM_DWORD))
    VP_ALLOC(vnt->pageCustoms, NM_LONG, VP_PAGES * sizeof(NM_LONG))
    VP_ALLOC(vnt->textSegs, T_VntSegment, VP_SEGMENTS * sizeof(T_VntSegment))
    VP_ALLOC(vnt->memoSegs, T_VntSegment, VP_SEGMENTS * sizeof(T_VntSegment))
    VP_ALLOC(vnt->buf, unsigned char, VP_BUF)
    VP_ALLOC(vnt->text, unsigned char, VP_BUF)
    VP_ALLOC(vnt->memo, unsigned char, VP_BUF)
    status = VP_GetWholeTextLen(vnt);
    if (vnt->type) {
        status = VP_GetActorName(vnt);
        vnt->actorCount = VP_GetActorNumber(vnt);
    }
    if (status)
        return status;
    return CTRL_SUCCESS;
}

NM_LONG InitPicture(T_VntPlay *vnt)
{
    VP_CHECK
    unsigned short i = 0;
    unsigned short n = 0;
    const char *names[VP_PICS] = {
        "BTN_CLOSE", "TITLEBAR_BG",
        "3times", "3times_clk", "3times_gry",
        "a", "a_clk", "a_gry",
        "ab", "ab_clk", "ab_gry",
        "act", "act_clk", "act_gry",
        "b", "b_clk", "b_gry",
        "bg",
        "button", "button_clk", "button_gry",
        "chi", "chi_clk", "chi_gry",
        "chi_eng", "chi_eng_clk", "chi_eng_gry",
        "converse", "converse_clk", "converse_gry",
        "disorder", "disorder_clk", "disorder_gry",
        "eng", "eng_clk", "eng_gry",
        "follow", "follow_clk", "follow_gry",
        "font", "font_clk", "font_gry",
        "foreign", "foreign_clk", "foreign_gry",
        "inorder", "inorder_clk", "inorder_gry",
        "original", "original_clk", "original_gry",
        "pause_gry", "pause", "pause_clk",
        "play", "play_clk", "play_gry",
        "readagain", "readagain_clk", "readagain_gry",
        "repeat", "repeat_clk", "repeat_gry",
        "stop", "stop_clk", "stop_gry",
        "volume", "volume_clk", "volume_gry",
        "help", "sort", "fill", "sort_gry", "fill_gry"
    };

    n = sizeof(names) / sizeof(names[0]);
    for (i = 0; i < n; i++)
        vnt->pics[i] = new QPixmap;
    for (i = 0; i < n; i++)
        Vnt_InitBgPicture(vnt->pics[i], (unsigned char *)names[i]);
    for (i = 0; i < VP_BUTTONS; i++) {
        if (i == 0)
            vnt->buttons[i].left = 5;
        else
            vnt->buttons[i].left = vnt->buttons[i - 1].right + 3;
        vnt->buttons[i].top = 219;
        vnt->buttons[i].right = vnt->buttons[i].left + 36;
        vnt->buttons[i].bottom = 240;
    }
    return CTRL_SUCCESS;
}

NM_LONG Vnt_InitBgPicture(QPixmap *picture, unsigned char *name)
{
    char file[100];

    if (!picture)
        return 0;
    memset(file, 0, sizeof(file));
    strcpy(file, getenv("OPIEDIR"));
    strcat(file, "/pics/np1000/Acsync/");
    strcat(file, (char *)name);
    strcat(file, ".png");
    if (NM_LoadBitmap(0, picture, file)) {
        printf("----------------PicPath=%s---------------------\n", file);
        return 0;
    }
    return 1;
}

/* Finds the roles: the names before ':' at the beginning of the sentences. */
NM_LONG VP_GetActorName(T_VntPlay *vnt)
{
    NM_LONG i = 0;
    NM_LONG len = 0;
    NM_LONG n = 0;
    NM_LONG start = 0;
    NM_LONG textLen = 0;
    NM_LONG pos = 0;
    NM_LONG bufLen = 0;
    NM_LONG first = 0;
    NM_LONG left = 0;
    short actor = -1;
    unsigned char buf[VP_BUF];
    unsigned char text[VP_BUF + 1];

    VP_CHECK
    if (!vnt->buf)
        return CTRL_FAIL;
    if (!vnt->fp)
        return CTRL_READ_ERROR;
    left = vnt->wholeTextLen;
    len = NM_MIN(left, VP_BUF);
    for (i = 0; i < VP_ACTORS; i++)
        memset(vnt->actors[i], 0, VP_ACTOR_NAME);
    vnt->randomCells = (short *)malloc(vnt->cellCount * sizeof(short));     /* vendor: freed with NM_Free */
    if (!vnt->randomCells)
        return CTRL_FAIL;
    memset(vnt->randomCells, 0, vnt->cellCount * sizeof(short));
    while (1) {
        memset(buf, 0, sizeof(buf));
        memset(text, 0, sizeof(text));
        n = NM_ReadNepFile(vnt->fp, vnt->offset + vnt->textPos + pos, buf, len);
        bufLen = n;
        if (n < 0)
            return CTRL_READ_ERROR;
        for (i = first; i < vnt->cellCount; i++) {
            start = vnt->cells[i].text - pos;
            if (bufLen - start < (NM_LONG)vnt->cells[i].textLen)
                break;
            textLen = NM_MIN((NM_LONG)vnt->cells[i].textLen, bufLen - start);
            if (textLen > 0) {
                memcpy(text, &buf[start], textLen);
                actor = VP_SelectName(text, vnt);
                if (actor != -1)
                    vnt->cells[i].actor = actor + 1;
                memset(text, 0, sizeof(text));
            }
        }
        if (i == vnt->cellCount)
            break;
        first = i;
        pos = vnt->cells[i].text;
        left = vnt->wholeTextLen - pos;
        len = NM_MIN(left, VP_BUF);
    }
    return CTRL_SUCCESS;
}

short VP_SelectName(unsigned char *text, T_VntPlay *vnt)
{
    short i = 0;
    char name[VP_ACTOR_NAME + 1];

    if (!text)
        return CTRL_FAIL;
    memset(name, 0, sizeof(name));
    i = 0;
    while (1) {
        if (i >= 16)
            break;
        if (!text[i])
            break;
        if (text[i] == ':') {
            strncpy(name, (char *)text, i);
            break;
        }
        i++;
    }
    if (strlen(name) == 0)
        return -1;
    for (i = 0; i < VP_ACTORS; i++) {
        if (strlen((char *)vnt->actors[i]) == 0) {
#ifndef __mips__
            name[VP_ACTOR_NAME - 1] = 0;
#endif
            strcpy((char *)vnt->actors[i], name);       /* vendor: a name of 15 bytes is too long */
            return i;
        }
        if (strcmp((char *)vnt->actors[i], name) == 0)
            return i;
    }
    return -1;
}

NM_LONG VP_DestroyVntPlay(T_VntPlay *vnt)
{
    char cmd[256];

    VP_CHECK
    VP_StopSound(vnt);
    NM_SAFE_FREE(vnt->pageStarts)
    NM_SAFE_FREE(vnt->pageCustoms)
    NM_SAFE_FREE(vnt->textSegs)
    NM_SAFE_FREE(vnt->memoSegs)
    NM_SAFE_FREE(vnt->cells)
    NM_SAFE_FREE(vnt->buf)
    NM_SAFE_FREE(vnt->text)
    NM_SAFE_FREE(vnt->memo)
    if (vnt->memDC) {
        NM_DeleteMemDC(vnt->memDC);
        vnt->memDC = 0;
    }
    if (vnt->dc) {
        NM_ReleaseDC(vnt->dc);
        vnt->dc = 0;
    }
    if (vnt->logFont) {
        NM_DestroyLogFont(vnt->logFont);
        vnt->logFont = 0;
    }
    if (vnt->type) {
        for (NM_LONG i = 0; i < VP_PICS - 1; i++) {     /* vendor: the last one leaks */
            if (vnt->pics[i]) {
                delete vnt->pics[i];
                vnt->pics[i] = 0;
            }
        }
    }
    NM_SAFE_FREE(vnt->randomCells)
#ifdef NOAH_HOST_PORT
    noahRemoveTmp("VP_Record*.wav");
#else
    sprintf(cmd, "rm %s*.wav", "/tmp/");
    system(cmd);
#endif
    memset(vnt, 0, sizeof(T_VntPlay));
    return CTRL_SUCCESS;
}

NM_LONG VP_InitVntPlay(T_VntPlay *vnt)
{
    unsigned char status = 0;
    NM_LONG w = 0;
    NM_LONG h = 0;
    QPainter *dc = 0;
    NM_RECT rc;

    VP_CHECK
    dc = vnt->memDC;
    if (vnt->holeMode == 1) {
        if (vnt->type) {
            vnt->area.left = 5;
            vnt->area.top = 33;
            vnt->area.bottom = 211;
            vnt->area.right = 315;
        } else {
            vnt->area.left = 0;
            vnt->area.top = 0;
            vnt->area.bottom = NM_SCREEN_H - 1;
            vnt->area.right = NM_SCREEN_W - 1;
        }
    } else {
        if (vnt->type) {
            vnt->area.left = 5;
            vnt->area.top = 33;
            vnt->area.bottom = 211;
            vnt->area.right = 315;
        }
    }
    rc = vnt->area;
    w = rc.right - rc.left + 1;
    h = rc.bottom - rc.top + 1;
    vnt->rowH = NM_GetFontHeight(dc);
    vnt->rowH += 2;
    if (!h || !vnt->rowH)
        vnt->rows = 1;
    else
        vnt->rows = h / vnt->rowH;
    status = VP_CalcDrawArea(vnt);
    if (status)
        return status;
    return CTRL_SUCCESS;
}

NM_LONG VP_Record(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->type) {
        if (vnt->mode == VP_FL_RECORD) {
            if (vnt->state == VP_PLAYING) {
                VP_RECORD_TIME {
                    VP_STOP_RECORDING
                    usleep(250000);
                    vnt->pauseTime = 0;
                    vnt->mode = VP_FL_CMP_ORIGINAL;
                    VP_PlayVntPlay(vnt);
                }
            }
        } else if (vnt->mode == VP_FL_CMP_RECORD) {
            if (vnt->state == VP_PLAYING) {
                if (IsPlayWAVOnIdle()) {
                    VP_STOP_WAV
                    vnt->mode = VP_FL_PROMPT;
                    vnt->promptSel = 0;
                    usleep(250000);
                    VP_DrawScreen(vnt);
                }
            }
        } else if (vnt->mode == VP_ACT_RECORD) {
            if (vnt->state == VP_PLAYING) {
                VP_RECORD_TIME {
                    VP_STOP_RECORDING
                    vnt->pauseTime = 0;
                    usleep(500000);
                    VP_PlayNextCell(vnt);
                }
            }
        } else if (vnt->mode == VP_ACT_CMP_RECORD) {
            if (vnt->state == VP_PLAYING) {
                if (IsPlayWAVOnIdle()) {
                    VP_STOP_WAV
                    usleep(250000);
                    VP_PlayNextCell(vnt);
                }
            }
        }
    }
    return CTRL_SUCCESS;
}

NM_LONG VP_OnSoundIdle(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->order == VP_BACKWARDS) {
        if (vnt->cell.prev == CTRL_NO_ADDR)
            return VP_PlayFinish(vnt);
        VP_PlayNextCell(vnt);
        return CTRL_SUCCESS;
    }
    if (vnt->order == VP_AT_RANDOM) {
        if (vnt->randomNext >= vnt->cellCount)
            return VP_PlayFinish(vnt);
        VP_PlayNextCell(vnt);
        return CTRL_SUCCESS;
    }
    if (vnt->cell.next == CTRL_NO_ADDR && vnt->mode != VP_FL_LISTEN && vnt->mode != VP_FL_CMP_ORIGINAL
        && vnt->mode != VP_REREAD) {
        if (!vnt->type)
            return VP_SkipVntPlay(vnt);
        return VP_PlayFinish(vnt);
    }
    VP_PlayNextCell(vnt);
    return CTRL_SUCCESS;
}

NM_LONG VP_OnKeyRight(T_VntPlay *vnt)
{
    VP_CHECK
    return VP_OnKeyDown(vnt);
}

NM_LONG VP_OnKeyPagedown(T_VntPlay *vnt)
{
    VP_CHECK
    VP_OnKeyDown(vnt);
    return CTRL_SUCCESS;
}

NM_LONG VP_OnKeyDown(T_VntPlay *vnt)
{
    unsigned char status = 0;

    VP_CHECK
    if (vnt->state)
        return status;
    if (VP_OnKeyDownPrompt(vnt) == 0)
        return status;
    if (vnt->dispMode == 0 && vnt->page >= -1 && vnt->page + 1 <= vnt->pageCount - 1) {
        vnt->page++;
        VP_SHOW_PAGE
    }
    VP_StopSound(vnt);
    vnt->startSound = 1;
    vnt->started = 1;
    VP_PlayNextCell(vnt);
    vnt->startSound = 0;
    vnt->started = 0;
    return CTRL_SUCCESS;
}

NM_LONG VP_OnKeyOk(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->mode == VP_ACT_SELECT) {
        switch (vnt->actorSel) {
        case 0:
            vnt->actor = 1;
            break;
        case 1:
            vnt->actor = 2;
            break;
        case 2:
            vnt->actor = 3;
            break;
        case 3:
            vnt->actor = 4;
            break;
        }
        vnt->mode = VP_ACT_LISTEN;
        vnt->state = VP_PLAYING;
        VP_BEGIN_ACT
        return CTRL_SUCCESS;
    }
    if (vnt->mode == VP_FL_PROMPT && vnt->state == VP_PLAYING) {
        switch (vnt->promptSel) {
        case 0:
            vnt->mode = VP_FL_LISTEN;
            VP_PlayVntPlay(vnt);
            return CTRL_SUCCESS;
        case 1:
            vnt->mode = VP_FL_CMP_ORIGINAL;
            VP_PlayVntPlay(vnt);
            return CTRL_SUCCESS;
        case 2:
            vnt->mode = VP_NORMAL;
            vnt->startSound = 1;
            VP_PlayNextCell(vnt);
            return CTRL_SUCCESS;
        case 3:
            vnt->mode = VP_NORMAL;
            vnt->startSound = 1;
            VP_PlayPrevCell(vnt);
            vnt->mode = VP_FL_LISTEN;
            VP_DrawScreen(vnt);
            return CTRL_SUCCESS;
        case 4:
            vnt->mode = VP_NORMAL;
            vnt->startSound = 1;
            VP_PlayNextCell(vnt);
            vnt->mode = VP_FL_LISTEN;
            VP_DrawScreen(vnt);
            return CTRL_SUCCESS;
        }
    }
    if (vnt->mode == VP_ACT_PROMPT) {
        switch (vnt->promptSel) {
        case 0:
            vnt->mode = VP_ACT_LISTEN;
            vnt->state = VP_PLAYING;
            VP_BEGIN_ACT
            return CTRL_SUCCESS;
        case 1:
            vnt->mode = VP_ACT_CMP_ORIGINAL;
            VP_BEGIN_ACT_CMP
            return CTRL_SUCCESS;
        case 2:
            vnt->mode = VP_NORMAL;
            vnt->startSound = 0;
            vnt->state = VP_STOPPED;
            VP_PlayCell(vnt, 0);
            return CTRL_SUCCESS;
        }
    }
    VP_ChangeDispMode(vnt);
    return CTRL_SUCCESS;
}

NM_LONG VP_LBUTTONUPOnFLReadPrompt(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    short i;
    NM_RECT rc[5];

    VP_CHECK
    VP_LIST_RECTS(5)
    if (vnt->mode == VP_FL_PROMPT && vnt->state == VP_PLAYING) {
        if (NM_PtInRect(&rc[0], x, y)) {
            vnt->mode = VP_NORMAL;
            vnt->startSound = 1;
            VP_PlayPrevCell(vnt);
            vnt->mode = VP_FL_LISTEN;
            VP_DrawScreen(vnt);
            return CTRL_SUCCESS;
        }
        if (NM_PtInRect(&rc[1], x, y)) {
            vnt->mode = VP_NORMAL;
            vnt->startSound = 1;
            VP_PlayNextCell(vnt);
            vnt->mode = VP_FL_LISTEN;
            VP_DrawScreen(vnt);
            return CTRL_SUCCESS;
        }
        if (NM_PtInRect(&rc[2], x, y)) {
            vnt->mode = VP_FL_LISTEN;
            VP_PlayVntPlay(vnt);
            return CTRL_SUCCESS;
        }
        if (NM_PtInRect(&rc[3], x, y)) {
            vnt->mode = VP_FL_CMP_ORIGINAL;
            VP_PlayVntPlay(vnt);
            return CTRL_SUCCESS;
        }
        vnt->mode = VP_NORMAL;
        vnt->startSound = 1;
        VP_PlayNextCell(vnt);
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}

NM_DWORD VP_Get3ByteToDWord(unsigned char *p)
{
    if (!p)
        return 0;
    if (memcmp(p, "\xff\xff\xff", 3) == 0)
        return 0;
    return NM_Get3ByteToDWord(p);
}

NM_LONG VP_ReadHeadFormat(T_VntPlay *vnt, T_VntHeadFormat *head)
{
    NM_LONG n = 0;

    VP_CHECK
    if (!head)
        return CTRL_FAIL;
    if (!vnt->fp)
        return CTRL_FAIL;
    n = NM_ReadNepFile(vnt->fp, vnt->offset, (unsigned char *)head, sizeof(T_VntHeadFormat));
    if (n != sizeof(T_VntHeadFormat))
        return CTRL_READ_ERROR;
    return CTRL_SUCCESS;
}

NM_LONG VP_ReadCellFormat(T_VntPlay *vnt, NM_LONG addr, T_VntCellFormat *cell)
{
    NM_LONG n = 0;

    VP_CHECK
    if (!cell)
        return CTRL_FAIL;
    if (!vnt->fp)
        return CTRL_FAIL;
    n = NM_ReadNepFile(vnt->fp, vnt->offset + vnt->cellsPos + addr, (unsigned char *)cell, sizeof(T_VntCellFormat));
    if (n != sizeof(T_VntCellFormat))
        return CTRL_READ_ERROR;
    return CTRL_SUCCESS;
}

NM_LONG VP_PlayCurCell(T_VntPlay *vnt)
{
    unsigned char status = 0;

    VP_CHECK
    if (!vnt->fp)
        return CTRL_FAIL;
    status = VP_OnCellChange(vnt);
    if (status)
        return status;
    status = VP_DrawScreen(vnt);
    if (status)
        return status;
    if (vnt->startSound == 1) {
        status = VP_PlaySoundSE(vnt, vnt->cell.sound, vnt->cell.sound + vnt->cell.soundLen);
        if (status) {
            vnt->startSound = 0;
            return 10;
        }
        vnt->startSound = 0;
    }
    return CTRL_SUCCESS;
}

/* The current sentence must be on the screen; if it needs several screens, finds them. */
NM_LONG VP_OnCellChange(T_VntPlay *vnt)
{
    NM_LONG start = 0;
    NM_LONG len = 0;
    NM_LONG end = 0;
    NM_LONG memoStart = 0;
    NM_LONG memoLen = 0;
    NM_LONG memoEnd = 0;
    unsigned char status = 0;

    VP_CHECK
    VP_CELL_INFO
    if (status) {
        VP_FILL
        status = VP_LayoutScreen(vnt, start, NM_TRUE, NM_FALSE);
        VP_RETURN_ERROR
    } else {
        VP_CELL_ENDS
    }
    vnt->pageCount = 0;
    vnt->page = 0;
    if (VP_IsCharInCurScreen(vnt, start) && VP_IsCharInCurScreen(vnt, end)) {
        VP_LayoutScreen(vnt, 0, NM_FALSE, NM_FALSE);
        return CTRL_SUCCESS;
    }
    if (start < 0 || start >= vnt->textLen || end < 0 || end >= vnt->textLen) {
        VP_FILL
    }
    status = VP_LayoutScreen(vnt, start, NM_TRUE, NM_FALSE);
    VP_RETURN_ERROR
    if (vnt->textRows < vnt->rows && vnt->bufPos + vnt->bufLen < vnt->wholeTextLen) {
        VP_FILL
        status = VP_LayoutScreen(vnt, start, NM_TRUE, NM_FALSE);
        VP_RETURN_ERROR
    }
    /* vendor: the end is meant */
    if (VP_IsCharInCurScreen(vnt, start) && VP_IsCharInCurScreen(vnt, start)) {
        VP_LayoutScreen(vnt, 0, NM_FALSE, NM_FALSE);
        return CTRL_SUCCESS;
    }
    NM_LONG i = 0;
    vnt->pageStarts[0] = vnt->textSegs[0].start;
    vnt->pageCustoms[0] = vnt->textSegs[0].custom;
    for (i = 1; i < VP_PAGES; i++) {
        status = VP_LayoutScreen(vnt, vnt->textSegs[2].start, NM_TRUE, vnt->textSegs[2].custom);
        VP_RETURN_ERROR
        vnt->pageStarts[i] = vnt->textSegs[0].start;
        vnt->pageCustoms[i] = vnt->textSegs[0].custom;
        if (VP_IsCharInCurScreen(vnt, end))
            break;
    }
    vnt->pageCount = i + 1 < VP_PAGES ? i + 1 : VP_PAGES;
    status = VP_LayoutScreen(vnt, vnt->pageStarts[0], NM_TRUE, (NM_BOOL)vnt->pageCustoms[0]);
    VP_RETURN_ERROR
    VP_LayoutScreen(vnt, 0, NM_FALSE, NM_FALSE);
    return CTRL_SUCCESS;
}

/* Reads the text from pos on, the beginning of a cell, and takes text and translation of
 * all cells that are complete apart. */
NM_LONG VP_FillTextBuf(T_VntPlay *vnt, NM_LONG pos)
{
    NM_LONG i = 0;
    NM_LONG len = 0;
    NM_LONG n = 0;
    NM_LONG start = 0;
    NM_LONG textLen = 0;
    NM_LONG memoStart = 0;
    NM_LONG memoLen = 0;

    VP_CHECK
    if (!vnt->buf)
        return CTRL_FAIL;
    if (!vnt->fp)
        return CTRL_READ_ERROR;
    len = vnt->wholeTextLen - pos;
    len = NM_MIN(len, VP_BUF);
    if (len <= 0)
        return CTRL_BAD_INDEX;
    vnt->bufPos = pos;
    vnt->bufLen = 0;
    memset(vnt->buf, 0, VP_BUF);
    memset(vnt->text, 0, VP_BUF);
    memset(vnt->memo, 0, VP_BUF);
    n = NM_ReadNepFile(vnt->fp, vnt->offset + vnt->textPos + pos, vnt->buf, len);
    vnt->bufLen = n;
    if (n < 0)
        return CTRL_READ_ERROR;
    vnt->curCell = -1;
    for (i = 0; i < vnt->cellCount; i++) {
        if ((NM_LONG)vnt->cells[i].text == pos) {
            vnt->curCell = i;
            break;
        }
    }
    if (vnt->curCell == -1)
        return CTRL_BAD_INDEX;
    vnt->textLen = 0;
    vnt->memoLen = 0;
    for (i = vnt->curCell; i < vnt->cellCount; i++) {
        start = vnt->cells[i].text - vnt->bufPos;
        memoStart = start + vnt->cells[i].textLen;
        if (vnt->bufLen - start < (NM_LONG)vnt->cells[i].textLen)
            break;
        if (vnt->bufLen - memoStart < (NM_LONG)vnt->cells[i].memoLen)
            break;
        textLen = NM_MIN((NM_LONG)vnt->cells[i].textLen, vnt->bufLen - start);
        if (textLen > 0) {
            memcpy(vnt->text + vnt->textLen, vnt->buf + start, textLen);
            vnt->textLen += textLen;
        }
        memoLen = NM_MIN((NM_LONG)vnt->cells[i].memoLen, vnt->bufLen - memoStart);
        if (memoLen > 0) {
            memcpy(vnt->memo + vnt->memoLen, vnt->buf + memoStart, memoLen);
            vnt->memoLen += memoLen;
        }
    }
    vnt->bufLen = start;
    return CTRL_SUCCESS;
}

NM_LONG VP_RecordFLVoice(T_VntPlay *vnt)
{
    char file[256];

    VP_CHECK
    memset(file, 0, sizeof(file));
    VP_STOP_RECORDING
    InitRecordWAV();
    strcpy(file, VP_FL_FILE);
    remove(NOAH_PATH_C(file));
    RecordWAVFile(file);
    return CTRL_SUCCESS;
}

NM_LONG VP_PlayFLRecordVoice(T_VntPlay *vnt)
{
    char file[256];

    VP_CHECK
    InitPlayWAV();
    memset(file, 0, sizeof(file));
    strcpy(file, VP_FL_FILE);
    PlayWAVFile(file);
    return CTRL_SUCCESS;
}

NM_LONG VP_RecordActVoice(T_VntPlay *vnt, short cell)
{
    char file[256];

    VP_CHECK
    memset(file, 0, sizeof(file));
    VP_STOP_RECORDING
    InitRecordWAV();
    sprintf(file, VP_ACT_FILE, cell);
    remove(NOAH_PATH_C(file));
    RecordWAVFile(file);
    return CTRL_SUCCESS;
}

NM_LONG VP_PlayActRecordVoice(T_VntPlay *vnt, short cell)
{
    char file[256];

    VP_CHECK
    InitPlayWAV();
    memset(file, 0, sizeof(file));
    sprintf(file, VP_ACT_FILE, cell);
    PlayWAVFile(file);
    return CTRL_SUCCESS;
}

NM_LONG VP_PauseVntPlay(T_VntPlay *vnt)
{
    VP_CHECK
    VP_StopSound(vnt);
    return CTRL_SUCCESS;
}

NM_LONG VP_StopSound(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->soundType == 2) {
        if (vnt->mp3On) {
            NM_TerminataVolume();
            StopMp3();
            DestroyMp3();
            vnt->mp3On = 0;
        }
    } else if (vnt->soundType == 7) {
        if (vnt->wavOn) {
            NM_TerminataVolume();
            VP_STOP_WAV
            vnt->wavOn = 0;
        }
    }
    return CTRL_SUCCESS;
}

NM_LONG VP_CurrentUnitIsOver(T_VntPlay *vnt)
{
    NM_LONG time = 0;           /* ms */

    if (!vnt)
        return 0;
    if (!vnt->cell.soundLen && !VP_IS_LAST_CELL)
        return 1;
    if (!vnt->cell.soundLen)
        return VP_IsSoundIdle(vnt);
    if (vnt->soundType == 2 && vnt->mp3On == 1 && !IsMp3OnIdle()) {
        time = getCurTime();
        if (time > 30000)
            time = 0;
        else
            time *= 10;
    }
    if (time >= (NM_LONG)(vnt->cell.sound + vnt->cell.soundLen + 30))
        return 1;
    return 0;
}

NM_LONG VP_IsSoundIdle(T_VntPlay *vnt)
{
    if (!vnt)
        return 0;
    if (vnt->soundType == 2) {
        if (vnt->mp3On) {
            if (IsMp3OnIdle())
                return 1;
        }
    } else if (vnt->soundType == 7) {
        if (vnt->wavOn) {
            if (IsPlayWAVOnIdle())
                return 1;
        }
    }
    return 0;
}

NM_LONG VP_PlaySoundSE(T_VntPlay *vnt, NM_DWORD, NM_DWORD)
{
    NM_LONG len = 0;

    VP_CHECK
    len = vnt->len - vnt->soundPos;
    if (vnt->soundType == 2) {
        if (!vnt->mp3On) {
            if (InitMp3()) {
                mp3_set_volume(NM_GetVolume());
                NM_InitVolume(1);
                vnt->mp3On = 1;
            }
        }
        if (vnt->mp3On) {
            unsigned char key = NM_GetXORCode();
            NM_LONG start = 0;
            NM_LONG end = 0;
            start = vnt->cell.sound / 10;
            end = 0x7fffffff;
            if (PlayMP3_File(NM_GetFileName(), vnt->offset + vnt->soundPos, len, start, end, key))
                return 10;
        } else
            return 10;
    } else if (vnt->soundType == 7) {
        if (!vnt->wavOn) {
            if (InitPlayWAV() == 0) {
                setVolume(NM_GetVolume());
                NM_InitVolume(2);
                vnt->wavOn = 1;
            }
        }
        if (vnt->wavOn) {
            unsigned char key = NM_GetXORCode();
            NM_LONG start = 0;
            NM_LONG end = 0;
            start = vnt->cell.sound / 10;
            end = -1;
            key = NM_GetXORCode();
            /* vendor: the MP3 player, for WAV */
            if (PlayMP3_File(NM_GetFileName(), vnt->offset + vnt->soundPos, len, vnt->cell.sound / 10,
                             (vnt->cell.sound + vnt->cell.soundLen) / 10, key))
                return 10;
        } else
            return 10;
    }
    return CTRL_SUCCESS;
}

NM_LONG VP_LayoutScreen(T_VntPlay *vnt, NM_LONG start, NM_BOOL isText, NM_BOOL custom)
{
    NM_LONG i = 0;
    NM_LONG fit = 0;
    unsigned char *text = 0;
    NM_LONG len = 0;
    T_VntSegment *segs = 0;
    T_VntSegment *left = 0;
    T_VntSegment *right = 0;
    NM_LONG *rows = 0;
    NM_LONG leftWhole = 0;
    NM_LONG rightWhole = 0;
    unsigned char status = 0;

    VP_CHECK
    if (!vnt->buf)
        return CTRL_FAIL;
    if (!vnt->text)
        return CTRL_FAIL;
    if (!vnt->memo)
        return CTRL_FAIL;
    if (isText) {
        text = vnt->text;
        len = vnt->textLen;
        segs = vnt->textSegs;
        rows = &vnt->textRows;
        if (vnt->type) {
            NM_LONG cellStart = 0;
            NM_LONG cellLen = 0;
            NM_LONG memoStart = 0;
            NM_LONG memoLen = 0;
            if (VP_GetCurCellTextInfo(vnt, &cellStart, &cellLen, &memoStart, &memoLen) == 0) {
                start = cellStart;
                if (cellStart + cellLen < len)
                    len = cellStart + cellLen;
            } else {
                start = 0;
                len = 0;
            }
        }
    } else {
        NM_LONG cellStart = 0;
        NM_LONG cellLen = 0;
        NM_LONG memoStart = 0;
        NM_LONG memoLen = 0;
        text = vnt->memo;
        len = vnt->memoLen;
        segs = vnt->memoSegs;
        rows = &vnt->memoRows;
        if (VP_GetCurCellTextInfo(vnt, &cellStart, &cellLen, &memoStart, &memoLen) == 0) {
            start = memoStart;
            if (memoStart + memoLen < len)
                len = memoStart + memoLen;
        } else {
            start = 0;
            len = 0;
        }
    }
    *rows = 0;
    for (i = 0; i < VP_SEGMENTS; i++) {
        segs[i].start = 0;
        segs[i].len = 0;
    }
    segs[0].custom = custom;
    for (i = 0; i < vnt->rows; i++) {
        left = &segs[i * 2];
        right = &segs[i * 2 + 1];
        if (right->w > left->w) {
            leftWhole = 0;
            rightWhole = 0;
        } else {
            leftWhole = 0;
            rightWhole = 0;
        }
        if (start < 0 || start >= len)
            return CTRL_SUCCESS;
        left->start = start;
        left->len = 0;
        if (left->w > 0) {
            custom = left->custom;
            status = NM_TypeSet(vnt->memDC, left->w, text + start, len - start, leftWhole, &fit, &custom);
            if (status)
                break;
            left->len = fit;
            left[1].custom = custom;
            left[2].custom = custom;
            start += fit;
        }
        right->start = start;
        right->len = 0;
        if (right->w > 0) {
            if (left->len > 0) {        /* vendor: start is a place in text, not in buf */
                if (vnt->buf[start - 1] == '\n' || vnt->buf[start - 1] == '\r')
                    continue;
            }
            custom = right->custom;
            status = NM_TypeSet(vnt->memDC, right->w, text + start, len - start, rightWhole, &fit, &custom);
            if (status)
                break;
            right->len = fit;
            right[1].custom = custom;
            right[2].custom = custom;
            start += fit;
        }
        ++*rows;
    }
    return CTRL_SUCCESS;
}

NM_LONG VP_LBUTTONUPDispMode(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    VP_CHECK
    VP_IF_BUTTON(VP_BTN_DISP) {
        VP_ChangeDispMode(vnt);
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}

NM_LONG VP_ChangeDispMode(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->dispMode == 0)
        vnt->dispMode = 1;
    else if (vnt->dispMode == 1)
        vnt->dispMode = 2;
    else
        vnt->dispMode = 0;
    VP_DrawScreen(vnt);
    return CTRL_SUCCESS;
}

NM_LONG VP_OnKeyUpPrompt(T_VntPlay *vnt)
{
    unsigned char status = 0;

    VP_CHECK
    if (vnt->mode) {
        if (vnt->mode == VP_FL_PROMPT) {
            switch (vnt->promptSel) {
            VP_SELECT(promptSel, 0, 4)
            VP_SELECT(promptSel, 1, 0)
            VP_SELECT(promptSel, 2, 1)
            VP_SELECT(promptSel, 3, 2)
            VP_SELECT(promptSel, 4, 3)
            }
            VP_DrawScreen(vnt);
        } else if (vnt->mode == VP_ACT_PROMPT) {
            switch (vnt->promptSel) {
            VP_SELECT(promptSel, 0, 2)
            VP_SELECT(promptSel, 1, 0)
            VP_SELECT(promptSel, 2, 1)
            }
            VP_DrawScreen(vnt);
        } else if (vnt->mode == VP_ACT_SELECT) {
            switch (vnt->actorCount) {
            case 1:
                vnt->actorSel = 0;
                break;
            case 2:
                switch (vnt->actorSel) {
                VP_SELECT(actorSel, 0, 1)
                VP_SELECT(actorSel, 1, 0)
                }
                break;
            case 3:
                switch (vnt->actorSel) {
                VP_SELECT(actorSel, 0, 2)
                VP_SELECT(actorSel, 1, 0)
                VP_SELECT(actorSel, 2, 1)
                }
                break;
            case 4:
                switch (vnt->actorSel) {
                VP_SELECT(actorSel, 0, 3)
                VP_SELECT(actorSel, 1, 0)
                VP_SELECT(actorSel, 2, 1)
                VP_SELECT(actorSel, 3, 2)
                }
                break;
            }
            VP_DrawScreen(vnt);
        }
        return status;
    }
    return CTRL_FAIL;
}

NM_LONG VP_OnKeyDownPrompt(T_VntPlay *vnt)
{
    unsigned char status = 0;

    VP_CHECK
    if (vnt->mode) {
        if (vnt->mode == VP_FL_PROMPT) {
            switch (vnt->promptSel) {
            VP_SELECT(promptSel, 0, 1)
            VP_SELECT(promptSel, 1, 2)
            VP_SELECT(promptSel, 2, 3)
            VP_SELECT(promptSel, 3, 4)
            VP_SELECT(promptSel, 4, 0)
            }
            VP_DrawScreen(vnt);
        } else if (vnt->mode == VP_ACT_PROMPT) {
            switch (vnt->promptSel) {
            VP_SELECT(promptSel, 0, 1)
            VP_SELECT(promptSel, 1, 2)
            VP_SELECT(promptSel, 2, 0)
            }
            VP_DrawScreen(vnt);
        } else if (vnt->mode == VP_ACT_SELECT) {
            switch (vnt->actorCount) {
            case 1:
                vnt->actorSel = 0;
                break;
            case 2:
                switch (vnt->actorSel) {
                VP_SELECT(actorSel, 0, 1)
                VP_SELECT(actorSel, 1, 0)
                }
                break;
            case 3:
                switch (vnt->actorSel) {
                VP_SELECT(actorSel, 0, 1)
                VP_SELECT(actorSel, 1, 2)
                VP_SELECT(actorSel, 2, 0)
                }
                break;
            case 4:
                switch (vnt->actorSel) {
                VP_SELECT(actorSel, 0, 1)
                VP_SELECT(actorSel, 1, 2)
                VP_SELECT(actorSel, 2, 3)
                VP_SELECT(actorSel, 3, 0)
                }
                break;
            }
            VP_DrawScreen(vnt);
        } else if (vnt->mode == VP_AB_PLAY)
            return CTRL_FAIL;
        return status;
    }
    return CTRL_FAIL;
}

NM_LONG VP_DrawScreen(T_VntPlay *vnt)
{
    QPainter *dc = 0;
#ifdef __mips__
    QPainter *window = vnt->dc;         /* vendor: before the check of vnt */
#else
    QPainter *window = vnt ? vnt->dc : 0;
#endif
    char text[50];

    VP_CHECK
    VP_DC
    if (!vnt->type) {
        VP_SET_BACKGROUND
        NM_FillBox(dc, vnt->area.left, vnt->area.top, vnt->area.right - vnt->area.left + 1,
                   vnt->area.bottom - vnt->area.top + 1);
    }
    if (vnt->type) {
        NM_SetBkMode(dc, 0);
        VP_DrawPicOnScreen(vnt);
    }
    if (vnt->dispMode == 0) {
        VP_DrawVntText(vnt, dc);
        if (vnt->type)
            VP_DrawVntMemoText(vnt, dc);
    } else if (vnt->dispMode == 1) {
        NM_LONG start = 0;
        NM_LONG len = 0;
        NM_LONG memoStart = 0;
        NM_LONG memoLen = 0;
        unsigned char status = 0;
        VP_CELL_INFO
        VP_RETURN_ERROR
        if (!memoLen) {
            NM_RECT r;
            r.left = 0;
            r.right = NM_SCREEN_W - 1;
            r.top = 80;
            r.bottom = 110;
            CTRL_TR(text, "please listen...")
            NM_SetTextColor(dc, NM_RGB(dc, vnt->textColor));
            NM_DrawText(dc, (char *)text, -1, &r, 0x24);
        } else
            VP_DrawVntMemoText(vnt, dc);
    } else {
        NM_SetBkMode(dc, 0);
        CTRL_TR(text, "please listen...")
        NM_RECT r;
        r.left = 0;
        r.right = NM_SCREEN_W - 1;
        r.top = 0;
        r.bottom = 30;
        if (vnt->type)
            VP_DrawVntText(vnt, dc);
        else
            NM_DrawText(dc, (char *)text, -1, &r, 0x21);
    }
    if (vnt->type)
        VP_DrawPromtTextOnScreen(vnt);
    if (dc != window) {
        NM_LONG i = 0;
        if (vnt->type) {
            for (i = 0; i < vnt->partCount; i++)
                NM_BitBlt(dc, vnt->parts[i].left - 5, 0, vnt->parts[i].right - vnt->parts[i].left + 10,
                          vnt->parts[i].bottom + 29, window, vnt->parts[i].left - 5, 0, 0);
        } else {
            for (i = 0; i < vnt->partCount; i++)
                NM_BitBlt(dc, vnt->parts[i].left, vnt->parts[i].top, vnt->parts[i].right - vnt->parts[i].left + 1,
                          vnt->parts[i].bottom - vnt->parts[i].top + 1, window, vnt->parts[i].left,
                          vnt->parts[i].top, 0);
        }
    }
    return CTRL_SUCCESS;
}

/* The title and what is being done. */
NM_LONG VP_DrawPromtTextOnScreen(T_VntPlay *vnt)
{
    QPainter *dc = 0;
    QPainter *window = vnt->dc;
    unsigned char title[50] = { 0 };
    unsigned char pausePlaying[50] = { 0 };
    unsigned char pauseRecording[50] = { 0 };
    unsigned char playOriginal[50] = { 0 };
    unsigned char recordFollow[50] = { 0 };
    unsigned char playRecord[50] = { 0 };
    unsigned char recordAct[50] = { 0 };
    unsigned char reReading[50] = { 0 };
    unsigned char abReading[50] = { 0 };
    NM_RECT titleRect = { 1, 3, 105, 26 };
    NM_RECT stateRect = { VP_LIST_LEFT, 196, VP_LIST_RIGHT, VP_LIST_BOTTOM };

    VP_CHECK
    if (vnt->type == VP_TALKSHOW)
        CTRL_TR(title, "Talkshow")
    else
        CTRL_TR(title, "SeeHear")
    CTRL_TR(pausePlaying, "PausePlaying")
    CTRL_TR(pauseRecording, "PauseRecording")
    CTRL_TR(playOriginal, "PlayOriginal")
    CTRL_TR(recordFollow, "RecordFLRead")
    CTRL_TR(playRecord, "PlayRecord")
    CTRL_TR(recordAct, "RecordingAct")
    CTRL_TR(reReading, "ReReading")
    CTRL_TR(abReading, "ABReading")
    NM_LONG size = NM_FontSize(vnt->logFont);
    VP_DC
    VP_SET_FONT(16)
    NM_DrawText(dc, (char *)title, -1, &titleRect, 9);
    VP_SET_FONT(size)
    VP_SET_FONT(16)
    switch (vnt->mode) {
    case VP_NORMAL:
        if (vnt->state == VP_PAUSED)
            VP_STATE_TEXT(pausePlaying)
        break;
    case VP_FL_LISTEN:
    case VP_FL_CMP_ORIGINAL:
    case VP_ACT_LISTEN:
    case VP_ACT_REPEAT:
    case VP_ACT_ORIGINAL:
    case VP_ACT_CMP_ORIGINAL:
        VP_STATE(pausePlaying, playOriginal)
        break;
    case VP_FL_RECORD:
        VP_STATE(pauseRecording, recordFollow)
        break;
    case VP_FL_CMP_RECORD:
    case VP_ACT_CMP_RECORD:
        VP_STATE(pausePlaying, playRecord)
        break;
    case VP_FL_PROMPT:
        VP_DrawFLPromtOnScreen(vnt);
        break;
    case VP_ACT_PROMPT:
        VP_DrawACPromtOnScreen(vnt);
        break;
    case VP_ACT_SELECT:
        VP_DrawActSelectOnScreen(vnt);
        break;
    case VP_ACT_RECORD:
        VP_STATE(pauseRecording, recordAct)
        break;
    case VP_REREAD:
        VP_STATE(pausePlaying, reReading)
        break;
    case VP_AB_PLAY:
        if (vnt->state == VP_PAUSED)
            VP_STATE_TEXT(pausePlaying)
        if (vnt->abState == 2 && vnt->state == VP_PLAYING)
            VP_STATE_TEXT(abReading)
        break;
    }
    VP_SET_FONT(size)
    return CTRL_SUCCESS;
}

NM_LONG VP_DrawACPromtOnScreen(T_VntPlay *vnt)
{
    QPainter *dc = 0;
    QPainter *window = vnt->dc;
    unsigned char again[50] = { 0 };
    unsigned char compare[50] = { 0 };
    unsigned char leave[50] = { 0 };
    short i;
    NM_RECT rc[4];

    VP_CHECK
    CTRL_TR(again, "SCAct")
    CTRL_TR(compare, "ActCMP")
    CTRL_TR(leave, "OutAct")
    rc[0].left = VP_LIST_LEFT;
    rc[0].top = VP_LIST_BOTTOM - 3 * VP_LIST_ROW;
    rc[0].right = VP_LIST_RIGHT;
    rc[0].bottom = VP_LIST_BOTTOM;
    VP_LIST(3)
    VP_DC
    VP_LIST_FRAME
    switch (vnt->promptSel) {
    VP_LIST_SELECTED(0, 1)
    VP_LIST_SELECTED(1, 2)
    VP_LIST_SELECTED(2, 3)
    }
    NM_DrawText(dc, (char *)again, -1, &rc[1], 0x24);
    NM_DrawText(dc, (char *)compare, -1, &rc[2], 0x24);
    NM_DrawText(dc, (char *)leave, -1, &rc[3], 0x24);
    return CTRL_SUCCESS;
}

NM_LONG VP_DrawFLPromtOnScreen(T_VntPlay *vnt)
{
    QPainter *dc = 0;
    QPainter *window = vnt->dc;
    unsigned char again[50] = { 0 };
    unsigned char compare[50] = { 0 };
    unsigned char leave[50] = { 0 };
    unsigned char next[50] = { 0 };
    unsigned char previous[50] = { 0 };
    short i;
    NM_RECT rc[6];

    VP_CHECK
    CTRL_TR(again, "SCFLRead")
    CTRL_TR(compare, "FLReadCMP")
    CTRL_TR(leave, "OutFLRead")
    CTRL_TR(next, "FLReadNext")
    CTRL_TR(previous, "FLReadForward")
    rc[0].left = VP_LIST_LEFT;
    rc[0].top = VP_LIST_BOTTOM - 5 * VP_LIST_ROW;
    rc[0].right = VP_LIST_RIGHT;
    rc[0].bottom = VP_LIST_BOTTOM;
    VP_LIST(5)
    VP_DC
    VP_LIST_FRAME
    switch (vnt->promptSel) {
    VP_LIST_SELECTED(0, 3)
    VP_LIST_SELECTED(1, 4)
    VP_LIST_SELECTED(2, 5)
    VP_LIST_SELECTED(3, 1)
    VP_LIST_SELECTED(4, 2)
    }
    NM_DrawText(dc, (char *)previous, -1, &rc[1], 0x24);
    NM_DrawText(dc, (char *)next, -1, &rc[2], 0x24);
    NM_DrawText(dc, (char *)again, -1, &rc[3], 0x24);
    NM_DrawText(dc, (char *)compare, -1, &rc[4], 0x24);
    NM_DrawText(dc, (char *)leave, -1, &rc[5], 0x24);
    return CTRL_SUCCESS;
}

NM_LONG VP_DrawActSelectOnScreen(T_VntPlay *vnt)
{
    QPainter *dc = 0;
    QPainter *window = vnt->dc;
    short n = 0;
    NM_RECT rc[VP_ACTORS + 1];

    VP_CHECK
    n = vnt->actorCount;
    rc[0].left = VP_LIST_LEFT;
    rc[0].top = VP_LIST_BOTTOM - n * VP_LIST_ROW;
    rc[0].right = VP_LIST_RIGHT;
    rc[0].bottom = VP_LIST_BOTTOM;
    VP_DC
    VP_LIST_FRAME
    for (short i = 1; i < n + 1; i++) {
        rc[i].left = VP_LIST_LEFT;
        rc[i].top = VP_LIST_BOTTOM - (n - i + 1) * VP_LIST_ROW;
        rc[i].right = VP_LIST_RIGHT;
        rc[i].bottom = rc[i].top + VP_LIST_ROW;
    }
    switch (vnt->actorSel) {
    VP_LIST_SELECTED(0, 1)
    VP_LIST_SELECTED(1, 2)
    VP_LIST_SELECTED(2, 3)
    VP_LIST_SELECTED(3, 4)
    }
    for (short i = 1; i < n + 1; i++)
        NM_DrawText(dc, (char *)vnt->actors[i - 1], -1, &rc[i], 0x24);
    return CTRL_SUCCESS;
}

NM_LONG VP_DrawPicOnScreen(T_VntPlay *vnt)
{
    QPainter *dc = 0;
    QPainter *window = vnt->dc;

    VP_CHECK
    VP_DC
    NM_FillBoxWithBitmap(dc, 0, 0, NM_SCREEN_W, 26, vnt->pics[VP_PIC_TITLEBAR_BG]);
    NM_FillBoxWithBitmap(dc, 300, 3, 19, 19, vnt->pics[VP_PIC_BTN_CLOSE]);
    NM_FillBoxWithBitmap(dc, 278, 3, 20, 20, vnt->pics[VP_PIC_HELP]);
    if (VP_JudegWord(vnt)) {
        NM_FillBoxWithBitmap(dc, 256, 3, 20, 20, vnt->pics[VP_PIC_FILL]);
        NM_FillBoxWithBitmap(dc, 234, 3, 20, 20, vnt->pics[VP_PIC_SORT]);
    } else {
        NM_FillBoxWithBitmap(dc, 256, 3, 20, 20, vnt->pics[VP_PIC_FILL_GRY]);
        NM_FillBoxWithBitmap(dc, 234, 3, 20, 20, vnt->pics[VP_PIC_SORT_GRY]);
    }
    NM_FillBoxWithBitmap(dc, 212, 3, 20, 20, vnt->pics[VP_PIC_VOLUME]);
    NM_FillBoxWithBitmap(dc, 0, 27, NM_SCREEN_W, 214, vnt->pics[VP_PIC_BG]);
    VP_DrawButton0OnScreen(vnt);
    VP_DrawButton1OnScreen(vnt);
    VP_DrawButton25OnScreen(vnt);
    VP_DrawButton6OnScreen(vnt);
    VP_DRAW_BUTTON(FONT, FONT)
    return CTRL_SUCCESS;
}

NM_LONG VP_DrawButton0OnScreen(T_VntPlay *vnt)
{
    QPainter *dc = 0;
    QPainter *window = vnt->dc;

    VP_DC
    if (VP_IS_PROMPT) {
        VP_DRAW_BUTTON(PLAY, PLAY_GRY)
        return CTRL_SUCCESS;
    }
    if (vnt->state == VP_PLAYING)
        VP_DRAW_BUTTON(PLAY, PAUSE)
    else if (vnt->state == VP_PAUSED)
        VP_DRAW_BUTTON(PLAY, PLAY)
    else
        VP_DRAW_BUTTON(PLAY, PLAY)
    return CTRL_SUCCESS;
}

NM_LONG VP_DrawButton1OnScreen(T_VntPlay *vnt)
{
    QPainter *dc = 0;
    QPainter *window = vnt->dc;

    VP_DC
    if (VP_IS_PROMPT) {
        VP_DRAW_BUTTON(STOP, STOP_GRY)
        return CTRL_SUCCESS;
    }
    if (vnt->state == VP_PLAYING || vnt->state == VP_PAUSED)
        VP_DRAW_BUTTON(STOP, STOP)
    else
        VP_DRAW_BUTTON(STOP, STOP_GRY)
    return CTRL_SUCCESS;
}

/* The buttons 2 to 5. */
NM_LONG VP_DrawButton25OnScreen(T_VntPlay *vnt)
{
    QPainter *dc = 0;
    QPainter *window = vnt->dc;

    VP_DC
    switch (vnt->mode) {
    case VP_NORMAL:
        if (vnt->type == VP_TALKSHOW) {
            if (!vnt->actorCount)
                VP_DRAW_BUTTON(ACT, ACT_GRY)
            else
                VP_DRAW_BUTTON(ACT, ACT)
            VP_DRAW_BUTTON(ORIGINAL, ORIGINAL_GRY)
            if (vnt->state == VP_STOPPED) {
                VP_DRAW_BUTTON(AGAIN, READAGAIN_GRY)
                VP_DRAW_BUTTON(FOLLOW, FOLLOW_GRY)
            } else {
                VP_DRAW_BUTTON(AGAIN, READAGAIN)
                VP_DRAW_BUTTON(FOLLOW, FOLLOW)
            }
        } else {
            VP_DRAW_BUTTON(FOLLOW, FOLLOW_GRY)
            VP_DRAW_BUTTON(ACT, REPEAT_GRY)
            VP_DRAW_BUTTON(AGAIN, AB_GRY)
            switch (vnt->order) {
            case VP_IN_ORDER:
                if (vnt->state != VP_STOPPED) {
                    VP_DRAW_BUTTON(ORIGINAL, INORDER)
                    VP_DRAW_BUTTON(FOLLOW, FOLLOW)
                    VP_DRAW_BUTTON(ACT, REPEAT)
                    VP_DRAW_BUTTON(AGAIN, AB)
                } else
                    VP_DRAW_BUTTON(ORIGINAL, INORDER_GRY)
                break;
            case VP_THREE_TIMES:
                VP_DRAW_BUTTON(ORIGINAL, 3TIMES)
                break;
            case VP_BACKWARDS:
                VP_DRAW_BUTTON(ORIGINAL, CONVERSE)
                break;
            case VP_AT_RANDOM:
                VP_DRAW_BUTTON(ORIGINAL, DISORDER)
                break;
            }
        }
        break;
    case VP_REPEAT:
    case VP_FL_LISTEN:
    case VP_FL_RECORD:
    case VP_FL_CMP_ORIGINAL:
    case VP_FL_CMP_RECORD:
    case VP_FL_PROMPT:
    case VP_ACT_SELECT:
    case VP_ACT_REPEAT:
    case VP_ACT_ORIGINAL:
    case VP_ACT_CMP_ORIGINAL:
    case VP_ACT_CMP_RECORD:
    case VP_ACT_PROMPT:
    case VP_REREAD:
        if (vnt->type == VP_TALKSHOW) {
            VP_DRAW_BUTTON(FOLLOW, FOLLOW_GRY)
            VP_DRAW_BUTTON(ACT, ACT_GRY)
            VP_DRAW_BUTTON(AGAIN, READAGAIN_GRY)
            VP_DRAW_BUTTON(ORIGINAL, ORIGINAL_GRY)
        } else {
            VP_DRAW_BUTTON(FOLLOW, FOLLOW_GRY)
            VP_DRAW_BUTTON(ACT, REPEAT_GRY)
            VP_DRAW_BUTTON(AGAIN, AB_GRY)
            VP_DRAW_BUTTON(ORIGINAL, INORDER_GRY)
        }
        break;
    case VP_ACT_LISTEN:
        VP_DRAW_BUTTON(FOLLOW, FOLLOW_GRY)
        VP_DRAW_BUTTON(ACT, ACT_GRY)
        VP_DRAW_BUTTON(AGAIN, READAGAIN)
        VP_DRAW_BUTTON(ORIGINAL, ORIGINAL_GRY)
        break;
    case VP_ACT_RECORD:
        VP_DRAW_BUTTON(FOLLOW, FOLLOW_GRY)
        VP_DRAW_BUTTON(ACT, ACT_GRY)
        VP_DRAW_BUTTON(AGAIN, READAGAIN_GRY)
        VP_DRAW_BUTTON(ORIGINAL, ORIGINAL)
        break;
    case VP_AB_PLAY:
        if (vnt->abState == 1)
            VP_DRAW_BUTTON(AGAIN, A)
        else if (vnt->abState == 2)
            VP_DRAW_BUTTON(AGAIN, AB_GRY)
        VP_DRAW_BUTTON(FOLLOW, FOLLOW_GRY)
        VP_DRAW_BUTTON(ACT, REPEAT_GRY)
        VP_DRAW_BUTTON(ORIGINAL, INORDER_GRY)
        break;
    }
    return CTRL_SUCCESS;
}

NM_LONG VP_DrawButton6OnScreen(T_VntPlay *vnt)
{
    QPainter *dc = 0;
    QPainter *window = vnt->dc;

    VP_DC
    if (vnt->dispMode == 0)
        VP_DRAW_BUTTON(DISP, CHI_ENG)
    else if (vnt->dispMode == 1)
        VP_DRAW_BUTTON(DISP, CHI)
    else
        VP_DRAW_BUTTON(DISP, ENG)
    return CTRL_SUCCESS;
}

/* The text; the current sentence is marked if there are others. */
NM_LONG VP_DrawVntText(T_VntPlay *vnt, QPainter *dc)
{
    T_VntSegment *seg = 0;
    NM_LONG start = 0;
    NM_LONG len = 0;
    NM_LONG end = 0;
    NM_LONG memoStart = 0;
    NM_LONG memoLen = 0;
    NM_LONG memoEnd = 0;
    NM_LONG segStart = 0;
    NM_LONG segEnd = 0;
    unsigned char *text = 0;
    NM_LONG custom = 0;
    NM_LONG n = 0;
    NM_LONG i = 0;
    unsigned char status = 0;

    VP_CHECK_TEXT
    VP_CELL_INFO
    VP_RETURN_ERROR
    VP_CELL_ENDS
    NM_SetBkMode(dc, 0);
    for (i = 0; i < vnt->textRows; i++) {
        NM_LONG j = 0;
        for (j = i * 2; j <= i * 2 + 1; j++) {
            seg = &vnt->textSegs[j];
            segStart = seg->start;
            segEnd = segStart + seg->len - 1;
            custom = seg->custom;
            if (seg->len > 0) {
                if (segStart >= 0 && segStart < vnt->textLen && segEnd >= 0 && segEnd <= vnt->textLen) {
                    text = vnt->text + segStart;
                    n = seg->len;
                    if (!vnt->noSel && !vnt->type && start <= segEnd && end >= segStart) {
                        NM_LONG left = 0;
                        NM_LONG right = 0;
                        NM_LONG top = seg->y;
                        NM_LONG bottom = top + vnt->rowH - 1;
                        left = seg->x;
                        if (segStart < start) {
                            NM_LONG w = 0;
                            NM_GetTextWidth(dc, text, start - segStart, &w, custom);
                            left += w;
                        }
                        right = seg->x + seg->w - 1;
                        if (end < segEnd) {
                            NM_LONG w = 0;
                            NM_GetTextWidth(dc, text, end - segStart + 1, &w, custom);
                            right = seg->x + w;
                        }
                        VP_MARK(left, top, right, bottom)
                    }
                    VP_TEXT_COLORS
                    NM_RowTextOut(dc, seg->x + 1, seg->y, text, n, seg->custom);
                }
            } else {
                if (!vnt->noSel && segStart >= start && segStart <= end) {
                    NM_LONG left = seg->x;
                    NM_LONG right = seg->x + seg->w - 1;
                    NM_LONG top = seg->y;
                    NM_LONG bottom = top + vnt->rowH - 1;
                    VP_MARK(left, top, right, bottom)
                }
            }
        }
    }
    return CTRL_SUCCESS;
}

/* The translation; under the text if both are shown. */
NM_LONG VP_DrawVntMemoText(T_VntPlay *vnt, QPainter *dc)
{
    T_VntSegment *seg = 0;
    NM_LONG start = 0;
    NM_LONG len = 0;
    NM_LONG end = 0;
    NM_LONG memoStart = 0;
    NM_LONG memoLen = 0;
    NM_LONG memoEnd = 0;
    NM_LONG segStart = 0;
    NM_LONG segEnd = 0;
    unsigned char *text = 0;
    NM_LONG custom = 0;
    NM_LONG n = 0;
    NM_LONG i = 0;
    NM_LONG y = 0;
    unsigned char status = 0;

    VP_CHECK_TEXT
    VP_CELL_INFO
    VP_RETURN_ERROR
    VP_CELL_ENDS
    NM_SetBkMode(dc, 0);
    for (i = 0; i < vnt->memoRows; i++) {
        NM_LONG j = 0;
        for (j = i * 2; j <= i * 2 + 1; j++) {
            seg = &vnt->memoSegs[j];
            if (vnt->type && vnt->dispMode == 0) {
                y = vnt->textSegs[(vnt->textRows - 1) * 2].y + vnt->rowH * (i + 1);
                if (y >= vnt->area.bottom - vnt->rowH)
                    return CTRL_SUCCESS;
            }
            segStart = seg->start;
            segEnd = segStart + seg->len - 1;
            custom = seg->custom;
            if (seg->len > 0) {
                if (segStart >= 0 && segStart < vnt->memoLen && segEnd >= 0 && segEnd < vnt->memoLen) {
                    text = vnt->memo + segStart;
                    n = seg->len;
                    VP_TEXT_COLORS
                    if (vnt->type && vnt->dispMode == 0)
                        NM_RowTextOut(dc, seg->x, y, text, n, seg->custom);
                    else
                        NM_RowTextOut(dc, seg->x, seg->y, text, n, seg->custom);
                }
            }
        }
    }
    return CTRL_SUCCESS;
}

/* The cells in random order. */
NM_LONG VP_GetDisOrderNum(T_VntPlay *vnt)
{
    VP_CHECK
    unsigned short i = 0;
    unsigned short j = 0;

    srand(time(0));
    if (vnt->cellCount == 1) {
        vnt->randomCells[0] = 0;
        return CTRL_SUCCESS;
    }
    for (i = 0; i < vnt->cellCount; i++)
        vnt->randomCells[i] = 0;
    for (i = 0; i < vnt->cellCount; i++) {
        vnt->randomCells[i] = rand() % vnt->cellCount;
        do {
            for (j = 0; j < i; j++) {
                if (vnt->randomCells[j] == vnt->randomCells[i]) {
                    vnt->randomCells[i] = rand() % vnt->cellCount;
                    break;
                }
            }
        } while (j < i);
    }
    return CTRL_SUCCESS;
}

NM_LONG VP_JudegWord(T_VntPlay *vnt)
{
    NM_LONG pos;
    unsigned char *text = 0;
    NM_LONG textLen = 0;
    unsigned char sentence[VP_BUF] = { 0 };
    NM_LONG i = 0;
    text = vnt->text;
    textLen = vnt->textLen;
    NM_LONG start = 0;
    NM_LONG len = 0;
    NM_LONG memoStart = 0;
    NM_LONG memoLen = 0;
    if (VP_GetCurCellTextInfo(vnt, &start, &len, &memoStart, &memoLen) == 0) {
        pos = start;
        if (start + len < textLen)
            textLen = start + len;
        memcpy(sentence, text + pos, len);
        i = 0;
    } else
        return 0;
    while (i < len) {
        if (*(sentence + i) > 128 && *(sentence + i) != 255)
            return 0;
        i++;
    }
    return 1;
}

/* Sets A, then B, then ends it. */
NM_LONG VP_AB(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->mode == VP_NORMAL) {
        vnt->mode = VP_AB_PLAY;
        vnt->abState = 1;
        vnt->abFrom = vnt->cell.addr;
    } else if (vnt->mode == VP_AB_PLAY) {
        if (vnt->abState == 1) {
            vnt->abState = 2;
            vnt->abTo = vnt->cell.addr;
            if (vnt->abFrom > vnt->abTo) {
                NM_LONG t = 0;
                t = vnt->abFrom;
                vnt->abFrom = vnt->abTo;
                vnt->abTo = t;
            }
        } else if (vnt->abState == 2) {
            vnt->mode = VP_NORMAL;
            vnt->abState = 0;
            vnt->abFrom = 0;
            vnt->abTo = 0;
        } else {
            vnt->abState = 1;
            vnt->abFrom = vnt->cell.addr;
        }
    }
    return CTRL_SUCCESS;
}

NM_LONG VP_PlayVntPlay(T_VntPlay *vnt)
{
    VP_CHECK
    vnt->startSound = 1;
    vnt->started = 1;
    VP_PlayCell(vnt, vnt->cell.addr);
    vnt->startSound = 0;
    vnt->started = 0;
    return CTRL_SUCCESS;
}

NM_LONG VP_OnKeyLeft(T_VntPlay *vnt)
{
    VP_CHECK
    return VP_OnKeyUp(vnt);
}

NM_LONG VP_OnKeyPageup(T_VntPlay *vnt)
{
    VP_CHECK
    VP_OnKeyUp(vnt);
    return CTRL_SUCCESS;
}

NM_LONG VP_OnKeyUp(T_VntPlay *vnt)
{
    unsigned char status = 0;

    VP_CHECK
    if (vnt->state)
        return status;
    if (VP_OnKeyUpPrompt(vnt) == 0)
        return status;
    if (vnt->dispMode == 0 && vnt->page > 0 && vnt->page - 1 < vnt->pageCount) {
        vnt->page--;
        VP_SHOW_PAGE
    }
    VP_StopSound(vnt);
    vnt->startSound = 1;
    vnt->started = 1;
    VP_PlayPrevCell(vnt);
    vnt->startSound = 0;
    vnt->started = 0;
    return CTRL_SUCCESS;
}

NM_LONG VP_PlayPrevCell(T_VntPlay *vnt)
{
    NM_DWORD addr = 0;

    VP_CHECK
    if (vnt->type && vnt->mode)
        return CTRL_SUCCESS;
    if (vnt->mode == VP_REPEAT) {
        addr = vnt->cell.addr;
        vnt->mode = VP_NORMAL;
    } else if (vnt->mode == VP_AB_PLAY && vnt->abState == 2) {
        if (vnt->cell.addr == vnt->abFrom)
            return CTRL_SUCCESS;
        addr = vnt->cell.prev;
    } else
        addr = vnt->cell.prev;
    if (addr == CTRL_NO_ADDR)
        return VP_PlayCell(vnt, 0);
    return VP_PlayCell(vnt, addr);
}

NM_LONG VP_PlayFinish(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->mode == VP_NORMAL || vnt->mode == VP_AB_PLAY) {
        VP_StopSound(vnt);
        vnt->mode = VP_NORMAL;
        vnt->startSound = 0;
        vnt->state = VP_STOPPED;
        vnt->order = VP_IN_ORDER;
        vnt->times = 0;
        vnt->randomNext = 0;
        VP_PlayCell(vnt, 0);
    } else if (vnt->mode == VP_ACT_LISTEN || vnt->mode == VP_ACT_ORIGINAL || vnt->mode == VP_ACT_RECORD)
        VP_ActRecordFinish(vnt);
    else if (vnt->mode == VP_ACT_CMP_ORIGINAL || vnt->mode == VP_ACT_CMP_RECORD)
        VP_ActPlayRecordFinish(vnt);
    return CTRL_SUCCESS;
}

NM_LONG VP_LBUTTONUPStop(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    VP_CHECK
    VP_IF_BUTTON(VP_BTN_STOP) {
        switch (vnt->state) {
        case VP_PLAYING:
        case VP_PAUSED:
            switch (vnt->mode) {
            case VP_NORMAL:
            case VP_REPEAT:
            case VP_FL_LISTEN:
            case VP_FL_CMP_ORIGINAL:
            case VP_ACT_LISTEN:
            case VP_ACT_REPEAT:
            case VP_ACT_CMP_ORIGINAL:
                vnt->mode = VP_NORMAL;
                vnt->order = VP_IN_ORDER;
                VP_PauseVntPlay(vnt);
                vnt->startSound = 0;
                vnt->state = VP_STOPPED;
                vnt->times = 0;
                VP_PlayCell(vnt, 0);
                break;
            case VP_FL_RECORD:
                vnt->mode = VP_NORMAL;
                vnt->state = VP_STOPPED;
                VP_STOP_RECORDING
                vnt->pauseTime = 0;
                vnt->startSound = 0;
                VP_PlayCell(vnt, 0);
                break;
            case VP_FL_CMP_RECORD:
                vnt->mode = VP_NORMAL;
                vnt->state = VP_STOPPED;
                VP_STOP_WAV
                vnt->startSound = 0;
                VP_PlayCell(vnt, 0);
                break;
            case VP_ACT_RECORD:
            case VP_ACT_ORIGINAL:
                VP_ActRecordFinish(vnt);
                break;
            case VP_ACT_CMP_RECORD:
                VP_STOP_WAV
                vnt->mode = VP_NORMAL;
                vnt->startSound = 0;
                vnt->state = VP_STOPPED;
                VP_PlayCell(vnt, 0);
                break;
            case VP_REREAD:
                VP_ReRead(vnt);
                VP_DrawScreen(vnt);
                break;
            case VP_AB_PLAY:
                if (vnt->abState == 1 || vnt->abState == 2) {
                    vnt->abState = 2;
                    VP_AB(vnt);
                    VP_DrawScreen(vnt);
                }
                break;
            }
            break;
        }
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}

/* The role play is over: all of it again with the recordings. */
NM_LONG VP_ActRecordFinish(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->mode == VP_ACT_RECORD) {
        VP_STOP_RECORDING
        vnt->pauseTime = 0;
    } else if (vnt->mode == VP_ACT_ORIGINAL || vnt->mode == VP_ACT_LISTEN)
        VP_PauseVntPlay(vnt);
    vnt->mode = VP_ACT_CMP_ORIGINAL;
    vnt->lastActCell = vnt->curCell;
    if (vnt->actor == vnt->cells[0].actor) {
        vnt->startSound = 0;
        vnt->mode = VP_ACT_CMP_RECORD;
        usleep(1000000);
        VP_PlayActRecordVoice(vnt, 0);
    } else
        vnt->startSound = 1;
    vnt->state = VP_PLAYING;
    VP_PlayCell(vnt, 0);
    return CTRL_SUCCESS;
}

NM_LONG VP_ActPlayRecordFinish(T_VntPlay *vnt)
{
    VP_CHECK
    if (vnt->mode == VP_ACT_CMP_ORIGINAL)
        VP_PauseVntPlay(vnt);
    else {
        VP_STOP_WAV
    }
    vnt->mode = VP_ACT_PROMPT;
    vnt->promptSel = 0;
    vnt->startSound = 0;
    VP_PlayCell(vnt, 0);
#ifndef __mips__
    return CTRL_SUCCESS;
#endif
}                               /* vendor: returns nothing */

NM_LONG VP_LBUTTONUPOnACReadPrompt(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    short i;
    NM_RECT rc[3];

    VP_CHECK
    VP_LIST_RECTS(3)
    if (vnt->mode == VP_ACT_PROMPT) {
        if (NM_PtInRect(&rc[0], x, y)) {
            vnt->mode = VP_ACT_LISTEN;
            vnt->state = VP_PLAYING;
            VP_BEGIN_ACT
            return CTRL_SUCCESS;
        }
        if (NM_PtInRect(&rc[1], x, y)) {
            vnt->mode = VP_ACT_CMP_ORIGINAL;
            VP_BEGIN_ACT_CMP
            return CTRL_SUCCESS;
        }
        vnt->mode = VP_NORMAL;
        vnt->startSound = 0;
        vnt->state = VP_STOPPED;
        VP_PlayCell(vnt, 0);
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}

NM_LONG VP_LBUTTONUPOnActorSelect(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    short n = 0;
    short i = 0;
    NM_RECT rc[VP_ACTORS];

    VP_CHECK
    n = vnt->actorCount;
    VP_LIST_RECTS(n)
    if (vnt->mode == VP_ACT_SELECT) {
        for (i = 0; i < n; i++) {
            if (NM_PtInRect(&rc[i], x, y)) {
                vnt->mode = VP_ACT_LISTEN;
                vnt->actor = (NM_DWORD)i + 1;
                vnt->state = VP_PLAYING;
                VP_BEGIN_ACT
                return CTRL_SUCCESS;
            }
        }
        vnt->mode = VP_NORMAL;
        vnt->startSound = 1;
        vnt->state = VP_PLAYING;
        VP_PlayCell(vnt, 0);
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}

NM_LONG VP_LBUTTONUPPlay(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    VP_CHECK
    VP_IF_BUTTON(VP_BTN_PLAY) {
        switch (vnt->state) {
        case VP_PLAYING:
            switch (vnt->mode) {
            case VP_NORMAL:
            case VP_AB_PLAY:
            case VP_REPEAT:
            case VP_FL_LISTEN:
            case VP_FL_CMP_ORIGINAL:
            case VP_ACT_LISTEN:
            case VP_ACT_REPEAT:
            case VP_ACT_ORIGINAL:
            case VP_ACT_CMP_ORIGINAL:
            case VP_REREAD:
                if (!vnt->interrupted) {
                    if (PauseMp3Play())
                        vnt->state = VP_PAUSED;
                } else {
                    StopMp3();
                    DestroyMp3();
                    vnt->state = VP_PAUSED;
                }
                break;
            case VP_FL_RECORD:
            case VP_ACT_RECORD:
                if (!vnt->interrupted) {
                    PauseRecordWAV();
                    vnt->pauseStart = NM_GetTickCount();
                } else {
                    VP_STOP_RECORDING
                    vnt->pauseTime = 0;
                }
                vnt->state = VP_PAUSED;
                break;
            case VP_FL_CMP_RECORD:
            case VP_ACT_CMP_RECORD:
                if (!vnt->interrupted)
                    PausePlayWAV();
                else {
                    VP_STOP_WAV
                }
                vnt->state = VP_PAUSED;
                break;
            }
            break;
        case VP_PAUSED:
            switch (vnt->mode) {
            case VP_NORMAL:
            case VP_AB_PLAY:
            case VP_REPEAT:
            case VP_FL_LISTEN:
            case VP_FL_CMP_ORIGINAL:
            case VP_ACT_LISTEN:
            case VP_ACT_REPEAT:
            case VP_ACT_ORIGINAL:
            case VP_ACT_CMP_ORIGINAL:
            case VP_REREAD:
                if (vnt->interrupted) {
                    vnt->startSound = 1;
                    VP_END_INTERRUPTION
                    VP_PlayCurCell(vnt);
                    vnt->state = VP_PLAYING;
                } else {
                    if (ContinueMp3Play())
                        vnt->state = VP_PLAYING;
                }
                break;
            case VP_FL_RECORD:
            case VP_ACT_RECORD:
                if (vnt->interrupted) {
                    VP_END_INTERRUPTION
                    vnt->recordStart = NM_GetTickCount();
                    if (vnt->mode == VP_FL_RECORD)
                        VP_RecordFLVoice(vnt);
                    else
                        VP_RecordActVoice(vnt, vnt->curCell);
                } else {
                    ContinueRecordWAV();
                    vnt->pauseEnd = NM_GetTickCount();
                    vnt->pauseTime += vnt->pauseEnd - vnt->pauseStart;
                }
                vnt->state = VP_PLAYING;
                break;
            case VP_FL_CMP_RECORD:
            case VP_ACT_CMP_RECORD:
                if (vnt->interrupted) {
                    VP_END_INTERRUPTION
                    if (vnt->mode == VP_FL_CMP_RECORD)
                        VP_PlayFLRecordVoice(vnt);
                    else
                        VP_PlayActRecordVoice(vnt, vnt->curCell);
                } else
                    ContinuePlayWAV();
                vnt->state = VP_PLAYING;
                break;
            }
            break;
        case VP_STOPPED:
            switch (vnt->mode) {
            case VP_NORMAL:
            case VP_REPEAT:
                if (vnt->interrupted) {
                    VP_END_INTERRUPTION
                }
                vnt->startSound = 1;
                vnt->state = VP_PLAYING;
                VP_PlayCell(vnt, 0);
                return CTRL_SUCCESS;
            }
            break;
        }
        VP_DrawScreen(vnt);
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}

NM_LONG VP_PlayCell(T_VntPlay *vnt, NM_LONG addr)
{
    unsigned char status = 0;

    VP_CHECK
    status = VP_ReadCell(vnt, addr, &vnt->cell);
    if (status)
        return status;
    return VP_PlayCurCell(vnt);
}

/* The length of its sound is up to that of the next cell: its own, or of its parent. */
NM_LONG VP_ReadCell(T_VntPlay *vnt, NM_LONG addr, T_VntCell *cell)
{
    NM_DWORD end = 0;
    NM_DWORD next = 0;
    unsigned char status = 0;
    T_VntCellFormat format;

    VP_CHECK
    if (!cell)
        return CTRL_FAIL;
    if (!vnt->fp)
        return CTRL_READ_ERROR;
    status = VP_ReadCellFormat(vnt, addr, &format);
    if (status)
        return status;
    cell->parent = NM_Get3ByteToDWord(format.parent);
    cell->child = NM_Get3ByteToDWord(format.child);
    cell->prev = NM_Get3ByteToDWord(format.prev);
    cell->next = NM_Get3ByteToDWord(format.next);
    cell->addr = addr;
    cell->sound = VP_Get3ByteToDWord(format.sound);
    cell->text = NM_Get3ByteToDWord(format.text);
    cell->textLen = VP_Get3ByteToDWord(format.textLen);
    cell->memoLen = VP_Get3ByteToDWord(format.memoLen);
    while (1) {
        next = NM_Get3ByteToDWord(format.next);
        if (next != CTRL_NO_ADDR) {
            status = VP_ReadCellFormat(vnt, next, &format);
            if (status)
                break;
            end = VP_Get3ByteToDWord(format.sound);
            break;
        } else {
            next = NM_Get3ByteToDWord(format.parent);
            if (next != CTRL_NO_ADDR) {
                status = VP_ReadCellFormat(vnt, next, &format);
                if (status)
                    break;
            } else {
                end = vnt->soundEnd;
                break;
            }
        }
    }
    if (end < cell->sound)
        cell->soundLen = 0;
    else
        cell->soundLen = end - cell->sound;
    if (vnt->started == 1)
        vnt->startedSound = cell->sound;
    return CTRL_SUCCESS;
}

NM_LONG VP_GetWholeTextLen(T_VntPlay *vnt)
{
    NM_LONG addr = 0;
    NM_LONG end = 0;
    NM_LONG max = 0;
    NM_LONG i = 0;
    unsigned char status = 0;
    T_VntCellFormat format;

    VP_CHECK
    vnt->cells = (T_VntCellInfo *)NM_Malloc(vnt->cellCount * sizeof(T_VntCellInfo));
    if (!vnt->cells)
        return CTRL_FAIL;
    memset(vnt->cells, 0, vnt->cellCount * sizeof(T_VntCellInfo));
    i = 0;
    while (addr != CTRL_NO_ADDR && i < vnt->cellCount) {
        status = VP_ReadCellFormat(vnt, addr, &format);
        if (status)
            return status;
        vnt->cells[i].text = NM_Get3ByteToDWord(format.text);
        vnt->cells[i].textLen = VP_Get3ByteToDWord(format.textLen);
        vnt->cells[i].memoLen = VP_Get3ByteToDWord(format.memoLen);
        vnt->cells[i].addr = addr;
        end = vnt->cells[i].text + vnt->cells[i].textLen + vnt->cells[i].memoLen;
        if (end > max)
            max = end;
        addr = NM_Get3ByteToDWord(format.next);
        i++;
    }
    vnt->cellCount = i;
    vnt->wholeTextLen = max;
    return CTRL_SUCCESS;
}

NM_LONG VP_LBUTTONUPReapt(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    VP_CHECK
    VP_IF_BUTTON(VP_BTN_AGAIN) {
        if (vnt->type == VP_TALKSHOW) {
            if (vnt->mode == VP_NORMAL && vnt->state != VP_STOPPED) {
                if (vnt->state == VP_PAUSED)
                    VP_PRESS_PLAY
                VP_Repeat(vnt);
                VP_DrawScreen(vnt);
            } else if (vnt->mode == VP_ACT_LISTEN && vnt->state == VP_PLAYING) {
                vnt->mode = VP_ACT_REPEAT;
                VP_DrawScreen(vnt);
            }
        } else if (vnt->type == VP_SEEHEAR) {
            if ((vnt->mode == VP_NORMAL && vnt->state == VP_PLAYING && vnt->order == VP_IN_ORDER)
                || (vnt->mode == VP_AB_PLAY && vnt->abState == 1 && vnt->state == VP_PLAYING
                    && vnt->order == VP_IN_ORDER)) {
                VP_AB(vnt);
                VP_DrawScreen(vnt);
            }
        }
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}

NM_LONG VP_LBUTTONUPAct(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    VP_CHECK
    VP_IF_BUTTON(VP_BTN_ACT) {
        if (vnt->type == VP_TALKSHOW) {
            if (!vnt->actorCount)
                return CTRL_SUCCESS;
            if (vnt->mode == VP_NORMAL) {
                vnt->mode = VP_ACT_SELECT;
                VP_PauseVntPlay(vnt);
                vnt->startSound = 0;
                VP_PlayCell(vnt, 0);
            }
        } else {
            if (vnt->mode == VP_NORMAL && vnt->order == VP_IN_ORDER && vnt->state != VP_STOPPED) {
                if (vnt->state == VP_PAUSED)
                    VP_PRESS_PLAY
                VP_ReRead(vnt);
                VP_DrawScreen(vnt);
            }
        }
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}

NM_LONG VP_LBUTTONUP(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    NM_RECT close = { 300, 3, 319, 22 };
    NM_RECT help = { 278, 3, 298, 23 };
    NM_RECT fill = { 256, 3, 276, 23 };
    NM_RECT sort = { 234, 3, 254, 23 };
    NM_RECT volume = { 212, 3, 232, 23 };

    VP_CHECK
    if (NM_PtInRect(&close, x, y)) {
        VP_SkipVntPlay(vnt);
        return CTRL_SUCCESS;
    }
    if (NM_PtInRect(&fill, x, y) || NM_PtInRect(&sort, x, y)) {
        /* exercises of the program: the sentence, and with the translation in a second line */
        if (VP_JudegWord(vnt) == 0)
            return CTRL_SUCCESS;
        NM_LONG pos;
        unsigned char *text = 0;
        unsigned char *memo = 0;
        NM_LONG textLen = 0;
        NM_LONG memoLen = 0;
        unsigned char sentence[VP_BUF] = { 0 };
        unsigned char both[VP_BUF] = { 0 };
        char newline[2] = { '\r', '\n' };
        text = vnt->text;
        memo = vnt->memo;
        textLen = vnt->textLen;
        memoLen = vnt->memoLen;
        NM_LONG start = 0;
        NM_LONG len = 0;
        NM_LONG memoStart = 0;
        NM_LONG memoLength = 0;
        if (VP_GetCurCellTextInfo(vnt, &start, &len, &memoStart, &memoLength) == 0) {
            pos = start;
            VP_CUT_TO_CELL(textLen, memoLen)
            memcpy(sentence, text + pos, len);
            memcpy(both, text + pos, len - 1);
            memcpy(both + len - 1, newline, 2);
            memcpy(both + len + 1, memo + memoStart, memoLength);
        } else
            return CTRL_SUCCESS;
        if (NM_PtInRect(&fill, x, y))
            NM_SendMessage(NM_GetWindow(), 1021, (NM_WPARAM)sentence, (NM_LPARAM)both);
        else
            NM_SendMessage(NM_GetWindow(), 1022, (NM_WPARAM)sentence, (NM_LPARAM)both);
        return CTRL_SUCCESS;
    }
    if (NM_PtInRect(&volume, x, y)) {
        NM_SendMessage(NM_GetWindow(), 1019, 0, 0);
        return CTRL_SUCCESS;
    }
    if (NM_PtInRect(&help, x, y)) {
        if (vnt->type == VP_TALKSHOW)
            NM_SendMessage(NM_GetWindow(), 1020, (NM_WPARAM)"tshow-CrazyWidget.html", 0);
        else
            NM_SendMessage(NM_GetWindow(), 1020, (NM_WPARAM)"seehear-ListenWidget.html", 0);
        return CTRL_SUCCESS;
    }
    if (VP_LBUTTONUPDispMode(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (VP_LBUTTONUPFont(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (VP_LBUTTONUPPlay(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (VP_LBUTTONUPStop(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (VP_LBUTTONUPReapt(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (VP_LBUTTONUPFLRead(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (VP_LBUTTONUPAct(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (VP_LBUTTONUPOnActorNormal(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (VP_LBUTTONUPOnActorSelect(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (VP_LBUTTONUPOnFLReadPrompt(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (VP_LBUTTONUPOnACReadPrompt(vnt, x, y) == 0)
        return CTRL_SUCCESS;
    if (vnt->type) {            /* a word to look up */
        if (x > vnt->area.right || x < vnt->area.left || y > vnt->area.bottom || y < vnt->area.top)
            return CTRL_SUCCESS;
        memset(vnt->word, 0, sizeof(vnt->word));
        memset(&vnt->wordRect, 0, sizeof(NM_RECT));
        vnt->wordRect.left = vnt->area.left + 1;
        vnt->wordRect.top = vnt->area.top;
        vnt->wordRect.right = vnt->area.right;
        vnt->wordRect.bottom = vnt->area.bottom;
        NM_LONG pos;
        unsigned char *text = 0;
        unsigned char *memo = 0;
        NM_LONG textLen = 0;
        NM_LONG memoLen = 0;
        char shown[VP_BUF] = { 0 };
        text = vnt->text;
        memo = vnt->memo;
        textLen = vnt->textLen;
        memoLen = vnt->memoLen;
        NM_LONG start = 0;
        NM_LONG len = 0;
        NM_LONG memoStart = 0;
        NM_LONG memoLength = 0;
        if (VP_GetCurCellTextInfo(vnt, &start, &len, &memoStart, &memoLength) == 0) {
            pos = start;
            VP_CUT_TO_CELL(textLen, memoLen)
        } else
            return CTRL_SUCCESS;
        if (vnt->dispMode == 0) {
            memcpy(shown, text + pos, len);
            memcpy(shown + len, memo + memoStart, memoLength);
        } else if (vnt->dispMode == 1)
            memcpy(shown, memo + memoStart, memoLength);
        else
            memcpy(shown, text + pos, len);
        NM_LONG rop;
        QRgb brush;
        get_words_from_screen(shown, vnt->memDC, &vnt->wordRect, vnt->rowH, x, y, vnt->word,
                              sizeof(vnt->word));
        if (strlen(vnt->word) != 0) {
            printf("------word=%s-----------------\n", vnt->word);
            if (vnt->wordRect.bottom != vnt->wordRect.top)
                goto found;
            goto end;
        } else
            return CTRL_SUCCESS;
    found:
        rop = 0;
        brush = 0;
        if (!vnt->interrupted)
            vnt->interrupted = 1;
        if (vnt->state == VP_PLAYING || vnt->state == VP_PAUSED) {
            vnt->state = VP_PLAYING;
            VP_PRESS_PLAY
        }
        rop = NM_SetRasterOperation(vnt->memDC, 2);
        brush = NM_SetBrushColor(vnt->memDC, 0xffffff);
        NM_FillBox(vnt->memDC, vnt->wordRect.left, vnt->wordRect.top, vnt->wordRect.right - vnt->wordRect.left,
                   vnt->wordRect.bottom - vnt->wordRect.top);
        NM_BitBlt(vnt->memDC, vnt->wordRect.left, vnt->wordRect.top, vnt->wordRect.right - vnt->wordRect.left,
                  vnt->wordRect.bottom - vnt->wordRect.top, vnt->dc, vnt->wordRect.left, vnt->wordRect.top, 0);
        NM_SendMessage(NM_GetWindow(), 1016, (NM_WPARAM)vnt->word, (NM_LPARAM)&vnt->wordRect);
        NM_SetBrushColor(vnt->memDC, brush);
        NM_SetRasterOperation(vnt->memDC, rop);
        VP_PRESS_PLAY
    }
end:
    return CTRL_SUCCESS;
}

/* 16, 12, 24 and 16 again */
NM_LONG VP_LBUTTONUPFont(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    VP_CHECK
    QFont font;
    unsigned char status = 0;
    NM_LONG start = 0;
    NM_LONG len = 0;
    NM_LONG end = 0;
    NM_LONG memoStart = 0;
    NM_LONG memoLen = 0;
    NM_LONG memoEnd = 0;

    VP_IF_BUTTON(VP_BTN_FONT) {
        NM_LONG size = NM_FontSize(vnt->logFont);
        font = NM_GetCurFont(vnt->memDC);
        switch (size) {
        case 16:
            NM_SetFontSize(vnt->logFont, 12);
            break;
        case 12:
            NM_SetFontSize(vnt->logFont, 24);
            break;
        case 24:
            NM_SetFontSize(vnt->logFont, 16);
            break;
        }
        NM_SelectFont(vnt->memDC, vnt->logFont);
        status = VP_InitVntPlay(vnt);
        if (status) {
            puts("------------VP_InitVntPlay-----error----------");
            return status;
        }
        status = VP_GetCurCellTextInfo(vnt, &start, &len, &memoStart, &memoLen);
        if (status)
            return status;
        end = start + len - 1;
        memoEnd = memoStart + memoLen - 1;
        status = VP_LayoutScreen(vnt, start, NM_TRUE, NM_FALSE);
        VP_LayoutScreen(vnt, 0, NM_FALSE, NM_FALSE);
        VP_DrawScreen(vnt);
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}

NM_LONG VP_LBUTTONUPOnActorNormal(T_VntPlay *vnt, NM_LONG x, NM_LONG y)
{
    VP_CHECK
    VP_IF_BUTTON(VP_BTN_ORIGINAL) {
        if (vnt->type == VP_TALKSHOW) {
            if (vnt->mode == VP_ACT_RECORD && vnt->state == VP_PLAYING) {
                vnt->mode = VP_ACT_ORIGINAL;
                VP_STOP_RECORDING
                usleep(250000);
                vnt->pauseTime = 0;
                VP_PlayVntPlay(vnt);
            }
        } else {
            if (vnt->mode == VP_NORMAL && vnt->state != VP_STOPPED) {
                if (vnt->state == VP_PAUSED)
                    VP_PRESS_PLAY
                switch (vnt->order) {
                case VP_IN_ORDER:
                    vnt->order = VP_THREE_TIMES;
                    vnt->times = 1;
                    break;
                case VP_THREE_TIMES:
                    vnt->order = VP_BACKWARDS;
                    VP_PauseVntPlay(vnt);
                    vnt->startSound = 1;
                    VP_PlayCell(vnt, vnt->cells[vnt->cellCount - 1].addr);
                    return CTRL_SUCCESS;
                case VP_BACKWARDS:
                    vnt->order = VP_AT_RANDOM;
                    VP_GetDisOrderNum(vnt);
                    VP_PauseVntPlay(vnt);
                    vnt->startSound = 1;
                    VP_PlayCell(vnt, vnt->cells[vnt->randomCells[0]].addr);
                    vnt->randomNext = 1;
                    break;
                case VP_AT_RANDOM:
                    vnt->order = VP_IN_ORDER;
                    VP_PauseVntPlay(vnt);
                    vnt->startSound = 1;
                    VP_PlayCell(vnt, 0);
                    vnt->randomNext = 0;
                    break;
                }
                VP_DrawScreen(vnt);
            }
        }
        return CTRL_SUCCESS;
    }
    return CTRL_FAIL;
}
