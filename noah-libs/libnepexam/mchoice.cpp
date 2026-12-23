/*
 * mchoice.cpp: a text with several gaps, choices for each one.
 */
#include "exam.h"

NM_LONG EX_EM_OnKeyNO()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->mchoice.choosing) {
        env->running = 0;
        if (env->redo) {
            T_ExamResult *res = 0;
            NM_LONG cur = 0;
            cur = env->mchoice.cur;
            env->test.index += cur;
            res = env->results[env->test.index];
            if (!res)
                return 1;
            NM_SetCurCmdAddr(env->menu.addr);
        }
    } else if (env->mchoice.choosing == 1) {
        env->mchoice.choosing = 0;
        EX_DrawExamMchoice(0);
    }
    return 0;
}

NM_LONG EX_EM_InitDisplayTheme(QPainter *dc, T_MchoiceIn *in)
{
    unsigned char hole = 0;
    unsigned char *text = 0;
    NM_LONG len = 0;
    unsigned short from = 0;
    NM_LONG i = 0;
    NM_LONG start = 0;
    NM_LONG len2 = 0;
    if (!in)
        return 1;
    text = in->text;
    T_ExamEnv *env = 0;
    EX_ENV
    if (env->redo) {
        unsigned char title[EX_TITLE] = { 0 };
        NM_LONG number = 0;
        number = env->test.number;
        sprintf((char *)title, "(%d)  ", number + 1);
        len = strlen((char *)title);
        memcpy(text, title, len);
        text += len;
    }
    in->holeStart[0] = 0;
    in->holeW[0] = 0;
    while (i < in->textLen) {
        if (in->theme[from] != 0xfe && in->theme[from]) {
            text[i] = in->theme[from];
            i++;
            from++;
            continue;
        }
        if (in->theme[from] == 0xfe) {
            hole++;
            in->holeStart[hole] = (unsigned short)i;
            start = i;
            text[i] = '[';
            i++;
            sprintf((char *)text + i, "%d", hole);
            len2 = strlen((char *)text + i);
            i += len2;
            text[i] = ']';
            NM_GetTextWidth(dc, text + start, len2 + 2, (NM_LONG *)(in->holeW + hole), 0);
            i++;
            from += 2;
            continue;
        }
        if (!in->theme[from]) {
            in->textLen = i + len;
            break;
        }
    }
    {
        NM_LONG pos = 0;
        NM_LONG reserved = 0;
        NM_LONG row = 0;
        NM_LONG fit = 0;
        NM_BOOL custom = NM_FALSE;
        NM_LONG rows = 0;
        NM_LONG reserved2 = 0;
        NM_LONG page = 0;
        rows = NM_SCREEN_H / NM_GetFontHeight(dc);
        reserved2 = pos;
        pos = 0;
        while (pos < in->textLen) {
            if (row % rows == 0) {
                in->pageStart[page] = pos;
                page++;
            }
            NM_TypeSet(dc, 318, in->text + pos, in->textLen - pos, 0, &fit, &custom);
            pos += fit;
            row++;
        }
        in->pages = page;
        in->pageStart[page] = pos;
    }
    return 0;
}

NM_LONG EX_EM_OnKeyOK()
{
    T_ExamEnv *env = 0;
    T_MchoiceIn *in = 0;
    EX_ENV
    if (!env->mchoice.choosing) {
        in = env->mchoiceIn;
        env->mchoice.choosing = 1;
        EX_DrawExamMchoice(0);
    } else {
        EX_EM_DoHadExam();
        env->mchoice.sel = 0;
    }
    return 0;
}

void EX_EM_CountCurPage()
{
    NM_LONG i = 0;
    T_ExamEnv *env = 0;
    T_MchoiceIn *in = 0;
    env = EX_GetExamEnvPtr();
    if (env) {
        in = env->mchoiceIn;
        for (i = 0; i < in->pages; i++) {
            if (in->start >= in->pageStart[i] && in->start < in->pageStart[i + 1]) {
                in->page = i;
                return;
            }
        }
    }
}

NM_LONG EX_EM_DisplayTheme(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG right, NM_LONG bottom,
                           T_MchoiceIn *in, NM_LONG cur)
{
    unsigned char fontH = 0;
    unsigned short row = 0;
    unsigned short top = 0;
    NM_LONG first = 0;
    NM_LONG fit = 0;
    NM_LONG pos = 0;
    NM_LONG textLen = 0;
    NM_LONG i = 0;
    NM_LONG hole = 0;
    NM_BOOL nextCustom = NM_FALSE;
    NM_BOOL custom = NM_FALSE;
    T_ExamEnv *env = 0;
    EX_ENV
    if (!in)
        return 1;
    top = y;
    fontH = NM_GetFontHeight(dc);
    if (in->byPage) {
        for (i = 0; i < in->count; i++) {
            if (in->holeStart[i + 1] >= in->pageStart[in->page]) {
                in->first = i;
                break;
            }
        }
    } else if (cur < in->first || cur >= in->last)
        in->first = cur;
    first = in->first;
    NM_SetBrushColor(dc, 0xffffff);
    NM_FillBox(dc, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    NM_FillBoxWithBitmap(dc, 0, 0, NM_SCREEN_W, NM_SCREEN_H, env->background);
    textLen = in->textLen;
    if (in->byPage) {
        if (in->page >= 0 && in->page < in->pages)
            pos = in->pageStart[in->page];
    } else {
        pos = in->holeStart[first ? first + 1 : 0];
    }
    in->start = pos;
    row = 0;
    while (pos < textLen) {
        hole = first;
        i = hole;
        EX_TypeSetEx(dc, right - x, in->text + pos, textLen - pos, &fit, (NM_LONG *)in->holeX,
            &hole, &nextCustom);
        while (i < hole) {
            in->holeY[first] = top;
            first++;
            i++;
        }
        NM_RowTextOut(dc, x, top, in->text + pos, fit, custom);
        custom = nextCustom;
        pos += fit;
        top += fontH;
        if (top > bottom - fontH)
            break;
        row++;
    }
    in->last = first;
    if (!in->byPage) {
        EX_Reverse(dc, in->holeX[cur], in->holeY[cur] + 2, in->holeW[cur + 1], fontH);
    } else {
        NM_LONG from = 0;
        NM_LONG to = 0;
        from = in->pageStart[in->page];
        to = in->pageStart[in->page + 1];
        if (in->holeStart[cur + 1] >= from && to >= in->holeStart[cur + 1])
            EX_Reverse(dc, in->holeX[cur], in->holeY[cur] + 2, in->holeW[cur + 1], fontH);
    }
    return 0;
}

NM_LONG EX_GetMchoiceRes(NM_DWORD id, T_MchoiceIn *in)
{
    FILE *fp = 0;
    unsigned char ret = 0;
    NM_LONG offset = 0;
    NM_LONG size = 0;
    NM_LONG len = 0;
    unsigned char *p = 0;
    unsigned char *buf = 0;
    unsigned char *q = 0;
    NM_LONG total = 0;
    unsigned char count = 0;
    unsigned char i = 0;
    NM_LONG themePos = 0;
    NM_LONG choicesPos = 0;
    NM_LONG choicesLen = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    ret = NM_GetResourcePtr(4, id, &fp, &offset, (NM_DWORD *)&size);
    if (ret)
        return ret;
    if (size <= 0)
        return 1;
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
    p = buf;
    q = buf;
    in->count = buf[0];
    count = buf[0];
    in->answers = (unsigned char *)NM_Malloc(count);
    if (!in->answers)
        return 1;
    memset(in->answers, 0, count);
    in->counts = (unsigned char *)NM_Malloc(count);
    if (!in->counts)
        return 1;
    memset(in->counts, 0, count);
    in->choiceStart = (NM_LONG *)NM_Malloc(count * 4);
    if (!in->choiceStart)
        return 1;
    memset(in->choiceStart, 0, count * 4);
    in->holeStart = (unsigned short *)NM_Malloc(count * 2 + 2);
    if (!in->holeStart)
        return 1;
    memset(in->holeStart, 0, count * 2);
    in->holeX = (NM_DWORD *)NM_Malloc(count * 4);
    if (!in->holeX)
        return 1;
    memset(in->holeX, 0, count * 4);
    in->holeY = (unsigned short *)NM_Malloc(count * 2);
    if (!in->holeY)
        return 1;
    memset(in->holeY, 0, count * 2);
    in->holeW = (NM_DWORD *)NM_Malloc(count * 4 + 4);
    if (!in->holeW)
        return 1;
    memset(in->holeW, 0, count * 4);
    for (i = 0; i < count; i++) {
        in->answers[i] = buf[i + 1];
        in->counts[i] = buf[count + i + 1];
        in->choiceStart[i] = NM_GETWORD(buf + (count + i) * 2 + 1);
        total += in->counts[i];
    }
    in->reserved = 0;
    themePos = count * 4 + 1;
    p += themePos;
    len = strlen((char *)p);
    choicesPos = themePos + len + 1;
    q += choicesPos;
    for (i = 0; i < count; i++) {
        in->choiceStart[i] -= choicesPos;
        q += in->choiceStart[i];
        q = buf;
        q += choicesPos;
    }
    in->textLen = len + 21;
    in->theme = (unsigned char *)NM_Malloc(in->textLen + 1);
    if (!in->theme)
        return 1;
    memset(in->theme, 0, in->textLen + 1);
    offset += themePos;
    if (NM_FileSeek(fp, offset, 0) != 0) {
        EX_FREE(buf)
        return 1;
    }
    if (NM_FileRead(in->theme, len, 1, fp) != len) {
        EX_FREE(buf)
        return 1;
    }
    in->textLen = in->textLen + count * 2 + 1;
    in->text = (unsigned char *)NM_Malloc(in->textLen);
    if (!in->text)
        return 1;
    memset(in->text, 0, in->textLen);
    choicesLen = size - len - themePos;
    in->choicesLen = choicesLen;
    in->choices = (unsigned char *)NM_Malloc(choicesLen + 1);
    if (!in->choices)
        return 1;
    memset(in->choices, 0, choicesLen + 1);
    NM_LONG textLen = 0;
    textLen = total * 4 + choicesLen + 21;
    in->choiceText = (unsigned char *)NM_Malloc(textLen);
    if (!in->choiceText)
        return 1;
    memset(in->choiceText, 0, textLen);
    offset = offset + len + 1;
    if (NM_FileSeek(fp, offset, 0) != 0) {
        EX_FREE(buf)
        return 1;
    }
    if (NM_FileRead(in->choices, choicesLen, 1, fp) != choicesLen) {
        EX_FREE(buf)
        return 1;
    }
    EX_FREE(buf)
    return 0;
}

NM_LONG EX_EM_DisplaySel(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG w, NM_LONG h,
                         unsigned char *choices, NM_LONG count, NM_LONG topic, NM_LONG *last,
                             NM_LONG *shown)
{
    NM_LONG n = 0;
    NM_LONG reserved = 0;
    NM_LONG i = 0;
    NM_LONG reserved2 = 0;
    NM_LONG reserved3 = 0;
    NM_LONG reserved4 = 0;
    unsigned char reserved5 = 0;
    unsigned char *buf = 0;
    unsigned char *p = 0;
    NM_LONG size = 0;
    NM_LONG len = 0;
    NM_LONG rows = 0;
    unsigned char letter = 'A';
    unsigned char open = '[';
    unsigned char close = ']';
    unsigned char space = ' ';
    NM_LONG reserved6 = 0;
    NM_LONG reserved7 = 0;
    unsigned char ret = 0;
    if (!choices)
        return 1;
    if (!last)
        return 1;
    len = strlen((char *)choices) + 1;
    size = count * 4 + len + 21;
    buf = (unsigned char *)NM_Malloc(size);
    if (!buf) {
        ret = 1;
    } else {
        memset(buf, 0, size);
        p = buf;
        T_ExamEnv *env = 0;
        EX_ENV
        if (env->redo) {
            unsigned char title[EX_TITLE] = { 0 };
            NM_LONG len2 = 0;
            NM_LONG index = 0;
            NM_LONG cur = 0;
            NM_LONG number = 0;
            NM_LONG sub = 0;
            cur = env->mchoice.cur;
            if (env->mode == EX_MODE_ANSWER || env->mode == EX_MODE_CORRECT) {
                index = env->test.index;
            } else {
                index = env->test.index + cur;
            }
            number = env->results[index]->number;
            sub = env->results[index]->sub;
            sprintf((char *)title, "(%d.%d)\n", number + 1, sub);
            len2 = strlen((char *)title);
            memcpy(p, title, len2);
            p += len2;
        }
        p[n] = open;
        p[n + 1] = letter;
        p[n + 2] = close;
        p[n + 3] = space;
        n += 4;
        letter++;
        while (i < len) {
            if (!choices[i])
                break;
            if (choices[i] == '\n' || choices[i] == '\r') {
                p[n] = choices[i];
                p[n + 1] = open;
                p[n + 2] = letter;
                p[n + 3] = close;
                p[n + 4] = space;
                n += 5;
                letter++;
                i++;
            }
            p[n] = choices[i];
            n++;
            i++;
        }
        {
            T_ExamEnv *env = 0;
            EX_ENV
            EX_ExamTextOut(dc, x, y, w, h, buf, topic, &rows, shown, &env->mchoice.selRow);
        }
        *last = rows;
        {
            T_ExamEnv *env = 0;
            EX_ENV
            memcpy(env->mchoiceIn->choiceText, buf, size);
        }
    }
    EX_FREE(buf)
    return ret;
}

NM_LONG EX_DrawExamMchoice(NM_LONG topic)
{
    T_ExamEnv *env = 0;
    T_MchoiceState *state = 0;
    T_MchoiceIn *in = 0;
    NM_RECT rc = { 0 };
    NM_LONG fontH = 0;
    NM_LONG charH = 0;
    NM_RECT rects = { 0 };
    NM_LONG cur = 0;
    EX_ENV
    in = env->mchoiceIn;
    state = &env->mchoice;
    cur = state->cur;
    EX_CLEAR
    fontH = NM_GetFontHeight(env->memDC);
    charH = fontH;
    NM_SetRect(&rc, 0, NM_SCREEN_H - fontH, NM_SCREEN_W, NM_SCREEN_H);
    fontH += 2;
    if (!env->mchoice.choosing) {
        EX_EM_DisplayTheme(env->memDC, 1, 0, 319, 240, in, state->cur);
    } else if (state->choosing == 1) {
        NM_LONG choiceStart = 0;
        NM_LONG counts = 0;
        choiceStart = in->choiceStart[cur];
        counts = in->counts[cur];
        EX_EM_DisplaySel(env->memDC, 1, 0, 318, NM_SCREEN_H - fontH, in->choices + choiceStart,
            counts, topic, &state->rows, &in->shown);
        NM_MoveTo(env->memDC, 0, NM_SCREEN_H - fontH);
        NM_LineTo(env->memDC, NM_SCREEN_W, NM_SCREEN_H - fontH);
        if (env->mode == EX_MODE_ANSWER) {
            char letter[5] = { 0 };
            char text[30] = { 0 };
            cur = state->cur;
            strcpy(letter, EX_LETTERS[in->answers[cur]]);
            CTRL_TR(text, "answer is:")
            strcat(text, letter);
            NM_SetTextColor(env->memDC, 0xff0000);
            NM_DrawText(env->memDC, text, strlen(text), &rc, 12);
        } else {
            unsigned char counts = in->counts[cur];
            NM_LONG sel = state->sel;
            EX_DrawSelectText(env->memDC, counts, sel);
        }
    }
    EX_SHOW
    return 0;
}

NM_LONG EX_OnMsgExamMchoice(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    NM_LONG reserved = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    T_MchoiceState *state = 0;
    T_MchoiceIn *in = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->running)
        return 0;
    mode = env->mode;
    in = env->mchoiceIn;
    state = &env->mchoice;
    switch (message) {
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_STOP:
            env->running = 0;
            break;
        case EX_CMD_UP:
            EX_EM_OnKeyUp();
            break;
        case EX_CMD_DOWN:
            EX_EM_OnKeyDown();
            break;
        case NM_CMD_PAUSE:
            EX_IGNORE(cmd)
            break;
        case NM_CMD_CONTINUE:
            EX_IGNORE(cmd)
            break;
        }
        break;
    }
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_DOWN:
            EX_EM_OnKeyDown();
            break;
        case CTRL_KEY_UP:
            EX_EM_OnKeyUp();
            break;
        case CTRL_KEY_RIGHT:
            EX_EM_OnKeyRight();
            break;
        case CTRL_KEY_LEFT:
            EX_EM_OnKeyLeft();
            break;
        case 'A':
            if (env->mchoice.choosing == 1 && env->mchoiceIn->counts[env->mchoice.cur]) {
                env->mchoice.sel = 0;
                EX_DrawExamMchoice(env->mchoice.topic);
                EX_EM_OnKeyOK();
            }
            break;
        case 'B':
            if (env->mchoice.choosing == 1 && env->mchoiceIn->counts[env->mchoice.cur] >= 2) {
                env->mchoice.sel = 1;
                EX_DrawExamMchoice(env->mchoice.topic);
                EX_EM_OnKeyOK();
            }
            break;
        case 'C':
            if (env->mchoice.choosing == 1 && env->mchoiceIn->counts[env->mchoice.cur] >= 3) {
                env->mchoice.sel = 2;
                EX_DrawExamMchoice(env->mchoice.topic);
                EX_EM_OnKeyOK();
            }
            break;
        case 'D':
            if (env->mchoice.choosing == 1 && env->mchoiceIn->counts[env->mchoice.cur] >= 4) {
                env->mchoice.sel = 3;
                EX_DrawExamMchoice(env->mchoice.topic);
                EX_EM_OnKeyOK();
            }
            break;
        case 'E':
            if (env->mchoice.choosing == 1 && env->mchoiceIn->counts[env->mchoice.cur] >= 5) {
                env->mchoice.sel = 4;
                EX_DrawExamMchoice(env->mchoice.topic);
                EX_EM_OnKeyOK();
            }
            break;
        case 'F':
            if (env->mchoice.choosing == 1 && env->mchoiceIn->counts[env->mchoice.cur] >= 6) {
                env->mchoice.sel = 5;
                EX_DrawExamMchoice(env->mchoice.topic);
                EX_EM_OnKeyOK();
            }
        }
    }
    return 0;
}

NM_LONG EX_ExamMchoice(NM_DWORD id)
{
    T_MSG msg = { 0 };
    unsigned char mode = EX_MODE_PRACTICE;
    unsigned char count = 0;
    unsigned char i = 0;
    unsigned char ret = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    env->kind = EX_MCHOICE;
    env->right = 0;
    EX_DestroyMchoice();
    env->mchoiceIn = (T_MchoiceIn *)NM_Malloc(sizeof(T_MchoiceIn));
    if (!env->mchoiceIn)
        return 1;
    memset(env->mchoiceIn, 0, sizeof(*env->mchoiceIn));
    EX_Prompt();
    ret = EX_GetMchoiceRes(id, env->mchoiceIn);
    if (ret)
        return 1;
    count = env->mchoiceIn->count;
    EX_EM_InitDisplayTheme(env->memDC, env->mchoiceIn);
    memset(&msg, 0, sizeof(msg));
    msg.message = NM_MSG_KEYDOWN;
    mode = env->mode;
    switch (mode) {
    case EX_MODE_PRACTICE:
        EX_DrawExamMchoice(0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            if (!EX_EM_DoMouse(&msg) || env->mchoice.choosing == 1 && !EX_OnMouse(&msg))
                continue;
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_EM_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                EX_EM_OnKeyNO();
            NM_NeplayerProcess();
        }
        break;
    case EX_MODE_TEST: {
        T_ExamResult *res = 0;
        NM_LONG index = 0;
        if (env->redo) {
            env->mchoice.cur = env->menu.sub;
            env->menu.sub = 0;
        }
        index = env->test.index;
        for (i = 0; i < count; i++) {
            res = env->results[index];
            if (!res)
                return 1;
            if (!env->redo) {
                res->number = env->test.number;
                res->sub = i + 1;
                NM_GetCurCmdAddr(&res->addr);
            }
            res->kind = EX_MCHOICE;
            res->id = id;
            res->right = EX_NOT_DONE;
            res->answer = (unsigned char)(env->mchoiceIn->answers[i] + 1);
            index++;
        }
        EX_DrawExamMchoice(0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            if (!EX_EM_DoMouse(&msg) || env->mchoice.choosing == 1 && !EX_OnMouse(&msg))
                continue;
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_EM_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                EX_EM_OnKeyNO();
            NM_NeplayerProcess();
        }
        if (env->redo)
            break;
        env->test.index += count;
        env->test.number++;
        break;
    }
    case EX_MODE_ANSWER: {
        NM_DWORD ms = 5000;
        unsigned char ret = 0;
        NM_LONG index = 0;
        NM_LONG sub = 0;
        index = env->test.index;
        sub = env->results[index]->sub;
        env->mchoice.cur = sub - 1;
        env->mchoice.choosing = 1;
        EX_DrawExamMchoice(0);
        env->running = 1;
        ret = EX_Delay(ms);
        if (!ret) {
            env->running = 0;
            break;
        }
        return ret;
    }
    case EX_MODE_CORRECT: {
        NM_LONG index = 0;
        NM_LONG sub = 0;
        env->mchoice.choosing = 0;
        index = env->test.index;
        sub = env->results[index]->sub;
        env->mchoice.cur = sub - 1;
        EX_DrawExamMchoice(0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            if (!EX_EM_DoMouse(&msg) || env->mchoice.choosing == 1 && !EX_OnMouse(&msg))
                continue;
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_EM_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                EX_EM_OnKeyNO();
            NM_NeplayerProcess();
        }
    }
    }
    memset(&env->mchoice, 0, sizeof(env->mchoice));
    if (env->mode != EX_MODE_SCAN)
        NM_ClearScreen();
    EX_DestroyMchoice();
    EX_SetLeapEnd();
    return 0;
}

NM_LONG EX_EM_OnKeyDown()
{
    T_MchoiceState *state = 0;
    T_MchoiceIn *in = 0;
    T_ExamEnv *env = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    EX_ENV
    mode = env->mode;
    in = env->mchoiceIn;
    state = &env->mchoice;
    if (!state->choosing) {
        EX_EM_CountCurPage();
        in->byPage = 1;
        in->page++;
        if (in->page >= in->pages)
            in->page = 0;
        EX_EM_DisplayTheme(env->memDC, 1, 0, 319, 240, in, state->cur);
        EX_SHOW
        in->byPage = 0;
    } else if (state->rows > EX_ROWS - 1) {
        if (state->topic <= state->rows) {
            state->topic = state->topic + EX_ROWS - 1;
            if (state->topic <= state->rows) {
                EX_DrawExamMchoice(env->mchoice.topic);
            } else {
                state->topic = state->topic - EX_ROWS + 1;
            }
        }
    }
    return 0;
}

NM_LONG EX_EM_OnKeyUp()
{
    T_MchoiceState *state = 0;
    T_MchoiceIn *in = 0;
    T_ExamEnv *env = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    EX_ENV
    mode = env->mode;
    in = env->mchoiceIn;
    state = &env->mchoice;
    if (!state->choosing) {
        EX_EM_CountCurPage();
        in->byPage = 1;
        printf("===ptMchoice->iCurPageNum is:%d==\n", in->page);
        in->page--;
        if (in->page < 0) {
            printf("ptMchoice->iTotalPageNum is:%d\n", in->pages);
            in->page = in->pages - 1;
        }
        EX_DrawExamMchoice(state->topic);
    } else {
        if (state->topic > 0 && state->topic - EX_ROWS >= -1) {
            state->topic = state->topic - EX_ROWS + 1;
            EX_DrawExamMchoice(state->topic);
        } else {
            env->mchoice.topic = 0;
        }
    }
    return 0;
}

NM_LONG EX_EM_OnKeyRight()
{
    T_MchoiceState *state = 0;
    T_MchoiceIn *in = 0;
    T_ExamEnv *env = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    NM_LONG cur = 0;
    EX_ENV
    mode = env->mode;
    in = env->mchoiceIn;
    state = &env->mchoice;
    cur = state->cur;
    if (!state->choosing) {
        env->mchoice.cur = state->cur + 1 <= in->count - 1 ? state->cur + 1 : 0;
        EX_EM_DisplayTheme(env->memDC, 1, 0, 319, 240, in, state->cur);
        EX_SHOW
        in->byPage = 0;
    } else {
        unsigned char counts = in->counts[cur];
        state->sel++;
        if (state->sel > counts - 1)
            state->sel = 0;
        EX_DrawExamMchoice(state->topic);
    }
    return 0;
}

NM_LONG EX_EM_DoMouse(T_MSG *msg)
{
    T_ExamEnv *env = 0;
    T_MchoiceState *state = 0;
    T_MchoiceIn *in = 0;
    unsigned char ret = 1;
    unsigned char count = 0;
    EX_ENV
    in = env->mchoiceIn;
    state = &env->mchoice;
    if (!in)
        return 1;
    if (!state)
        return 1;
    if (state->choosing == 1) {
        count = in->counts[state->cur];
        if (EX_MouseEvent(msg, state->topic, state->selRow, count, &state->sel) == 0) {
            NM_GetMessage(msg);
            EX_DrawExamMchoice(env->mchoice.topic);
            EX_SHOW
            return 0;
        }
    } else if (!state->choosing && NM_PeekMessage(msg) == 0 && msg->message == NM_MSG_LBUTTONDOWN) {
        NM_LONG i;
        NM_LONG x = 0;
        NM_LONG y = 0;
        x = CTRL_X(msg->lParam);
        y = CTRL_Y(msg->lParam);
        for (i = in->first; i < in->last; i++) {
            if (x > in->holeX[i] && x < in->holeX[i] + in->holeW[i + 1] && y > in->holeY[i] &&
                y < in->holeY[i] + NM_GetFontHeight(env->memDC)) {
                NM_GetMessage(msg);
                env->mchoice.cur = i;
                EX_EM_OnKeyOK();
                return 0;
            }
        }
    }
    return ret;
}

NM_LONG EX_DestroyMchoice()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->mchoiceIn)
        return 1;
    EX_FREE(env->mchoiceIn->answers)
    EX_FREE(env->mchoiceIn->counts)
    EX_FREE(env->mchoiceIn->choiceStart)
    EX_FREE(env->mchoiceIn->holeStart)
    EX_FREE(env->mchoiceIn->holeX)
    EX_FREE(env->mchoiceIn->holeY)
    EX_FREE(env->mchoiceIn->holeW)
    EX_FREE(env->mchoiceIn->reserved)
    EX_FREE(env->mchoiceIn->theme)
    EX_FREE(env->mchoiceIn->text)
    EX_FREE(env->mchoiceIn->choices)
    EX_FREE(env->mchoiceIn->choiceText)
    EX_FREE(env->mchoiceIn)
    return 0;
}

NM_LONG EX_EM_OnKeyLeft()
{
    T_MchoiceState *state = 0;
    T_MchoiceIn *in = 0;
    T_ExamEnv *env = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    NM_LONG cur = 0;
    EX_ENV
    mode = env->mode;
    in = env->mchoiceIn;
    state = &env->mchoice;
    cur = state->cur;
    if (!state->choosing) {
        env->mchoice.cur = state->cur <= 0 ? in->count - 1 : state->cur - 1;
        EX_EM_DisplayTheme(env->memDC, 1, 0, 319, 240, in, state->cur);
        EX_SHOW
        in->byPage = 0;
    } else {
        unsigned char counts = in->counts[cur];
        state->sel--;
        if (state->sel < 0)
            state->sel = counts - 1;
        EX_DrawExamMchoice(state->topic);
    }
    return 0;
}

NM_LONG EX_EM_DoHadExam()
{
    T_MchoiceState *state = 0;
    T_MchoiceIn *in = 0;
    T_ExamEnv *env = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    NM_LONG sel = 0;
    NM_LONG index = 0;
    EX_ENV
    mode = env->mode;
    in = env->mchoiceIn;
    state = &env->mchoice;
    sel = state->sel + 1;
    index = env->test.index;
    if (env->mode != EX_MODE_ANSWER && env->mode != EX_MODE_CORRECT) {
        NM_LONG cur = env->mchoice.cur;
        unsigned char counts = in->counts[cur];
        if (in->count - 1 >= cur) {
            if (!mode) {
                unsigned char answers = 0;
                answers = in->answers[cur] + 1;
                env->right = 1;
                if (answers == sel) {
                    env->right = env->right & 0x1;
                } else {
                    env->right = 0;
                }
                env->mchoice.cur++;
            } else if (mode == EX_MODE_TEST) {
                NM_LONG answer = 0;
                index = env->test.index;
                if (!env->redo) {
                    NM_LONG question = 0;
                    question = index + cur;
                    answer = env->results[question]->answer;
                    env->results[question]->right = sel == answer ? 1 : 0;
                    env->results[question]->done = 1;
                } else if (env->redo) {
                    NM_LONG sub = 0;
                    NM_LONG cur = 0;
                    NM_LONG question = 0;
                    sub = index - env->results[index]->sub + 1;
                    cur = env->mchoice.cur;
                    question = sub + cur;
                    answer = env->results[question]->answer;
                    env->results[question]->right = sel == answer ? 1 : 0;
                    env->results[question]->done = 1;
                }
                env->mchoice.cur++;
            }
            env->mchoice.choosing = 0;
            if (env->mchoice.cur >= env->mchoiceIn->count) {
                if (env->redo)
                    env->test.index += env->mchoiceIn->count;
                env->running = 0;
            } else {
                EX_DrawExamMchoice(0);
            }
        } else {
            env->running = 0;
        }
    } else if (mode == EX_MODE_CORRECT && env->mchoice.choosing == 1) {
        NM_LONG cur = env->mchoice.cur;
        unsigned char counts = in->counts[cur];
        NM_LONG answer = env->results[index]->answer;
        env->results[index]->right = sel == answer ? 1 : 0;
        env->results[index]->done = 1;
        env->running = 0;
    }
    return 0;
}
