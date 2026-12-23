/*
 * examstart.cpp: the start of a test, its timer.
 */
#include "exam.h"

NM_LONG EX_OnMsgExamStart(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_ExamEnv *env = 0;
    EX_ENV
    if (!env->test.running)
        return 0;
    switch (message) {
    case NM_MSG_COMMAND:
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_STOP:
            env->test.running = 0;
        }
    }
    return 0;
}

NM_LONG EX_DrawExamStart()
{
    NM_RECT rc = { 0 };
    T_ExamEnv *env = 0;
    NM_LONG fontH = 0;
    NM_LONG top = 0;
    EX_ENV
    fontH = NM_GetFontHeight(env->memDC);
    top = (NM_SCREEN_H - fontH) / 2;
    NM_SetRect(&rc, 0, top, 320, top + fontH);
    EX_CLEAR
    char text[20] = { 0 };
    CTRL_TR(text, "start by any key")
    NM_DrawText(env->memDC, text, strlen(text), &rc, 12);
    EX_SHOW
    return 0;
}

void EX_CreateTimer()
{
    T_ExamEnv *env = 0;
    unsigned char ret = 0;
    env = EX_GetExamEnvPtr();
    if (env) {
        if (env->test.timer) {
            NM_Delete_Timer(env->test.timer);
            env->test.timer = 0;
        }
        if (env->test.minutes)
            ret = NM_Create_Timer(&env->test.timer, &EX_OnExamTimer, 0, env->test.minutes * 60000,
                1);
    }
}

void EX_OnExamTimer(void *arg)
{
    T_MSG msg = { 0 };
    T_ExamEnv *env = 0;
    env = EX_GetExamEnvPtr();
    if (env->test.timer) {
        NM_Delete_Timer(env->test.timer);
        env->test.timer = 0;
    }
    memset(&msg, 0, sizeof(msg));
    msg.message = EX_MSG_TIME_OVER;
    NM_PutMessage(msg);
}

NM_LONG EX_CreateExamEnv()
{
    NM_LONG i = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    for (i = 0; i < EX_RESULTS; i++) {
        env->results[i] = (T_ExamResult *)NM_Malloc(sizeof(T_ExamResult));
        if (!env->results[i]) {
            EX_DestroyExamEnv();
            return 1;
        }
        memset(env->results[i], 0, sizeof(T_ExamResult));
    }
    return 0;
}

NM_LONG EX_DestroyExamEnv()
{
    NM_LONG i = 0;
    T_ExamEnv *env = 0;
    EX_ENV
    for (i = 0; i < EX_RESULTS; i++) {
        if (env->results[i] && env->results[i]) {
            NM_Free(env->results[i]);
            env->results[i] = 0;
        }
    }
    return 0;
}

NM_LONG EX_ExamStart(unsigned char *para)
{
    T_MSG msg = { 0 };
    NM_LONG reserved = 0;
    T_ExamEnv *env = 0;
    unsigned char ret = 0;
    EX_ENV
    env->test.count = NM_GETWORD(para);
    env->test.para = NM_GETWORD(para + 2);
    env->test.flags = para[4];
    env->test.minutes = NM_GETWORD(para + 5);
    env->test.index = 0;
    env->test.number = 0;
    env->test.screen = EX_SCREEN_FIRST;
    ret = NM_GetCurCmdAddr(&env->test.startAddr);
    if (ret)
        return ret;
    ret = NM_FindExamEndAddr(&env->test.endAddr);
    if (ret)
        return ret;
    env->mode = EX_MODE_TEST;
    env->kind = EX_START;
    env->end.statusSel = 1;
    env->end.firstSel = 0;
    env->end.questionSel = 0;
    EX_DestroyExamEnv();
    ret = EX_CreateExamEnv();
    if (ret)
        return 1;
    EX_DrawExamStart();
    env->test.running = 1;
    while (1) {
        CTRL_WAIT(env->test.running)
        EX_PeekAndGetOtherMsg();
        if (NM_PeekMessage(&msg) == 0 && (msg.message == NM_MSG_KEYDOWN
            || msg.message == NM_MSG_LBUTTONUP)) {
            NM_GetMessage(&msg);
            env->test.running = 0;
        }
        NM_NeplayerProcess();
    }
    NM_ClearScreen();
    return 0;
}
