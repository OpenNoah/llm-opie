/*
 * env.cpp: the state of the player and its queue of messages.
 */
#include <string.h>

#include "engine.h"

T_NEPLAYERENGINE g_tNeplayerEngine;

unsigned short NM_GETWORD(const unsigned char *p)
{
    unsigned short w = 0;
    w = p[0];
    w += p[1] << 8;
    return w;
}

unsigned short NM_GETHLWORD(const unsigned char *p)
{
    unsigned short w = 0;
    w = (p[0] << 8) | p[1];
    return w;
}

NM_DWORD NM_Get3ByteToDWord(const unsigned char *p)
{
    NM_DWORD dw = 0;
    dw = p[0];
    dw += (NM_DWORD)p[1] << 8;
    dw += (NM_DWORD)p[2] << 16;
    return dw;
}

NM_DWORD NM_Get4ByteToDWord(const unsigned char *p)
{
    NM_DWORD dw = p[0];
    dw += (NM_DWORD)p[1] << 8;
    dw += (NM_DWORD)p[2] << 16;
    dw += (NM_DWORD)p[3] << 24;
    return dw;
}

QPainter *NM_GetNeplayerMemDC()
{
    return g_tNeplayerEngine.hMemDC;
}

void *NM_GetSubCtrlEnvPtr()
{
    return g_tNeplayerEngine.pSubCtrlEnv;
}

void *NM_GetBBSEnvPtr()
{
    return g_tNeplayerEngine.pBBSEnv;
}

void *NM_GetStudyWordEnvPtr()
{
    return g_tNeplayerEngine.pStudyWordEnv;
}

void *NM_GetEBookEnvPtr()
{
    return g_tNeplayerEngine.pEBookEnv;
}

void *NM_GetSubNorCtrlEnvPtr()
{
    return g_tNeplayerEngine.pNorCtrlEnv;
}

void *NM_GetNEPEnvPtr()
{
    return g_tNeplayerEngine.pNepExamEnv;
}

NM_LONG NM_GetCurCmdAddr(NM_DWORD *addr)
{
    *addr = g_tNeplayerEngine.ptEngine->dwCmdAddr;
    return NM_SUCCESS;
}

/* The length in the file, with the four bytes of the instruction and itself */
unsigned short GetCurCmdLen()
{
    return NM_GETWORD(g_tNeplayerEngine.ptEngine->pInstBuf + g_tNeplayerEngine.ptEngine->dwCmdAddr + 2);
}

/* vendor: the word at the end of the buffer is read before the place is checked, and
   an instruction of length 0 is never passed. */
NM_LONG NM_FindCmdAddr(unsigned short wCmd, NM_DWORD *addr)
{
    NM_DWORD dwAddr = 0;
    unsigned short wLen = 0;
    NM_DWORD dwCmd = 0;
    if (!addr)
        return NM_BAD_PARAM;
    dwAddr = g_tNeplayerEngine.ptEngine->dwCmdAddr;
    do {
        dwAddr += wLen;
#ifndef __mips__
        if (dwAddr + 4 > g_tNeplayerEngine.ptEngine->dwInstLen) {
            dwCmd = 0xffffffff;
            break;
        }
#endif
        dwCmd = NM_GETWORD(g_tNeplayerEngine.ptEngine->pInstBuf + dwAddr);
        wLen = NM_GETWORD(g_tNeplayerEngine.ptEngine->pInstBuf + dwAddr + 2);
#ifndef __mips__
        if (!wLen)
            break;
#endif
    } while (dwCmd != wCmd && dwAddr < g_tNeplayerEngine.ptEngine->dwInstLen);
    if (dwCmd == wCmd) {
        *addr = dwAddr;
        return NM_SUCCESS;
    }
    *addr = 0;
    return NM_BAD_PARAM;
}

NM_LONG NM_FindLoopEndAddr(NM_DWORD *addr)
{
    return NM_FindCmdAddr(0x011b, addr);
}

NM_LONG NM_FindExamEndAddr(NM_DWORD *addr)
{
    return NM_FindCmdAddr(0x1301, addr);
}

NM_LONG NM_FindRpcEndAddr(NM_DWORD *addr)
{
    return NM_FindCmdAddr(0x1501, addr);
}

NM_LONG NM_FindRpcDefineEndAddr(NM_DWORD *addr)
{
    return NM_FindCmdAddr(0x1503, addr);
}

NM_LONG NM_FindGroupLevelEndAddr(NM_DWORD *addr)
{
    return NM_FindCmdAddr(0x0121, addr);
}

NM_LONG NM_HwndRegist(QWidget *w)
{
    if (w) {
        g_tNeplayerEngine.hWnd = w;
        return 1;
    }
    return 0;
}

QWidget *NM_GetWindow()
{
    return g_tNeplayerEngine.hWnd;
}

NM_DWORD NM_GetVntPlayType()
{
    return g_tNeplayerEngine.dwVntType;
}

unsigned char NM_GetXORCode()
{
    return g_tNeplayerEngine.ptEngine->tHead.aucXor[0];
}

void NM_SetGroupLevel(NM_DWORD level)
{
    g_tNeplayerEngine.ptEngine->dwGroupLevel = level;
}

NM_DWORD NM_GetGroupLevel()
{
    return g_tNeplayerEngine.ptEngine->dwGroupLevel;
}

NM_DWORD NM_GetCurCmdBufLen()
{
    return NM_GETWORD(g_tNeplayerEngine.ptEngine->pInstBuf + g_tNeplayerEngine.ptEngine->dwCmdAddr + 2);
}

char *NM_GetFileName()
{
    return g_tNeplayerEngine.szFile;
}

FILE *NM_GetMp3IntHandle()
{
    return g_tNeplayerEngine.ptEngine->fpCurfile;
}

unsigned char NM_ConstructMsgQuene()
{
    unsigned char status = 0;
    status = NM_Semaphore_Create(&g_tNeplayerEngine.hMsgSem, 1, 1);
    g_tNeplayerEngine.pMsgHead = 0;
    g_tNeplayerEngine.pMsgTail = 0;
    return status;
}

unsigned char NM_DestructMsgQuene()
{
    unsigned char status = 0;
    T_MSG msg;
    while (NM_GetMessage(&msg) == NM_SUCCESS)
        ;
    status = NM_Semaphore_Close(g_tNeplayerEngine.hMsgSem);
    return status;
}

NM_LONG NM_PutMessage(T_MSG msg)
{
    T_MSGNODE *node = 0;
    node = (T_MSGNODE *)NM_Malloc(sizeof(T_MSGNODE));
    memset(node, 0, sizeof(T_MSGNODE));
    node->msg = msg;
    node->next = 0;
    NM_Semaphore_Get(g_tNeplayerEngine.hMsgSem);
    if (!g_tNeplayerEngine.pMsgHead) {
        g_tNeplayerEngine.pMsgHead = node;
        g_tNeplayerEngine.pMsgTail = node;
        g_tNeplayerEngine.pMsgHead->next = g_tNeplayerEngine.pMsgTail;  /* itself; the tail ends the list */
    } else {
        g_tNeplayerEngine.pMsgTail->next = node;
        g_tNeplayerEngine.pMsgTail = node;
    }
    NM_Semaphore_Release(g_tNeplayerEngine.hMsgSem, 1, 0);
    return NM_SUCCESS;
}

NM_LONG NM_PeekAndGetMsg(T_MSG *msg)
{
    T_MSG peeked;
    if (NM_PeekMessage(&peeked) == NM_SUCCESS) {
        if (msg->message == peeked.message && msg->wParam == peeked.wParam) {
            NM_GetMessage(msg);
            return NM_SUCCESS;
        }
    }
    return NM_BAD_PARAM;
}

/* vendor: the head is looked at before the semaphore is taken. */
NM_LONG NM_GetMessage(T_MSG *msg)
{
    T_MSGNODE *node = 0;
#ifdef NOAH_HOST_PORT
    noahGuiYield();
#endif
    if (!g_tNeplayerEngine.pMsgHead)
        return NM_NO_MESSAGE;
    NM_Semaphore_Get(g_tNeplayerEngine.hMsgSem);
    *msg = g_tNeplayerEngine.pMsgHead->msg;
    node = g_tNeplayerEngine.pMsgHead;
    if (g_tNeplayerEngine.pMsgHead == g_tNeplayerEngine.pMsgTail) {
        g_tNeplayerEngine.pMsgHead = 0;
        g_tNeplayerEngine.pMsgTail = 0;
    } else {
        g_tNeplayerEngine.pMsgHead = g_tNeplayerEngine.pMsgHead->next;
    }
    NM_SAFE_FREE(node);
    NM_Semaphore_Release(g_tNeplayerEngine.hMsgSem, 1, 0);
    return NM_SUCCESS;
}

NM_DWORD NM_FileRead(void *buf, NM_DWORD size, NM_DWORD n, FILE *fp)
{
    NM_DWORD unused = 0;
    NM_LONG pos = 0;
    unsigned char key = 0;
    NM_DWORD done = 0;
    NM_LONG status;
    if (!fp || !buf)
        return 1;               /* vendor: an error, but here a number of bytes */
    pos = ftell(fp);
    status = getXorValueForPlay(&key);
    if (!status) {
        printf("===lyx===NM_288_GetXOrCode return value is:%d\n", status);
        return 0;
    }
    fread(buf, size, n, fp);
    status = noah_decrypt(pos - g_tNeplayerEngine.dwOffset, size * n, (unsigned char *)buf, &done);
    if (!status) {
        printf("===lyx===noah_decrypt return value is:%d\n", status);
        return 0;
    }
    return done;
}

/* The next instruction is addr. */
NM_LONG NM_SetCurCmdAddr(NM_DWORD addr)
{
    if (addr >= g_tNeplayerEngine.ptEngine->dwInstLen)
        return NM_BAD_PARAM;
    g_tNeplayerEngine.ptEngine->dwCmdAddr = addr;
    g_tNeplayerEngine.ptEngine->wCmdLen = GetCurCmdLen();
    if (g_tNeplayerEngine.ptEngine->wCmdLen >= 0xff)
        printf("g_tNeplayerEngine.ptEngine->wCmdLen >= 0xff");
    g_tNeplayerEngine.ptEngine->ucLeap = 0xff;
    return NM_SUCCESS;
}

NM_LONG NM_GetNextCmdAddr(NM_DWORD *addr)
{
    NM_DWORD dwAddr = 0;
    if (!g_tNeplayerEngine.ptEngine->wCmdLen)
        printf("0 == g_tNeplayerEngine.ptEngine->wCmdLen");
    dwAddr += g_tNeplayerEngine.ptEngine->dwCmdAddr;
    dwAddr += g_tNeplayerEngine.ptEngine->wCmdLen;
    *addr = dwAddr;
    return NM_SUCCESS;
}

NM_LONG NM_GetSysGroupLevel(NM_DWORD *level)
{
    if (!level)
        return NM_BAD_PARAM;
    *level = g_tNeplayerEngine.ptEngine->dwGroupLevel;
    if (!*level)
        printf("Here group level maybe not initialed");
    return NM_SUCCESS;
}

NM_LONG NM_ConstructNeplayerMemDC()
{
    if (!g_tNeplayerEngine.hMemDC) {
        QWidget *w = NM_GetWindow();
        QPainter *dc = NM_GetDC(w);
        g_tNeplayerEngine.hMemDC = NM_CreateCompatibleDCEx(dc, NM_SCREEN_W, NM_SCREEN_H);
        NM_ReleaseDC(dc);
        if (!g_tNeplayerEngine.hMemDC)
            return 0;
    }
    NM_SetBrushColor(g_tNeplayerEngine.hMemDC, 0xffffff);
    NM_FillBox(g_tNeplayerEngine.hMemDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    return 1;
}

NM_LONG NM_PeekMessage(T_MSG *msg)
{
    NM_Semaphore_Get(g_tNeplayerEngine.hMsgSem);
    if (g_tNeplayerEngine.pMsgHead) {
        *msg = g_tNeplayerEngine.pMsgHead->msg;
        NM_Semaphore_Release(g_tNeplayerEngine.hMsgSem, 1, 0);
        return NM_SUCCESS;
    }
    NM_Semaphore_Release(g_tNeplayerEngine.hMsgSem, 1, 0);
    return NM_NO_MESSAGE;
}

NM_DWORD NM_GetEngineStatus()
{
#ifdef NOAH_HOST_PORT
    if (!noahGuiIsMain())
        noahGuiYield();         /* loops that wait for a change */
#endif
    unsigned char status = 0;
    if (!g_tNeplayerEngine.ptEngine)
        return NM_ENGINE_STOPPED;
    NM_Semaphore_Get(g_tNeplayerEngine.hStatusSem);
    status = g_tNeplayerEngine.ptEngine->ucStatus;
    NM_Semaphore_Release(g_tNeplayerEngine.hStatusSem, 1, 0);
    return status;
}

void NM_SetEngineStatus(unsigned char status)
{
    if (g_tNeplayerEngine.ptEngine) {
        NM_Semaphore_Get(g_tNeplayerEngine.hStatusSem);
        g_tNeplayerEngine.ptEngine->ucStatus = status;
        NM_Semaphore_Release(g_tNeplayerEngine.hStatusSem, 1, 0);
    }
}
