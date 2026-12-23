/*
 * exam.cpp: the state of the library, messages, what the exercises share.
 */
#include <stdlib.h>
#include <unistd.h>
#include "exam.h"

NM_LONG EX_PeekAndGetOtherMsg()
{
    T_MSG msg = { 0 };
    if (NM_PeekMessage(&msg) == 0) {
        if (msg.message == NM_MSG_COMMAND) {
            switch ((short)msg.wParam) {
            case NM_CMD_REPLAY_TAG:
            case NM_CMD_PREV_TAG:
            case NM_CMD_NEXT_TAG:
            case EX_CMD_1008:
                NM_GetMessage(&msg);
            }
        }
    }
    return 0;
}

NM_LONG EX_ConstructExam()
{
    QFont font;
    T_ExamEnv *env = 0;
    char file[256] = { 0 };

    env = (T_ExamEnv *)NM_GetNEPEnvPtr();
    if (!env)
        return CTRL_FAIL;
    memset(env, 0, sizeof(T_ExamEnv));
    env->mode = EX_MODE_PRACTICE;
    env->soundOn = 0;
    env->returnAddr = CTRL_NO_ADDR;
    env->background = new QPixmap;
    env->dc = NM_GetDC(NM_GetWindow());
    env->logFont = NM_CreateLogFont(0, font.family().ascii(), font.charSet(), 'r', 'r', 'n', 'c',
        'n', 'n',
                                    16, 0);
    env->memDC = NM_CreateCompatibleDCEx(env->dc, NM_SCREEN_W, NM_SCREEN_H);
    NM_SetBkMode(env->memDC, 0);
    strcpy(file, getenv("QPEDIR"));
    strcat(file, "/pics/np1000/neplayer/exambg.png");
    NM_LoadBitmap(0, env->background, file);
    NM_SelectFont(env->memDC, env->logFont);
    return CTRL_SUCCESS;
}

T_ExamEnv *EX_GetExamEnvPtr()
{
    T_ExamEnv *env = 0;
    env = (T_ExamEnv *)NM_GetNEPEnvPtr();
    return env;
}

NM_LONG EX_DestructExam()
{
    NM_LONG i = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    if (env->test.timer) {
        NM_Delete_Timer(env->test.timer);
        env->test.timer = 0;
    }
    for (i = 0; i < 200; i++)
        EX_FREE(env->results[i])
    if (env->background) {
        delete env->background;
        env->background = 0;
    }
    EX_DestroyFB();
    EX_DestroyChoice();
    EX_DestroyListen();
    EX_DestroyTorF();
    EX_DestoryUDF();
    EX_DestroyRead();
    EX_DestroyMchoice();
    EX_DestroyCorrection();
    if (env->dc) {
        NM_ReleaseDC(env->dc);
        env->dc = 0;
    }
    if (env->memDC) {
        NM_DeleteMemDC(env->memDC);
        env->memDC = 0;
    }
    EX_DestroyExamMenu(&env->menu);
    memset(env, 0, sizeof(T_ExamEnv));
    return 0;
}

NM_LONG EX_OnMsgExam(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned char kind = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    T_ExamEnv *env = 0;
    EX_ENV
    if (env->test.delayTimer)
        EX_Delay_Command(hwnd, message, wParam, lParam);
    if (message == EX_MSG_TIME_OVER) {
        env->running = 0;
        return NM_SetCurCmdAddr(env->test.endAddr);
    }
    mode = env->mode;
    kind = env->kind;
    switch (kind) {
    case EX_FILLBLANK:
        if (mode != EX_MODE_5)
            EX_OnMsgExamFillBlank(hwnd, message, wParam, lParam);
        break;
    case EX_CHOICE:
        if (mode != EX_MODE_5)
            EX_OnMsgExamChoice(hwnd, message, wParam, lParam);
        break;
    case EX_MCHOICE:
        if (mode != EX_MODE_5)
            EX_OnMsgExamMchoice(hwnd, message, wParam, lParam);
        break;
    case EX_LISTEN:
        if (mode != EX_MODE_5)
            EX_OnMsgExamListen(hwnd, message, wParam, lParam);
        break;
    case EX_READING:
        if (mode != EX_MODE_5)
            EX_OnMsgExamReading(hwnd, message, wParam, lParam);
        break;
    case EX_TORF:
        if (mode != EX_MODE_5)
            EX_OnMsgExamTorF(hwnd, message, wParam, lParam);
        break;
    case EX_CORRECTION:
        if (mode != EX_MODE_5)
            EX_OnMsgExamCorrection(hwnd, message, wParam, lParam);
        break;
    case EX_UDF:
        if (mode != EX_MODE_5)
            EX_OnMsgExamUDF(hwnd, message, wParam, lParam);
        break;
    case EX_START:
        EX_OnMsgExamStart(hwnd, message, wParam, lParam);
        break;
    case EX_END:
        EX_EE_OnMsg(hwnd, message, wParam, lParam);
        break;
    case EX_MENU:
        EX_OnMsgMenu(hwnd, message, wParam, lParam);
        break;
    case EX_RICHTEXT:
        RTE_OnMsg(hwnd, message, wParam, lParam);
    }
    return 0;
}

void EX_GetCurExamRange(NM_LONG *first, NM_LONG *count, NM_LONG *group)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    T_ExamMenu *menu = 0;
    NM_LONG index = 0;
    NM_LONG i = 0;
    env = EX_GetExamEnvPtr();
    if (env && count && group) {
        test = &env->test;
        menu = &env->menu;
        index = test->index;
        *first = 0;
        *count = test->count;
        *group = 0;
        if (env->redo) {
            for (i = 0; i < test->count; i++) {
                if (index >= menu->first[i] && index < menu->first[i] + menu->counts[i]) {
                    *first = menu->first[i];
                    *count = menu->counts[i];
                    *group = i;
                    return;
                }
            }
            if (i >= menu->count && menu->count > 0) {
                *first = menu->first[menu->count - 1];
                *count = menu->counts[menu->count - 1];
                *group = menu->count - 1;
            }
        }
    }
}

NM_LONG EX_FindCurExamIndex(NM_DWORD addr, NM_LONG *index)
{
    T_ExamEnv *env = 0;
    T_ExamTest *test = 0;
    T_ExamMenu *menu = 0;
    NM_LONG i = 0;
    NM_LONG count = 0;
    env = EX_GetExamEnvPtr();
    if (!env)
        return 0;
    test = &env->test;
    menu = &env->menu;
    *index = -1;
    count = test->count;
    for (i = 0; i < count; i++) {
        if (env->results[i] && env->results[i]->addr == addr) {
            *index = i;
            return 1;
        }
    }
    return 0;
}

void EX_SetLeapEnd()
{
    T_ExamEnv *env = 0;
    env = EX_GetExamEnvPtr();
    if (env && (env->mode == EX_MODE_ANSWER || env->mode == EX_MODE_CORRECT)
        && (env->test.endAddr || env->test.endAddr != CTRL_NO_ADDR))
        NM_SetCurCmdAddr(env->test.endAddr);
}

NM_LONG EX_Exam_Empty()
{
    T_ExamEnv *env = 0;
    EX_ENV
    switch (env->mode) {
    case EX_MODE_SCAN:
        T_ExamResult *res = 0;
        res = env->results[env->test.index];
        if (!res)
            return 1;
        memset(res, 0, sizeof(*res));
        res->number = env->test.number;
        res->sub = 0;
        res->kind = EX_EMPTY;
        res->addr = env->test.curAddr;
        env->test.index++;
        env->test.number++;
    }
    return 0;
}

void EX_Prompt()
{
    T_ExamEnv *env = 0;
    NM_RECT rc = { 0 };
    char text[48] = { 0 };
    NM_LONG w = 0;
    env = EX_GetExamEnvPtr();
    rc.left = 0;
    rc.right = 319;
    rc.top = 150;
    rc.bottom = rc.top + EX_ROW;
    NM_SetBrushColor(env->memDC, 0xffffff);
    NM_FillBox(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    CTRL_TR(text, "data analyzing...")
    NM_GetTextWidth(env->memDC, (unsigned char *)text, strlen(text), &w, 0);
    rc.left = (319 - w) / 2;
    NM_DrawText(env->memDC, text, strlen(text), &rc, 8);
    EX_SHOW
}

NM_LONG EX_OnMouseClickSelectText(QPainter *dc, unsigned char count, NM_LONG *sel)
{
    T_MSG msg = { 0 };
    NM_LONG x = 0;
    NM_LONG y = 0;
    unsigned char ret = 0;
    char text[48] = { 0 };
    NM_LONG charH = 0;
    NM_LONG x1 = 1;
    NM_LONG fontH = 0;
    NM_LONG right = 0;
    NM_LONG len = 0;
    NM_LONG w2 = 0;
    NM_RECT rc2 = { 0 };
    unsigned char space = 10;
    NM_LONG top = 0;
    NM_LONG left = 0;
    NM_RECT rc = { 0 };
    NM_LONG w = 0;
    NM_LONG from = 0;
    NM_LONG to = 0;
    NM_LONG old = EX_GetExamEnvPtr()->udf.sel;
    if (!sel)
        return 1;
    fontH = NM_GetFontHeight(dc);
    charH = fontH;
    fontH += 2;
    CTRL_TR(text, "please select")
    len = strlen(text);
    NM_GetTextWidth(dc, (unsigned char *)text, len, &w2, 0);
    right = x1 + w2;
    left = right;
    NM_SetRect(&rc2, x1, NM_SCREEN_H - charH, right, 240);
    top = NM_SCREEN_H - fontH;
    ret = NM_PeekMessage(&msg);
    if (ret)
        return ret;
    if (msg.message != NM_MSG_LBUTTONDOWN)
        return 1;
    x = CTRL_X(msg.lParam);
    y = CTRL_Y(msg.lParam);
    NM_GetTextWidth(dc, (unsigned char *)EX_LETTERS[0], strlen(EX_LETTERS[0]), &w, 0);
    from = space + left;
    to = count * (space + w) + left + w;
    if (y < top || from > x || x > to)
        return 1;
    NM_LONG i = 0;
    while (i < count) {
        rc.left = space * (i + 1) + w * i + left;
        rc.right = rc.left + w;
        rc.top = top;
        rc.bottom = 240;
        if (NM_PtInRect(&rc, x, y) != 0) {
            *sel = i;
            if (old != i) {
                NM_LONG rop = 0;
                NM_DWORD pen = 0;
                rop = NM_SetRasterOperation(dc, 2);
                pen = NM_SetPenColor(dc, 0xffffff);
                NM_FillBox(dc, space * (old + 1) + w * old + left, top, w, fontH);
                NM_FillBox(dc, rc.left, top, w, fontH);
                NM_SetPenColor(dc, pen);
                NM_SetRasterOperation(dc, rop);
            }
            return 0;
        }
        i++;
    }
    return 1;
}

NM_LONG EX_Leap_Addr(NM_DWORD addr)
{
    T_ExamEnv *env = 0;
    T_ExamMenu *menu = 0;
    T_ExamResult *res = 0;
    NM_LONG index = 0;
    NM_LONG first = 0;
    NM_LONG count = 0;
    NM_LONG group = 0;
    NM_LONG i = 0;
    NM_LONG ret = 0;
    NM_LONG found = 0;
    env = EX_GetExamEnvPtr();
    if (!env)
        return 0;
    menu = &env->menu;
    if (!menu)
        return 0;
    if (!env->redo)
        return 0;
    if (env->mode == EX_MODE_TEST) {
        if (env->redo) {
            for (i = 0; i < env->test.count; i++) {
                if (menu->addrs[i] == addr) {
                    env->test.index = i;
                    index = env->test.index;
                    found = 1;
                    break;
                }
            }
        }
        if (found) {
            EX_GetCurExamRange(&first, &count, &group);
            if (menu->group != group) {
                NM_SetCurCmdAddr(env->menu.addr);
                env->running = 0;
                ret = 1;
            }
            if (!ret) {
                res = env->results[index];
                if (res && res->kind == EX_EMPTY)
                    env->test.index++;
            }
        }
    } else if (env->mode == EX_MODE_ANSWER || env->mode == EX_MODE_CORRECT) {
        NM_LONG count = 0;
        NM_LONG index = 0;
        NM_LONG i = 0;
        index = env->test.index;
        count = env->test.count;
        if (index + 1 >= count)
            return 0;
        for (i = index; i < count; i++) {
            if (env->results[i]->addr != env->results[i + 1]->addr)
                break;
        }
        if (i + 1 < count && env->redo && menu->addrs[i + 1] == addr)
            NM_SetCurCmdAddr(env->test.endAddr);
    }
    return ret;
}

NM_LONG EX_MouseEvent(T_MSG *msg, NM_LONG topic, NM_LONG row, unsigned char count, NM_LONG *sel)
{
    T_ExamEnv *env = 0;
    NM_LONG below = 0;
    NM_LONG first = 0;
    unsigned char ret = 1;
    NM_LONG x = 0;
    NM_LONG y = 0;
    NM_LONG i = 0;
    unsigned char rowH = 0;
    NM_LONG fit = 0;
    NM_LONG rows = 0;
    NM_LONG shown = 0;
    NM_LONG bottom = 0;
    NM_RECT rc = { 0 };
    EX_ENV
    if (NM_PeekMessage(msg) == 0) {
        if (msg->message == NM_MSG_LBUTTONDOWN) {
            x = CTRL_X(msg->lParam);
            y = CTRL_Y(msg->lParam);
            rowH = (unsigned char)EX_ROW;
            rows = EX_ROWS - 1;
            bottom = rowH * rows;
            if (y > bottom)
                return ret;
            if (row != -1) {
                first = row - topic;
                if (first <= rows && y >= rowH * first) {
                    if (first >= 0) {
                        fit = rows - first;
                        below = 1;
                    } else {
                        fit = count - abs(first);
                        first = count + first - 1;
                    }
                    if (fit >= 0) {
                        if (fit >= count) {
                            shown = count;
                        } else {
                            shown = fit;
                        }
                        for (i = 0; i < shown; i++) {
                            NM_SetRect(&rc, 1, (first + i) * rowH, 300, (first + i + 1) * rowH);
                            if (NM_PtInRect(&rc, x, y) != 0) {
                                if (*sel == i)
                                    return ret;
                                if (below) {
                                    *sel = i;
                                } else {
                                    *sel = count - i - 1;
                                }
                                return 0;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}

NM_LONG EX_DrawSelectText(QPainter *dc, unsigned char count, NM_LONG sel)
{
    NM_LONG len = 0;
    NM_LONG promptW = 0;
    NM_LONG x = 1;
    char text[48] = { 0 };
    NM_LONG right = 0;
    NM_LONG charH = 0;
    NM_LONG fontH = 0;
    NM_RECT rc = { 0 };
    fontH = NM_GetFontHeight(dc);
    charH = fontH;
    fontH += 2;
    CTRL_TR(text, "please select")
    len = strlen(text);
    NM_GetTextWidth(dc, (unsigned char *)text, len, &promptW, 0);
    right = x + promptW;
    NM_SetBkColor(dc, 0xffffff);
    NM_SetTextColor(dc, 0);
    NM_SetRect(&rc, x, NM_SCREEN_H - charH, right, 240);
    NM_MoveTo(dc, right + 1, NM_SCREEN_H - fontH);
    NM_LineTo(dc, right + 1, 240);
    NM_DrawText(dc, text, -1, &rc, 12);
    NM_SetBrushColor(dc, 0xffffff);
    NM_SetPenColor(dc, 0);
    NM_SetTextColor(dc, 0);
    NM_SetBkColor(dc, 0xffffff);
    unsigned char space = 10;
    NM_LONG top = NM_SCREEN_H - fontH;
    NM_LONG left = right;
    NM_RECT r = { 0 };
    NM_LONG w = 0;
    NM_GetTextWidth(dc, (unsigned char *)EX_LETTERS[0], strlen(EX_LETTERS[0]), &w, 0);
    for (NM_LONG i = 0; i < count; i++) {
        r.left = space * (i + 1) + w * i + left;
        r.right = r.left + w;
        r.top = top;
        r.bottom = 240;
        NM_TextOut(dc, r.left, r.top, EX_LETTERS[i]);
        if (i == sel) {
            NM_LONG rop = 0;
            NM_DWORD pen = 0;
            rop = NM_SetRasterOperation(dc, 2);
            pen = NM_SetPenColor(dc, 0xffffff);
            NM_FillBox(dc, r.left, top, w, 240);
            NM_SetPenColor(dc, pen);
            NM_SetRasterOperation(dc, rop);
        }
    }
    return 0;
}

NM_LONG EX_OnMouse(T_MSG *msg)
{
    unsigned char ret = 1;
    T_ExamEnv *env = 0;
    unsigned char kind = 0;
    unsigned char count = 0;
    EX_ENV
    if (!msg)
        return 1;
    if (NM_PeekMessage(msg) == 0) {
        if (msg->message == NM_MSG_LBUTTONDOWN) {
            NM_LONG sel = 0;
            kind = env->kind;
            switch (kind) {
            case EX_CHOICE:
                count = env->choiceIn->count;
                break;
            case EX_MCHOICE: {
                T_MchoiceState *state = 0;
                NM_LONG cur = 0;
                state = &env->mchoice;
                cur = state->cur;
                count = env->mchoiceIn->counts[cur];
                break;
            }
            case EX_LISTEN:
                count = env->listenIn->count;
                break;
            case EX_READING: {
                T_ReadingState *state = 0;
                state = &env->reading;
                count = env->readingIn->counts[state->cur];
                break;
            }
            case EX_UDF:
                count = env->udfIn->counts[env->udf.cur];
            }
            ret = EX_OnMouseClickSelectText(env->memDC, count, &sel);
            if (!ret) {
                NM_GetMessage(msg);
                EX_SHOW
                usleep(80000);
                switch (kind) {
                case EX_CHOICE:
                    env->choiceIn->sel = sel;
                    EX_EH_OnKeyOK();
                    break;
                case EX_MCHOICE: {
                    T_MchoiceState *state = 0;
                    state = &env->mchoice;
                    state->sel = sel;
                    EX_EM_OnKeyOK();
                    break;
                }
                case EX_LISTEN:
                    env->listenIn->sel = sel;
                    EX_EL_OnKeyOK();
                    break;
                case EX_READING: {
                    T_ReadingState *state = 0;
                    state = &env->reading;
                    state->sel = sel;
                    EX_ER_OnKeyOK();
                    break;
                }
                case EX_UDF:
                    env->udf.sel = sel;
                }
                return 0;
            }
        }
    }
    return ret;
}
