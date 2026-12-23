/*
 * bbs.cpp: writing on the screen, stroke by stroke, and the marks (tags) of a movie that the
 * user can leap between while it goes on.
 */
#include "studywords.h"

/* the way of the pen, y and x, by the low bits of a step */
static const short s_asStep[8][2] = {
    { 0, -1 }, { -1, -1 }, { -1, 0 }, { -1, 1 }, { 0, 1 }, { 1, 1 }, { 1, 0 }, { 1, -1 }
};

static const NM_LONG s_anColor[16][3] = {
    { 255, 255, 255 }, { 255, 255, 0 }, { 192, 192, 192 }, { 0, 255, 255 },
    { 0, 255, 0 }, { 128, 128, 128 }, { 128, 128, 0 }, { 255, 0, 255 },
    { 0, 128, 128 }, { 255, 0, 0 }, { 0, 128, 0 }, { 128, 0, 128 },
    { 128, 0, 0 }, { 0, 0, 255 }, { 0, 0, 128 }, { 0, 0, 0 }
};

NM_LONG InstBBSTag(unsigned char *para)
{
    unsigned short id = 0;
    NM_LONG start = 0;
    NM_DWORD paused = 0;
    NM_LONG tick = 0;
    NM_LONG now = 0;
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (!env)
        return 1;
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    id = NM_GETWORD(para);
    env->tags->time = id;
    paused = BBSGetTickCount() - env->tags->paused;
    start = paused - env->tags->start;
    env->leap = NM_FALSE;
    env->stop = NM_FALSE;
    while ((NM_DWORD)id * 100 > start) {
        env->busy = NM_TRUE;
        if (env->leap)
            break;
        if (NM_GetEngineStatus() == 2) {
            if (!tick)
                tick = BBSGetTickCount();
            NM_NeplayerProcess();
            continue;
        }
        if (tick) {
            now = BBSGetTickCount();
            env->tags->paused += now - tick;
            tick = 0;
            now = 0;
        }
        start = BBSGetTickCount() - env->tags->paused - env->tags->start;
        if (env->stop) {
            BBSStopKeyDown();
            break;
        }
        NM_NeplayerProcess();
    }
    env->busy = NM_FALSE;
    env->leap = NM_FALSE;
    env->stop = NM_FALSE;
    return 0;
}

NM_LONG BBSMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (!env)
        return 0;
    switch (message) {
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_UP:
            env->leap = NM_TRUE;
            BBSQUIICKBACK();
            break;
        case CTRL_KEY_DOWN:
            env->leap = NM_TRUE;
            BBSQUIICKFOWORD();
            break;
        case CTRL_KEY_RIGHT:
            env->leap = NM_TRUE;
            BBSQUIICKFOWORD();
            break;
        case CTRL_KEY_LEFT:
            env->leap = NM_TRUE;
            BBSQUIICKBACK();
            break;
        }
        break;
    case NM_MSG_LBUTTONDOWN:
        break;
    case NM_MSG_SETCURSOR:
        break;
    case NM_MSG_COMMAND: {
        NM_LONG x = (short)wParam;
        switch (x) {
        case 1006:
            env->leap = NM_TRUE;
            BBSQUIICKBACK();
            break;
        case 1007:
            env->leap = NM_TRUE;
            BBSQUIICKFOWORD();
            break;
        case 1009:
            if (env->busy) {
                env->stop = NM_TRUE;
                break;
            }
            BBSStopKeyDown();
        }
    }
    }
    return 0;
}

NM_LONG InstBBSNum(unsigned char *para)
{
    unsigned short id = 0;
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (!env)
        return 1;
    id = NM_GETWORD(para);
    env->tags->cur = id;
    env->tags->start = BBSGetTickCount();
    env->tags->paused = 0;
    return 0;
}

NM_DWORD BBSGetTickCount()
{
    return NM_GetTickCount() * 10;
}

void BBSStopKeyDown()
{
    InstBBSEnd();
}

NM_LONG InstHandWriting(unsigned char *para)
{
    T_HandWriteStruct *write = 0;
    unsigned short color = 0;
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (!env)
        return 1;
    write = (T_HandWriteStruct *)NM_Malloc(sizeof(T_HandWriteStruct));
    memset(write, 0, sizeof(T_HandWriteStruct));
    NM_BitBlt(env->dc, 0, 0, 320, 240, env->memDC, 0, 0, 0);
    color = para[0];
    if (color >= 16)
        color = 15;
    write->color = NM_RGB2Pixel(env->memDC, s_anColor[color][0], s_anColor[color][1],
        s_anColor[color][2]);
    write->lineWidth = para[1];
    printf("-------ptHandWriting->lineWidth = %d-------------\n", write->lineWidth);
    write->x = NM_GETHLWORD(para + 2);
    write->y = NM_GETHLWORD(para + 4);
    write->len = ((NM_DWORD)para[6] << 24) | ((NM_DWORD)para[7] << 16) | ((NM_DWORD)para[8] << 8) | (NM_DWORD)para[9];
    write->data = para + 10;
    BBSDrawLine(write);
    SW_FREE(write)
    return 0;
}

NM_LONG InstBBSStart(unsigned char *para)
{
    FILE *fp = 0;
    NM_LONG offset = 0;
    unsigned short count = 0;
    unsigned short id = 0;
    unsigned char ret = 1;
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (!env)
        return 1;
    BBSInitData();
    env->running = NM_TRUE;
    count = NM_GETWORD(para);
    id = NM_GETWORD(para + 2);
    env->dc = (QPainter *)NM_GetDC(NM_GetWindow());
    env->memDC = (QPainter *)NM_CreateCompatibleDCEx(env->dc, 320, 240);
    env->tags = (T_BBSTags *)malloc(sizeof(T_BBSTags));
    memset(env->tags, 0, sizeof(T_BBSTags));
    env->tags->count = count;
    ret = NM_GetResourcePtr(4, id, &fp, &offset, &env->tags->len);
    if (ret || !env->tags->len) {
        free(env->tags);
        env->tags = 0;
        return 100;
    }
    env->tags->addrs = (unsigned char *)malloc(env->tags->len);
    memset(env->tags->addrs, 0, env->tags->len);
    NM_FileSeek(fp, offset, 0);
    if (NM_FileRead(env->tags->addrs, 1, env->tags->len, fp) < env->tags->len) {
        free(env->tags->addrs);
        env->tags->addrs = 0;
        free(env->tags);
        env->tags = 0;
        return 100;
    }
    return 0;
}

void BBSNoKeyDown()
{
    InstBBSEnd();
}

NM_LONG InstBBSEnd()
{
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (!env)
        return 1;
    SW_FREE(env->tags->addrs)
    SW_FREE(env->tags)
    NM_ReleaseDC(env->dc);
    NM_DeleteMemDC(env->memDC);
    env->leap = NM_FALSE;
    env->stop = NM_FALSE;
    env->busy = NM_FALSE;
    env->running = NM_FALSE;
    env->dc = 0;
    env->memDC = 0;
    env->sem = 0;
    return 0;
}

void NM_BBSTimerProc(void *arg)
{
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (env)
        NM_Semaphore_Release(env->sem, 1, 0);
}

void BBSQUIICKBACK()
{
    unsigned short cur = 0;
    NM_DWORD addr = 0;
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (env) {
        if (env->tags->cur) {
            cur = env->tags->cur - 1;
        } else {
            cur = 0;
        }
        addr = (NM_DWORD)env->tags->addrs[cur * 3 + 2] << 16;
        addr |= (NM_DWORD)env->tags->addrs[cur * 3 + 1] << 8;
        addr |= (NM_DWORD)env->tags->addrs[cur * 3];
        NM_SetCurCmdAddr(addr);
    }
}

void BBSQUIICKFOWORD()
{
    unsigned short cur = 0;
    NM_DWORD addr = 0;
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (env) {
        if (env->tags->cur < env->tags->count - 1) {
            cur = env->tags->cur + 1;
        } else {
            cur = env->tags->count - 1;
        }
        addr = (NM_DWORD)env->tags->addrs[cur * 3 + 2] << 16;
        addr |= (NM_DWORD)env->tags->addrs[cur * 3 + 1] << 8;
        addr |= (NM_DWORD)env->tags->addrs[cur * 3];
        NM_SetCurCmdAddr(addr);
    }
}

void BBSDrawLine(T_HandWriteStruct *write)
{
    unsigned char *data = 0;
    NM_DWORD i = 0;
    unsigned char dir = 0;
    NM_DWORD delay = 0;
    NM_DWORD high = 0;
    unsigned char step = 0;
    NM_TIMER timer = 0;
    NM_LONG pause = 0;
    NM_LONG now = 0;
    unsigned short j = 0;
    unsigned short k = 0;
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (env) {
        QWidget *hwnd = NM_GetWindow();
        T_MSG msg;
        memset(&msg, 0, sizeof(msg));
        data = write->data;
        NM_Semaphore_Create(&env->sem, 0, 100000);
        NM_Create_Timer(&timer, NM_BBSTimerProc, 0, 0, 0);
        j = 0;
        while (j < write->lineWidth) {
            k = 0;
            while (k < write->lineWidth) {
                NM_SetPixel(env->memDC, write->x + j, write->y + k, write->color);
                k++;
            }
            j++;
        }
        if (env->memDC)
            NM_BitBlt(env->memDC, 0, 0, 320, 240, env->dc, 0, 0, 0);
        env->leap = NM_FALSE;
        env->stop = NM_FALSE;
        while (i < write->len) {
            env->busy = NM_TRUE;
            if (env->leap)
                break;
            if (NM_GetEngineStatus() == 2) {
                if (!pause) {
                    pause = BBSGetTickCount();
                    NM_Reset_Timer(timer, NM_BBSTimerProc, 0, delay, 0);
                }
                NM_NeplayerProcess();
                continue;
            }
            if (pause) {
                now = BBSGetTickCount();
                env->tags->paused += now - pause;
                pause = 0;
            }
            if (env->stop) {
                BBSStopKeyDown();
                break;
            }
            step = data[i];
            dir = step & 0x7;
            delay = (NM_DWORD)(step & 0xf8) >> 3;
            high = delay;
            if (delay) {
                if (delay == 31) {
                    delay = data[i + 1];
                    delay = delay * 100;
                    i++;
                } else {
                    delay = delay * 10;
                }
            }
            write->x = write->x + s_asStep[dir][1];
            write->y = write->y + s_asStep[dir][0];
            j = 0;
            while (j < write->lineWidth) {
                k = 0;
                while (k < write->lineWidth) {
                    NM_SetPixel(env->memDC, write->x + j, write->y + k, write->color);
                    k++;
                }
                j++;
            }
            if (delay >= 26) {
                NM_Reset_Timer(timer, NM_BBSTimerProc, 0, delay, 1);
                NM_Semaphore_Get(env->sem);
            }
            if (!(i % (write->lineWidth * 5)) || write->len - i < write->lineWidth * 5 ||
                    high == 31) {
                if (env->memDC) {
                    NM_BitBlt(env->memDC, 0, 0, 320, 240, env->dc, 0, 0, 0);
                } else {
                    puts("---------------ptBGBackup->memdc == HDC_INVALID-------------");
                }
            }
            i++;
            NM_NeplayerProcess();
            T_MSG msg;
            memset(&msg, 0, sizeof(msg));
            msg.hwnd = hwnd;
            msg.message = SW_MSG_2153;
            NM_PutMessage(msg);
        }
        env->busy = NM_FALSE;
        env->stop = NM_FALSE;
        env->leap = NM_FALSE;
        NM_Delete_Timer(timer);
        NM_Semaphore_Close(env->sem);
    }
}
