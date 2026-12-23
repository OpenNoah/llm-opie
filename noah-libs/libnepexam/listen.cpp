/*
 * listen.cpp: a choice with sound.
 */
#include "exam.h"

NM_LONG EX_GetListenRes(NM_DWORD id, T_ListenIn *in)
{
    FILE *fp = 0;
    unsigned char ret = 0;
    NM_LONG offset = 0;
    NM_LONG size = 0;
    NM_LONG textLen = 0;
    unsigned char *buf = 0;
    NM_LONG len = 0;
    T_ExamEnv *env = 0;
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
    in->fp = fp;
    in->answer = buf[0];
    in->count = buf[1];
    in->soundPos = NM_GETWORD(buf + 2);
    len = in->soundPos - 4;
    in->choicesLen = len;
    in->soundLen = size - in->soundPos;
    textLen = in->count * 4 + len + 20;
    in->choices = (unsigned char *)NM_Malloc(len + 1);
    if (!in->choices)
        return 1;
    memset(in->choices, 0, len + 1);
    in->text = (unsigned char *)NM_Malloc(textLen + 1);
    if (!in->text)
        return 1;
    memset(in->text, 0, textLen + 1);
    if (NM_FileSeek(fp, offset + 4, 0) != 0) {
        EX_FREE(buf)
        return 1;
    }
    if (NM_FileRead(in->choices, 1, len, fp) != len) {
        EX_FREE(buf)
        return 1;
    }
    in->soundOffset = in->soundPos + offset;
    EX_FREE(buf)
    return 0;
}

NM_LONG EX_EL_OnKeyOK()
{
    NM_LONG reserved = 0;
    T_ExamEnv *env = 0;
    NM_LONG reserved2 = 0;
    NM_LONG reserved3 = 0;
    NM_LONG answer = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    NM_LONG sel = 0;
    unsigned char count = 0;
    EX_ENV
    sel = env->listenIn->sel + 1;
    mode = env->mode;
    answer = env->listenIn->answer + 1;
    count = env->listenIn->count;
    if (sel > 0 && count >= sel) {
        env->right = sel == answer ? 1 : 0;
        if (mode == EX_MODE_TEST || mode == EX_MODE_CORRECT) {
            NM_LONG index = 0;
            index = env->test.index;
            env->results[index]->right = env->right;
            env->results[index]->done = 1;
        }
        env->running = 0;
        if (env->soundOn)
            EX_DestroySound();
    }
    EX_NO_RETURN
}

NM_LONG EX_EL_OnKeyUp()
{
    T_ExamEnv *env = 0;
    T_ChoiceState *state = 0;
    EX_ENV
    state = &env->choice;
    if (!state)
        return 1;
    if (state->topic > 0 && state->topic - EX_ROWS >= -1) {
        state->topic = state->topic - EX_ROWS + 1;
        EX_DrawExamListen(env->listenIn, state->topic);
    } else {
        state->topic = 0;
    }
    return 0;
}

NM_LONG EX_DestroyListen()
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (env->soundOn)
        EX_DestroySound();
    if (!env->listenIn)
        return 1;
    EX_FREE(env->listenIn->choices)
    EX_FREE(env->listenIn->text)
    EX_FREE(env->listenIn)
    return 0;
}

/* The choices, a row each, with "[A] " in front. Vendor bug: the number of the exercise is made
 * in title but the empty title2 is copied, so it never appears. */
NM_LONG EX_ParseSel(unsigned char *from, unsigned char *to)
{
    unsigned short pos = 0;
    unsigned short n = 0;
    unsigned char letter = 'A';
    unsigned char close = ']';
    unsigned char open = '[';
    unsigned char space = ' ';
    unsigned char *p = 0;
    if (!from)
        return 1;
    if (!to)
        return 1;
    p = to;
    T_ExamEnv *env = 0;
    EX_ENV
    if (env->redo) {
        char title[EX_TITLE] = { 0 };
        char title2[EX_TITLE] = { 0 };
        NM_LONG len = 0;
        NM_LONG index = 0;
        NM_LONG number = 0;
        index = env->test.index;
        number = env->results[index]->number;
        sprintf(title, "(%d)\n", number + 1);
        len = strlen(title2);   /* 0, see above */
        memcpy(p, title2, len);
        p += len;
    }
    p[n] = open;
    p[n + 1] = letter;
    p[n + 2] = close;
    p[n + 3] = space;
    n += 4;
    while (1) {
        if (from[pos] == '\n') {
            p[n] = from[pos];
            letter++;
            p[n + 1] = open;
            p[n + 2] = letter;
            p[n + 3] = close;
            p[n + 4] = space;
            n += 5;
            pos++;
            continue;
        }
        if (!from[pos]) {
            p[n] = 0;
            return 0;
        }
        p[n] = from[pos];
        pos++;
        n++;
    }
}

NM_LONG EX_EL_OnKeyDown()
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
                EX_DrawExamListen(env->listenIn, state->topic);
            } else {
                state->topic = state->topic - EX_ROWS + 1;
            }
        }
    }
    return 0;
}

NM_LONG EX_OnMsgExamListen(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    NM_LONG reserved = 0;
    T_ExamEnv *env = 0;
    T_ChoiceState *state = 0;
    T_ListenIn *in = 0;
    NM_LONG answer = 0;
    unsigned char mode = EX_MODE_PRACTICE;
    NM_LONG reserved2 = 0;
    unsigned char count = 0;
    EX_ENV
    if (!env->running)
        return 0;
    state = &env->choice;
    if (!state)
        return 1;
    in = env->listenIn;
    if (!in)
        return 1;
    mode = env->mode;
    answer = env->listenIn->answer + 1;
    count = env->listenIn->count;
    switch (message) {
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_STOP:
            env->running = 0;
            break;
        case EX_CMD_UP:
            EX_EL_OnKeyUp();
            break;
        case EX_CMD_DOWN:
            EX_EL_OnKeyDown();
            break;
        case NM_CMD_CONTINUE:
            if (!env->soundOn)
                break;
            if (env->soundType == 2) {
                ContinueMp3Play();
                break;
            }
            if (env->soundType != 7)
                break;
            ContinuePlayWAV();
            break;
        case NM_CMD_PAUSE:
            if (!env->soundOn)
                break;
            if (env->soundType == 2) {
                PauseMp3Play();
                break;
            }
            if (env->soundType != 7)
                break;
            PausePlayWAV();
            break;
        }
        break;
    }
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_UP:
            EX_EL_OnKeyUp();
            break;
        case CTRL_KEY_DOWN:
            EX_EL_OnKeyDown();
            break;
        case CTRL_KEY_RIGHT:
            in->sel++;
            if (in->sel > in->count - 1)
                in->sel = 0;
            EX_DrawExamListen(env->listenIn, state->topic);
            break;
        case CTRL_KEY_LEFT:
            in->sel--;
            if (in->sel < 0)
                in->sel = in->count - 1;
            EX_DrawExamListen(env->listenIn, state->topic);
            break;
        case 'A':
            if (!env->listenIn->count)
                break;
            env->listenIn->sel = 0;
            EX_DrawExamListen(env->listenIn, state->topic);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EL_OnKeyOK();
            break;
        case 'B':
            if (env->listenIn->count < 2)
                break;
            env->listenIn->sel = 1;
            EX_DrawExamListen(env->listenIn, state->topic);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EL_OnKeyOK();
            break;
        case 'C':
            if (env->listenIn->count < 3)
                break;
            env->listenIn->sel = 2;
            EX_DrawExamListen(env->listenIn, state->topic);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EL_OnKeyOK();
            break;
        case 'D':
            if (env->listenIn->count < 4)
                break;
            env->listenIn->sel = 3;
            EX_DrawExamListen(env->listenIn, state->topic);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EL_OnKeyOK();
            break;
        case 'E':
            if (env->listenIn->count < 5)
                break;
            env->listenIn->sel = 4;
            EX_DrawExamListen(env->listenIn, state->topic);
            if (env->mode == EX_MODE_ANSWER)
                break;
            EX_EL_OnKeyOK();
            break;
        case 'F':
            if (env->listenIn->count >= 6) {
                env->listenIn->sel = 5;
                EX_DrawExamListen(env->listenIn, state->topic);
                if (env->mode != EX_MODE_ANSWER)
                    EX_EL_OnKeyOK();
            }
        }
    }
    if (env->mode != EX_MODE_ANSWER && message == NM_MSG_KEYDOWN && wParam == CTRL_KEY_OK)
        EX_EL_OnKeyOK();
    return 0;
}

NM_LONG EX_DrawExamListen(T_ListenIn *in, NM_LONG topic)
{
    T_ExamEnv *env = 0;
    NM_RECT rc = { 0, 224, 320, 240 };
    T_ChoiceState *state = 0;
    NM_LONG fontH = 0;
    NM_LONG charH = 0;
    EX_ENV
    state = &env->choice;
    EX_CLEAR
    fontH = NM_GetFontHeight(env->memDC);
    charH = fontH;
    fontH += 2;
    EX_ExamTextOutEx(env->memDC, 1, 0, 318, NM_SCREEN_H - fontH, in->text, topic, &state->rows,
        &in->shown);
    NM_MoveTo(env->memDC, 0, NM_SCREEN_H - fontH);
    NM_LineTo(env->memDC, NM_SCREEN_W, NM_SCREEN_H - fontH);
    if (env->mode == EX_MODE_ANSWER) {
        char text[30] = { 0 };
        CTRL_TR(text, "correct is:")
        strcat(text, EX_LETTERS[in->answer]);
        NM_SetTextColor(env->memDC, 0xff0000);
        NM_DrawText(env->memDC, text, strlen(text), &rc, 12);
    } else {
        unsigned char count = in->count;
        NM_LONG sel = in->sel;
        EX_DrawSelectText(env->memDC, count, sel);
    }
    EX_SHOW
    return 0;
}

NM_LONG EX_PlaySound(NM_LONG type, NM_DWORD offset, NM_DWORD len)
{
    T_ExamEnv *env = 0;
    EX_ENV
    switch (type) {
    case EX_SOUND_MP3: {
        FILE *fp = NM_GetMp3IntHandle();
        env->soundType = EX_SOUND_MP3;
        DestroyMp3();
        if (InitMp3() == 0)
            return 1;
        mp3_set_volume(NM_GetVolume());
        if (PlayMp3File(NM_GetFileName(), offset, len, NM_GetXORCode()) != 0)
            return 1;
        NM_InitVolume(1);
        env->soundOn = 1;
    }
    }
    return 0;
}

void EX_DestroySound()
{
    T_ExamEnv *env = 0;
    env = EX_GetExamEnvPtr();
    if (env->soundType == 2) {
        StopMp3();
        DestroyMp3();
        return;
    }
    if (env->soundType == 7) {
        StopPlayWAV();
        DestroyPlayWAV();
    }
}

/* The instruction: shows the choices and plays the sound. */
NM_LONG EX_ExamListen(NM_DWORD id, NM_LONG soundType)
{
    T_MSG msg = { 0 };
    unsigned char mode = EX_MODE_PRACTICE;
    T_ExamEnv *env = 0;
    T_ChoiceState *state = 0;
    unsigned char ret = 0;
    EX_ENV
    EX_DestroyListen();
    env->listenIn = (T_ListenIn *)NM_Malloc(sizeof(T_ListenIn));
    if (!env->listenIn)
        return 1;
    memset(env->listenIn, 0, sizeof(*env->listenIn));
    mode = env->mode;
    env->soundOn = 0;
    env->soundType = 0;
    env->right = 0;
    env->kind = EX_LISTEN;
    state = &env->choice;
    memset(state, 0, sizeof(*state));
    ret = EX_GetListenRes(id, env->listenIn);
    if (ret)
        return 1;
    EX_ParseSel(env->listenIn->choices, env->listenIn->text);
    memset(&msg, 0, sizeof(msg));
    msg.message = NM_MSG_KEYDOWN;
    switch (mode) {
    case EX_MODE_PRACTICE:
        EX_PlaySound(soundType, env->listenIn->soundOffset, env->listenIn->soundLen);
        EX_DrawExamListen(env->listenIn, 0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                env->running = 0;
            if (EX_OnMouse(&msg) == 0)
                continue;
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
            res->kind = EX_LISTEN;
            res->id = id;
            res->right = EX_NOT_DONE;
            res->answer = (unsigned char)(env->listenIn->answer + 1);
            NM_GetCurCmdAddr(&res->addr);
        } else {
            NM_DWORD addr = 0;
            NM_LONG found = 0;
            NM_GetCurCmdAddr(&addr);
            if (EX_FindCurExamIndex(addr, &found) == 0)
                return 0;
            env->test.index = found;
        }
        EX_PlaySound(soundType, env->listenIn->soundOffset, env->listenIn->soundLen);
        EX_DrawExamListen(env->listenIn, 0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            CTRL_IF_KEY(msg, CTRL_KEY_NO) {
                env->running = 0;
                if (env->redo)
                    NM_SetCurCmdAddr(env->menu.addr);
            }
            if (EX_OnMouse(&msg) == 0)
                continue;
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
        EX_PlaySound(soundType, env->listenIn->soundOffset, env->listenIn->soundLen);
        EX_DrawExamListen(env->listenIn, 0);
        env->running = 1;
        ret = EX_Delay(ms);
        if (!ret) {
            env->running = 0;
            break;
        }
        printf("Delay exit!");
        return ret;
    }
    case EX_MODE_CORRECT:
        EX_PlaySound(soundType, env->listenIn->soundOffset, env->listenIn->soundLen);
        EX_DrawExamListen(env->listenIn, 0);
        env->running = 1;
        while (1) {
            CTRL_WAIT(env->running)
            EX_PeekAndGetOtherMsg();
            CTRL_IF_KEY(msg, CTRL_KEY_NO)
                env->running = 0;
            if (EX_OnMouse(&msg) == 0)
                continue;
            NM_NeplayerProcess();
        }
    }
    if (env->mode != EX_MODE_SCAN)
        NM_ClearScreen();
    EX_DestroyListen();
    EX_SetLeapEnd();
    return 0;
}
