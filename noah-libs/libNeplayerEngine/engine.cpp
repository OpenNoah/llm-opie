/*
 * engine.cpp: opening a movie, and the thread that plays it.
 */
#include <qobject.h>
#include <qstring.h>
#include <qtextcodec.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

#include "engine.h"
#include "md5.h"
#include <qpe/noahrootfs.h>  /* NOAH_PATH_C: host builds */

/* The start of the three functions for tags: reads the table of tags, 3-byte offsets in
   the file, to pTagBuf. vendor: it is measured against the place of the instructions;
   in "V1.00" movies the entries have four bytes but are read as three. */
#define NM_READ_TAGS() \
    unsigned char *pTagBuf = 0; \
    unsigned char *p = 0; \
    NM_DWORD dwTagBufLen = 0; \
    FILE *fp = 0; \
    NM_LONG nTmp = 0; \
    NM_DWORD dwNone = NM_IS_V1() ? 0xffffffff : 0xffffff; \
    NM_DWORD dwAddr; \
    if (!g_tNeplayerEngine.ptEngine->fpCurfile) \
        printf("NULL == g_tNeplayerEngine.ptEngine->fpCurfile"); \
    fp = g_tNeplayerEngine.ptEngine->fpCurfile; \
    if (g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[0] != dwNone) \
        dwTagBufLen = g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[0] - \
                      g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldTag; \
    else if (g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[1] != dwNone) \
        dwTagBufLen = g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[1] - \
                      g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldTag; \
    else if (g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[2] != dwNone) \
        dwTagBufLen = g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[2] - \
                      g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldTag; \
    else if (g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst != dwNone) \
        dwTagBufLen = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst - \
                      g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldTag; \
    else \
        printf("Taglength cal error\n"); \
    nTmp = g_tNeplayerEngine.dwLength; \
    if (nTmp != -1) { \
        if (dwTagBufLen > nTmp - g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst) { \
            printf("(dwTagBufLen > nTmp - g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst)"); \
            return 0xffffffff; \
        } \
        pTagBuf = (unsigned char *)NM_Malloc(dwTagBufLen + 1); \
        memset(pTagBuf, 0, dwTagBufLen + 1); \
        nTmp = NM_FileSeek(fp, g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldTag + g_tNeplayerEngine.dwOffset, \
                           SEEK_SET); \
        nTmp = NM_FileRead(pTagBuf, 1, dwTagBufLen, fp); \
        if (nTmp != dwTagBufLen) { \
            printf("nTmp != dwTagBufLen"); \
            NM_SAFE_FREE(pTagBuf); \
            return 0xffffffff; \
        } \
    } else { \
        return 0xffffffff; \
    }

/* The length of the instructions: up to the first resources, or the end. */
#define NM_INST_LEN(none) \
    if (g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[0] != none) \
        dwInstBufLen = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[0] - \
                       g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst; \
    else if (g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[1] != none) \
        dwInstBufLen = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[1] - \
                       g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst; \
    else if (g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[2] != none) \
        dwInstBufLen = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[2] - \
                       g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst; \
    else if (g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[3] != none) \
        dwInstBufLen = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[3] - \
                       g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst; \
    else if (g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[4] != none) \
        dwInstBufLen = g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[4] - \
                       g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst; \
    else \
        dwInstBufLen = g_tNeplayerEngine.dwLength - g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst;

static NM_LONG DefMsgProc(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam);

NM_TASK NM_GetEngineTask()
{
    return g_tNeplayerEngine.hTask;
}

void NM_InitVolume(NM_LONG handle)
{
    g_tNeplayerEngine.ptEngine->nVolumeHandle = handle;
}

void NM_TerminataVolume()
{
    g_tNeplayerEngine.ptEngine->nVolumeHandle = 0;
}

NM_LONG NM_SetVolume(NM_LONG volume)
{
    NM_LONG ok = 1;
    return ok;
}

NM_LONG NM_GetVolume()
{
    if (!g_tNeplayerEngine.ptEngine)
        return 76;
    return g_tNeplayerEngine.ptEngine->nVolume;
}

NM_LONG NM_EngineConstruct()
{
    NM_LONG ok = 1;
    NM_DWORD size = 0;
    const char *sn;
    do {
        size = NM_GetEbookEnvSize();
        g_tNeplayerEngine.pEBookEnv = NM_Malloc(size);
        if (!g_tNeplayerEngine.pEBookEnv) {
            ok = 0;
            break;
        }
        memset(g_tNeplayerEngine.pEBookEnv, 0, size);
        size = NM_GetNepExamEnvSize();
        g_tNeplayerEngine.pNepExamEnv = NM_Malloc(size);
        if (!g_tNeplayerEngine.pNepExamEnv) {
            ok = 0;
            break;
        }
        memset(g_tNeplayerEngine.pNepExamEnv, 0, size);
        size = NM_GetStudyWordsEnvSize();
        g_tNeplayerEngine.pStudyWordEnv = NM_Malloc(size);
        if (!g_tNeplayerEngine.pStudyWordEnv) {
            ok = 0;
            break;
        }
        memset(g_tNeplayerEngine.pStudyWordEnv, 0, size);
        size = NM_GetBBSEnvSize();
        g_tNeplayerEngine.pBBSEnv = NM_Malloc(size);
        if (!g_tNeplayerEngine.pBBSEnv) {
            ok = 0;
            break;
        }
        memset(g_tNeplayerEngine.pBBSEnv, 0, size);
        size = NM_GetNflashControlEnvSize();
        g_tNeplayerEngine.pSubCtrlEnv = NM_Malloc(size);
        if (!g_tNeplayerEngine.pSubCtrlEnv) {
            ok = 0;
            break;
        }
        memset(g_tNeplayerEngine.pSubCtrlEnv, 0, size);
        size = NM_GetNorNflashControlEnvSize();
        g_tNeplayerEngine.pNorCtrlEnv = NM_Malloc(size);
        if (!g_tNeplayerEngine.pNorCtrlEnv) {
            ok = 0;
            break;
        }
        memset(g_tNeplayerEngine.pNorCtrlEnv, 0, size);
        g_tNeplayerEngine.hTask = 0;
        size = sizeof(T_ENGINE);
        g_tNeplayerEngine.ptEngine = (T_ENGINE *)NM_Malloc(size);
        if (!g_tNeplayerEngine.ptEngine) {
            ok = 0;
            break;
        }
        memset(g_tNeplayerEngine.ptEngine, 0, size);
        g_tNeplayerEngine.ptEngine->nVolume = 75;
        /* The device the movies are for: always the same one */
        sn = "500106110001203";
        HashDevice("OKWAP", "i885", sn, g_tNeplayerEngine.ptEngine->aucHash);
        if (NM_ConstructMsgQuene() != NM_SUCCESS) {
            ok = 0;
            break;
        }
        if (NM_Semaphore_Create(&g_tNeplayerEngine.hStatusSem, 1, 1) != NM_SUCCESS) {
            ok = 0;
            break;
        }
    } while (0);
    if (!ok) {
        /* vendor: pBBSEnv is left */
        NM_Semaphore_Close(g_tNeplayerEngine.hStatusSem);
        NM_DestructMsgQuene();
        NM_SAFE_FREE(g_tNeplayerEngine.ptEngine);
        NM_SAFE_FREE(g_tNeplayerEngine.pNorCtrlEnv);
        NM_SAFE_FREE(g_tNeplayerEngine.pSubCtrlEnv);
        NM_SAFE_FREE(g_tNeplayerEngine.pStudyWordEnv);
        NM_SAFE_FREE(g_tNeplayerEngine.pNepExamEnv);
        NM_SAFE_FREE(g_tNeplayerEngine.pEBookEnv);
        if (g_tNeplayerEngine.hMemDC) {
            NM_DeleteMemDC(g_tNeplayerEngine.hMemDC);
            g_tNeplayerEngine.hMemDC = 0;
        }
        return 0;
    }
    return 1;
}

NM_LONG NM_EngineDestruct()
{
    NM_Semaphore_Close(g_tNeplayerEngine.hStatusSem);
    NM_DestructMsgQuene();
    NM_SAFE_FREE(g_tNeplayerEngine.ptEngine);
    NM_SAFE_FREE(g_tNeplayerEngine.pNorCtrlEnv);
    NM_SAFE_FREE(g_tNeplayerEngine.pSubCtrlEnv);
    NM_SAFE_FREE(g_tNeplayerEngine.pBBSEnv);
    NM_SAFE_FREE(g_tNeplayerEngine.pStudyWordEnv);
    NM_SAFE_FREE(g_tNeplayerEngine.pNepExamEnv);
    NM_SAFE_FREE(g_tNeplayerEngine.pEBookEnv);
    if (g_tNeplayerEngine.hMemDC) {
        NM_DeleteMemDC(g_tNeplayerEngine.hMemDC);
        g_tNeplayerEngine.hMemDC = 0;
    }
    return 1;
}

/* fread() for the protection */
NOAH_FREAD_RESULT NoahFread(NM_DWORD pos, unsigned char *buf, NM_DWORD len, NM_DWORD *done, void *arg)
{
    NM_FileSeek((FILE *)arg, g_tNeplayerEngine.dwOffset + pos, SEEK_SET);
    *done = fread(buf, 1, len, (FILE *)arg);
#ifdef NOAH_HOST_PORT
    return *done != 0;
#endif
}

NM_LONG NM_Play(const unsigned char *file, NM_DWORD offset, NM_DWORD length, NM_DWORD type)
{
    unsigned char status = 0xff;
    status = NM_GetEngineStatus();
    switch (status) {
    case NM_ENGINE_STOPPED:
        if (!file) {
            if (g_tNeplayerEngine.ptEngine && g_tNeplayerEngine.ptEngine->fpCurfile) {
                NM_SetEngineStatus(NM_ENGINE_PLAYING);
                NM_Task_Create(&g_tNeplayerEngine.hTask, 0, NM_PlayNeplayer, 0, 0, 1);
                return NM_SUCCESS;
            }
        } else {
            NM_KeJianUnInit();
            if (NM_KeJianInit(file, offset, length, type) == 1) {
                NM_SetEngineStatus(NM_ENGINE_PLAYING);
                return NM_Task_Create(&g_tNeplayerEngine.hTask, 0, NM_PlayNeplayer, 0, 0, 1);
            }
            return NM_FAIL;
        }
        break;
    /* vendor: the file is changed under the thread that still plays the old one */
    case NM_ENGINE_PLAYING:
        if (file) {
            NM_KeJianUnInit();
            if (NM_KeJianInit(file, offset, length, type) == 1) {
                NM_SetEngineStatus(NM_ENGINE_STOPPED);
                T_MSG msg;
                memset(&msg, 0, sizeof(msg));
                msg.hwnd = NM_GetWindow();
                msg.message = NM_MSG_COMMAND;
                msg.wParam = NM_CMD_STOP;
                NM_PutMessage(msg);
            } else {
                return NM_FAIL;
            }
        }
        break;
    case NM_ENGINE_PAUSED:
        if (file) {
            NM_KeJianUnInit();
            if (NM_KeJianInit(file, offset, length, type) == 1) {
                NM_SetEngineStatus(NM_ENGINE_STOPPED);
                T_MSG msg;
                memset(&msg, 0, sizeof(msg));
                msg.hwnd = NM_GetWindow();
                msg.message = NM_MSG_COMMAND;
                msg.wParam = NM_CMD_STOP;
                NM_PutMessage(msg);
            } else {
                return NM_FAIL;
            }
        }
        break;
    case NM_ENGINE_READY:
        if (!file) {
            return NM_BAD_PARAM;
        } else {
            NM_SetEngineStatus(NM_ENGINE_READY);
            T_MSG msg;
            memset(&msg, 0, sizeof(msg));
            msg.hwnd = NM_GetWindow();
            msg.message = NM_MSG_COMMAND;
            msg.wParam = NM_CMD_STOP;
            NM_PutMessage(msg);
            NM_KeJianUnInit();
            if (NM_KeJianInit(file, offset, length, type) != 1)
                return NM_FAIL;
        }
        break;
    case NM_ENGINE_END:
        if (!file) {
            if (g_tNeplayerEngine.ptEngine && g_tNeplayerEngine.ptEngine->fpCurfile) {
                NM_SetEngineStatus(NM_ENGINE_PLAYING);
                NM_Task_Create(&g_tNeplayerEngine.hTask, 0, NM_PlayNeplayer, 0, 0, 1);
                return NM_SUCCESS;
            }
        } else {
            NM_KeJianUnInit();
            if (NM_KeJianInit(file, offset, length, type) == 1) {
                NM_SetEngineStatus(NM_ENGINE_PLAYING);
                return NM_Task_Create(&g_tNeplayerEngine.hTask, 0, NM_PlayNeplayer, 0, 0, 1);
            }
            return NM_FAIL;
        }
        break;
    }
    return NM_SUCCESS;
}

/* Opens a movie. 0: failure */
NM_LONG NM_KeJianInit(const unsigned char *file, NM_DWORD offset, NM_DWORD length, NM_DWORD type)
{
    NM_LONG dwStatus = 0;
    if (!file)
        return 0;
    strcpy(g_tNeplayerEngine.szFile, (const char *)file);
    g_tNeplayerEngine.dwOffset = offset;
    g_tNeplayerEngine.dwLength = length;
    g_tNeplayerEngine.dwVntType = type;
    g_tNeplayerEngine.ptEngine->fpCurfile = NM_FileOpen((const char *)file, "rb");
    g_tNeplayerEngine.ptEngine->fd = open(NOAH_PATH_C((const char *)file), O_RDONLY);
    if (!g_tNeplayerEngine.ptEngine->fpCurfile || g_tNeplayerEngine.ptEngine->fd == -1)
        return 0;
    if (!g_tNeplayerEngine.dwLength) {
        g_tNeplayerEngine.dwOffset = 0;
        g_tNeplayerEngine.dwLength = NM_GetFileLen(g_tNeplayerEngine.ptEngine->fpCurfile);
    }
    dwStatus = createNePlay(NoahFread, g_tNeplayerEngine.dwLength, g_tNeplayerEngine.ptEngine->aucHash,
                            g_tNeplayerEngine.ptEngine->fpCurfile);
    if (dwStatus != 1) {
        printf("NM_288_PidAndIsFreeOfPay NM_SUCCESS != dwStatus\n");
        unsigned char text[100] = { 0 };
        if (dwStatus == 4)
            qstrcpy((char *)text, QTextCodec::codecForName("gbk")->fromUnicode(
                              QObject::tr("File Error\n\xa3\xacPlease Download!")));    /* GBK comma */
        else
            qstrcpy((char *)text, QTextCodec::codecForName("gbk")->fromUnicode(QObject::tr("File Error!")));
        NM_NotifyDialogBox(NM_GetWindow(), (char *)text, NM_MB_OK | 0x2000, 100);
        return 0;
    }
    return 1;
}

NM_U32 NM_PlayNeplayer(void *arg)
{
    NM_NeplayerMain(0, 0);
    return 0;
}

/* Plays the movie that NM_KeJianInit() has opened. */
void NM_NeplayerMain(NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned char ucStatus = 0;
    unsigned short wCmd = 0;
    unsigned char *pInst = 0;
    T_INST inst;
    unsigned char text[100];
    memset(text, 0, sizeof(text));
    memset(&inst, 0, sizeof(inst));
    qstrcpy((char *)text, QTextCodec::codecForName("gbk")->fromUnicode(QObject::tr("Opening...")));
    usleep(200000);
    NM_Prompt(text, 1);
    ucStatus = NM_InitNeplayer();
    if (ucStatus) {
        memset(text, 0, sizeof(text));
        qstrcpy((char *)text, QTextCodec::codecForName("gbk")->fromUnicode(QObject::tr("File Error!")));
        NM_Prompt(text, 1);
        sleep(1);
        NM_SetEngineStatus(NM_ENGINE_STOPPED);
    } else {
        ucStatus = InitInstBuf();
        if (ucStatus) {
            /* vendor: the file stays open and hTask set */
            NM_SetEngineStatus(NM_ENGINE_STOPPED);
            printf("NM_SUCCESS != ucStatus\n");
            return;
        }
        pInst = g_tNeplayerEngine.ptEngine->pInstBuf;
        NM_ClearScreen();
        while (g_tNeplayerEngine.ptEngine->ucStatus) {
            NM_NeplayerProcess();
            if (NM_GetEngineStatus() == NM_ENGINE_READY || NM_GetEngineStatus() == NM_ENGINE_END)
                break;
            if (NM_GetEngineStatus() == NM_ENGINE_STOPPED)
                break;
            wCmd = NM_GETWORD(pInst + g_tNeplayerEngine.ptEngine->dwCmdAddr);
            if (wCmd == 0x011c) {
                NM_SetEngineStatus(NM_ENGINE_END);
                break;
            }
            ucStatus = NM_InstFunc(wCmd, &inst);
            if (ucStatus) {
                /* not an instruction: four bytes on */
                printf("NM_SUCCESS != ucStatus\n");
                g_tNeplayerEngine.ptEngine->dwCmdAddr += 4;
                if (g_tNeplayerEngine.ptEngine->dwCmdAddr < g_tNeplayerEngine.ptEngine->dwInstLen)
                    continue;
                NM_SetEngineStatus(NM_ENGINE_END);
                break;
            }
            if (inst.wLen == 0xff)
                g_tNeplayerEngine.ptEngine->wCmdLen =
                    NM_GETWORD(pInst + g_tNeplayerEngine.ptEngine->dwCmdAddr + 2);
            else
                g_tNeplayerEngine.ptEngine->wCmdLen = inst.wLen;
            if (NM_Leap_Addr(g_tNeplayerEngine.ptEngine->dwCmdAddr) != NM_SUCCESS) {
                if (g_tNeplayerEngine.ptEngine->ucLeap == 0xff)
                    g_tNeplayerEngine.ptEngine->ucLeap = 0;
            } else {
                ucStatus = inst.pfn(pInst + g_tNeplayerEngine.ptEngine->dwCmdAddr + 4);
                if (ucStatus)
#if defined(__LP64__) || defined(_WIN64) // RE: a whole pointer
                    printf("=======exec command 0x%x para=%p error=%d in NM_NeplayerMain()\n", wCmd,
                           pInst + g_tNeplayerEngine.ptEngine->dwCmdAddr + 4, ucStatus);
#else
                    printf("=======exec command 0x%x para=0x%x error=%d in NM_NeplayerMain()\n", wCmd,
                           pInst + g_tNeplayerEngine.ptEngine->dwCmdAddr + 4, ucStatus);
#endif
                if (g_tNeplayerEngine.ptEngine->ucLeap == 0xff) {
                    g_tNeplayerEngine.ptEngine->ucLeap = 0;
                } else {
                    g_tNeplayerEngine.ptEngine->dwCmdAddr += g_tNeplayerEngine.ptEngine->wCmdLen;
                    wCmd = NM_GETWORD(pInst + g_tNeplayerEngine.ptEngine->dwCmdAddr);
                    g_tNeplayerEngine.ptEngine->wCmdLen =
                        NM_GETWORD(pInst + g_tNeplayerEngine.ptEngine->dwCmdAddr + 2);
                }
            }
            if (g_tNeplayerEngine.ptEngine->dwCmdAddr >= g_tNeplayerEngine.ptEngine->dwInstLen - 1)
                break;
        }
    }
    UnInitInstBuf();
    NM_UnInitNeplayer();
    NM_KeJianUnInit();
    g_tNeplayerEngine.hTask = 0;
    NM_SetBrushColor(g_tNeplayerEngine.hMemDC, 0xffffff);
    NM_FillBox(g_tNeplayerEngine.hMemDC, 0, 0, NM_SCREEN_W, NM_SCREEN_H);
    NM_SendMessage(NM_GetWindow(), NM_MSG_FINISHED, 0, 0);
}

/* Between two instructions: waits while paused, passes one message on. */
void NM_NeplayerProcess()
{
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    while (NM_GetEngineStatus() == NM_ENGINE_PAUSED) {
        T_MSG paused;
        while (NM_PeekMessage(&paused) == NM_SUCCESS) {
            if (paused.message == NM_MSG_COMMAND) {
                NM_LONG id = (short)paused.wParam;
                if (id == NM_CMD_CONTINUE) {
                    NM_SetEngineStatus(NM_ENGINE_PLAYING);
                    break;
                } else if (id == NM_CMD_STOP) {
                    NM_SetEngineStatus(NM_ENGINE_STOPPED);
                    break;
                }
            } else if (paused.message == NM_MSG_KEYDOWN) {
                if (paused.wParam == 0x8e) {
                    NM_SetEngineStatus(NM_ENGINE_STOPPED);
                    break;
                }
            } else if (paused.message == NM_MSG_LBUTTONUP) {
                NM_OnMsg_EBook(paused.hwnd, paused.message, paused.wParam, paused.lParam);
            }
            NM_GetMessage(&paused);
        }
        usleep(1000);
    }
    if (NM_GetMessage(&msg) != NM_SUCCESS)
        usleep(15000);
    NM_OnMsg_GDICtrl(msg.hwnd, msg.message, msg.wParam, msg.lParam);
    if (msg.message) {
        NM_OnMsg_SubCtrl(msg.hwnd, msg.message, msg.wParam, msg.lParam);
        NM_OnMsg_EBook(msg.hwnd, msg.message, msg.wParam, msg.lParam);
        NM_OnMsg_Exam(msg.hwnd, msg.message, msg.wParam, msg.lParam);
        NM_OnMsg_RichText(msg.hwnd, msg.message, msg.wParam, msg.lParam);
        NM_OnMsg_StudyWord(msg.hwnd, msg.message, msg.wParam, msg.lParam);
        NM_OnMsg_BBS(msg.hwnd, msg.message, msg.wParam, msg.lParam);
        NM_OnMsg_VBBS(msg.hwnd, msg.message, msg.wParam, msg.lParam);
        DefMsgProc(msg.hwnd, msg.message, msg.wParam, msg.lParam);
    }
}

/* The messages of the player itself */
static NM_LONG DefMsgProc(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    switch (message) {
    /* one more message below NM_MSG_MOUSEMOVE is ignored in the vendor's; the code does not
       tell which one */
    case NM_MSG_LBUTTONDOWN:
        break;
    case NM_MSG_MOUSEMOVE:
        break;
    case NM_MSG_KEYUP:
        break;
    case NM_MSG_TIMER:
        return 1;
    case NM_MSG_SETCURSOR:
        return 0;
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case 0x8e: {
            T_MSG msg;
            msg.message = NM_MSG_COMMAND;
            msg.hwnd = NM_GetWindow();
            msg.wParam = NM_CMD_STOP;
            NM_PutMessage(msg);
            return 0;
        }
        }
        break;
    case NM_MSG_COMMAND: {
        NM_LONG id = (short)wParam;
        switch (id) {
        case NM_CMD_1001:
            break;
        case NM_CMD_REPLAY_TAG: {
            NM_DWORD addr = NM_GetCurTag();
            if (addr != 0xffffffff)
                NM_SetCurCmdAddr(addr);
            break;
        }
        case NM_CMD_PREV_TAG:
            if (!NM_IsInBBS() && Is3GPOnIdle()) {
                NM_DWORD addr = NM_GetPreTag();
                if (addr != 0xffffffff)
                    NM_SetCurCmdAddr(addr);
            }
            break;
        case NM_CMD_NEXT_TAG:
            if (!NM_IsInBBS() && Is3GPOnIdle()) {
                NM_DWORD addr = NM_GetNextTag();
                if (addr != 0xffffffff)
                    NM_SetCurCmdAddr(addr);
            }
            break;
        case NM_CMD_STOP: {
            unsigned char status = NM_GetEngineStatus();
            if (status == NM_ENGINE_READY)
                NM_Stop(NM_ENGINE_READY);
            else
                NM_Stop(NM_ENGINE_END);
            break;
        }
        case NM_CMD_CONTINUE:
            NM_SetEngineStatus(NM_ENGINE_PLAYING);
            break;
        case NM_CMD_PAUSE:
            NM_SetEngineStatus(NM_ENGINE_PAUSED);
            break;
        }
        break;
    }
    case NM_MSG_CLOSE:
        printf("case MSG_CLOSE");
        break;
    }
    return 0;
}

NM_LONG NM_UnInitNeplayer()
{
    NM_DestructSubCtrl();
    DestructNorCtrl();
    NM_DestructExam();
    return NM_SUCCESS;
}

/* Reads the head and the places of the parts. */
NM_LONG NM_InitNeplayer()
{
    FILE *fp = 0;
    unsigned char *p = 0;
    unsigned short w;
    NM_LONG status;
    if (g_tNeplayerEngine.ptEngine->fpCurfile) {
        w = 0;
        fp = g_tNeplayerEngine.ptEngine->fpCurfile;
        NM_FileSeek(fp, g_tNeplayerEngine.dwOffset, SEEK_SET);
        NM_FileRead(&g_tNeplayerEngine.ptEngine->tHead, 1, sizeof(T_FILEHEAD), fp);
        w = g_tNeplayerEngine.ptEngine->tHead.ucLCDDescrip;
        if (w != 1 && w != 2) {
            printf("--------------ucLCDDescrip=%d---------------\n", w);
            return NM_FAIL;
        }
        w = NM_GETWORD(g_tNeplayerEngine.ptEngine->tHead.aucColor);
        if (w != 0xffff && w != 16)
            printf("--------------aucColor=%d---------------\n", w);
        w = NM_GETWORD(g_tNeplayerEngine.ptEngine->tHead.aucLCDSeg);
        if (w != 320 && w != 240)
            printf("--------------aucLCDSeg=%d---------------\n", w);
        w = NM_GETWORD(g_tNeplayerEngine.ptEngine->tHead.aucLCDCom);
        if (w != 240 && w != 120)
            printf("--------------aucLCDCom=%d---------------\n", w);
        w = g_tNeplayerEngine.ptEngine->tHead.ucCodecType;
        if (w != 3 && w != 2) {
            printf("--------------ucCodecType=%d---------------\n", w);
            return NM_FAIL;
        }
        status = getXorValueForPlay(g_tNeplayerEngine.ptEngine->tHead.aucXor);
    } else {
        printf("NULL != g_tNeplayerEngine.ptEngine->fpCurfile");
        return NM_FAIL;
    }
    if (!status)
        printf("NM_288_GetXOrCodeNM_SUCCESS != dwStatus\n");
    NM_FileSeek(fp, g_tNeplayerEngine.dwOffset + 64, SEEK_SET);
    NM_FileRead(&g_tNeplayerEngine.ptEngine->ucFieldCount, 1, 1, fp);
    if (NM_IS_V1()) {
#ifdef NOAH_HOST_PORT
        p = (unsigned char *)NM_Malloc(g_tNeplayerEngine.ptEngine->ucFieldCount * 4 + 1);
#else
        p = (unsigned char *)NM_Malloc(g_tNeplayerEngine.ptEngine->ucFieldCount * 4);
#endif
        if (!p)
            return NM_NO_MEMORY;
#ifdef __mips__
        memset(p, 0, g_tNeplayerEngine.ptEngine->ucFieldCount * 4 + 1);     /* vendor: one byte too many */
#else
        memset(p, 0, g_tNeplayerEngine.ptEngine->ucFieldCount * 4);
#endif
        NM_FileSeek(fp, g_tNeplayerEngine.dwOffset + 65, SEEK_SET);
        NM_FileRead(p, 1, g_tNeplayerEngine.ptEngine->ucFieldCount * 4, fp);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldTag = NM_Get4ByteToDWord(p);
        p += 4;
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[0] = NM_Get4ByteToDWord(p);
        p += 4;
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[1] = NM_Get4ByteToDWord(p);
        p += 4;
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[2] = NM_Get4ByteToDWord(p);
        p += 4;
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst = NM_Get4ByteToDWord(p);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[0] = 0xffffffff;
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[1] = 0xffffffff;
        p += 4;
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[2] = NM_Get4ByteToDWord(p);
        p += 4;
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[3] = NM_Get4ByteToDWord(p);
        p += 4;
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[4] = NM_Get4ByteToDWord(p);
        p -= 28;
    } else {
        p = (unsigned char *)NM_Malloc(g_tNeplayerEngine.ptEngine->ucFieldCount * 3 + 1);
        if (!p)
            return NM_NO_MEMORY;
        memset(p, 0, g_tNeplayerEngine.ptEngine->ucFieldCount * 3 + 1);
        NM_FileSeek(fp, g_tNeplayerEngine.dwOffset + 64, SEEK_SET);
        NM_FileRead(p, 1, g_tNeplayerEngine.ptEngine->ucFieldCount * 3 + 1, fp);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldTag = NM_Get3ByteToDWord(p + 1);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[0] = NM_Get3ByteToDWord(p + 4);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[1] = NM_Get3ByteToDWord(p + 7);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwField[2] = NM_Get3ByteToDWord(p + 10);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst = NM_Get3ByteToDWord(p + 13);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[0] = NM_Get3ByteToDWord(p + 16);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[1] = NM_Get3ByteToDWord(p + 19);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[2] = NM_Get3ByteToDWord(p + 22);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[3] = NM_Get3ByteToDWord(p + 25);
        g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldRes[4] = NM_Get3ByteToDWord(p + 28);
    }
    g_tNeplayerEngine.ptEngine->dwMagic = 0xabcdef01;
    NM_SAFE_FREE(p);
    NM_ConstructSubCtrl();
    ConstructNorCtrl();
    NM_ConstructExam();
    return NM_SUCCESS;
}

/* Throws the messages away and closes the file. */
void NM_KeJianUnInit()
{
    T_MSG msg;
    while (NM_GetMessage(&msg) == NM_SUCCESS)
        ;
    if (g_tNeplayerEngine.ptEngine->fpCurfile) {
        NM_FileClose(g_tNeplayerEngine.ptEngine->fpCurfile);
        g_tNeplayerEngine.ptEngine->fpCurfile = 0;
        close(g_tNeplayerEngine.ptEngine->fd);
        g_tNeplayerEngine.ptEngine->fd = 0;
    }
}

void NM_MainThreadCreate()
{
    unsigned char status = NM_GetEngineStatus();
    switch (status) {
    case NM_ENGINE_STOPPED:
        break;
    case NM_ENGINE_PLAYING:
        break;
    case NM_ENGINE_PAUSED:
        break;
    case NM_ENGINE_READY:
        NM_SetEngineStatus(NM_ENGINE_PLAYING);
        NM_Task_Create(&g_tNeplayerEngine.hTask, 0, NM_PlayNeplayer, 0, 0, 1);
        break;
    }
}

NM_LONG NM_Stop(unsigned char status)
{
    NM_SetEngineStatus(status);
    return NM_SUCCESS;
}

/* The one before NM_GetCurTag()'s */
NM_DWORD NM_GetPreTag()
{
    NM_READ_TAGS()
#ifdef NOAH_HOST_PORT
    p = pTagBuf + dwTagBufLen - 3;      /* the last one */
#else
    p = pTagBuf + dwTagBufLen;
#ifndef __mips__
    if (dwTagBufLen >= 3)
        p -= 3;
#endif
#endif
    dwAddr = 0;
    while (p >= pTagBuf + 3) {
        dwAddr = NM_Get3ByteToDWord(p);
        dwAddr -= g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst;
        if (dwAddr < g_tNeplayerEngine.ptEngine->dwCmdAddr) {
            if (p >= pTagBuf + 3) {
                p -= 3;
                dwAddr = NM_Get3ByteToDWord(p);
                dwAddr -= g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst;
            }
            NM_SAFE_FREE(pTagBuf);
            return dwAddr;
        }
        p -= 3;
    }
    NM_SAFE_FREE(pTagBuf);
    return 0xffffffff;
}

/* The last tag before the current instruction. vendor: the search starts behind the
   table (one byte is ours, two are not) and leaves the first entry out. */
NM_DWORD NM_GetCurTag()
{
    NM_READ_TAGS()
#ifdef NOAH_HOST_PORT
    p = pTagBuf + dwTagBufLen - 3;      /* the last one */
#else
    p = pTagBuf + dwTagBufLen;
#ifndef __mips__
    if (dwTagBufLen >= 3)
        p -= 3;
#endif
#endif
    dwAddr = 0;
    while (p >= pTagBuf + 3) {
        dwAddr = NM_Get3ByteToDWord(p);
        dwAddr -= g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst;
        if (dwAddr < g_tNeplayerEngine.ptEngine->dwCmdAddr) {
            NM_SAFE_FREE(pTagBuf);
            return dwAddr;
        }
        p -= 3;
    }
    NM_SAFE_FREE(pTagBuf);
    return 0xffffffff;
}

/* The first tag behind the current instruction */
NM_DWORD NM_GetNextTag()
{
    NM_READ_TAGS()
    p = pTagBuf;
    dwAddr = 0;
    while (pTagBuf + dwTagBufLen >= p + 3) {
        dwAddr = NM_Get3ByteToDWord(p);
        dwAddr -= g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst;
        if (dwAddr > g_tNeplayerEngine.ptEngine->dwCmdAddr) {
            NM_SAFE_FREE(pTagBuf);
            return dwAddr;
        }
        p += 3;
    }
    NM_SAFE_FREE(pTagBuf);
    return 0xffffffff;
}

/* Reads the instructions. */
NM_LONG InitInstBuf()
{
    NM_DWORD dwInstBufLen = 0;
    NM_LONG nTmp = 0;
    FILE *fp = 0;
    if (!g_tNeplayerEngine.ptEngine->fpCurfile)
        printf("NULL == g_tNeplayerEngine.ptEngine->fpCurfile");
    fp = g_tNeplayerEngine.ptEngine->fpCurfile;
    if (NM_IS_V1()) {
        NM_INST_LEN(0xffffffff)
    } else {
        NM_INST_LEN(0xffffff)
    }
    nTmp = g_tNeplayerEngine.dwLength;
    if (nTmp != -1) {
        if (dwInstBufLen > nTmp - g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst) {
            printf("(dwInstBufLen > nTmp - g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst\n)");
            return NM_BAD_PARAM;
        }
        g_tNeplayerEngine.ptEngine->pInstBuf = (unsigned char *)NM_Malloc(dwInstBufLen + 1);
        g_tNeplayerEngine.ptEngine->dwInstLen = dwInstBufLen;
        memset(g_tNeplayerEngine.ptEngine->pInstBuf, 0, dwInstBufLen + 1);
        nTmp = NM_FileSeek(fp, g_tNeplayerEngine.ptEngine->tFieldIndex.dwFieldInst + g_tNeplayerEngine.dwOffset,
                           SEEK_SET);
        nTmp = NM_FileRead(g_tNeplayerEngine.ptEngine->pInstBuf, 1, dwInstBufLen, fp);
        if (nTmp != dwInstBufLen) {
            printf("nTmp != dwInstBufLen");
            NM_SAFE_FREE(g_tNeplayerEngine.ptEngine->pInstBuf);
            return NM_BAD_PARAM;
        }
        g_tNeplayerEngine.ptEngine->dwCmdAddr = 0;
        g_tNeplayerEngine.ptEngine->wCmdLen =
            NM_GETWORD(g_tNeplayerEngine.ptEngine->pInstBuf + g_tNeplayerEngine.ptEngine->dwCmdAddr + 2);
        return NM_SUCCESS;
    }
    return NM_BAD_PARAM;
}

NM_LONG NM_ScanNepExamInst(NM_DWORD addr, NM_DWORD *len, NM_DWORD *kind)
{
    unsigned short wCmd = 0;
    if (addr >= g_tNeplayerEngine.ptEngine->dwInstLen || !len || !kind)
        return NM_BAD_PARAM;
    wCmd = NM_GETWORD(g_tNeplayerEngine.ptEngine->pInstBuf + addr);
    *len = NM_GETWORD(g_tNeplayerEngine.ptEngine->pInstBuf + addr + 2);
    switch (wCmd) {
    case 0x1400:
        *kind = 1;
        break;
    case 0x1401:
        *kind = 2;
        break;
    case 0x1402:
        *kind = 3;
        break;
    case 0x1403:
        *kind = 4;
        break;
    case 0x1404:
        *kind = 5;
        break;
    case 0x1405:
        *kind = 6;
        break;
    case 0x1406:
        *kind = 7;
        break;
    case 0x1407:
        *kind = 8;
        break;
    case 0x1002:
        *kind = 9;
        break;
    default:
        *kind = 0;
        break;
    }
    return NM_SUCCESS;
}

NM_LONG NM_GetCmdBuf(char **buf)
{
    if (!buf) {
        printf("NULL == pdwCmdAddr\n");
        return NM_BAD_PARAM;
    }
    *buf = (char *)g_tNeplayerEngine.ptEngine->pInstBuf;
    return NM_SUCCESS;
}

NM_LONG UnInitInstBuf()
{
    if (g_tNeplayerEngine.ptEngine->pInstBuf)
        NM_SAFE_FREE(g_tNeplayerEngine.ptEngine->pInstBuf);
    return NM_SUCCESS;
}

/* The MD5 of a text with the three, in 32 hex digits. */
void HashDevice(const char *manufacturer, const char *model, const char *sn, char *hash)
{
    int i;
    unsigned short size = 0;
    unsigned int len = 0;
    char *text = 0;
    MD5_CTX ctx;
    memset(&ctx, 0, sizeof(ctx));
    size = strlen(manufacturer) + strlen(model) + strlen(sn) + 34;
    text = (char *)NM_Malloc(size);
    memset(text, 0, size);
    strcat(text, "Manufacturer:");
    strcat(text, manufacturer);
    strcat(text, "\r\n");
    strcat(text, "Model:");
    strcat(text, model);
    strcat(text, "\r\n");
    strcat(text, "SN:");
    strcat(text, sn);
    strcat(text, "\r\n");
    len = strlen(text);
    MD5Init(&ctx);
    MD5Update(&ctx, (unsigned char *)text, len);
    MD5Final(&ctx);
    for (i = 0; i < 16; i++)
        sprintf(hash + i * 2, "%02x", ctx.digest[i]);
    NM_SAFE_FREE(text);
}

void NM_PlaySoundForRPC(unsigned char *para)
{
    NM_InstPlaySound(para);
}

void NM_PlayMediaForRPC(unsigned char *para)
{
    NM_InstPlayMedia(para);
}
