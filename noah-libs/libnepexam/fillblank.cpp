/*
 * fillblank.cpp: a text with one gap to type into.
 */
#include "exam.h"
#include <qcopchannel_qws.h>

NM_LONG EX_Edit_DoCancel()
{
    return 0;
}

NM_LONG EX_GetFillBlankRes(NM_DWORD id, T_FillBlank *in)
{
    FILE *fp = 0;
    unsigned char ret = 0;
    T_FillBlank *in2 = 0;
    NM_LONG offset = 0;
    NM_LONG size = 0;
    NM_LONG pos = 1;
    NM_LONG n = 0;
    NM_LONG len = 0;
    unsigned char *buf = 0;
    unsigned char *res = 0;
    unsigned char *text = 0;
    unsigned char *answer = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    ret = NM_GetResourcePtr(4, id, &fp, &offset, (NM_DWORD *)&size);
    in2 = in;
    if (ret)
        return ret;
    if (size <= 0)
        return 0;
    env->fp = fp;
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
    in2->text = (unsigned char *)NM_Malloc(size + 20);
    if (!in2->text)
        return 1;
    memset(in2->text, 0, size + 20);
    in2->answerLen = buf[0];
    res = buf;
    in2->answer = (unsigned char *)NM_Malloc(in2->answerLen + 1);
    if (!in2->answer)
        return 1;
    memset(in2->answer, 0, in2->answerLen + 1);
    in2->input = (unsigned char *)NM_Malloc(in2->answerLen + 1);
    if (!in2->input)
        return 1;
    memset(in2->input, 0, in2->answerLen + 1);
    in2->res = (unsigned char *)NM_Malloc(size - sizeof(in->answerLen));
#ifdef NOAH_HOST_PORT
    if (!in2->res)
        return 1;
    memset(in2->res, 0, size - sizeof(in->answerLen));
#else
    if (!in2->text)             /* vendor bug: res is meant */
        return 1;
    memset(in2->res, 0, size - 1);
#endif
    text = in2->text;
    answer = in2->answer;
    EX_NUMBER(text, unsigned char, "(%d)  ")
    while (1) {
        if (res[pos] == 0xff) {
            pos++;
            while (1) {
                NM_LONG ch = res[pos];
                if (ch == 0xff) {
                    pos++;
                    break;
                }
                answer[n] = res[pos];
                text[len] = '_';
                n++;
                pos++;
                len++;
            }
        }
        if (!res[pos])
            break;
        text[len] = res[pos];
        len++;
        pos++;
    }
    if (NM_FileSeek(fp, offset + 1, 0) != 0) {
        EX_FREE(buf)
        return 1;
    }
    if ((size - sizeof(in->answerLen)) != NM_FileRead(in2->res, size - 1, 1, fp)) {
        EX_FREE(buf)
        return 1;
    }
    EX_FREE(buf)
    return 0;
}

NM_LONG EX_FB_OnKeyOK()
{
    NM_LONG reserved = 0;
    unsigned char answerLen = 0;
    unsigned char reserved2 = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    NM_LONG index = 0;
    NM_LONG diff = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    index = env->test.index;
    mode = env->mode;
    answerLen = env->fillBlankIn->answerLen;
    NM_GetWindowText(NM_GetDlgItem(NM_GetWindow(), 500), (char *)env->fillBlankIn->input,
        answerLen);
    diff = strcasecmp((char *)env->fillBlankIn->answer, (char *)env->fillBlankIn->input);
    env->right = diff == 0 ? 1 : 0;
    if (mode == EX_MODE_TEST || mode == EX_MODE_CORRECT) {
        env->results[index]->right = env->right;
        env->results[index]->done = 1;
    }
    return 0;
}

NM_LONG EX_FB_OnKeyNo()
{
    T_ExamEnv *env = 0;
    EX_ENV
    env->running = 0;
    EX_DeleteEdit();
    return 0;
}

NM_LONG EX_FB_OnKeyUp()
{
    T_ExamEnv *env = 0;
    T_FillBlank *in = 0;
    EX_ENV
    in = env->fillBlankIn;
    if (in->topic > 0 && in->topic - EX_ROWS >= -2) {
        in->topic = in->topic - EX_ROWS + 2;
        EX_DrawFillBlank(in, in->topic);
    } else {
        in->topic = 0;
    }
    return 0;
}

NM_LONG EX_DestroyFB()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->fillBlankIn)
        return 1;
    EX_FREE(env->fillBlankIn->res)
    EX_FREE(env->fillBlankIn->text)
    EX_FREE(env->fillBlankIn->answer)
    EX_FREE(env->fillBlankIn->input)
    EX_FREE(env->fillBlankIn)
    return 0;
}

NM_LONG EX_DrawFillBlank(T_FillBlank *in, NM_LONG topic)
{
    T_ExamEnv *env = 0;
    NM_LONG fontH = 0;
    EX_ENV
    fontH = NM_GetFontHeight(env->memDC);
    fontH += 2;
    NM_SetBrushColor(env->memDC, 0xffffff);
    NM_FillBox(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H - fontH);
    NM_FillBox(env->memDC, 0, NM_SCREEN_H - fontH, env->fillBlankIn->promptW, 240);
    NM_SetBkColor(env->memDC, 0xffffff);
    NM_SetTextColor(env->memDC, 0);
    NM_FillBoxWithBitmap(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->background);
    EX_FB_DisplayTheme(env->memDC, 1, 0, 318, NM_SCREEN_H - fontH * 2,
        in->text + in->starts[topic]);
    if (env->mode == EX_MODE_ANSWER) {
        NM_SendMessage(NM_GetWindow(), 1013, 0, 0);
        char text[20] = { 0 };
        char *buf = 0;
        unsigned char answerLen = 0;
        unsigned char len = 0;
        NM_RECT rc = { 0 };
        rc.right = 320;
        rc.bottom = 240;
        rc.top = NM_SCREEN_H - fontH;
        CTRL_TR(text, "correct is:")
        len = strlen(text);
        answerLen = env->fillBlankIn->answerLen;
        buf = (char *)NM_Malloc(answerLen + len + 1);
        if (!buf)
            return 1;
        memset(buf, 0, answerLen + len + 1);
        strcpy(buf, text);
        strcat(buf, (char *)env->fillBlankIn->answer);
        NM_SetTextColor(env->memDC, 0xff0000);
        NM_DrawText(env->memDC, buf, -1, &rc, 9);
        EX_SHOW
        EX_FREE(buf)
        NM_MoveTo(env->memDC, 0, 238 - fontH);
        NM_LineTo(env->memDC, 320, 238 - fontH);
    }
    EX_SHOW
    return 0;
}

NM_LONG EX_FB_OnKeyDown()
{
    T_ExamEnv *env = 0;
    T_FillBlank *in = 0;
    EX_ENV
    in = env->fillBlankIn;
    if (in->rows > EX_ROWS - 2) {
        if (in->topic <= in->rows) {
            in->topic = in->topic + EX_ROWS - 2;
            if (in->topic <= in->rows) {
                EX_DrawFillBlank(in, in->topic);
            } else {
                in->topic = in->topic - EX_ROWS + 2;
            }
        }
    }
    return 0;
}

NM_LONG EX_CreateEdit(NM_LONG x, NM_LONG y, NM_LONG w, NM_LONG h)
{
    T_ExamEnv *env = 0;
    QWidget *edit = 0;
    NM_LONG fontH = 0;
    EX_ENV
    fontH = NM_GetFontHeight(env->memDC);
    fontH += 2;
    edit = NM_GetDlgItem(NM_GetWindow(), 500);
    if (!edit) {
        QCopChannel::send("QPE/IME", "imeEnableShow()");
        edit = (QWidget *)NM_CreateWindowEx("iacmedit", "", 138412032, 0, 500, x, y, w, h,
            NM_GetWindow(), 0);
        NM_SetCurIMEModel(64);
        NM_SetFocusChild(edit);
        NM_SendMessage(edit, NM_EM_LIMITTEXT, env->fillBlankIn->answerLen, 0);
    }
    return 0;
}

NM_LONG EX_OnMsgExamFillBlank(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    T_FillBlank *in = 0;
    EX_ENV
    if (!env->running)
        return 0;
    in = env->fillBlankIn;
    switch (message) {
    case 177:
        EX_DrawFillBlank(in, in->topic);
        break;
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_UP:
            EX_FB_OnKeyUp();
            break;
        case CTRL_KEY_DOWN:
            EX_FB_OnKeyDown();
            break;
        }
        break;
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case EX_CMD_UP:
            EX_FB_OnKeyUp();
            break;
        case EX_CMD_DOWN:
            EX_FB_OnKeyDown();
            break;
        case NM_CMD_STOP:
            env->running = 0;
            EX_DeleteEdit();
            break;
        case NM_CMD_CONTINUE:
            NM_SetEngineStatus(1);
            break;
        case NM_CMD_PAUSE:
            NM_SetEngineStatus(2);
        }
    }
    }
    return 0;
}

/* vendor bug: called from the movie's thread too (as is EX_CreateEdit()), while the GUI thread
 * may be painting the field's blinking cursor: a crash in QLineEdit::paintEvent(), now and then. */
NM_LONG EX_DeleteEdit()
{
    QWidget *edit = 0;
    edit = NM_GetDlgItem(NM_GetWindow(), 500);
    if (edit) {
        QCopChannel::send("QPE/IME", "imeUnableShow()");
        NM_SendMessage(NM_GetWindow(), 1013, 0, 0);
        NM_DestroyWindow(edit);
    }
    return 1;
}

NM_LONG EX_FB_DisplayTheme(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG right, NM_LONG bottom,
                           unsigned char *text)
{
    unsigned char fontH = 0;
    unsigned short row = 0;
    unsigned short top = 0;
    NM_LONG fit = 0;
    NM_LONG pos = 0;
    NM_LONG len = 0;
    NM_LONG reserved = 0;
    NM_LONG gapX = -1;
    NM_LONG gapY = -1;
    NM_LONG gapW = -1;
    NM_BOOL nextCustom = NM_FALSE;
    NM_BOOL custom = NM_FALSE;
    if (!text)
        return 1;
    top = y;
    fontH = NM_GetFontHeight(dc);
    NM_SetBrushColor(dc, 0xffffff);
    len = strlen((char *)text);
    row = 0;
    while (pos < len) {
        EX_TypeSetEx(dc, right - x, text + pos, len - pos, &fit, &gapX, &gapW, &nextCustom);
        if (gapX != -1 && gapW != -1 && gapY == -1)
            gapY = top;
        NM_RowTextOut(dc, x, top, text + pos, fit, custom);
        custom = nextCustom;
        pos += fit;
        top += fontH;
        if (top > bottom - fontH)
            break;
        row++;
    }
    if (gapX != -1 && gapW != -1 && gapY != -1) {
        EX_CreateEdit(gapX, gapY, gapW, fontH);
    } else {
        EX_DeleteEdit();
    }
    return 0;
}

NM_LONG EX_ExamFillBlank(NM_DWORD id)
{
    T_MSG msg = { 0 };
    unsigned char mode = EX_MODE_PRACTICE;
    NM_LONG rows = 0;
    unsigned char ret = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    EX_DestroyFB();
    env->fillBlankIn = (T_FillBlank *)NM_Malloc(sizeof(T_FillBlank));
    if (!env->fillBlankIn)
        return 1;
    memset(env->fillBlankIn, 0, sizeof(*env->fillBlankIn));
    mode = env->mode;
    env->right = 0;
    env->kind = EX_FILLBLANK;
    ret = EX_GetFillBlankRes(id, env->fillBlankIn);
    if (ret)
        return 1;
    EX_ER_TypeSet(env->memDC, 318, env->fillBlankIn->text, env->fillBlankIn->lens,
        env->fillBlankIn->starts, env->fillBlankIn->customs, &rows);
    env->fillBlankIn->rows = rows;
    memset(&msg, 0, sizeof(msg));
    msg.message = NM_MSG_KEYDOWN;
    switch (mode) {
    case EX_MODE_PRACTICE:
        EX_DrawFillBlank(env->fillBlankIn, 0);
        env->running = 1;
        while (1) {
            if (!(env->running))
                break;
            EX_Edit_DoCancel();
            if (NM_GetEngineStatus() != 1) {
                NM_NeplayerProcess();
                continue;
            }
            CTRL_IF_KEY(msg, CTRL_KEY_OK) {
                env->running = 0;
                EX_FB_OnKeyOK();
            }
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                env->running = 0;
            NM_NeplayerProcess();
        }
        break;
    case EX_MODE_SCAN: {
        T_ExamResult *res = 0;
        res = env->results[env->test.index];
        if (!res)
            return 1;
        memset(res, 0, sizeof(*res));
        res->number = env->test.number;
        res->sub = 0;
        res->kind = EX_FILLBLANK;
        res->id = id;
        res->right = 2;
        res->addr = env->test.curAddr;
        env->test.index++;
        env->test.number++;
        break;
    }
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
            res->kind = EX_FILLBLANK;
            res->id = id;
            res->right = 2;
            NM_GetCurCmdAddr(&res->addr);
        } else {
            NM_DWORD addr = 0;
            NM_LONG found = 0;
            NM_GetCurCmdAddr(&addr);
            if (EX_FindCurExamIndex(addr, &found) == 0)
                return 0;
            env->test.index = found;
        }
        EX_DrawFillBlank(env->fillBlankIn, 0);
        env->running = 1;
        while (env->running) {
            if (NM_GetEngineStatus() != 1) {
                NM_NeplayerProcess();
                continue;
            }
            CTRL_IF_KEY(msg, CTRL_KEY_OK) {
                env->running = 0;
                EX_FB_OnKeyOK();
            }
            CTRL_IF_KEY(msg, CTRL_KEY_NO) {
                env->running = 0;
                if (env->redo)
                    NM_SetCurCmdAddr(env->menu.addr);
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
        EX_DrawFillBlank(env->fillBlankIn, 0);
        env->running = 1;
        ret = EX_Delay(ms);
        if (!ret) {
            env->running = 0;
            break;
        }
        return ret;
    }
    case EX_MODE_CORRECT:
        EX_DrawFillBlank(env->fillBlankIn, 0);
        env->running = 1;
        while (1) {
            if (!(env->running))
                break;
            EX_Edit_DoCancel();
            if (NM_GetEngineStatus() != 1) {
                NM_NeplayerProcess();
                continue;
            }
            CTRL_IF_KEY(msg, CTRL_KEY_OK) {
                env->running = 0;
                EX_FB_OnKeyOK();
            }
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                env->running = 0;
            NM_NeplayerProcess();
        }
    }
    EX_DeleteEdit();
    if (env->mode != EX_MODE_SCAN)
        NM_ClearScreen();
    EX_DestroyFB();
    EX_SetLeapEnd();
    return 0;
}
