/*
 * explain.cpp: what follows an answer, explanations, waiting.
 */
#include "exam.h"

NM_LONG EX_TrueExplainEnd()
{
    NM_DWORD endAddr = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    if (env->mode == EX_MODE_ANSWER) {
        endAddr = env->test.endAddr;
        if (endAddr == CTRL_NO_ADDR)
            return 0;
        NM_SetCurCmdAddr(endAddr);
    }
    if (!env->explaining)
        return 0;
    endAddr = env->returnAddr;
    if (endAddr == CTRL_NO_ADDR)
        return 0;
    if (!env->mode) {
        NM_SetCurCmdAddr(endAddr);
    } else if (env->mode == EX_MODE_TEST && (signed char)env->test.flags < 0)
        NM_SetCurCmdAddr(endAddr);
    env->explaining = 0;
    return 0;
}

/* After an exercise: the movie goes on at addr if all its answers are right. */
NM_LONG EX_TrueEcho(NM_DWORD addr)
{
    T_ExamEnv *env = 0;
    if (addr == CTRL_NO_ADDR)
        return 1;
    EX_ENV
    switch (env->mode) {
    case EX_MODE_PRACTICE:
        if (env->right != 1)
            break;
        NM_SetCurCmdAddr(addr);
        break;
    case EX_MODE_TEST: {
        NM_LONG found = 0;
        NM_LONG i = 0;
        unsigned char right = 1;
        NM_LONG index = 0;
        T_ExamResult *res = 0;
        index = env->test.index;
        if (index <= 0 || index >= 201)
            return 1;
        res = env->results[index - 1];
        EX_FindCurExamIndex(res->addr, &found);
        for (i = found; i < index; i++)
            right = env->results[i]->right & right;
        if (right == 1) {
            NM_DWORD explain = EX_FindExplain();
            if (explain)
                res->explain = explain;
            NM_SetCurCmdAddr(addr);
        }
    }
    }
    return 0;
}

NM_LONG EX_FindExplain()
{
    unsigned char *cmdBuf = 0;
    NM_DWORD addr = 0;
    NM_GetCmdBuf((char **)&cmdBuf);
    NM_GetNextCmdAddr(&addr);
    while (1) {
        if (NM_GETWORD(cmdBuf + addr) == 4098)
            return NM_Get3ByteToDWord(cmdBuf + addr + 4);
        if ((NM_GETWORD(cmdBuf + addr) == 4096 || NM_GETWORD(cmdBuf + addr) == 4097)) {
            addr = NM_GETWORD(cmdBuf + addr + 2) + addr;
            continue;
        }
        break;
    }
    return 0;
}

/* The same if one is wrong. A test keeps addr as the explanation and goes there only with
 * the flag 0x80. */
NM_LONG EX_FalseEcho(NM_DWORD addr)
{
    T_ExamEnv *env = 0;
    if (addr == CTRL_NO_ADDR)
        return 1;
    EX_ENV
    switch (env->mode) {
    case EX_MODE_PRACTICE:
        if (env->right)
            break;
        NM_SetCurCmdAddr(addr);
        break;
    case EX_MODE_TEST: {
        NM_LONG found = 0;
        NM_LONG i = 0;
        unsigned char right = 1;
        NM_LONG index = 0;
        T_ExamResult *res = 0;
        index = env->test.index;
        if (index <= 0 || index >= 201)
            return 1;
        res = env->results[index - 1];
        EX_FindCurExamIndex(res->addr, &found);
        for (i = found; i < index; i++)
            right = env->results[i]->right & right;
        if (!right) {
            NM_DWORD explain = EX_FindExplain();
            if (explain)
                res->explain = explain;
            NM_SetCurCmdAddr(addr);
        }
    }
    }
    return 0;
}

NM_LONG EX_TrueExplainStart(NM_DWORD addr)
{
    T_ExamEnv *env = 0;
    NM_LONG index = 0;
    T_ExamResult *res = 0;
    if (addr == CTRL_NO_ADDR)
        return 1;
    EX_ENV
    env->explaining = 1;
    index = env->test.index;
    switch (env->mode) {
    case EX_MODE_PRACTICE:
        env->returnAddr = CTRL_NO_ADDR;
        NM_GetNextCmdAddr(&env->returnAddr);
        NM_SetCurCmdAddr(addr);
        break;
    case EX_MODE_TEST: {
        NM_LONG found = 0;
        NM_LONG i = 0;
        unsigned char right = 1;
        if (index <= 0 || index >= 201)
            return 1;
        res = env->results[index - 1];
        if (!res)
            return 1;
        res->explain = addr;
        EX_FindCurExamIndex(res->addr, &found);
        for (i = found; i < index; i++)
            right = env->results[i]->right & right;
        if (right == 1) {
            env->explaining = 0;
            return 0;
        }
        if ((signed char)env->test.flags >= 0)
            break;
        env->returnAddr = CTRL_NO_ADDR;
        NM_GetNextCmdAddr(&env->returnAddr);
        return NM_SetCurCmdAddr(addr);
    }
    case EX_MODE_SCAN:
        if (index <= 0 || index >= 201)
            return 1;
        res = env->results[index - 1];
        if (!res)
            return 1;
        res->explain = addr;
    }
    return 0;
}

void EX_OnDelayTimer(void *arg)
{
    T_ExamEnv *env = 0;
    env = EX_GetExamEnvPtr();
    if (env)
        env->test.delayTimer = 0;
}

/* Waits ms, or until the NO key. */
NM_LONG EX_Delay(NM_DWORD ms)
{
    T_MSG msg = { 0 };
    unsigned char ret = 0;
    NM_LONG start = 0;
    start = NM_GetTickCount() * 10;
    while (NM_GetTickCount() * 10 < start + ms) {
        CTRL_IF_KEY(msg, CTRL_KEY_NO)
            break;
        NM_NeplayerProcess();
    }
    return 0;
}

/* The commands of the program while a test runs. */
NM_LONG EX_Delay_Command(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_MSG msg;
    T_ExamEnv *env = 0;
    NM_LONG cmd = 0;
    EX_ENV
    switch (message) {
    case NM_MSG_COMMAND:
        cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_REPLAY_TAG:
        case NM_CMD_PREV_TAG:
        case NM_CMD_NEXT_TAG:
        case EX_CMD_1008:
            msg.hwnd = hwnd;
            msg.message = message;
            msg.wParam = wParam;
            msg.lParam = lParam;
            NM_PeekAndGetMsg(&msg);
            break;
        case NM_CMD_STOP:
            env->test.delayTimer = 0;
            break;
        case NM_CMD_CONTINUE:
            if (!env->test.timer)
                break;
            NM_Control_Timer(env->test.timer, 1);
            break;
        case NM_CMD_PAUSE:
            if (env->test.timer)
                NM_Control_Timer(env->test.timer, 0);
        }
    }
    return 0;
}
