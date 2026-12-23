/*
 * correction.cpp: a text with marked words, some of them wrong: the user edits them.
 */
#include "exam.h"

/* Where the n-th word is in text, whose pieces end with 0. */
NM_LONG EX_EC_AnalyseTheme(unsigned char *text, unsigned short len, NM_LONG n,
                           unsigned short *from, unsigned short *to)
{
    unsigned short pos = 0;
    unsigned short start = 0;
    NM_LONG i = 0;
    if (!text)
        return 1;
    if (!from)
        return 1;
    if (!to)
        return 1;
    while (pos < len) {
        if (!text[pos]) {
            if (n == i)
                break;
            start = pos;
            start++;
            pos++;
            i++;
        } else {
            pos++;
        }
    }
    *from = start;
    *to = pos;
    return 0;
}

NM_LONG EX_EC_OnKeyOK()
{
    NM_LONG reserved = 0;
    T_ExamEnv *env = 0;
    unsigned char changed = 0;
    unsigned short from = 0;
    unsigned short to = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    EX_ENV
    mode = env->mode;
    if (!env->correction.editing) {
        env->correction.editing = 1;
        NM_SetBrushColor(env->memDC, 0xffffff);
        NM_FillBox(env->memDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
        EX_SHOW
        if (!env->correctionIn->done[env->correction.cur]) {
            EX_EC_AnalyseTheme(env->correctionIn->theme, env->correctionIn->themeLen,
                env->correction.cur, &from, &to);
            if (to > from) {
                unsigned char *buf = 0;
                unsigned short n = 0;
                env->correctionIn->from = from;
                env->correctionIn->to = to;
                n = to - from;
                buf = (unsigned char *)NM_Malloc(n + 1);
                if (!buf)
                    return 1;
                memset(buf, 0, n + 1);
                memcpy(buf, env->correctionIn->theme + from, n + 1);
                EX_Cn_CreateEdit(buf);
                EX_FREE(buf)
            } else {
                return 1;
            }
        } else {
        unsigned short len = 0;
        len = env->correctionIn->themeLen * 2;
        EX_EC_AnalyseTheme(env->correctionIn->modified, len, env->correction.cur, &from, &to);
        if (to > from) {
            unsigned char *buf = 0;
            unsigned short n = 0;
            n = to - from;
            buf = (unsigned char *)NM_Malloc(n + 1);
            if (!buf)
                return 1;
            memset(buf, 0, n + 1);
            memcpy(buf, env->correctionIn->modified + from, to - from);
            NM_SetWindowText(NM_GetDlgItem(NM_GetWindow(), EX_EDIT_CORRECTION), (char *)buf);
            EX_FREE(buf)
        } else {
            return 1;
        }
        }
    } else if (env->correction.editing == 1) {
        T_ExamResult *res = 0;
        if (NM_GetDlgItem(NM_GetWindow(), EX_EDIT_CORRECTION) != 0) {
            changed = EX_EC_SetModiTheme(NM_GetDlgItem(NM_GetWindow(), EX_EDIT_CORRECTION),
                env->correctionIn->theme, env->correctionIn->themeLen, env->correctionIn->from,
                env->correctionIn->to);
            NM_DestroyWindow(NM_GetDlgItem(NM_GetWindow(), EX_EDIT_CORRECTION));
        }
        if (!mode) {
            env->right = 1;
            if (!env->correction.right) {
                env->right = 0;
            } else if (env->correction.right == 1)
                env->right = env->right & 0x1;
        } else if (mode == EX_MODE_TEST) {
            NM_LONG cur = 0;
            NM_LONG index = 0;
            if (!env->redo) {
                cur = env->correction.cur;
                index = env->test.index + cur;
                res = env->results[index];
                res->right = env->correction.right == 1 ? 1 : 0;
            } else if (env->redo) {
                NM_LONG sub = 0;
                NM_LONG cur = 0;
                NM_LONG n = 0;
                index = env->test.index;
                sub = index - env->results[index]->sub + 1;
                cur = env->correction.cur;
                n = sub + cur;
                env->results[n]->right = env->correction.right == 1 ? 1 : 0;
                env->results[n]->done = 1;
            }
        } else if (mode == EX_MODE_CORRECT) {
            res = env->results[env->test.index];
            if (!res)
                return 1;
            res->right = env->correction.right == 1 ? 1 : 0;
            env->running = 0;
        }
        env->correction.editing = 0;
        if (mode != EX_MODE_CORRECT) {
            unsigned char *text = 0;
            NM_LONG cur = 0;
            text = env->correctionIn->text;
            cur = env->correction.cur;
            NM_LONG skip = 0;
            if (env->redo) {
                skip = env->correctionIn->holeStart[0];
                text += skip;
            }
            if (!changed)
                env->correctionIn->done[cur] = 1;
            if (!cur) {
                env->correctionIn->text[env->correctionIn->holeStart[cur] + 1] = '*';
            } else if (cur > 0 && cur < 9) {
                text[env->correctionIn->holeStart[cur] + 1] = '*';
            } else if (cur >= 9) {
                text[env->correctionIn->holeStart[cur] + 1] = '*';
                text[env->correctionIn->holeStart[cur] + 2] = '*';
            }
            env->correction.cur++;
            if (env->correction.cur >= env->correctionIn->count) {
                if (env->redo)
                    env->test.index += env->correctionIn->count;
                env->running = 0;
            } else {
                EX_DrawExamCorrection(0);
            }
        }
    }
    return 0;
}

NM_LONG EX_Cn_CreateEdit(unsigned char *text)
{
    QWidget *edit = 0;
    edit = NM_GetDlgItem(NM_GetWindow(), EX_EDIT_CORRECTION);
    if (!edit) {
        edit = (QWidget *)NM_CreateWindowEx("iacmedit", "", 138420224, 4, EX_EDIT_CORRECTION, 1, 1,
            318, 192, NM_GetWindow(), 0);
        NM_SendMessage(NM_GetWindow(), EX_MSG_EDIT_FOCUS, (NM_WPARAM)edit, 0);
        NM_SetWindowText(edit, (char *)text);
    }
    return 0;
}

NM_LONG EX_Cn_DeleteEdit()
{
    QWidget *edit = 0;
    edit = NM_GetDlgItem(NM_GetWindow(), EX_EDIT_CORRECTION);
    if (edit) {
        NM_SendMessage(NM_GetWindow(), EX_MSG_EDIT_GONE, (NM_WPARAM)edit, 0);
        NM_DestroyWindow(edit);
    }
    return 0;
}

NM_LONG EX_EC_OnKeyNo()
{
    QPainter *dc = 0;
    T_Correction *in = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    in = env->correctionIn;
    dc = env->memDC;
    if (!env->correction.editing) {
        env->running = 0;
        if (env->redo) {
            T_ExamResult *res = 0;
            NM_LONG sub = 0;
            NM_LONG index = 0;
            index = env->test.index;
            sub = index - env->results[index]->sub + 1;
            env->test.index = env->correction.cur + sub;
            res = env->results[env->test.index];
            NM_SetCurCmdAddr(env->menu.addr);
        }
    } else if (env->correction.editing == 1)
        EX_MulEdit_DoCancel();
    return 0;
}

NM_LONG EX_EC_InitDisplayTheme(QPainter *dc, T_Correction *in)
{
    unsigned char hole = 0;
    unsigned char mark[10] = { 0 };
    unsigned char *text = 0;
    NM_LONG len = 0;
    NM_LONG n = 0;
    NM_LONG i = 0;
    NM_LONG start = 0;
    NM_LONG numberLen = 0;
    unsigned short from = 0;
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
        n += len;
    }
    in->holeStart[hole] = (unsigned short)n;
    hole++;
    strcpy((char *)mark, "[1]");
    strcpy((char *)text, (char *)mark);
    i = 3;
    NM_GetTextWidth(dc, mark, 3, (NM_LONG *)in->holeW, 0);
    while (i < in->textLen) {
        if (!in->theme[from]) {
            if (!in->theme[from + 1]) {
                in->textLen = i + len;
                break;
            }
            in->holeStart[hole] = (unsigned short)i;
            start = i;
            text[i] = '[';
            i++;
            sprintf((char *)text + i, "%d", hole + 1);
            numberLen = (unsigned char)strlen((char *)text + i);
            i += numberLen;
            text[i] = ']';
            NM_GetTextWidth(dc, text + start, numberLen + 2, (NM_LONG *)(in->holeW + hole), 0);
            hole++;
        } else {
            text[i] = in->theme[from];
        }
        i++;
        from++;
    }
    return 0;
}

NM_LONG EX_DrawExamCorrection(NM_LONG topic)
{
    T_ExamEnv *env = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    NM_LONG fontH = 0;
    EX_ENV
    EX_CLEAR
    fontH = NM_GetFontHeight(env->memDC);
    fontH += 2;
    mode = env->mode;
    if (mode != EX_MODE_ANSWER) {
        NM_RECT rc = { 0 };
        rc.right = 320;
        rc.bottom = 240;
        rc.top = NM_SCREEN_H - fontH;
        NM_DWORD oldColor = 0;
        char text[30] = { 0 };
        EX_EC_DisplayTheme(env->memDC, 1, 0, 319, 228 - fontH, env->correctionIn,
            env->correction.cur, &env->correctionIn->start);
        NM_MoveTo(env->memDC, 0, 239 - fontH);
        NM_LineTo(env->memDC, 320, 239 - fontH);
        oldColor = NM_GetTextColor(env->memDC);
        NM_SetTextColor(env->memDC, 0xff0000);
        CTRL_TR(text, "modify by ok key")
        NM_DrawText(env->memDC, text, strlen(text), &rc, 12);
        NM_SetTextColor(env->memDC, oldColor);
    } else if (mode == EX_MODE_ANSWER) {
        unsigned short from = 0;
        unsigned short to = 0;
        unsigned char text[30] = { 0 };
        unsigned short n = 0;
        CTRL_TR((char *)text, "answer is:")
        EX_EC_AnalyseTheme(env->correctionIn->answers, env->correctionIn->answersLen,
            env->correction.cur, &from, &to);
        if (to > from) {
            unsigned char *buf = 0;
            NM_DWORD len = 0;
            NM_LONG start = 0;
            n = to - from;
            len = strlen((char *)text);
            buf = (unsigned char *)NM_Malloc(n + len + 1);
            if (!buf)
                return 1;
            memset(buf, 0, n + len + 1);
            memcpy(buf, text, len);
            memcpy(buf + len, env->correctionIn->answers + from, n);
            EX_ExamTextOutEx(env->memDC, 1, 0, 318, 240, buf, topic, &env->correction.rows, &start);
            EX_FREE(buf)
        }
    }
    EX_SHOW
    return 0;
}

NM_LONG EX_GetCnRes(NM_DWORD id, T_Correction *in)
{
    FILE *fp = 0;
    unsigned char ret = 0;
    NM_LONG offset = 0;
    NM_LONG size = 0;
    unsigned char *buf = 0;
    unsigned char *res = 0;
    unsigned char *theme = 0;
    unsigned char count = 0;
    unsigned short themeLen = 0;
    NM_LONG pos = 0;
    NM_LONG n = 0;
    NM_LONG start = 0;
    T_ExamEnv *env = 0;
    if (!in)
        return 1;
    EX_ENV
    ret = NM_GetResourcePtr(4, id, &fp, &offset, (NM_DWORD *)&size);
    if (ret)
        return ret;
    if (size <= 0)
        return 0;
    env->fp = fp;
    if (NM_FileSeek(fp, offset, 0) != 0)
        return 1;
    buf = (unsigned char *)NM_Malloc(size + 1);
    if (!buf)
        return 1;
    memset(buf, 0, size + 1);
    if (NM_FileRead(buf, size, 1, fp) != size) {
        EX_FREE(buf)
        return 1;
    }
    res = buf;
    in->count = res[0];
    count = res[0];
    in->reserved = (unsigned short *)NM_Malloc(count * 2);
    if (!in->reserved)
        return 1;
    memset(in->reserved, 0, count * 2);
    in->answers = (unsigned char *)NM_Malloc(size + 1);
    if (!in->answers)
        return 1;
    memset(in->answers, 0, size + 1);
    in->holeStart = (unsigned short *)NM_Malloc(count * 2);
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
    in->holeW = (NM_DWORD *)NM_Malloc(count * 4);
    if (!in->holeW)
        return 1;
    memset(in->holeW, 0, count * 4);
    in->done = (unsigned char *)NM_Malloc(count);
    if (!in->done)
        return 1;
    memset(in->done, 0, count);
    while (1) {
        if (!(res[themeLen] || res[themeLen + 1]))
            break;
        themeLen++;
    }
    in->themeLen = themeLen;
    in->theme = (unsigned char *)NM_Malloc(themeLen + 1);
    if (!in->theme)
        return 1;
    memset(in->theme, 0, themeLen + 1);
    in->modified = (unsigned char *)NM_Malloc(themeLen * 2);
    if (!in->modified)
        return 1;
    memset(in->modified, 0, themeLen * 2);
    theme = in->theme;
    pos = count * 2 + 1;
    while (1) {
        if (!res[pos] && !res[pos + 1]) {
            theme[n] = res[pos];
            n++;
            pos++;
            theme[n] = res[pos];
            break;
        }
        if (!res[pos]) {
            theme[n] = res[pos];
            n++;
            pos++;
            continue;
        }
        theme[n] = res[pos];
        n++;
        pos++;
    }
    in->textLen = count * 2 + pos;
    in->text = (unsigned char *)NM_Malloc(in->textLen + 20);
    if (!in->text)
        return 1;
    memset(in->text, 0, in->textLen + 20);
    pos++;
    start = pos;
    n = 0;
    theme = in->answers;
    while (1) {
        if (!res[pos] && !res[pos + 1]) {
            theme[n] = res[pos];
            n++;
            pos++;
            theme[n] = res[pos];
            break;
        }
        if (!res[pos]) {
            theme[n] = res[pos];
            n++;
            pos++;
            continue;
        }
        theme[n] = res[pos];
        n++;
        pos++;
    }
    in->answersLen = pos - start;
    EX_FREE(buf)
    return 0;
}

NM_LONG EX_OnMsgExamCorrection(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    T_Correction *in = 0;
    EX_ENV
    if (!env->running)
        return 0;
    in = env->correctionIn;
    switch (message) {
    case NM_MSG_COMMAND:
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_STOP:
            env->running = 0;
            break;
        case NM_CMD_CONTINUE: {
            if (env->mode == EX_MODE_ANSWER)
                break;
            QWidget *edit = 0;
            edit = NM_GetDlgItem(NM_GetWindow(), EX_EDIT_CORRECTION);
            if (!edit)
                break;
            edit->setFocus();
            break;
        }
        case NM_CMD_PAUSE:
            if (env->mode != EX_MODE_ANSWER) {
                QWidget *edit = 0;
                edit = NM_GetDlgItem(NM_GetWindow(), EX_EDIT_CORRECTION);
            }
        }
    }
    if (!env->correction.editing && env->mode != EX_MODE_CORRECT) {
        switch (message) {
        case NM_MSG_KEYDOWN: {
            NM_LONG draw = 0;
            switch (wParam) {
            case CTRL_KEY_DOWN:
                draw = 1;
                env->correction.cur = env->correction.cur + 1 <= env->correctionIn->count - 1
                    ? env->correction.cur + 1 : 0;
                break;
            case CTRL_KEY_UP:
                draw = 1;
                env->correction.cur = env->correction.cur <= 0 ? env->correctionIn->count - 1
                    : env->correction.cur - 1;
                break;
            case CTRL_KEY_RIGHT:
                draw = 1;
                env->correction.cur = env->correction.cur + 1 <= env->correctionIn->count - 1
                    ? env->correction.cur + 1 : 0;
                break;
            case CTRL_KEY_LEFT:
                draw = 1;
                env->correction.cur = env->correction.cur <= 0 ? env->correctionIn->count - 1
                    : env->correction.cur - 1;
            }
            if (draw)
                EX_DrawExamCorrection(0);
        }
        }
    } else {
        switch (message) {
        case NM_MSG_KEYDOWN:
            switch (wParam) {
            case 60: {
                if (env->mode == EX_MODE_ANSWER)
                    break;
                QWidget *edit = 0;
                edit = NM_GetDlgItem(NM_GetWindow(), EX_EDIT_CORRECTION);
                break;
            }
            case CTRL_KEY_DOWN:
                if (env->mode != EX_MODE_ANSWER)
                    break;
                env->correction.topic = env->correction.topic + EX_ROWS;
                if (env->correction.topic <= env->correction.rows) {
                    EX_DrawExamCorrection(env->correction.topic);
                    break;
                }
                env->correction.topic = env->correction.topic - EX_ROWS;
                break;
            case CTRL_KEY_UP:
                if (env->mode == EX_MODE_ANSWER) {
                    env->correction.topic = env->correction.topic - EX_ROWS;
                    if (env->correction.topic >= 0) {
                        EX_DrawExamCorrection(env->correction.topic);
                        break;
                    }
                    env->correction.topic = 0;
                }
            }
        }
    }
    return 0;
}

NM_LONG EX_EC_DisplayTheme(QPainter *dc, NM_LONG x, NM_LONG y, NM_LONG right, NM_LONG bottom,
                           T_Correction *in, NM_LONG cur, NM_LONG *start)
{
    unsigned char fontH = 0;
    unsigned short row = 0;
    unsigned short top = 0;
    NM_LONG first = 0;
    NM_LONG last = 0;
    NM_LONG fit = 0;
    NM_LONG pos = 0;
    NM_LONG textLen = 0;
    NM_LONG reserved = 0;
    NM_LONG i = 0;
    NM_LONG hole = 0;
    NM_BOOL nextCustom = NM_FALSE;
    NM_BOOL custom = NM_FALSE;
    if (!in)
        return 1;
    top = y;
    fontH = NM_GetFontHeight(dc);
    if (cur < in->first || cur >= in->last)
        in->first = cur;
    first = in->first;
    last = in->last;
    NM_SetBrushColor(dc, 0xffffff);
    NM_FillBox(dc, 0, 0, 320, bottom);
    textLen = in->textLen;
    pos = first ? in->holeStart[first] : 0;
    *start = pos;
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
        if (bottom < top)
            break;
        row++;
    }
    in->last = first;
    EX_Reverse(dc, in->holeX[cur], in->holeY[cur] + 2, in->holeW[cur], fontH);
    return 0;
}

NM_LONG EX_EC_SetModiTheme(QWidget *edit, unsigned char *theme, unsigned short len,
                           unsigned short from, unsigned short to)
{
    T_ExamEnv *env = 0;
    unsigned short n = 0;
    unsigned char *buf = 0;
    NM_LONG cur = 0;
    unsigned short answerFrom = 0;
    unsigned short answerTo = 0;
    unsigned short answerLen = 0;
    unsigned char *answer = 0;
    EX_ENV
    if (!theme)
        return 1;
    if (!edit)
        return 1;
    n = NM_GetWindowTextLength(edit);
    buf = (unsigned char *)NM_Malloc(n + 1);
    if (!buf)
        return 1;
    memset(buf, 0, n + 1);
    if (edit)
        NM_GetWindowText(edit, (char *)buf, n);
    cur = env->correction.cur;
    EX_EC_AnalyseTheme(env->correctionIn->answers, env->correctionIn->answersLen, cur, &answerFrom,
        &answerTo);
    if (answerTo >= answerFrom) {
        answerLen = answerTo - answerFrom;
        answer = (unsigned char *)NM_Malloc(answerLen + 1);
        if (!answer)
            return 1;
        memset(answer, 0, answerLen + 1);
        memcpy(answer, env->correctionIn->answers + answerFrom, answerLen);
        if (strcasecmp((char *)answer, (char *)buf) == 0) {
            env->correction.right = 1;
        } else {
            env->correction.right = 0;
        }
    }
    if (to > from) {
        memset(env->correctionIn->modified, 0, len);
        if (!from) {
            memcpy(env->correctionIn->modified, buf, n);
            memcpy(env->correctionIn->modified + n, theme + to, len - to);
        } else if (from) {
            memcpy(env->correctionIn->modified, theme, from);
            memcpy(env->correctionIn->modified + from, buf, n);
            memcpy(env->correctionIn->modified + (from + n), theme + to, len - to);
        } else if (to == len) {
            memcpy(env->correctionIn->modified, theme + from, to);
            memcpy(env->correctionIn->modified + to, buf, n);
        }
    }
    EX_FREE(buf)
    EX_FREE(answer)
    return 0;
}

NM_LONG EX_DestroyCorrection()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->correctionIn)
        return 1;
    EX_FREE(env->correctionIn->text)
    EX_FREE(env->correctionIn->theme)
    EX_FREE(env->correctionIn->modified)
    EX_FREE(env->correctionIn->answers)
    EX_FREE(env->correctionIn->holeW)
    EX_FREE(env->correctionIn->holeStart)
    EX_FREE(env->correctionIn->reserved)
    EX_FREE(env->correctionIn->holeX)
    EX_FREE(env->correctionIn->holeY)
    EX_FREE(env->correctionIn->done)
    if (env->correctionIn->reserved2)
        EX_FREE(env->correctionIn->reserved2)
    EX_FREE(env->correctionIn)
    return 0;
}

NM_LONG EX_MulEdit_DoCancel()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (env->correction.editing == 1)
        NM_SendMessage(NM_GetWindow(), 1009, 0, 0);
    return 0;
}

NM_LONG EX_ExamCorrection(NM_DWORD id)
{
    T_MSG msg = { 0 };
    unsigned char mode = EX_MODE_PRACTICE;
    unsigned char i = 0;
    NM_LONG reserved = 0;
    unsigned char count = 0;
    T_ExamEnv *env = 0;
    unsigned char ret = 0;
    EX_ENV
    EX_DestroyCorrection();
    env->correctionIn = (T_Correction *)NM_Malloc(sizeof(T_Correction));
    if (!env->correctionIn)
        return 1;
    memset(env->correctionIn, 0, sizeof(*env->correctionIn));
    EX_Prompt();
    env->right = 0;
    env->kind = EX_CORRECTION;
    ret = EX_GetCnRes(id, env->correctionIn);
    if (ret)
        return 1;
    EX_EC_InitDisplayTheme(env->memDC, env->correctionIn);
    count = env->correctionIn->count;
    mode = env->mode;
    msg.message = NM_MSG_KEYDOWN;
    switch (mode) {
    case EX_MODE_PRACTICE:
        EX_DrawExamCorrection(0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_EC_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                EX_EC_OnKeyNo();
            NM_NeplayerProcess();
        }
        break;
    case EX_MODE_TEST: {
        T_ExamResult *res = 0;
        NM_LONG index = 0;
        if (env->redo) {
            env->correction.cur = env->menu.sub;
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
            res->kind = EX_CORRECTION;
            res->id = id;
            res->right = EX_NOT_DONE;
            index++;
        }
        EX_DrawExamCorrection(0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_EC_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                EX_EC_OnKeyNo();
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
        env->correction.cur = sub - 1;
        env->correction.editing = 1;
        EX_DrawExamCorrection(0);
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
        index = env->test.index;
        env->correction.editing = 0;
        sub = env->results[index]->sub;
        env->correction.cur = sub - 1;
        EX_DrawExamCorrection(0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_EC_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                EX_EC_OnKeyNo();
            NM_NeplayerProcess();
        }
    }
    }
    EX_Cn_DeleteEdit();
    if (env->mode != EX_MODE_SCAN)
        NM_ClearScreen();
    EX_DestroyCorrection();
    memset(&env->correction, 0, sizeof(env->correction));
    EX_SetLeapEnd();
    return 0;
}
