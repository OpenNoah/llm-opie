/*
 * inst.cpp: the instructions as the engine calls them.
 */
#include <string.h>
#include "ctrl.h"

/* an instruction that is nothing but a call */
#define CTRL_INST(name, call) \
    NM_LONG NM_Inst##name(unsigned char *para) \
    { \
        return call; \
    }
/* one that checks its parameters */
#define CTRL_INST_CHECK(name, call) \
    NM_LONG NM_Inst##name(unsigned char *para) \
    { \
        if (!para) \
            return CTRL_FAIL; \
        return call; \
    }
/* one with a number in front: value is an expression */
#define CTRL_INST_NUMBER(name, value, func) \
    NM_LONG NM_Inst##name(unsigned char *para) \
    { \
        NM_DWORD n = 0; \
        if (!para) \
            return CTRL_FAIL; \
        n = value; \
        return func(n); \
    }

extern "C" {
NM_LONG NM_ConstructSubCtrl()
{
    return SC_Construct();
}

NM_LONG NM_DestructSubCtrl()
{
    return SC_Destruct();
}

void NM_OnMsg_SubCtrl(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    NM_OnMsg_ListMenu(hwnd, message, wParam, lParam);
    SC_OnMsg(hwnd, message, wParam, lParam);
}

NM_LONG NM_ConstructEBook()
{
    return EB_Construct();
}

NM_LONG NM_DestructEBook()
{
    return EB_Destruct();
}

NM_LONG NM_OnMsg_EBook(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    return EB_OnMsg(hwnd, message, wParam, lParam);
}

NM_LONG NM_InstDelay(unsigned char *para)
{
    NM_DWORD n = 0;

    if (!para)
        return CTRL_FAIL;
    n = NM_TIME_MS(para[0]);
    return SC_Delay(n);
}

CTRL_INST_NUMBER(Loop, para[0], SC_LoopTimes)
CTRL_INST_CHECK(LoopEnd, SC_LoopEnd())
CTRL_INST_CHECK(LoopBreak, SC_LoopBreak())

/* The keys, one byte each or fd fd fd for an area; then for each one the address to go to,
 * and for an area x, y, width and height of 12 bits */
NM_LONG NM_InstKeyProcess(unsigned char *para)
{
    NM_LONG count = 0;
    T_KeyProcessParam *params = 0;
    unsigned char status;
    NM_LONG i = 0;
    unsigned char *p = 0;
    NorCtrlData_info_Tag *env = NM_NOR_ENV();   /* not used */

    if (!para)
        return CTRL_FAIL;
    count = para[0];
    if (!count)
        return CTRL_SUCCESS;
    params = (T_KeyProcessParam *)NM_Malloc(count * sizeof(T_KeyProcessParam));
    if (!params)
        return CTRL_FAIL;
    p = para + 1;
    for (i = 0; i < count; i++) {
        if (para - p + count <= -1)
            break;
        if (para - p + count >= 2 && p[0] == 0xfd && p[1] == 0xfd && p[2] == 0xfd) {
            params[i].key = CTRL_AREA;
            p += 3;
        } else {
            params[i].key = *p;
            p++;
        }
    }
    count = i;
    for (i = 0; i < count; i++) {
        params[i].x = 0;
        params[i].y = 0;
        params[i].w = 0;
        params[i].h = 0;
        params[i].addr = NM_Get3ByteToDWord(p);
        p += 3;
        if (params[i].key == CTRL_AREA) {
            params[i].x = NM_GETWORD(p) & 0xfff;
            params[i].y = (NM_GETWORD(p + 1) >> 4) & 0xfff;
            params[i].w = NM_GETWORD(p + 3) & 0xfff;
            params[i].h = (NM_GETWORD(p + 4) >> 4) & 0xfff;
            p += 6;
        }
    }
    status = SC_KeyProcess(count, params);
    NM_SAFE_FREE(params)
    return CTRL_SUCCESS;
}

CTRL_INST_NUMBER(Goto, NM_Get3ByteToDWord(para), SC_Goto)
CTRL_INST_NUMBER(GroupLevel, para[0], SC_GroupLevel)
CTRL_INST_CHECK(GroupLevelEnd, SC_GroupLevelEnd())
CTRL_INST_NUMBER(CallSub, NM_Get3ByteToDWord(para), SC_CallSub)
CTRL_INST_CHECK(SubReturn, SC_SubEnd())

NM_LONG NM_InstMentryReturn(unsigned char *para)
{
    if (!para)
        return CTRL_FAIL;
    if (SC_ReturnListMenu() == CTRL_SUCCESS)
        return CTRL_SUCCESS;
    return PM_MentryEnd();
}

CTRL_INST(TextRead, RT_ReadText(para))
CTRL_INST(RPC_Start, RPC_Rpc(para))
CTRL_INST(RPC_End, RPC_RpcEnd(para))
CTRL_INST(RPCDefine, RPC_RpcDefine(para))
CTRL_INST(RPCDefine_End, RPC_RpcDefineEnd(para))
CTRL_INST(RPCPlaySound, RPC_RpcPlaySound(para))

/* coordinates of one byte become two, high byte first */
NM_LONG NM_InstRPCPlayMedia(unsigned char *para)
{
#ifdef __mips__
    unsigned char buf[14] = { 0 };
#else
    unsigned char buf[16] = { 0 };
#endif

    memcpy(buf, para, 4);
    buf[5] = para[4];
    buf[7] = para[5];
    buf[9] = para[6];
    buf[11] = para[7];
#ifdef NOAH_HOST_PORT
    memcpy(buf + 12, para + 8, 2);
    NM_PlayMediaForRPC(buf);
    return CTRL_SUCCESS;
#else
    memcpy(buf + 12, para + 8, 4);      /* vendor: 2 bytes too many */
    NM_PlayMediaForRPC(buf);
#ifndef __mips__
    return CTRL_SUCCESS;
#endif
#endif
}

CTRL_INST_CHECK(PopMenu, PM_PopMenu(para, (unsigned char *)"V0.99"))
CTRL_INST_CHECK(PopMenu100, PM_PopMenu(para, (unsigned char *)"V1.00"))

NM_LONG NM_InstRPCPlayMedia100(unsigned char *para)
{
    NM_PlayMediaForRPC(para);
#ifndef __mips__
    return CTRL_SUCCESS;
#endif
}

CTRL_INST(VNTPlay, VP_PlayVnt(para, NM_FALSE))
CTRL_INST(VNTPlayEx, VP_PlayVnt(para, NM_TRUE))
CTRL_INST(VNTPlayEx100, VP_PlayVnt(para, NM_TRUE))
CTRL_INST(ListMenu, SC_ListMenu(para))

NM_DWORD NM_GetNflashControlEnvSize()
{
    return sizeof(T_SubCtrlEnv);
}

NM_DWORD NM_GetEbookEnvSize()
{
    return sizeof(T_EBookEnv);
}

/* these do nothing */
CTRL_INST_CHECK(EndAll, CTRL_SUCCESS)
CTRL_INST_CHECK(MTReturn, CTRL_SUCCESS)
CTRL_INST_CHECK(SenseKeySet, CTRL_SUCCESS)
CTRL_INST_CHECK(TrackStart, CTRL_SUCCESS)
CTRL_INST_CHECK(TrackEnd, CTRL_SUCCESS)
}
