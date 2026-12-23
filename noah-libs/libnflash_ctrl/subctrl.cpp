/*
 * subctrl.cpp: jumps, subroutines, loops, delays and waiting for keys.
 */
#include <string.h>
#include <unistd.h>
#include "ctrl.h"

#define SC_KEYS 15
#define SC_OTHERS 5

T_SubCtrlEnv *SC_GetEnvPtr()
{
    return (T_SubCtrlEnv *)NM_GetSubCtrlEnvPtr();
}

NM_LONG SC_Goto(NM_DWORD addr)
{
    return NM_SetCurCmdAddr(addr);
}

NM_DWORD SC_GetEnvSize()
{
    return sizeof(T_SubCtrlEnv);
}

NM_LONG SC_Construct()
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    memset(env, 0, sizeof(T_SubCtrlEnv));
    env->subs = (T_Sub *)NM_Malloc(CTRL_STACK * sizeof(T_Sub));
    if (!env->subs)
        return CTRL_FAIL;
    env->loops = (T_Loop *)NM_Malloc(CTRL_STACK * sizeof(T_Loop));
    if (!env->loops)
        return CTRL_FAIL;
    return CTRL_SUCCESS;
}

NM_LONG SC_Destruct()
{
    T_SubCtrlEnv *env = 0;
    unsigned char status = 0;

    CTRL_ENV
    if (env->timer) {
        NM_Delete_Timer(env->timer);
        env->timer = 0;
    }
    NM_SAFE_FREE(env->subs)
    NM_SAFE_FREE(env->loops)
    status = PM_DestroyPopMenu(&env->menu);
    status = RPC_DestroyRpc(&env->rpc);
    memset(env, 0, sizeof(T_SubCtrlEnv));
    return CTRL_SUCCESS;
}

NM_LONG SC_OnMsg(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    PM_OnMsg(hwnd, message, wParam, lParam);
    RPC_OnMsg(hwnd, message, wParam, lParam);
    switch (message) {
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_REPLAY_TAG:
        case NM_CMD_PREV_TAG:
        case NM_CMD_NEXT_TAG:
        case 1008:
        case NM_CMD_STOP:
            SC_Skip();
            break;
        case NM_CMD_CONTINUE:
            SC_Play();
            break;
        case NM_CMD_PAUSE:
            SC_Pause();
            break;
        }
        break;
    }
    }
    return CTRL_SUCCESS;
}

NM_LONG SC_Play()
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    if (env->timer)
        NM_Control_Timer(env->timer, 1);
    return CTRL_SUCCESS;
}

NM_LONG SC_Pause()
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    if (env->timer)
        NM_Control_Timer(env->timer, 0);
    return CTRL_SUCCESS;
}

/* Leaves all subroutines, loops and waits. */
NM_LONG SC_Skip()
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    while (env->subCount)
        SC_SubEnd();
    env->loopCount = 0;
    env->delaying = 0;
    env->waiting = 0;
    env->menuRunning = 0;
    env->menuMade = 0;
    return CTRL_SUCCESS;
}

NM_LONG SC_Delay(NM_DWORD ms)
{
    unsigned char status = 0;
    T_SubCtrlEnv *env = 0;
    NM_DWORD start = 0;

    CTRL_ENV
    start = NM_GetTickCount() * 10;
    while (NM_GetTickCount() * 10 < start + ms) {
        T_MSG msg;
        NM_GetMessage(&msg);            /* vendor: msg is what it was if there is none */
        NM_OnMsg_GDICtrl(msg.hwnd, msg.message, msg.wParam, msg.lParam);
        if (msg.message == NM_MSG_KEYDOWN && msg.wParam == CTRL_KEY_NO)
            break;
        else if (msg.message == NM_MSG_COMMAND) {
            switch ((short)msg.wParam) {
            case NM_CMD_PREV_TAG: {
                NM_DWORD addr = NM_GetPreTag();
                if (addr != (NM_DWORD)-1) {
                    NM_SetCurCmdAddr(addr);
                    goto end;
                }
                break;
            }
            case NM_CMD_NEXT_TAG: {
                NM_DWORD addr = NM_GetNextTag();
                if (addr != (NM_DWORD)-1) {
                    NM_SetCurCmdAddr(addr);
                    goto end;
                }
                break;
            }
            case NM_CMD_CONTINUE:
                NM_SetEngineStatus(NM_ENGINE_PLAYING);
                break;
            case NM_CMD_PAUSE:
                NM_SetEngineStatus(NM_ENGINE_PAUSED);
                break;
            default:
                break;
            }
        }
        usleep(1000);
    }
end:
    return CTRL_SUCCESS;
}

void SC_OnDelayTimer(void *)
{
    T_SubCtrlEnv *env = 0;

    env = SC_GetEnvPtr();
    if (env)
        env->delaying = 0;
}

NM_LONG SC_CallSub(NM_DWORD addr)
{
    NM_DWORD next = 0;
    unsigned char status = 0;
    T_Sub sub;

    status = NM_GetNextCmdAddr(&next);
    if (status)
        return status;
    sub.addr = next;
    status = SC_PushSubStack(&sub);
    if (status)
        return status;
    return NM_SetCurCmdAddr(addr);
}

NM_LONG SC_PushSubStack(T_Sub *sub)
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    if (!env->subs)
        return CTRL_FAIL;
    if (env->subCount >= CTRL_STACK || env->subCount < 0)
        return CTRL_BAD_STACK;
    memcpy(&env->subs[env->subCount], sub, sizeof(T_Sub));
    env->subCount++;
    return CTRL_SUCCESS;
}

NM_LONG SC_SubEnd()
{
    NM_DWORD addr = 0;
    unsigned char status = 0;
    T_Sub sub;

    status = SC_PopSubStack(&sub);
    if (status)
        return status;
    addr = sub.addr;
    return NM_SetCurCmdAddr(addr);
}

NM_LONG SC_PopSubStack(T_Sub *sub)
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    if (!env->subs)
        return CTRL_FAIL;
    if (env->subCount > CTRL_STACK || env->subCount <= 0)
        return CTRL_BAD_STACK;
    env->subCount--;
    memcpy(sub, &env->subs[env->subCount], sizeof(T_Sub));
    return CTRL_SUCCESS;
}

NM_LONG SC_LoopTimes(NM_DWORD times)
{
    NM_DWORD next = 0;
    unsigned char status = 0;
    T_Loop loop;

    status = NM_GetNextCmdAddr(&next);
    if (status)
        return status;
    loop.addr = next;
    loop.times = times;
    loop.done = 0;
    status = SC_PushLoopStack(&loop);
    if (status)
        return status;
    return CTRL_SUCCESS;
}

NM_LONG SC_LoopEnd()
{
    unsigned char status = 0;
    T_Loop loop;

    status = SC_PopLoopStack(&loop);
    if (status)
        return status;
    loop.done++;
    if (!loop.times || loop.done < loop.times) {
        SC_PushLoopStack(&loop);
        NM_SetCurCmdAddr(loop.addr);
    }
    return CTRL_SUCCESS;
}

/* Goes to the end of the loop, which it makes the last time. */
NM_LONG SC_LoopBreak()
{
    T_Loop loop;
    NM_DWORD end = 0;
    unsigned char status = 0;

    status = NM_FindLoopEndAddr(&end);
    if (status)
        return CTRL_SUCCESS;
    status = SC_PopLoopStack(&loop);
    if (status)
        return status;
    loop.done = 0;
    loop.times = 1;
    SC_PushLoopStack(&loop);
    return NM_SetCurCmdAddr(end);
}

NM_LONG SC_PushLoopStack(T_Loop *loop)
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    if (!env->loops)
        return CTRL_FAIL;
    if (env->loopCount >= CTRL_STACK || env->loopCount < 0)
        return CTRL_BAD_STACK;
    memcpy(&env->loops[env->loopCount], loop, sizeof(T_Loop));
    env->loopCount++;
    return CTRL_SUCCESS;
}

NM_LONG SC_PopLoopStack(T_Loop *loop)
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    if (!env->loops)
        return CTRL_FAIL;
    if (env->loopCount > CTRL_STACK || env->loopCount <= 0)
        return CTRL_BAD_STACK;
    env->loopCount--;
    memcpy(loop, &env->loops[env->loopCount], sizeof(T_Loop));
    return CTRL_SUCCESS;
}

/* Waits for one of the keys or a click in one of the areas and goes to its address. With
 * CTRL_ANY_KEY any key or half a second does. */
NM_LONG SC_KeyProcess(NM_DWORD count, T_KeyProcessParam *params)
{
    /* a key the movie does not know -> the ones it is tried as, same row */
    static const NM_LONG knownKeys[SC_KEYS] = {
        CTRL_KEY_LEFT, CTRL_KEY_RIGHT, CTRL_KEY_UP, CTRL_KEY_DOWN, CTRL_KEY_OK, CTRL_KEY_NO, 176,
        'A', 'B', 'C', 'D', '1', '2', '3', '4'
    };
    static const NM_LONG otherKeys[SC_KEYS][SC_OTHERS] = {
        { CTRL_KEY_PAGEUP, CTRL_KEY_UP },
        { CTRL_KEY_PAGEDOWN, CTRL_KEY_DOWN },
        { CTRL_KEY_PAGEUP, CTRL_KEY_LEFT },
        { CTRL_KEY_PAGEDOWN, CTRL_KEY_RIGHT },
        { 'Y' },
        { 'N' },
        { 0 },
        { '1' },
        { '2' },
        { '3' },
        { '4' },
        { 'A' },
        { 'B' },
        { 'C' },
        { 'D' },
    };
    unsigned char status = 0;
    T_SubCtrlEnv *env = 0;
    NM_LONG any = 0;
    NM_DWORD anyAddr = 0;
    NM_DWORD i = 0;
    NorCtrlData_info_Tag *norEnv = NM_NOR_ENV();        /* not used */
    NM_DWORD keyboard = 0;       /* what the movie wants: 2 digits, 3 letters */
    T_MSG msg;

    CTRL_ENV
    for (i = 0; i < count; i++) {
        if (params[i].key == CTRL_ANY_KEY) {
            any = 1;
            anyAddr = params[i].addr;
            break;
        }
        if (params[i].key >= '1' && params[i].key < '1')        /* vendor: never */
            keyboard = keyboard == 3 ? 3 : 2;
        else if (params[i].key >= 'A' && params[i].key <= 'Z')
            keyboard = 3;
    }
    if (keyboard)
        NM_SendMessage(NM_GetWindow(), 1017, keyboard, 0);
    if (any) {
        NM_DWORD start = 0;
        NM_DWORD now = 0;
        start = NM_GetTickCount();
        env->waiting = 1;
        while (1) {
            CTRL_WAIT(env->waiting)
            now = NM_GetTickCount();
            if (IsAnyKeyPressed()) {
                NM_GetMessage(&msg);
                NM_SetCurCmdAddr(anyAddr);
                env->waiting = 0;
                break;
            }
            if (now - start >= 50) {
                env->waiting = 0;
                break;
            }
            if (env->waiting)
                NM_NeplayerProcess();
        }
    } else {
        env->waiting = 1;
        while (1) {
            CTRL_WAIT(env->waiting)
            status = NM_PeekMessage(&msg);
            if (!status) {
                if (msg.message == NM_MSG_KEYDOWN || msg.message == NM_MSG_COMMAND) {
                    NM_LONG key = -1;
                    if (msg.message == NM_MSG_COMMAND) {
                        NM_DWORD cmd = 0;
                        NM_DWORD cmdKey = 0;
                        cmd = (short)msg.wParam;
                        if (NM_Command2Key(cmd, &cmdKey) == 0)
                            key = cmdKey;
                    } else
                        key = msg.wParam;
                    if (key != -1) {
                        const NM_LONG *others = 0;
                        unsigned char tried = 0;
                        NM_LONG orikey = key;
                        for (i = 0; i < SC_KEYS; i++) {
                            if (knownKeys[i] == key) {
                                others = otherKeys[i];
                                break;
                            }
                        }
                        printf("======orikey = %d    pBakKey[%d]=====\n", orikey, i);
                    again:
                        printf("===========iKeyCode=%d=========\n", key);
                        for (i = 0; i < count; i++) {
                            if (params[i].key == key) {
                                NM_GetMessage(&msg);
                                NM_SetCurCmdAddr(params[i].addr);
                                env->waiting = 0;
                                break;
                            }
                        }
                        if (i == count && others) {
                            if (!others[tried])
                                key = orikey;
                            else {
                                key = others[tried];
                                tried++;
                                goto again;
                            }
                        }
                        if (key == 149 || key == 148) {
                            NM_GetMessage(&msg);
                            continue;
                        }
                    }
                } else if (msg.message == NM_MSG_LBUTTONDOWN) {
                    NM_LONG x = CTRL_X(msg.lParam);
                    NM_LONG y = CTRL_Y(msg.lParam);
                    NM_DWORD key = 0;
                    for (i = 0; i < count; i++) {
                        if (params[i].key == key) {
                            NM_GetMessage(&msg);
                            NM_SetCurCmdAddr(params[i].addr);
                            env->waiting = 0;
                            break;
                        }
                        if (params[i].key == CTRL_AREA) {
                            NM_RECT r;
                            r.left = params[i].x;
                            r.top = params[i].y;
                            r.right = r.left + params[i].w - 1;
                            r.bottom = r.top + params[i].h - 1;
                            if (NM_PtInRect(&r, x, y)) {
                                NM_GetMessage(&msg);
                                NM_SetCurCmdAddr(params[i].addr);
                                env->waiting = 0;
                                break;
                            }
                        }
                    }
                }
            }
            if (env->waiting)
                NM_NeplayerProcess();
        }
    }
    if (keyboard)
        NM_SendMessage(NM_GetWindow(), 1018, 0, 0);
    return CTRL_SUCCESS;
}

/* Skips the following part, up to its end, if the movie's level is not below. */
NM_LONG SC_GroupLevel(NM_DWORD level)
{
    NM_DWORD cur = 0;
    unsigned char status = 0;
    T_SubCtrlEnv *env = 0;
    NM_DWORD end;

    CTRL_ENV
    cur = NM_GetGroupLevel();
    if (cur >= level)
        return CTRL_SUCCESS;
    end = 0;
    status = NM_FindGroupLevelEndAddr(&end);
    if (status)
        return CTRL_SUCCESS;
    return NM_SetCurCmdAddr(end);
}

NM_LONG SC_GroupLevelEnd()
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    return CTRL_SUCCESS;
}
