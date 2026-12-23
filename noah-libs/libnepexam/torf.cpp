/*
 * torf.cpp: true or false.
 */
#include <unistd.h>
#include "exam.h"

NM_LONG EX_ET_OnKeyUp()
{
    T_ExamEnv *env = 0;
    T_TorFIn *in = 0;
    EX_ENV
    in = env->torFIn;
    if (in->topic > 0 && in->topic - EX_ROWS >= -1) {
        in->topic = in->topic - EX_ROWS + 1;
        EX_DrawExamTorF(in->topic);
    } else {
        in->topic = 0;
    }
    EX_NO_RETURN
}

NM_LONG EX_ET_OnKeyOK()
{
    unsigned char answer = 2;
    NM_LONG sel = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    NM_LONG index = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    index = env->test.index;
    sel = env->torFIn->sel;
    mode = env->mode;
    answer = env->torFIn->answer != 'T';
    env->right = answer == sel ? 1 : 0;
    if (mode == EX_MODE_TEST || mode == EX_MODE_CORRECT) {
        env->results[index]->right = answer == sel ? 1 : 0;
        env->results[index]->done = 1;
    }
    env->running = 0;
    return 0;
}

NM_LONG EX_DestroyTorF()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->torFIn)
        return 1;
    EX_FREE(env->torFIn->text)
    EX_FREE(env->torFIn)
    return 0;
}

NM_LONG EX_GetTorFRes(NM_DWORD id, T_TorFIn *in)
{
    FILE *fp = 0;
    unsigned char ret = 0;
    NM_LONG offset = 0;
    NM_LONG size = 0;
    unsigned char *buf = 0;
    unsigned char *text = 0;
    ret = NM_GetResourcePtr(4, id, &fp, &offset, (NM_DWORD *)&size);
    if (ret)
        return ret;
    if (size <= 0)
        return 0;
    if (NM_FileSeek(fp, offset, 0) != 0)
        return 1;
    buf = (unsigned char *)NM_Malloc(size);
    if (!buf)
        return 1;
    memset(buf, 0, size);
    if (NM_FileRead(buf, size, 1, fp) != size) {
        EX_FREE(buf)
        return 1;
    }
    in->answer = buf[0];
    in->text = (unsigned char *)NM_Malloc(size + 20);
    if (!in->text)
        return 1;
    memset(in->text, 0, size + 20);
    text = in->text;
    EX_NUMBER(text, unsigned char, "(%d)  ")
    if (NM_FileSeek(fp, offset + 1, 0) != 0) {
        EX_FREE(buf)
        return 1;
    }
    if ((size - sizeof(in->answer)) != NM_FileRead(text, size - 1, 1, fp)) {
        EX_FREE(buf)
        return 1;
    }
    EX_FREE(buf)
    return 0;
}

NM_LONG EX_ET_OnKeyRight()
{
    T_ExamEnv *env = 0;
    T_TorFIn *in = 0;
    EX_ENV
    in = env->torFIn;
    in->sel++;
    if (in->sel >= 2)
        in->sel = 0;
    EX_NO_RETURN
}

NM_LONG EX_ET_OnKeyDown()
{
    T_ExamEnv *env = 0;
    T_TorFIn *in = 0;
    EX_ENV
    in = env->torFIn;
    if (in->rows > EX_ROWS - 1) {
        if (in->topic <= in->rows) {
            in->topic = in->topic + EX_ROWS - 1;
            if (in->topic <= in->rows) {
                EX_DrawExamTorF(in->topic);
            } else {
                in->topic = in->topic - EX_ROWS + 1;
            }
        }
    }
    EX_NO_RETURN
}

NM_LONG EX_ET_OnKeyLeft()
{
    T_ExamEnv *env = 0;
    T_TorFIn *in = 0;
    EX_ENV
    in = env->torFIn;
    in->sel--;
    if (in->sel < 0)
        in->sel = 1;
    EX_NO_RETURN
}

NM_LONG EX_OnMsgExamTorF(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    T_TorFIn *in = 0;
    EX_ENV
    if (!env->running)
        return 0;
    in = env->torFIn;
    switch (message) {
    case NM_MSG_KEYDOWN: {
        NM_LONG draw = 0;
        switch (wParam) {
        case CTRL_KEY_LEFT:
            draw = 1;
            EX_ET_OnKeyLeft();
            break;
        case CTRL_KEY_RIGHT:
            draw = 1;
            EX_ET_OnKeyRight();
            break;
        case CTRL_KEY_UP:
            EX_ET_OnKeyUp();
            break;
        case CTRL_KEY_DOWN:
            EX_ET_OnKeyDown();
        }
        if (!draw)
            break;
        EX_DrawExamTorF(in->topic);
        break;
    }
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_STOP:
            env->running = 0;
            break;
        case EX_CMD_UP:
            EX_ET_OnKeyUp();
            break;
        case EX_CMD_DOWN:
            EX_ET_OnKeyDown();
            break;
        case NM_CMD_PAUSE:
            EX_IGNORE(cmd)
            break;
        case NM_CMD_CONTINUE:
            EX_IGNORE(cmd)
            break;
        }
    }
    }
    return 0;
}

NM_LONG EX_ET_DoMouse(T_MSG *msg)
{
    T_ExamEnv *env = 0;
    T_TorFIn *in = 0;
    NM_LONG trueX = 0;
    NM_LONG falseX = 0;
    NM_LONG trueW = 0;
    NM_LONG falseW = 0;
    NM_LONG buttonY = 0;
    unsigned char ret = 1;
    NM_RECT rects[2] = { { 0 }, { 0 } };
    NM_LONG i = 0;
    NM_LONG x = 0;
    NM_LONG y = 0;
    EX_ENV
    in = env->torFIn;
    if (!in)
        return 1;
    if (NM_PeekMessage(msg) == 0) {
        if (msg->message == NM_MSG_LBUTTONDOWN) {
            buttonY = in->buttonY;
            x = CTRL_X(msg->lParam);
            y = CTRL_Y(msg->lParam);
            if (y < buttonY)
                return ret;
            trueX = in->trueX;
            falseX = in->falseX;
            trueW = in->trueW;
            falseW = in->falseW;
            rects[0].left = trueX;
            rects[0].top = buttonY;
            rects[0].right = rects[0].left + trueW;
            rects[0].bottom = 239;
            rects[1].left = falseX;
            rects[1].top = buttonY;
            rects[1].right = rects[1].left + falseW;
            rects[1].bottom = 239;
            for (i = 0; i < 2; i++) {
                if (NM_PtInRect(&rects[i], x, y) != 0) {
                    in->sel = i;
                    NM_GetMessage(msg);
                    EX_DrawExamTorF(in->topic);
                    usleep(80000);
                    EX_ET_OnKeyOK();
                    return 0;
                }
            }
        }
    }
    return ret;
}

NM_LONG EX_DrawExamTorF(NM_LONG topic)
{
    NM_RECT rc = { 0, 224, 320, 240 };
    T_ExamEnv *env = 0;
    T_TorFIn *in = 0;
    signed char i = 0;
    NM_LONG sel = 0;
    NM_RECT rects[2] = { { 0 }, { 0 } };
    NM_LONG fontH = 0;
    EX_ENV
    fontH = EX_ROW;
    EX_CLEAR
    in = env->torFIn;
    sel = env->torFIn->sel;
    EX_ExamTextOutEx(env->memDC, 1, 0, 318, NM_SCREEN_H - fontH, in->text, topic, &in->rows,
        &in->shown);
    NM_MoveTo(env->memDC, 0, NM_SCREEN_H - fontH);
    NM_LineTo(env->memDC, NM_SCREEN_W, NM_SCREEN_H - fontH);
    if (env->mode == EX_MODE_ANSWER) {
        char text[30] = { 0 };
        char answer[10] = { 0 };
        CTRL_TR(text, "correct is:")
        if (env->torFIn->answer == 'T') {
            CTRL_TR(answer, "right")
        } else {
            CTRL_TR(answer, "wrong")
        }
        strcat(text, answer);
        NM_SetTextColor(env->memDC, 0xff0000);
        NM_DrawText(env->memDC, text, strlen(text), &rc, 9);
    } else {
        char names[2][30] = { 0 };
        CTRL_TR(names[0], "TRUE")
        CTRL_TR(names[1], "FALSE")
        rects[0].left = env->torFIn->trueX;
        rects[0].top = env->torFIn->buttonY;
        rects[0].right = rects[0].left + env->torFIn->trueW;
        rects[0].bottom = 239;
        rects[1].left = env->torFIn->falseX;
        rects[1].top = env->torFIn->buttonY;
        rects[1].right = rects[1].left + env->torFIn->falseW;
        rects[1].bottom = rects[0].bottom;
        NM_SetBrushColor(env->memDC, 0xffffff);
        NM_SetPenColor(env->memDC, 0);
        NM_SetTextColor(env->memDC, 0);
        NM_SetBkColor(env->memDC, 0xffffff);
        for (i = 0; i < 2; i++) {
            NM_DrawText(env->memDC, names[i], -1, &rects[i], 12);
            if (i == sel) {
                NM_LONG rop = 0;
                NM_LONG j = 0;
                rop = NM_SetRasterOperation(env->memDC, 2);
                NM_SetPenColor(env->memDC, 0xffffff);
                for (j = rects[i].top + 1; rects[i].bottom > j; j++) {
                    NM_MoveTo(env->memDC, rects[i].left, j);
                    NM_LineTo(env->memDC, rects[i].right, j);
                }
                NM_SetPenColor(env->memDC, 0);
                NM_SetRasterOperation(env->memDC, rop);
            }
        }
        NM_SetBkColor(env->memDC, 0xffffff);
        NM_SetTextColor(env->memDC, 0);
        {
            char text[48] = { 0 };
            NM_LONG selectW = 0;
            NM_RECT r = { 0 };
            NM_LONG charH = fontH - 2;
            selectW = env->torFIn->selectW;
            CTRL_TR(text, "please select")
            NM_MoveTo(env->memDC, selectW + 1, NM_SCREEN_H - fontH);
            NM_LineTo(env->memDC, selectW + 1, 240);
            NM_SetRect(&r, 1, NM_SCREEN_H - charH, selectW, 240);
            NM_DrawText(env->memDC, text, -1, &r, 12);
        }
    }
    EX_SHOW
    return 0;
}

NM_LONG EX_ExamTorF(NM_DWORD id)
{
    T_MSG msg = { 0 };
    unsigned char mode = EX_MODE_PRACTICE;
    T_ExamEnv *env = 0;
    unsigned char ret = 0;
    EX_ENV
    mode = env->mode;
    env->right = 0;
    env->kind = EX_TORF;
    EX_DestroyTorF();
    env->torFIn = (T_TorFIn *)NM_Malloc(sizeof(T_TorFIn));
    if (!env->torFIn)
        return 1;
    memset(env->torFIn, 0, sizeof(*env->torFIn));
    ret = EX_GetTorFRes(id, env->torFIn);
    if (ret)
        return 1;
    env->torFIn->sel = 0;
    memset(&msg, 0, sizeof(msg));
    msg.message = NM_MSG_KEYDOWN;
    EX_InitTorF();
    switch (mode) {
    case EX_MODE_PRACTICE:
        EX_DrawExamTorF(0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            if (EX_ET_DoMouse(&msg) == 0)
                continue;
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_ET_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO) {
                env->running = 0;
                break;
            }
            NM_NeplayerProcess();
        }
        break;
    case EX_MODE_TEST:
        if (!env->redo) {
            T_ExamResult *res = 0;
            NM_LONG index = 0;
            index = env->test.index;
            res = env->results[index];
            if (!res)
                return 1;
            memset(res, 0, sizeof(*res));
            res->number = env->test.number;
            res->sub = 0;
            res->kind = EX_TORF;
            res->id = id;
            res->right = EX_NOT_DONE;
            NM_GetCurCmdAddr(&res->addr);
        } else {
            NM_DWORD addr = 0;
            NM_LONG found = 0;
            NM_GetCurCmdAddr(&addr);
            if (EX_FindCurExamIndex(addr, &found) == 0)
                return 0;
            env->test.index = found;
        }
        EX_DrawExamTorF(0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            if (EX_ET_DoMouse(&msg) == 0)
                continue;
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_ET_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO) {
                env->running = 0;
                if (env->redo)
                    NM_SetCurCmdAddr(env->menu.addr);
                break;
            }
            NM_NeplayerProcess();
        }
        if (!env->redo) {
            env->test.index++;
            env->test.number++;
        } else if (env->redo) {
            if (env->results[env->test.index]->done)
                env->test.index++;
        }
        break;
    case EX_MODE_ANSWER: {
        unsigned char ret = 0;
        NM_DWORD ms = 5000;
        EX_DrawExamTorF(0);
        env->running = 1;
        ret = EX_Delay(ms);
        if (!ret) {
            env->running = 0;
            break;
        }
        return ret;
    }
    case EX_MODE_CORRECT:
        EX_DrawExamTorF(0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            if (EX_ET_DoMouse(&msg) == 0)
                continue;
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_ET_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO) {
                env->running = 0;
                break;
            }
            NM_NeplayerProcess();
        }
    }
    EX_DestroyTorF();
    EX_SetLeapEnd();
    return 0;
}

NM_LONG EX_InitTorF()
{
    char names[2][30] = { 0 };
    NM_LONG trueW = 0;
    NM_LONG falseW = 0;
    NM_LONG len = 0;
    NM_LONG w = 0;
    char text[48] = { 0 };
    T_ExamEnv *env = 0;
    T_TorFIn *in = 0;
    EX_ENV
    in = env->torFIn;
    CTRL_TR(text, "please select")
    len = strlen(text);
    NM_GetTextWidth(env->memDC, (unsigned char *)text, len, &w, 0);
    in->selectW = w;
    CTRL_TR(names[0], "TRUE")
    CTRL_TR(names[1], "FALSE")
    NM_GetTextWidth(env->memDC, (unsigned char *)names[0], strlen(names[0]), &trueW, 0);
    NM_GetTextWidth(env->memDC, (unsigned char *)names[1], strlen(names[1]), &falseW, 0);
    in->trueX = (w * 3 + 320) / 4 - trueW / 2;
    in->falseX = (w + 960) / 4 - falseW / 2;
    in->trueW = trueW;
    in->falseW = falseW;
    in->buttonY = NM_SCREEN_H - NM_GetFontHeight(env->memDC);
    return 0;
}
