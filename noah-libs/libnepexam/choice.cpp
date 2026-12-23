/*
 * choice.cpp: one question with choices.
 */
#include "exam.h"
#include <qlist.h>

NM_LONG EX_ExamChoice(NM_DWORD id)
{
    T_MSG msg = { 0 };
    unsigned char mode = EX_MODE_PRACTICE;
    T_ChoiceState *state = 0;
    T_ChoiceIn *in = 0;
    unsigned char ret = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    EX_DestroyChoice();
    env->choiceIn = (T_ChoiceIn *)NM_Malloc(sizeof(T_ChoiceIn));
    if (!env->choiceIn)
        return 1;
    memset(env->choiceIn, 0, sizeof(*env->choiceIn));
    in = env->choiceIn;
    mode = env->mode;
    env->kind = EX_CHOICE;
    env->right = 0;
    ret = EX_GetChoiceRes(id, env->choiceIn);
    if (ret)
        return 1;
    state = &env->choice;
    memset(state, 0, sizeof(*state));
    msg.message = NM_MSG_KEYDOWN;
    switch (mode) {
    case EX_MODE_PRACTICE:
        EX_DrawExamChoice(0, env->choiceIn);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            if (!EX_OnMouse(&msg) || !EX_EH_DoMouse(&msg))
                continue;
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
            res->kind = EX_CHOICE;
            res->id = id;
            res->right = EX_NOT_DONE;
            res->answer = (unsigned char)(env->choiceIn->answer + 1);
            NM_GetCurCmdAddr(&res->addr);
        } else {
            NM_DWORD addr = 0;
            NM_LONG found = 0;
            NM_GetCurCmdAddr(&addr);
            if (EX_FindCurExamIndex(addr, &found) == 0)
                return 0;
            env->test.index = found;
        }
        EX_DrawExamChoice(0, env->choiceIn);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            if (!EX_OnMouse(&msg) || !EX_EH_DoMouse(&msg))
                continue;
            CTRL_IF_KEY(msg, CTRL_KEY_NO) {
                env->running = 0;
                if (env->redo)
                    NM_SetCurCmdAddr(env->menu.addr);
                continue;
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
        NM_DWORD ms = 5000;
        unsigned char ret = 0;
        EX_DrawExamChoice(0, env->choiceIn);
        env->running = 1;
        ret = EX_Delay(ms);
        if (!ret) {
            env->running = 0;
            break;
        }
        return ret;
    }
    case EX_MODE_CORRECT:
        EX_DrawExamChoice(0, env->choiceIn);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            if (!EX_OnMouse(&msg) || !EX_EH_DoMouse(&msg))
                continue;
            CTRL_IF_KEY(msg, CTRL_KEY_NO) {
                env->running = 0;
                break;
            }
            NM_NeplayerProcess();
        }
    }
    if (env->mode != EX_MODE_SCAN)
        NM_ClearScreen();
    EX_DestroyChoice();
    EX_SetLeapEnd();
    return 0;
}

NM_LONG EX_DestroyChoice()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->choiceIn)
        return 1;
    EX_FREE(env->choiceIn->question)
    EX_FREE(env->choiceIn->choices)
    EX_FREE(env->choiceIn->text)
    EX_FREE(env->choiceIn)
    return 0;
}

NM_LONG EX_EH_OnKeyUp()
{
    T_ExamEnv *env = 0;
    T_ChoiceState *state = 0;
    EX_ENV
    state = &env->choice;
    if (!state)
        return 1;
    if (state->topic > 0 && state->topic - EX_ROWS >= -1) {
        state->topic = state->topic - EX_ROWS + 1;
        EX_DrawExamChoice(state->topic, env->choiceIn);
    } else {
        state->topic = 0;
    }
    return 0;
}

NM_LONG EX_DrawExamChoice(NM_LONG topic, T_ChoiceIn *in)
{
    NM_RECT rc = { 0 };
    NM_LONG fontH = 0;
    NM_LONG charH = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    EX_CLEAR
    fontH = NM_GetFontHeight(env->memDC);
    charH = fontH;
    fontH += 2;
    EX_ExamTextOut(env->memDC, 1, 0, 318, NM_SCREEN_H - fontH, in->text, topic, &env->choice.rows,
        &env->choiceIn->shown, &env->choiceIn->selRow);
    NM_MoveTo(env->memDC, 0, NM_SCREEN_H - fontH);
    NM_LineTo(env->memDC, NM_SCREEN_W, NM_SCREEN_H - fontH);
    if (env->mode == EX_MODE_ANSWER) {
        char text[30] = { 0 };
        NM_SetRect(&rc, 0, NM_SCREEN_H - charH, NM_SCREEN_W, NM_SCREEN_H);
        CTRL_TR(text, "correct is:")
        strcat(text, EX_LETTERS[in->answer]);
        NM_SetTextColor(env->memDC, 0xff0000);
        NM_DrawText(env->memDC, text, strlen(text), &rc, 9);
    } else {
        unsigned char count = env->choiceIn->count;
        NM_LONG sel = env->choiceIn->sel;
        EX_DrawSelectText(env->memDC, count, sel);
    }
    EX_SHOW
    return 0;
}

NM_LONG EX_GetChoiceRes(NM_DWORD id, T_ChoiceIn *in)
{
    unsigned char *buf = 0;
    unsigned char *question = 0;
    unsigned char *choices = 0;
    unsigned char *text = 0;
    NM_LONG count = 0;
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_DWORD size = 0;
    unsigned char *p = 0;
    NM_LONG custom = 0;
    T_ExamEnv *env = 0;
    NM_LONG pos = 2;
    NM_LONG len2 = 0;
    NM_LONG n = 4;
    unsigned char letter = 'A';
    unsigned char close = ']';
    unsigned char open = '[';
    unsigned char space = ' ';
    NM_LONG textLen = 0;
    NM_LONG len = 0;
    NM_LONG choicesLen = 0;
    unsigned char ret = 0;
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
    p = buf;
    in->answer = buf[0];
    in->count = buf[1];
    count = in->count;
    p += 2;
    len = strlen((char *)p);
    in->selRow = -1;
    in->question = (unsigned char *)NM_Malloc(len + 1);
    if (!in->question)
        return 1;
    memset(in->question, 0, len + 1);
    p += len;
    p++;
    len = strlen((char *)p);
    choicesLen = count * 4 + len;
    in->choices = (unsigned char *)NM_Malloc(choicesLen + 1);
    if (!in->choices)
        return 1;
    memset(in->choices, 0, choicesLen + 1);
    textLen = count * 3 + size + 21;
    in->text = (unsigned char *)NM_Malloc(textLen);
    if (!in->text)
        return 1;
    memset(in->text, 0, textLen);
    text = in->text;
    question = in->question;
    choices = in->choices;
    while (1) {
        unsigned char ch = buf[pos];
        if (!ch) {
            question[len2] = 0;
            pos++;
            break;
        }
        if (ch == 7 || custom == 1) {
            if (custom && ch == 7) {
                custom = 0;
            } else {
                custom = 1;
                question[len2] = buf[pos];
                len2++;
                pos++;
            }
        } else if (ch == 8 || ch == 6) {
            question[len2] = buf[pos];
            len2++;
            pos++;
        } else if (ch >= 0x81 && ch < 0xfe) {
            question[len2] = buf[pos];
            len2++;
            pos++;
        } else if (ch == 0xfe) {
            question[len2] = '_';
            len2++;
            question[len2] = '_';
            len2++;
            pos += 2;
            continue;
        }
        question[len2] = buf[pos];
        len2++;
        pos++;
    }
    EX_NUMBER(text, char, "(%d)  ")
    memcpy(text, in->question, len2);
    memcpy(text + len2, "\n", 1);
    choices[0] = open;
    choices[1] = letter;
    letter++;
    choices[2] = close;
    choices[3] = space;
    while (n <= choicesLen) {
        unsigned char ch = buf[pos];
        if (!ch) {
            choices[n] = 0;
            break;
        }
        if (ch == '\n') {
            choices[n] = buf[pos];
            n++;
            pos++;
            choices[n] = open;
            choices[n + 1] = letter;
            choices[n + 2] = close;
            choices[n + 3] = space;
            n += 4;
            letter++;
            continue;
        }
        choices[n] = buf[pos];
        pos++;
        n++;
    }
    memcpy(1 + text + len2, in->choices, n);
    EX_FREE(buf)
    return 0;
}

NM_LONG EX_EH_OnKeyDown()
{
    T_ExamEnv *env = 0;
    T_ChoiceState *state = 0;
    EX_ENV
    state = &env->choice;
    if (!state)
        return 1;
    if (state->rows > EX_ROWS - 1) {
        if (state->topic <= state->rows) {
            state->topic = state->topic + EX_ROWS - 1;
            if (state->topic <= state->rows) {
                EX_DrawExamChoice(state->topic, env->choiceIn);
            } else {
                state->topic = state->topic - EX_ROWS + 1;
            }
        }
    }
    return 0;
}

NM_LONG EX_EH_DoMouse(T_MSG *msg)
{
    T_ExamEnv *env = 0;
    T_ChoiceState *state = 0;
    T_ChoiceIn *in = 0;
    unsigned char ret = 1;
    EX_ENV
    in = env->choiceIn;
    state = &env->choice;
    if (!in)
        return 1;
    if (!state)
        return 1;
    if (EX_MouseEvent(msg, state->topic, in->selRow, in->count, &in->sel) == 0) {
        NM_GetMessage(msg);
        EX_DrawExamChoice(0, env->choiceIn);
        EX_SHOW
        return 0;
    }
    return ret;
}

NM_LONG EX_OnMsgExamChoice(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    NM_WPARAM key = 0;
    T_ExamEnv *env = 0;
    T_ChoiceState *state = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    EX_ENV
    if (!env->running)
        return 0;
    state = &env->choice;
    if (!state)
        return 1;
    mode = env->mode;
    switch (message) {
    case NM_MSG_KEYDOWN:
        key = wParam;
        switch (wParam) {
        case CTRL_KEY_UP:
            EX_EH_OnKeyUp();
            break;
        case CTRL_KEY_DOWN:
            EX_EH_OnKeyDown();
            break;
        case CTRL_KEY_RIGHT:
            env->choiceIn->sel++;
            if (env->choiceIn->sel > env->choiceIn->count - 1)
                env->choiceIn->sel = 0;
            EX_DrawExamChoice(state->topic, env->choiceIn);
            break;
        case CTRL_KEY_LEFT:
            env->choiceIn->sel--;
            if (env->choiceIn->sel < 0)
                env->choiceIn->sel = env->choiceIn->count - 1;
            EX_DrawExamChoice(state->topic, env->choiceIn);
            break;
        case 'A':
            if (!env->choiceIn->count)
                break;
            env->choiceIn->sel = 0;
            EX_DrawExamChoice(state->topic, env->choiceIn);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EH_OnKeyOK();
            break;
        case 'B':
            if (env->choiceIn->count < 2)
                break;
            env->choiceIn->sel = 1;
            EX_DrawExamChoice(state->topic, env->choiceIn);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EH_OnKeyOK();
            break;
        case 'C':
            if (env->choiceIn->count < 3)
                break;
            env->choiceIn->sel = 2;
            EX_DrawExamChoice(state->topic, env->choiceIn);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EH_OnKeyOK();
            break;
        case 'D':
            if (env->choiceIn->count < 4)
                break;
            env->choiceIn->sel = 3;
            EX_DrawExamChoice(state->topic, env->choiceIn);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EH_OnKeyOK();
            break;
        case 'E':
            if (env->choiceIn->count < 5)
                break;
            env->choiceIn->sel = 4;
            EX_DrawExamChoice(state->topic, env->choiceIn);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EH_OnKeyOK();
            break;
        case 'F':
            if (env->choiceIn->count < 6)
                break;
            env->choiceIn->sel = 5;
            EX_DrawExamChoice(state->topic, env->choiceIn);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EH_OnKeyOK();
            break;
        }
        break;
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_STOP:
            env->running = 0;
            break;
        case EX_CMD_UP:
            EX_EH_OnKeyUp();
            break;
        case EX_CMD_DOWN:
            EX_EH_OnKeyDown();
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
    if (env->mode != EX_MODE_ANSWER && message == NM_MSG_KEYDOWN && wParam == CTRL_KEY_OK)
        EX_EH_OnKeyOK();
    return 0;
}

NM_LONG EX_EH_OnKeyOK()
{
    T_ExamEnv *env = 0;
    NM_LONG sel = 0;
    unsigned char count = 0;
    NM_LONG answer = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    EX_ENV
    mode = env->mode;
    count = env->choiceIn->count;
    sel = env->choiceIn->sel + 1;
    answer = env->choiceIn->answer + 1;
    if (sel > 0 && count >= sel) {
        env->right = sel == answer ? 1 : 0;
        if (mode == EX_MODE_TEST || mode == EX_MODE_CORRECT) {
            NM_LONG index = 0;
            index = env->test.index;
            env->results[index]->right = sel == answer ? 1 : 0;
            env->results[index]->done = 1;
        }
        env->running = 0;
    }
    return 0;
}
