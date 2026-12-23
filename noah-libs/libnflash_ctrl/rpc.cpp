/*
 * rpc.cpp: dialogues in which the user speaks one of the roles ("RPC"). The movie
 * defines who speaks which sound; in place of the user's sounds the user is asked
 * for a recording, in a line at the bottom of the screen.
 */
#include <qobject.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>
#include "ctrl.h"
#include <qpe/noahrootfs.h>  /* NOAH_PATH_C: host builds */

#define RPC_RECORDS "/tmp/rpc_dub_"

#define RPC_CHECK \
    if (!rpc) \
        return CTRL_FAIL;

/* nothing to do unless the user is asked something */
#define RPC_CHECK_ASKED \
    if (!env->rpcMade || !env->rpcRunning) \
        return CTRL_SUCCESS;

/* mine: is this the user's sound in a mode that asks for it? */
#define RPC_CHECK_MINE(result) \
    if (rpc->curRole != rpc->role) \
        return result; \
    if (rpc->mode != RPC_ORIGINAL && rpc->mode != RPC_DUB && rpc->mode != RPC_IMITATE) \
        return result;

#define RPC_BAR_TO(from, fx, fy, to, tx, ty) \
    NM_BitBlt(from, fx, fy, rpc->bar.right - rpc->bar.left + 1, rpc->bar.bottom - rpc->bar.top + 1, to, tx, ty, 0);

/* choices side by side, the chosen one in red */
#define RPC_DRAW_CHOICES(n, sel) \
    for (i = 0; i < n; i++) { \
        if (sel == i) { \
            NM_SetBrushColor(dc, 0xff0000); \
            NM_FillBox(dc, rc[i].left, rc[i].top, rc[i].right - rc[i].left + 1, rc[i].bottom - rc[i].top + 1); \
        } \
        RPC_TEXT_COLORS \
        NM_DrawText(dc, (char *)text[i], -1, &rc[i], RPC_CENTER); \
    }
#define RPC_TEXT_COLORS \
    NM_SetTextColor(dc, 0); \
    NM_SetBkColor(dc, 0xffffff); \
    NM_SetBkMode(dc, 0);
#define RPC_CENTER 0x24         /* Qt's AlignCenter */

/* over when the sound is */
#define RPC_UPDATE_SOUND \
    if (RPC_IsSoundIdle(rpc)) { \
        rpc->state = RPC_IDLE; \
        rpc->busy = 0; \
        RPC_OnPlaySoundOk(rpc); \
        RPC_DrawScreen(rpc); \
    } else \
        rpc->timeNow = NM_GetTickCount();
#define RPC_START_CLOCK \
    rpc->state = RPC_RUNNING; \
    rpc->timeBase = 0; \
    rpc->timeStart = NM_GetTickCount(); \
    rpc->timeNow = NM_GetTickCount();
#define RPC_OPEN_RECORD(mode) \
    if (rpc->recordFp) \
        fclose(rpc->recordFp); \
    rpc->recordFp = fopen(NOAH_PATH_C((char *)rpc->record), mode);
/* a statement that fails: the sound cannot be played */
#define RPC_SOUND_FAILED(failed) \
    if (failed) { \
        rpc->state = RPC_ERROR; \
        return 10; \
    }
#define RPC_START_WAV \
    RPC_StopSound(rpc); \
    RPC_SOUND_FAILED(InitPlayWAV()) \
    setVolume(NM_GetVolume()); \
    NM_InitVolume(2); \
    rpc->wavOn = 1; \
    RPC_SOUND_FAILED(PlayWAVFile((char *)rpc->record))

NM_LONG RPC_Rpc(unsigned char *para)
{
    T_SubCtrlEnv *env = 0;
    T_Rpc *rpc = 0;
    NM_DWORD addr = 0;
    unsigned char status = 0;

    if (!para)
        return CTRL_FAIL;
    CTRL_ENV
    rpc = &env->rpc;
    NM_GetCurCmdAddr(&addr);
    if (!env->rpcMade || rpc->addr != addr) {
        status = RPC_CreateRpc(rpc, para);
        if (status)
            return status;
        rpc->addr = addr;
        env->rpcMade = 1;
    }
    NM_GetNextCmdAddr(&rpc->next);
    NM_FindRpcEndAddr(&rpc->end);
    rpc->step = RPC_STEP_NONE;
    rpc->busy = 0;
    rpc->curRole = 0;
    return CTRL_SUCCESS;
}

NM_LONG RPC_CreateRpc(T_Rpc *rpc, unsigned char *para)
{
    unsigned char status = 0;
    unsigned char *p = 0;
    QFont cur;
    QFont font;

    RPC_CHECK
    if (!para)
        return CTRL_FAIL;
    status = RPC_DestroyRpc(rpc);
    rpc->dc = NM_GetDC(NM_GetWindow());
    rpc->memDC = NM_CreateCompatibleDCEx(rpc->dc, NM_SCREEN_W, NM_SCREEN_H);
    if (!rpc->memDC)
        return CTRL_NO_MEMDC;
    cur = NM_GetCurFont(rpc->memDC);
    font = cur;
    NM_SetFontSize(&font, 16);
    rpc->logFont = NM_CreateLogFontIndirect(&font);
    NM_SelectFont(rpc->memDC, rpc->logFont);
    p = para;
    rpc->roles = *p++;
    rpc->role = *p++;
    rpc->mode = *p++;
    if (rpc->mode != RPC_ORIGINAL && rpc->mode != RPC_IMITATE && rpc->mode != RPC_DUB)
        rpc->mode = RPC_ORIGINAL;
    status = RPC_InitRpc(rpc);
    if (status)
        return status;
    return CTRL_SUCCESS;
}

NM_LONG RPC_InitRpc(T_Rpc *rpc)
{
    NM_LONG w = 0;
    NM_LONG h = 0;
    NM_LONG unused = 0;

    RPC_CHECK
    rpc->barH = NM_GetFontHeight(rpc->memDC);
    rpc->barH += 2;
    rpc->bar.left = 0;
    rpc->bar.right = NM_SCREEN_W - 1;
    rpc->bar.bottom = NM_SCREEN_H - 1;
    rpc->bar.top = rpc->bar.bottom - rpc->barH + 1;
    w = rpc->bar.right - rpc->bar.left + 1;
    h = rpc->bar.bottom - rpc->bar.top + 1;
    return CTRL_SUCCESS;
}

NM_LONG RPC_RpcEnd(unsigned char *para)
{
    T_SubCtrlEnv *env = 0;
    T_Rpc *rpc = 0;

    if (!para)
        return CTRL_FAIL;
    CTRL_ENV
    rpc = &env->rpc;
    if (!env->rpcMade)
        return CTRL_SUCCESS;
    rpc->step = RPC_STEP_END;
    rpc->busy = 0;
    rpc->curRole = 0;
    env->rpcRunning = 1;
    RPC_BackupScreen(rpc);
    RPC_DrawScreen(rpc);
    while (1) {
        T_MSG msg;
        CTRL_WAIT(env->rpcRunning)
        CTRL_IF_KEY(msg, CTRL_KEY_NO) {
            RPC_RpcEndOnNo(rpc);
            continue;
        }
        CTRL_IF_KEY(msg, CTRL_KEY_OK) {
            RPC_RpcEndOnOk(rpc);
            continue;
        }
        NM_NeplayerProcess();
    }
    RPC_RestoreScreen(rpc);
    RPC_StopSound(rpc);
    if (!env->rpcMade)
        RPC_DestroyRpc(rpc);
    return CTRL_SUCCESS;
}

NM_LONG RPC_DestroyRpc(T_Rpc *rpc)
{
    char cmd[256];

    RPC_CHECK
    if (rpc->memDC) {
        NM_DeleteMemDC(rpc->memDC);
        rpc->memDC = 0;
    }
    if (rpc->dc) {
        NM_ReleaseDC(rpc->dc);
        rpc->dc = 0;
    }
    if (rpc->logFont) {
        NM_DestroyLogFont(rpc->logFont);
        rpc->logFont = 0;
    }
    RPC_StopSound(rpc);
    if (rpc->recordFp) {
        fclose(rpc->recordFp);
        rpc->recordFp = 0;
    }
#ifdef NOAH_HOST_PORT
    noahRemoveTmp("rpc_dub_*.wav");
#else
    sprintf(cmd, "rm %s*.wav", RPC_RECORDS);
    system(cmd);
#endif
    memset(rpc, 0, sizeof(T_Rpc));
    return CTRL_SUCCESS;
}

NM_LONG RPC_RpcPlaySound(unsigned char *para)
{
    T_SubCtrlEnv *env = 0;
    T_Rpc *rpc = 0;
    unsigned char *p = 0;
    NM_LONG id = 0;
    NM_LONG foreground = 0;
    NM_LONG repeat;
    unsigned char status = 0;

    if (!para)
        return CTRL_FAIL;
    CTRL_ENV
    rpc = &env->rpc;
    RPC_GetCurCmdDubbingInfo(rpc);
    p = para;
    rpc->soundType = *p++;
    id = NM_GETWORD(p);
    p += 2;
    if (*p == 0)
        foreground = 1;
    else
        foreground = 0;
    p++;
    repeat = *p;
    rpc->mp3 = NM_GetMp3IntHandle();
    status = NM_GetResourcePtr(NM_RES_5, id, &rpc->fp, (NM_LONG *)&rpc->soundStart, &rpc->soundLen);
    if (status)
        return status;
    env->rpcRunning = 0;
    if (!foreground || RPC_IsExecOldSound(rpc)) {
        NM_PlaySoundForRPC(para);
        if (!env->rpcRunning)
            return CTRL_SUCCESS;
    }
    if (rpc->mode == RPC_PLAY_DUBBED) {
        status = RPC_PlayDubbing(rpc);
        if (status)
            return status;
    } else
        RPC_PlayMyselfSound(rpc);
    return CTRL_SUCCESS;
}

NM_LONG RPC_BackupScreen(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    rpc = &env->rpc;
    if (!env->rpcMade)
        return CTRL_SUCCESS;
    RPC_BAR_TO(rpc->dc, rpc->bar.left, rpc->bar.top, rpc->memDC, 0, 0)
    return CTRL_SUCCESS;
}

NM_LONG RPC_RestoreScreen(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    CTRL_ENV
    rpc = &env->rpc;
    if (!env->rpcMade)
        return CTRL_SUCCESS;
    RPC_BAR_TO(rpc->memDC, 0, 0, rpc->dc, rpc->bar.left, rpc->bar.top)
    return CTRL_SUCCESS;
}

NM_LONG RPC_OnMsg(QWidget *, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_SubCtrlEnv *env = 0;
    T_Rpc *rpc = 0;

    CTRL_ENV
    if (!env->rpcRunning && !env->menuMade)
        return CTRL_SUCCESS;
    rpc = &env->rpc;
    switch (message) {
    case NM_MSG_SETCURSOR:
        RPC_DrawScreen(rpc);
        break;
    case NM_MSG_KEYDOWN: {
        NM_LONG key = 0;
        key = wParam;
        RPC_OnKey(rpc, key);
        break;
    }
    case NM_MSG_LBUTTONDOWN: {
        NM_LONG x = 0;
        NM_LONG y = 0;
        x = CTRL_X(lParam);
        y = CTRL_Y(lParam);
        RPC_OnClick(rpc, x, y);
        break;
    }
    case NM_MSG_COMMAND: {
        NM_LONG cmd = (short)wParam;
        switch (cmd) {
        case NM_CMD_REPLAY_TAG:
        case NM_CMD_PREV_TAG:
        case NM_CMD_NEXT_TAG:
        case 1008:
        case NM_CMD_STOP:
            env->rpcRunning = 0;
            break;
        case NM_CMD_CONTINUE:
            break;
        case NM_CMD_PAUSE:
            if (rpc->step == RPC_STEP_SOUND && rpc->busy == 1) {
                rpc->busy = 0;
                RPC_OnPlaySoundOk(rpc);
                RPC_DrawScreen(rpc);
            }
            break;
        }
        break;
    }
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_RpcDefineOnNo(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    if (!rpc->busy) {
        env->rpcRunning = 0;
        NM_SetCurCmdAddr(rpc->end);
    } else {
        rpc->busy = 0;
        RPC_DrawScreen(rpc);
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_OnClick(T_Rpc *rpc, NM_LONG x, NM_LONG y)
{
    T_SubCtrlEnv *env = 0;
    unsigned char status = 0;

    RPC_CHECK
    CTRL_ENV
    RPC_CHECK_ASKED
    if (rpc->step == RPC_STEP_DEFINE)
        status = RPC_OnClickRpcDefine(rpc, x, y);
    else if (rpc->step == RPC_STEP_END)
        status = RPC_OnClickRpcEnd(rpc, x, y);
    else if (rpc->step == RPC_STEP_SOUND)
        status = RPC_OnClickRpcPlaySound(rpc, x, y);
    return status;
}

NM_LONG RPC_OnClickRpcDefine(T_Rpc *rpc, NM_LONG x, NM_LONG y)
{
    T_SubCtrlEnv *env = 0;
    NM_RECT rc[3];

    RPC_CHECK
    CTRL_ENV
    RPC_CHECK_ASKED
    if (rpc->chosen)
        return CTRL_SUCCESS;
    if (!rpc->busy) {
        RPC_DivRect(&rpc->bar, rc, 3);
        if (NM_PtInRect(&rc[0], x, y))
            rpc->mode = RPC_ORIGINAL;
        else if (NM_PtInRect(&rc[1], x, y))
            rpc->mode = RPC_IMITATE;
        else if (NM_PtInRect(&rc[2], x, y))
            rpc->mode = RPC_DUB;
        else
            return CTRL_SUCCESS;
        RPC_RpcDefineOnOk(rpc);
    } else {
        NM_LONG h = 0;
        NM_RECT left;
        NM_RECT right;
        h = rpc->bar.bottom - rpc->bar.top + 1;
        RPC_DivRect(&rpc->bar, rc, 2);
        left = right = rc[1];
        left.right = left.left + h - 1;
        right.left = right.right - h + 1;
        right.left -= 5;
        if (NM_PtInRect(&left, x, y))
            RPC_OnKey(rpc, CTRL_KEY_LEFT);
        else if (NM_PtInRect(&right, x, y))
            RPC_OnKey(rpc, CTRL_KEY_RIGHT);
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_OnKey(T_Rpc *rpc, NM_LONG key)
{
    T_SubCtrlEnv *env = 0;
    unsigned char status = 0;

    RPC_CHECK
    CTRL_ENV
    RPC_CHECK_ASKED
    if (rpc->step == RPC_STEP_DEFINE)
        status = RPC_OnKeyRpcDefine(rpc, key);
    else if (rpc->step == RPC_STEP_END)
        status = RPC_OnKeyRpcEnd(rpc, key);
    else if (rpc->step == RPC_STEP_SOUND)
        status = RPC_OnKeyRpcPlaySound(rpc, key);
    return status;
}

NM_LONG RPC_OnKeyRpcDefine(T_Rpc *rpc, NM_LONG key)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    RPC_CHECK_ASKED
    if (rpc->chosen)
        return CTRL_SUCCESS;
    if (key == CTRL_KEY_LEFT) {
        if (!rpc->busy) {
            rpc->mode--;
            if (rpc->mode < 0)
                rpc->mode = RPC_DUB;
            RPC_DrawScreen(rpc);
        } else {
            rpc->role--;
            if (rpc->role <= 0)
                rpc->role = rpc->roles;
            RPC_DrawScreen(rpc);
        }
    } else if (key == CTRL_KEY_RIGHT) {
        if (!rpc->busy) {
            rpc->mode++;
            if (rpc->mode > RPC_DUB)
                rpc->mode = RPC_ORIGINAL;
            RPC_DrawScreen(rpc);
        } else {
            rpc->role++;
            if (rpc->role > rpc->roles)
                rpc->role = 1;
            RPC_DrawScreen(rpc);
        }
    } else if (key == '1' || key == '2' || key == '3') {
        if (!rpc->busy) {
            if (key == '1')
                rpc->mode = RPC_ORIGINAL;
            else if (key == '2')
                rpc->mode = RPC_IMITATE;
            else
                rpc->mode = RPC_DUB;
            RPC_DrawScreen(rpc);
            RPC_RpcDefineOnOk(rpc);
        }
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_RpcDefineOnOk(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    if (!rpc->busy) {
        if (rpc->mode == RPC_ORIGINAL) {
            rpc->chosen = 1;
            env->rpcRunning = 0;
        } else {
            rpc->busy = 1;
            RPC_DrawScreen(rpc);
        }
    } else {
        rpc->chosen = 1;
        env->rpcRunning = 0;
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_OnKeyRpcEnd(T_Rpc *rpc, NM_LONG key)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    RPC_CHECK_ASKED
    if (key == CTRL_KEY_LEFT) {
        rpc->endSel--;
        if (rpc->endSel < 0)
            rpc->endSel = 1;
        RPC_DrawScreen(rpc);
    } else if (key == CTRL_KEY_RIGHT) {
        rpc->endSel++;
        if (rpc->endSel > 1)
            rpc->endSel = 0;
        RPC_DrawScreen(rpc);
    } else if (key == '1' || key == '2') {
        if (key == '1')
            rpc->endSel = 0;
        else
            rpc->endSel = 1;
        RPC_DrawScreen(rpc);
        RPC_RpcEndOnOk(rpc);
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_OnKeyRpcPlaySound(T_Rpc *rpc, NM_LONG key)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    RPC_CHECK_ASKED
    RPC_CHECK_MINE(CTRL_SUCCESS)
    if (key == CTRL_KEY_LEFT) {
        if (!rpc->busy) {
            rpc->soundSel--;
            if (rpc->soundSel < 0)
                rpc->soundSel = RPC_SOUND_GO_ON;
            RPC_DrawScreen(rpc);
        }
    } else if (key == CTRL_KEY_RIGHT) {
        if (!rpc->busy) {
            rpc->soundSel++;
            if (rpc->soundSel > RPC_SOUND_GO_ON)
                rpc->soundSel = RPC_SOUND_RECORD;
            RPC_DrawScreen(rpc);
        }
    } else if (key == '1' || key == '2' || key == '3' || key == '4') {
        if (!rpc->busy) {
            if (key == '1')
                rpc->soundSel = RPC_SOUND_RECORD;
            else if (key == '2')
                rpc->soundSel = RPC_SOUND_LISTEN;
            else if (key == '3')
                rpc->soundSel = RPC_SOUND_ORIGINAL;
            else
                rpc->soundSel = RPC_SOUND_GO_ON;
            RPC_RpcPlaySoundOnOk(rpc);
        }
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_OnClickRpcPlaySound(T_Rpc *rpc, NM_LONG x, NM_LONG y)
{
    T_SubCtrlEnv *env = 0;
    NM_RECT rc[4];

    RPC_CHECK
    CTRL_ENV
    RPC_CHECK_ASKED
    RPC_CHECK_MINE(CTRL_SUCCESS)
    if (!rpc->busy) {
        RPC_DivRect(&rpc->bar, rc, 4);
        if (NM_PtInRect(&rc[0], x, y))
            rpc->soundSel = RPC_SOUND_RECORD;
        else if (NM_PtInRect(&rc[1], x, y))
            rpc->soundSel = RPC_SOUND_LISTEN;
        else if (NM_PtInRect(&rc[2], x, y))
            rpc->soundSel = RPC_SOUND_ORIGINAL;
        else if (NM_PtInRect(&rc[3], x, y))
            rpc->soundSel = RPC_SOUND_GO_ON;
        else
            return CTRL_SUCCESS;
        RPC_RpcPlaySoundOnOk(rpc);
    } else {
        if (NM_PtInRect(&rpc->bar, x, y))
            RPC_RpcPlaySoundOnOk(rpc);
    }
    return CTRL_SUCCESS;
}

/* Begins what has been selected, or ends it if it runs. */
NM_LONG RPC_RpcPlaySoundOnOk(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    if (!rpc->busy) {
        if (rpc->soundSel == RPC_SOUND_RECORD || rpc->soundSel == RPC_SOUND_LISTEN
            || rpc->soundSel == RPC_SOUND_ORIGINAL) {
            rpc->busy = 1;
            RPC_OnPlaySound(rpc);
            RPC_DrawScreen(rpc);
        } else if (rpc->soundSel == RPC_SOUND_GO_ON)
            env->rpcRunning = 0;
    } else {
        rpc->busy = 0;
        RPC_OnPlaySoundOk(rpc);
        RPC_DrawScreen(rpc);
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_UpdatePlaySoundStatus(T_Rpc *rpc)
{
    RPC_CHECK
    if (rpc->state == RPC_RUNNING) {
        if (rpc->soundSel == RPC_SOUND_RECORD) {
            NM_LONG unused = 0;
            rpc->timeNow = NM_GetTickCount();
        } else if (rpc->soundSel == RPC_SOUND_LISTEN) {
            RPC_UPDATE_SOUND
        } else if (rpc->soundSel == RPC_SOUND_ORIGINAL) {
            if (rpc->soundType == 2) {
                RPC_UPDATE_SOUND
            } else if (rpc->soundType == 7) {
                RPC_UPDATE_SOUND
            }
        }
        RPC_DrawScreen(rpc);
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_DrawScreen(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;
    QPainter *dc = 0;
#ifdef __mips__
    QPainter *window = rpc->dc;         /* vendor: before the check of rpc */
#else
    QPainter *window = rpc ? rpc->dc : 0;
#endif
    unsigned char status = 0;

    RPC_CHECK
    CTRL_ENV
    RPC_CHECK_ASKED
    if (rpc->memDC)
        dc = rpc->memDC;
    else
        dc = window;
    NM_SetBrushColor(dc, 0xffff);
    NM_FillBox(dc, rpc->bar.left, rpc->bar.top, rpc->bar.right - rpc->bar.left + 1,
               rpc->bar.bottom - rpc->bar.top + 1);
    if (rpc->step == RPC_STEP_DEFINE)
        status = RPC_DrawRpcDefine(rpc, dc);
    else if (rpc->step == RPC_STEP_END)
        status = RPC_DrawRpcEnd(rpc, dc);
    else if (rpc->step == RPC_STEP_SOUND)
        status = RPC_DrawRpcPlaySound(rpc, dc);
    if (!status && dc != window)
        RPC_BAR_TO(dc, rpc->bar.left, rpc->bar.top, window, rpc->bar.left, rpc->bar.top)
    return CTRL_SUCCESS;
}

NM_LONG RPC_DrawRpcDefine(T_Rpc *rpc, QPainter *dc)
{
    NM_LONG i = 0;

    RPC_CHECK
    if (!dc)
        return CTRL_NO_DC;
    if (rpc->chosen)
        return CTRL_NO_ENTRY;
    if (!rpc->busy) {
        NM_RECT rc[3];
        unsigned char text[3][20];
        CTRL_TR(text[0], "1 original text")
        CTRL_TR(text[1], "2 imitate")
        CTRL_TR(text[2], "3 dub")
        RPC_DivRect(&rpc->bar, rc, 3);
        RPC_DRAW_CHOICES(3, rpc->mode)
    } else {
        unsigned char text[2][20];
        NM_RECT rc[2];
        CTRL_TR(text[0], "select role")
        sprintf((char *)text[1], "%d", rpc->role);
        RPC_DivRect(&rpc->bar, rc, 2);
        RPC_TEXT_COLORS
        NM_DrawText(dc, (char *)text[0], -1, &rc[0], RPC_CENTER);
        DrawArrow(dc, &rc[1], ARROW_LEFT);
        DrawArrow(dc, &rc[1], ARROW_RIGHT);
        NM_DrawText(dc, (char *)text[1], -1, &rc[1], RPC_CENTER);
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_DrawRpcEnd(T_Rpc *rpc, QPainter *dc)
{
    NM_LONG i = 0;
    NM_RECT rc[2];
    unsigned char text[2][20];

    RPC_CHECK
    if (!dc)
        return CTRL_NO_DC;
    CTRL_TR(text[0], "re exercise")
    CTRL_TR(text[1], "2 dub dialog")
    RPC_DivRect(&rpc->bar, rc, 2);
    RPC_DRAW_CHOICES(2, rpc->endSel)
    return CTRL_SUCCESS;
}

NM_LONG RPC_DrawRpcPlaySound(T_Rpc *rpc, QPainter *dc)
{
    NM_LONG i = 0;
    NM_RECT rc[4];
    unsigned char text[4][20];

    RPC_CHECK
    if (!dc)
        return CTRL_NO_DC;
    RPC_CHECK_MINE(CTRL_NO_ENTRY)
    if (!rpc->busy) {
        if (!rpc->recorded)
            CTRL_TR(text[0], "1 record")
        else
            CTRL_TR(text[0], "1 re record")
        CTRL_TR(text[1], "2 listen in")
        CTRL_TR(text[2], "3 original sound")
        CTRL_TR(text[3], "4 continue")
        RPC_DivRect(&rpc->bar, rc, 4);
        RPC_DRAW_CHOICES(4, rpc->soundSel)
    } else {
        unsigned char what[20];
        RPC_DivRect(&rpc->bar, rc, 3);
        RPC_TEXT_COLORS
        if (rpc->soundSel == RPC_SOUND_RECORD) {
            CTRL_TR(what, "recording...")
            NM_DrawText(dc, (char *)what, -1, &rc[0], RPC_CENTER);
        } else if (rpc->soundSel == RPC_SOUND_LISTEN) {
            CTRL_TR(what, "listen in...")
            NM_DrawText(dc, (char *)what, -1, &rc[0], RPC_CENTER);
        } else if (rpc->soundSel == RPC_SOUND_ORIGINAL) {
            CTRL_TR(what, "original sound")
            NM_DrawText(dc, (char *)what, -1, &rc[0], RPC_CENTER);
        }
        if (rpc->state == RPC_NO_FILE || rpc->state == RPC_ERROR) {
            NM_RECT r;
            unsigned char error[20] = { 0 };
            r = rc[1];
            r.right = rc[2].right;
            if (rpc->state == RPC_NO_FILE)
                CTRL_TR(error, "please record")
            else
                CTRL_TR(error, "audio error")
            NM_SetTextColor(dc, 0xff0000);
            NM_DrawText(dc, (char *)error, -1, &r, RPC_CENTER);
        } else {
            NM_DWORD t = 0;
            unsigned char seconds[20] = { 0 };
            t = rpc->timeBase + (rpc->timeNow - rpc->timeStart);
            t /= 10;
            sprintf((char *)seconds, "%.1f s", t / 10.0f);
            NM_DrawText(dc, (char *)seconds, -1, &rc[1], RPC_CENTER);
            unsigned char key[20] = { 0 };
            if (rpc->state == RPC_IDLE)
                CTRL_TR(key, "ok return")
            else if (rpc->state == RPC_RUNNING)
                CTRL_TR(key, "ok stop")
            NM_DrawText(dc, (char *)key, -1, &rc[2], RPC_CENTER);
        }
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_OnClickRpcEnd(T_Rpc *rpc, NM_LONG x, NM_LONG y)
{
    T_SubCtrlEnv *env = 0;
    NM_RECT rc[2];

    RPC_CHECK
    CTRL_ENV
    RPC_CHECK_ASKED
    RPC_DivRect(&rpc->bar, rc, 2);
    if (NM_PtInRect(&rc[0], x, y))
        rpc->endSel = 0;
    else if (NM_PtInRect(&rc[1], x, y))
        rpc->endSel = 1;
    else
        return CTRL_SUCCESS;
    RPC_RpcEndOnOk(rpc);
    return CTRL_SUCCESS;
}

NM_LONG RPC_OnPlaySound(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    if (rpc->soundSel == RPC_SOUND_RECORD) {
        rpc->busy = 1;
        RPC_GetCurCmdDubbingInfo(rpc);
        RPC_START_CLOCK
        RPC_OPEN_RECORD("w+")
        if (!rpc->recordFp) {
            rpc->state = RPC_NO_FILE;
            return CTRL_READ_ERROR;
        }
        RPC_StopSound(rpc);
        RPC_SOUND_FAILED(InitRecordWAV())
        rpc->recordOn = 1;
        RPC_SOUND_FAILED(RecordWAVFile((char *)rpc->record))
    } else if (rpc->soundSel == RPC_SOUND_LISTEN) {
        rpc->busy = 1;
        RPC_GetCurCmdDubbingInfo(rpc);
        RPC_START_CLOCK
        RPC_OPEN_RECORD("r")
        if (!rpc->recordFp) {
            rpc->state = RPC_NO_FILE;
            return CTRL_READ_ERROR;
        }
        RPC_START_WAV
    } else if (rpc->soundSel == RPC_SOUND_ORIGINAL) {
        rpc->busy = 1;
        RPC_START_CLOCK
        if (rpc->soundType == 2) {
            RPC_StopSound(rpc);
            RPC_SOUND_FAILED(InitMp3() == 0)
            mp3_set_volume(NM_GetVolume());
            NM_InitVolume(1);
            rpc->mp3On = 1;
            RPC_SOUND_FAILED(PlayMp3File(NM_GetFileName(), rpc->soundStart, rpc->soundLen, NM_GetXORCode()))
        } else if (rpc->soundType == 7) {
            RPC_START_WAV               /* vendor: the recording, not the original */
        }
    } else if (rpc->soundSel == RPC_SOUND_GO_ON)
        env->rpcRunning = 0;
    return CTRL_SUCCESS;
}

NM_LONG RPC_OnPlaySoundOk(T_Rpc *rpc)
{
    RPC_CHECK
    RPC_StopSound(rpc);
    if (rpc->soundSel == RPC_SOUND_RECORD || rpc->soundSel == RPC_SOUND_LISTEN) {
        if (rpc->recordFp) {
            fclose(rpc->recordFp);
            rpc->recordFp = 0;
        }
        RPC_GetCurCmdDubbingInfo(rpc);
    }
    return CTRL_SUCCESS;
}

/* The file for the sound at this instruction; is there one? */
NM_LONG RPC_GetCurCmdDubbingInfo(T_Rpc *rpc)
{
    FILE *fp = 0;

    RPC_CHECK
    NM_GetCurCmdAddr(&rpc->soundAddr);
    sprintf((char *)rpc->record, "%s%x.wav", RPC_RECORDS, rpc->soundAddr);
    if ((fp = NM_FileOpen((char *)rpc->record, "r")) == 0)
        rpc->recorded = 0;
    else {
        rpc->recorded = 1;
        rpc->recordLen = NM_GetFileLen(fp);
        NM_FileClose(fp);
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_PlayDubbing(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    rpc->step = RPC_STEP_DUBBING;
    rpc->busy = 0;
    RPC_OPEN_RECORD("r")
    if (!rpc->recordFp)
        return CTRL_READ_ERROR;
    RPC_StopSound(rpc);
    if (InitPlayWAV())
        return 10;
    setVolume(NM_GetVolume());
    NM_InitVolume(2);
    rpc->wavOn = 1;
    if (PlayWAVFile((char *)rpc->record))
        return 10;
    env->rpcRunning = 1;
    while (1) {
        CTRL_WAIT(env->rpcRunning)
        if (RPC_IsSoundIdle(rpc)) {
            env->rpcRunning = 0;
            continue;
        }
        NM_NeplayerProcess();
    }
    RPC_StopSound(rpc);
    return CTRL_SUCCESS;
}

NM_LONG RPC_StopSound(T_Rpc *rpc)
{
    RPC_CHECK
    if (rpc->mp3On) {
        NM_TerminataVolume();
        StopMp3();
        DestroyMp3();
        rpc->mp3On = 0;
    }
    if (rpc->wavOn) {
        NM_TerminataVolume();
        StopPlayWAV();
        DestroyPlayWAV();
        rpc->wavOn = 0;
    }
    if (rpc->recordOn) {
        StopRecordWAV();
        DestroyRecordWAV();
        rpc->recordOn = 0;
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_IsSoundIdle(T_Rpc *rpc)
{
    if (!rpc)
        return 0;
    if (rpc->mp3On) {
        if (IsMp3OnIdle())
            return 1;
    } else if (rpc->wavOn) {
        if (IsPlayWAVOnIdle())
            return 1;
    }
    return 0;
}

NM_LONG RPC_IsExecOldSound(T_Rpc *rpc)
{
    NM_LONG old = 0;
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    if (!env->rpcMade)
        old = 1;
    else if (rpc->curRole != rpc->role)
        old = 1;
    else if (rpc->mode == RPC_ORIGINAL)
        old = 1;
    else if (rpc->mode == RPC_PLAY_DUBBED) {
        if (!rpc->recorded)
            old = 1;
    } else if (rpc->mode == RPC_IMITATE) {
        old = 1;
        env->rpcRunning = 1;            /* the user's turn afterwards */
    }
    if (!old) {
        NM_DWORD addr = 0;
        NM_GetCurCmdAddr(&addr);
        if (addr <= rpc->addr || addr >= rpc->end)
            old = 1;
    }
    return old;
}

NM_LONG RPC_RpcEndOnOk(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    env->rpcRunning = 0;
    if (rpc->endSel == 1) {
        rpc->mode = RPC_PLAY_DUBBED;
        NM_SetCurCmdAddr(rpc->next);
    } else {
        rpc->chosen = 0;
        rpc->mode = RPC_ORIGINAL;
        NM_SetCurCmdAddr(rpc->addr);
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_RpcPlaySoundOnNo(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    if (!rpc->busy) {
        env->rpcRunning = 0;
        NM_SetCurCmdAddr(rpc->end);
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_RpcEndOnNo(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    env->rpcRunning = 0;
    env->rpcMade = 0;
    return CTRL_SUCCESS;
}

NM_LONG RPC_RpcDefineEnd(unsigned char *para)
{
    T_SubCtrlEnv *env = 0;
    T_Rpc *rpc = 0;

    if (!para)
        return CTRL_FAIL;
    CTRL_ENV
    rpc = &env->rpc;
    if (!env->rpcMade)
        return CTRL_SUCCESS;
    rpc->step = RPC_STEP_DEFINE_END;
    rpc->curRole = 0;
    return CTRL_SUCCESS;
}

NM_LONG RPC_DivRect(const NM_RECT *r, NM_RECT *parts, NM_LONG n)
{
    NM_LONG w = 0;

    if (!r)
        return CTRL_FAIL;
    if (!parts)
        return CTRL_FAIL;
    if (n != 1 && n != 2 && n != 3 && n != 4)
        return CTRL_BAD_INDEX;
    w = (r->right - r->left + 1) / n;
    if (n == 1)
        parts[0] = *r;
    else if (n == 2) {
        parts[0] = parts[1] = *r;
        parts[0].right = parts[0].left + w - 1;
        parts[1].left = parts[0].right + 1;
    } else if (n == 3) {
        parts[0] = parts[1] = parts[2] = *r;
        parts[0].right = parts[0].left + w - 1;
        parts[2].left = parts[2].right - w + 1;
        parts[1].left = parts[0].right + 1;
        parts[1].right = parts[2].left - 1;
    } else if (n == 4) {
        parts[0] = parts[1] = parts[2] = parts[3] = *r;
        parts[0].right = parts[0].left + w - 1;
        parts[3].left = parts[3].right - w + 1;
        parts[1].left = parts[0].right + 1;
        parts[1].right = parts[1].left + w - 1;
        parts[2].right = parts[3].left - 1;
        parts[2].left = parts[1].right + 1;
    }
    return CTRL_SUCCESS;
}

NM_LONG RPC_RpcDefine(unsigned char *para)
{
    T_SubCtrlEnv *env = 0;
    T_Rpc *rpc = 0;
    NM_LONG role = 0;

    if (!para)
        return CTRL_FAIL;
    CTRL_ENV
    rpc = &env->rpc;
    if (!env->rpcMade)
        return CTRL_SUCCESS;
    role = para[0];
    rpc->step = RPC_STEP_DEFINE;
    rpc->curRole = role;
    if (rpc->chosen)
        return CTRL_SUCCESS;
    if (rpc->mode == RPC_PLAY_DUBBED)
        return CTRL_SUCCESS;
    env->rpcRunning = 1;
    rpc->busy = 0;
    RPC_BackupScreen(rpc);
    RPC_DrawScreen(rpc);
    while (1) {
        T_MSG msg;
        CTRL_WAIT(env->rpcRunning)
        CTRL_IF_KEY(msg, CTRL_KEY_NO) {
            RPC_RpcDefineOnNo(rpc);
            continue;
        }
        CTRL_IF_KEY(msg, CTRL_KEY_OK) {
            RPC_RpcDefineOnOk(rpc);
            continue;
        }
        NM_NeplayerProcess();
    }
    RPC_RestoreScreen(rpc);
    return CTRL_SUCCESS;
}

/* The user's sound: record, listen, the original or go on. */
NM_LONG RPC_PlayMyselfSound(T_Rpc *rpc)
{
    T_SubCtrlEnv *env = 0;

    RPC_CHECK
    CTRL_ENV
    rpc->step = RPC_STEP_SOUND;
    rpc->busy = 0;
    env->rpcRunning = 1;
    RPC_BackupScreen(rpc);
    RPC_DrawScreen(rpc);
    while (1) {
        T_MSG msg;
        CTRL_WAIT(env->rpcRunning)
        if (rpc->busy == 1)
            RPC_UpdatePlaySoundStatus(rpc);
        if (!rpc->busy) {
            CTRL_IF_KEY(msg, CTRL_KEY_NO) {
                RPC_RpcPlaySoundOnNo(rpc);
                continue;
            }
            CTRL_IF_KEY(msg, CTRL_KEY_OK) {
                RPC_RpcPlaySoundOnOk(rpc);
                continue;
            }
        } else {
            CTRL_IF_KEY(msg, CTRL_KEY_OK) {
                NM_GetMessage(&msg);
                RPC_RpcPlaySoundOnOk(rpc);
                continue;
            }
        }
        NM_NeplayerProcess();
    }
    RPC_RestoreScreen(rpc);
    RPC_StopSound(rpc);
    return CTRL_SUCCESS;
}

