/*
 * reading.cpp: a long text and questions with choices.
 */
#include "exam.h"

NM_LONG EX_ER_OnKeyNO()
{
    T_ExamEnv *env = 0;
    NM_LONG textTop = 0;
    unsigned char choosing = 0;
    T_ReadingIn *in = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    EX_ENV
    textTop = env->reading.textTop;
    in = env->readingIn;
    choosing = env->reading.choosing;
    mode = env->mode;
    if (mode != EX_MODE_CORRECT) {
        if (!env->reading.choosing) {
            env->running = 0;
            if (env->redo) {
                T_ExamResult *res = 0;
                NM_LONG cur = 0;
                cur = env->reading.cur;
                env->test.index += cur;
                res = env->results[env->test.index];
                if (!res)
                    return 1;
                NM_SetCurCmdAddr(env->menu.addr);
            }
        } else if (env->reading.choosing == 1) {
            unsigned char choosing = 0;
            env->reading.choosing = choosing;
            EX_DrawExamReading(choosing, textTop, in);
        }
    } else if (mode == EX_MODE_CORRECT)
        env->running = 0;
    return 0;
}

NM_LONG EX_GetReadingRes(T_ReadingIn *in, NM_DWORD id)
{
    FILE *fp = 0;
    unsigned char ret = 0;
    unsigned char *buf = 0;
    unsigned char *res = 0;
    unsigned char *choices = 0;
    unsigned char *p = 0;
    unsigned char *text = 0;
    unsigned char close = ']';
    unsigned char open = '[';
    unsigned char space = ' ';
    unsigned char count = 0;
    unsigned char i = 0;
    NM_LONG pos = 0;
    NM_LONG offset = 0;
    NM_LONG size = 0;
    NM_LONG textPos = 0;
    NM_LONG len = 0;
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
    buf = (unsigned char *)NM_Malloc(size);
    if (!buf)
        return 1;
    memset(buf, 0, size);
    if (NM_FileRead(buf, size, 1, fp) != size) {
        EX_FREE(buf)
        return 1;
    }
    res = buf;
    p = buf;
    in->count = res[0];
    count = in->count;
    in->answers = (unsigned char *)NM_Malloc(count);
    memset(in->answers, 0, count);
    if (!in->answers)
        return 1;
    in->counts = (unsigned char *)NM_Malloc(count);
    memset(in->counts, 0, count);
    if (!in->counts)
        return 1;
    in->starts = (NM_LONG *)NM_Malloc(count * 4);
    memset(in->starts, 0, count * 4);
    if (!in->starts)
        return 1;
    for (i = 0; i < count; i++) {
        in->answers[i] = res[i + 1];
        in->counts[i] = res[count + i + 1];
        in->starts[i] = NM_GETWORD(res + (count + i) * 2 + 1);
    }
    textPos = count * 4 + 1;
    p += textPos;
    if (size < p - buf)
        return 1;
    len = strlen((char *)p);
    p = 1 + len + p;
    in->text = (unsigned char *)NM_Malloc(len + 21);
    if (!in->text)
        return 1;
    memset(in->text, 0, len + 21);
    text = in->text;
    EX_NUMBER(text, unsigned char, "(%d)  ")
    for (i = 0; i < count; i++) {
        NM_LONG len2 = 0;
        unsigned char n = 0;
        n = in->counts[i];
        if (size < p - buf)
            break;
        len2 = strlen((char *)p);
        p = 1 + len2 + p;
        len2 += n * 3;
        len2 += 20;
        in->choices[i] = (unsigned char *)NM_Malloc(len2 + 1);
        if (!in->choices[i])
            return 1;
        memset(in->choices[i], 0, len2 + 1);
    }
    pos = textPos;
    offset += pos;
    if (NM_FileSeek(fp, offset, 0) != 0) {
        EX_FREE(buf)
        return 1;
    }
    if (NM_FileRead(text, len, 1, fp) != len) {
        EX_FREE(buf)
        return 1;
    }
    pos = len + pos + 1;
    i = 0;
    while (1) {
        if (!(i < count))
            break;
        unsigned char letter = 'A';
        NM_LONG n = 0;
        choices = in->choices[i];
        {
            T_ExamEnv *env = 0;
            EX_ENV
            if (env->redo) {
                unsigned char title[EX_TITLE] = { 0 };
                NM_LONG len = 0;
                NM_LONG index = 0;
                NM_LONG cur = 0;
                NM_LONG number = 0;
                NM_LONG sub = 0;
                cur = env->mchoice.cur;
                index = env->test.index + cur;
                number = env->results[index]->number;
                sub = i + 1;
                sprintf((char *)title, "(%d.%d)  ", number + 1, sub);
                len = strlen((char *)title);
                memcpy(choices, title, len);
                choices += len;
            }
        }
        while (1) {
            NM_LONG ch = res[pos];
            if (!ch) {
                i++;
                pos++;
                break;
            }
            if (ch == '\r' || (ch == '\n' && letter >= 'B')) {
                choices[n] = res[pos];
                choices[n + 1] = open;
                choices[n + 2] = letter;
                choices[n + 3] = close;
                choices[n + 4] = space;
                pos++;
                n += 5;
                letter++;
                continue;
            }
            choices[n] = res[pos];
            n++;
            pos++;
        }
    }
    EX_FREE(buf)
    return 0;
}

NM_LONG EX_ER_TextOut(QPainter *dc, NM_LONG x, NM_LONG y, unsigned char *text, NM_LONG *lens,
                      NM_LONG *starts, NM_BOOL *customs, NM_LONG from, NM_LONG rows)
{
    unsigned char rowH = 0;
    NM_LONG i = 0;
    NM_LONG n = 0;
    NM_LONG pageRows = 0;
    if (!text)
        return 1;
    if (!lens)
        return 1;
    if (!starts)
        return 1;
    rowH = (unsigned char)NM_GetFontHeight(dc) + 2;
    pageRows = NM_SCREEN_H / (NM_GetFontHeight(dc) + 2) - 1;
    n = rows <= pageRows ? rows : pageRows;
    for (i = 0; i < n; i++)
        NM_RowTextOut(dc, x, rowH * i + y, text + starts[from + i], lens[from + i],
            customs[from + i]);
    return 0;
}

NM_LONG EX_DrawExamReading(NM_LONG choosing, NM_LONG topic, T_ReadingIn *in)
{
    T_ExamEnv *env = 0;
    unsigned char *choices = 0;
    NM_LONG rows = 0;
    NM_LONG charH = 0;
    NM_RECT rc = { 0 };
    T_ReadingState *state = 0;
    EX_ENV
    if (!in)
        return 1;
    state = &env->reading;
    EX_CLEAR
    if (!choosing) {
        char name[64] = { 0 };
        rows = state->rows;
        EX_ER_TextOut(env->memDC, 1, 0, in->text, state->lens, state->starts, state->customs,
            topic, rows);
        NM_LineEx(env->memDC, 0, 239 - NM_GetFontHeight(env->memDC), 320,
            239 - NM_GetFontHeight(env->memDC));
        memset(name, 0, sizeof(name));
        CTRL_TR(name, "DoAnswer")
        NM_TextOut(env->memDC, 1, NM_SCREEN_H - NM_GetFontHeight(env->memDC), name);
    } else {
        if (state->cur < 0 || state->cur > in->count - 1)
            return 0;
        choices = in->choices[state->cur];
        if (choices) {
            NM_LONG fontH = 0;
            fontH = NM_GetFontHeight(env->memDC);
            charH = fontH;
            NM_SetRect(&rc, 0, NM_SCREEN_H - fontH, 319, 240);
            fontH += 2;
            EX_ExamTextOut(env->memDC, 1, 0, 318, NM_SCREEN_H - fontH, choices, topic,
                &state->choiceRows, &state->shown, &state->selRow);
            NM_MoveTo(env->memDC, 0, NM_SCREEN_H - fontH);
            NM_LineTo(env->memDC, NM_SCREEN_W, NM_SCREEN_H - fontH);
            if (env->mode == EX_MODE_ANSWER) {
                char letter[5] = { 0 };
                char text[30] = { 0 };
                NM_SetTextColor(env->memDC, 0xff0000);
                strcpy(letter, EX_LETTERS[in->answers[state->cur]]);
                CTRL_TR(text, "answer is:")
                strcat(text, letter);
                EX_DrawText(env->memDC, (unsigned char *)text, -1, &rc, 5);
            } else {
                unsigned char counts = in->counts[state->cur];
                NM_LONG sel = state->sel;
                char name[64] = { 0 };
                EX_DrawSelectText(env->memDC, counts, sel);
                memset(name, 0, sizeof(name));
                CTRL_TR(name, "SeeSubject")
                NM_TextOut(env->memDC, 270, NM_SCREEN_H - NM_GetFontHeight(env->memDC), name);
            }
        }
    }
    EX_SHOW
    return 0;
}

NM_LONG EX_ER_DoHadExam()
{
    T_ExamEnv *env = 0;
    T_ReadingState *state = 0;
    EX_ENV
    state = &env->reading;
    if (!state)
        return 1;
    if (env->mode != EX_MODE_ANSWER) {
        T_ReadingIn *in = 0;
        NM_LONG cur = 0;
        NM_LONG count = 0;
        NM_LONG sel = 0;
        in = env->readingIn;
        if (!in)
            return 1;
        cur = env->reading.cur;
#ifdef NOAH_HOST_PORT
        if (cur < 0 || cur >= env->readingIn->count)
#else
        if (cur < 0 && cur >= env->readingIn->count)    /* vendor bug: never true, || is meant */
#endif
            return 0;
        count = in->counts[cur];
        sel = state->sel + 1;
        if (sel > 0 && sel <= count) {
            env->reading.topic = 0;
            if (env->reading.cur <= env->readingIn->count - 1) {
                if (env->mode == EX_MODE_PRACTICE) {
                    NM_LONG cur = 0;
                    unsigned char answer = 0;
                    cur = env->reading.cur;
                    answer = env->readingIn->answers[cur] + 1;
                    env->right = 1;
                    if (answer == sel)
                        env->right = env->right & 1;
                    else
                        env->right = 0;
                    env->reading.cur++;
                    if (env->reading.cur >= env->readingIn->count) {
                        env->running = 0;
                    } else {
                        state->sel = 0;
                        EX_DrawExamReading(1, env->reading.topic, in);
                    }
                } else if (env->mode == EX_MODE_TEST) {
                    NM_LONG index = 0;
                    NM_LONG answer = 0;
                    index = env->test.index;
                    if (!env->redo) {
                        NM_LONG n = 0;
                        n = index + cur;
                        answer = env->results[n]->answer;
                        env->results[n]->right = (answer == sel) ? 1 : 0;
                    } else if (env->redo) {
                        NM_LONG n = 0;
                        n = index + cur;
                        answer = env->results[n]->answer;
                        env->results[n]->right = (answer == sel) ? 1 : 0;
                        env->results[n]->done = 1;
                    }
                    env->reading.cur++;
                    if (env->reading.cur >= env->readingIn->count) {
                        if (env->redo)
                            env->test.index += env->readingIn->count;
                        env->running = 0;
                    } else {
                        state->sel = 0;
                        EX_DrawExamReading(1, env->reading.topic, in);
                    }
                } else if (env->mode == EX_MODE_CORRECT) {
                    NM_LONG index = env->test.index;
                    NM_LONG answer = env->results[index]->answer;
                    if (answer == sel)
                        env->results[index]->right = 1;
                    else
                        env->results[index]->right = 0;
                    env->results[index]->done = 1;
                    env->running = 0;
                }
            } else {
                env->running = 0;
            }
        }
    }
#ifdef NOAH_HOST_PORT
    return 0;
#endif
}

NM_LONG EX_ER_OnKeyDown()
{
    T_ExamEnv *env = 0;
    T_ReadingState *state = 0;
    EX_ENV
    state = &env->reading;
    if (!state->choosing) {
        state->textTop = state->textTop + EX_ROWS - 1;
        if (state->textTop <= state->rows) {
            EX_DrawExamReading(0, state->textTop, env->readingIn);
        } else {
            state->textTop = state->textTop - EX_ROWS + 1;
        }
    } else if (state->choiceRows > EX_ROWS - 1) {
        state->topic = state->topic + EX_ROWS - 1;
        if (state->topic <= state->choiceRows) {
            EX_DrawExamReading(1, state->topic, env->readingIn);
        } else {
            state->topic = state->topic - EX_ROWS + 1;
        }
    }
    EX_NO_RETURN
}

NM_LONG EX_ER_OnKeyUp()
{
    T_ExamEnv *env = 0;
    T_ReadingState *state = 0;
    EX_ENV
    state = &env->reading;
    if (!state->choosing) {
        state->textTop = state->textTop - EX_ROWS + 1;
        if (state->textTop >= 0) {
            EX_DrawExamReading(0, state->textTop, env->readingIn);
        } else {
            state->textTop = 0;
        }
    } else {
        if (state->topic > 0 && state->topic - EX_ROWS >= -1) {
            state->topic = state->topic - EX_ROWS + 1;
            EX_DrawExamReading(1, state->topic, env->readingIn);
        } else {
            state->topic = 0;
        }
    }
    EX_NO_RETURN
}

NM_LONG EX_ER_OnKeyRight()
{
    T_ExamEnv *env = 0;
    T_ReadingState *state = 0;
    EX_ENV
    state = &env->reading;
    if (state->choosing == 1) {
        unsigned char counts = env->readingIn->counts[state->cur];
        state->sel++;
        if (state->sel > counts - 1)
            state->sel = 0;
        EX_DrawExamReading(1, state->topic, env->readingIn);
    }
    EX_NO_RETURN
}

NM_LONG EX_ER_OnKeyLeft()
{
    T_ExamEnv *env = 0;
    T_ReadingState *state = 0;
    EX_ENV
    state = &env->reading;
    if (state->choosing == 1) {
        unsigned char counts = env->readingIn->counts[state->cur];
        state->sel--;
        if (state->sel < 0)
            state->sel = counts - 1;
        EX_DrawExamReading(1, state->topic, env->readingIn);
    }
    EX_NO_RETURN
}

NM_LONG EX_ER_OnKeyOK()
{
    NM_LONG topic = 0;
    unsigned char choosing = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->reading.choosing) {
        env->reading.choosing = 1;
        choosing = env->reading.choosing;
        EX_DrawExamReading(choosing, topic, env->readingIn);
    } else {
        EX_ER_DoHadExam();
    }
    return 0;
}

NM_LONG EX_OnMsgExamReading(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->running)
        return 0;
    switch (message) {
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_STOP:
            env->running = 0;
            break;
        case EX_CMD_UP:
            EX_ER_OnKeyUp();
            break;
        case EX_CMD_DOWN:
            EX_ER_OnKeyDown();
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
            EX_ER_OnKeyDown();
            break;
        case CTRL_KEY_UP:
            EX_ER_OnKeyUp();
            break;
        case CTRL_KEY_RIGHT:
            EX_ER_OnKeyRight();
            break;
        case CTRL_KEY_LEFT:
            EX_ER_OnKeyLeft();
            break;
        case 'A':
            if (env->reading.choosing == 1 && env->readingIn->counts[env->reading.cur]) {
                env->reading.sel = 0;
                EX_DrawExamReading(1, env->reading.topic, env->readingIn);
                EX_ER_OnKeyOK();
            }
            break;
        case 'B':
            if (env->reading.choosing == 1 && env->readingIn->counts[env->reading.cur] >= 2) {
                env->reading.sel = 1;
                EX_DrawExamReading(1, env->reading.topic, env->readingIn);
                EX_ER_OnKeyOK();
            }
            break;
        case 'C':
            if (env->reading.choosing == 1 && env->readingIn->counts[env->reading.cur] >= 3) {
                env->reading.sel = 2;
                EX_DrawExamReading(1, env->reading.topic, env->readingIn);
                EX_ER_OnKeyOK();
            }
            break;
        case 'D':
            if (env->reading.choosing == 1 && env->readingIn->counts[env->reading.cur] >= 4) {
                env->reading.sel = 3;
                EX_DrawExamReading(1, env->reading.topic, env->readingIn);
                EX_ER_OnKeyOK();
            }
            break;
        case 'E':
            if (env->reading.choosing == 1 && env->readingIn->counts[env->reading.cur] >= 5) {
                env->reading.sel = 4;
                EX_DrawExamReading(1, env->reading.topic, env->readingIn);
                EX_ER_OnKeyOK();
            }
            break;
        case 'F':
            if (env->reading.choosing == 1 && env->readingIn->counts[env->reading.cur] >= 6) {
                env->reading.sel = 5;
                EX_DrawExamReading(1, env->reading.topic, env->readingIn);
                EX_ER_OnKeyOK();
            }
        }
    }
    if (env->readingIn && env->reading.cur >= env->readingIn->count)
        env->running = 0;
    return 0;
}

NM_LONG EX_DestroyRead()
{
    T_ExamEnv *env = 0;
    NM_LONG i = 0;
    EX_ENV
    if (!env->readingIn)
        return 1;
    EX_FREE(env->readingIn->answers)
    EX_FREE(env->readingIn->counts)
    EX_FREE(env->readingIn->text)
    EX_FREE(env->readingIn->starts)
    for (i = 0; i < 30; i++)
        EX_FREE(env->readingIn->choices[i])
    EX_FREE(env->readingIn)
    return 0;
}

NM_LONG EX_ER_DoMouse(T_MSG *msg)
{
    T_ExamEnv *env = 0;
    unsigned char ret = 1;
    T_ReadingState *state = 0;
    T_ReadingIn *in = 0;
    unsigned char counts = 0;
    EX_ENV
    state = &env->reading;
    in = env->readingIn;
    if (!state)
        return 1;
    if (!in)
        return 1;
    if (state->choosing == 1) {
        counts = in->counts[state->cur];
        if (EX_MouseEvent(msg, state->topic, state->selRow, counts, &state->sel) == 0) {
            NM_GetMessage(msg);
            EX_DrawExamReading(1, env->reading.topic, in);
            EX_SHOW
            return 0;
        }
    }
    return ret;
}

NM_LONG EX_ExamReading(NM_DWORD id)
{
    T_MSG msg;
    unsigned char i = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    unsigned char count = 0;
    NM_LONG rows = 0;
    unsigned char ret = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    mode = env->mode;
    env->right = 0;
    env->kind = EX_READING;
    EX_DestroyRead();
    env->readingIn = (T_ReadingIn *)NM_Malloc(sizeof(T_ReadingIn));
    if (!env->readingIn)
        return 1;
    memset(env->readingIn, 0, sizeof(*env->readingIn));
    EX_Prompt();
    ret = EX_GetReadingRes(env->readingIn, id);
    if (ret)
        return 1;
    EX_ER_TypeSet(env->memDC, 318, env->readingIn->text, env->reading.lens, env->reading.starts,
        env->reading.customs, &rows);
    env->reading.rows = rows;
    count = env->readingIn->count;
    memset(&msg, 0, sizeof(msg));
    msg.message = NM_MSG_KEYDOWN;
    switch (mode) {
    case EX_MODE_PRACTICE:
        EX_DrawExamReading(0, 0, env->readingIn);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            if (env->reading.choosing == 1) {
                if (!EX_ER_DoMouse(&msg) || !EX_OnMouse(&msg))
                    continue;
                if (msg.message == NM_MSG_LBUTTONUP && CTRL_X(msg.lParam) >= 271
                    && CTRL_Y(msg.lParam) >= 221) {
                    EX_ER_OnKeyNO();
                    continue;
                }
            } else if (NM_PeekMessage(&msg) == 0 && msg.message == NM_MSG_LBUTTONUP
                && CTRL_X(msg.lParam) < 40 &&
                       CTRL_Y(msg.lParam) >= 221) {
                NM_GetMessage(&msg);
                EX_ER_OnKeyOK();
                continue;
            }
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_ER_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                EX_ER_OnKeyNO();
            NM_NeplayerProcess();
        }
        break;
    case EX_MODE_TEST: {
        T_ExamResult *res = 0;
        NM_LONG index = 0;
        if (env->redo) {
            env->reading.cur = env->menu.sub;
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
                res->kind = EX_READING;
            }
            res->id = id;
            res->right = EX_NOT_DONE;
            res->answer = (unsigned char)(env->readingIn->answers[i] + 1);
            index++;
        }
        EX_DrawExamReading(env->reading.choosing, 0, env->readingIn);
        env->running = 1;
        while (1) {
            if (!(env->running))
                break;
            EX_PeekAndGetOtherMsg();
            if (env->reading.choosing == 1) {
                if (!EX_ER_DoMouse(&msg) || !EX_OnMouse(&msg))
                    continue;
                if (msg.message == NM_MSG_LBUTTONUP && CTRL_X(msg.lParam) >= 271
                    && CTRL_Y(msg.lParam) >= 221) {
                    EX_ER_OnKeyNO();
                    continue;
                }
            } else if (NM_PeekMessage(&msg) == 0 && msg.message == NM_MSG_LBUTTONUP
                && CTRL_X(msg.lParam) < 40 &&
                       CTRL_Y(msg.lParam) >= 221) {
                NM_GetMessage(&msg);
                EX_ER_OnKeyOK();
                continue;
            }
            if (NM_GetEngineStatus() != NM_ENGINE_PLAYING) {
                NM_NeplayerProcess();
                continue;
            }
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_ER_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                EX_ER_OnKeyNO();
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
        env->reading.cur = sub - 1;
        env->reading.choosing = 1;
        EX_DrawExamReading(sub, 0, env->readingIn);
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
        sub = env->results[index]->sub;
        env->reading.cur = sub - 1;
        EX_DrawExamReading(sub, env->reading.topic, env->readingIn);
        env->reading.choosing = 1;
        env->running = 1;
        while (1) {
            if (!(env->running))
                break;
            EX_PeekAndGetOtherMsg();
            if (env->reading.choosing == 1) {
                if (!EX_ER_DoMouse(&msg) || !EX_OnMouse(&msg))
                    continue;
                if (msg.message == NM_MSG_LBUTTONUP && CTRL_X(msg.lParam) >= 271
                    && CTRL_Y(msg.lParam) >= 221) {
                    EX_ER_OnKeyNO();
                    continue;
                }
            } else if (NM_PeekMessage(&msg) == 0 && msg.message == NM_MSG_LBUTTONUP
                && CTRL_X(msg.lParam) < 40 &&
                       CTRL_Y(msg.lParam) >= 221) {
                NM_GetMessage(&msg);
                EX_ER_OnKeyOK();
                continue;
            }
            if (NM_GetEngineStatus() != NM_ENGINE_PLAYING) {
                NM_NeplayerProcess();
                continue;
            }
            CTRL_IF_KEY(msg, CTRL_KEY_OK)
                EX_ER_OnKeyOK();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                EX_ER_OnKeyNO();
            NM_NeplayerProcess();
        }
    }
    }
    if (env->mode != EX_MODE_SCAN)
        NM_ClearScreen();
    EX_DestroyRead();
    memset(&env->reading, 0, sizeof(env->reading));
    EX_SetLeapEnd();
    return 0;
}
