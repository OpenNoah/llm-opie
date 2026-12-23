#include "studywords.h"
#include <qlist.h>

void NM_InstBBS_Start(unsigned char *para)
{
    InstBBSStart(para);
}

void NM_InstBBS_End(unsigned char *para)
{
    InstBBSEnd();
}

void NM_InstBBSTag(unsigned char *para)
{
    InstBBSTag(para);
}

void NM_InstBBS_Num(unsigned char *para)
{
    InstBBSNum(para);
}

NM_LONG NM_InstHandWriting(unsigned char *para)
{
    unsigned char *data = 0;
    unsigned char *buf = 0;
    FILE *fp = 0;
    NM_LONG offset = 0;
    unsigned short id = 0;
    NM_DWORD size = 0;
    unsigned char ret = 0;
    id = NM_GETWORD(para);
    if (NM_GetResourcePtr(4, id, &fp, &offset, &size) || !size)
        return 100;
    data = (unsigned char *)malloc(size);
    memset(data, 0, size);
    NM_FileSeek(fp, offset, 0);
    if (NM_FileRead(data, 1, size, fp) < size) {
        SW_FREE(data)
        return 100;
    }
    buf = (unsigned char *)malloc(size + 2);
    memset(buf, 0, size + 2);
    memcpy(buf, data, 2);
    buf[3] = data[2];
    buf[5] = data[3];
    memcpy(buf + 6, data + 4, size - 4);
    ret = InstHandWriting(buf);
    SW_FREE(data)
    SW_FREE(buf)
    return ret;
}

NM_LONG NM_OnMsg_BBS(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (!env)
        return 1;
    if (env->running)
        BBSMainProc(hwnd, message, wParam, lParam);
    return 0;
}

NM_TASK NM_GetGamesTask()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    return env->task;
}

NM_DWORD NM_GetStudyWordsEnvSize()
{
    return sizeof(T_StudyWordEnv);
}

NM_LONG NM_OnMsg_StudyWord(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    NM_DWORD game;
    game = env->game;
    switch (game) {
    case SW_GAME_QLOOK:
        SWQLookWordsMainProc(hwnd, message, wParam, lParam);
        break;
    case SW_GAME_LISTEN:
        SWListenWordsMainProc(hwnd, message, wParam, lParam);
        break;
    case SW_GAME_POKE:
        SWPokeWordsMainProc(hwnd, message, wParam, lParam);
        break;
    case SW_GAME_STARSWAR:
        StarsWarMainProc(hwnd, message, wParam, lParam);
        break;
    case SW_GAME_WORDLINE:
        WordLineMainProc(hwnd, message, wParam, lParam);
    }
    return 0;
}

NM_LONG NM_InstLinkWords(unsigned char *para)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = NM_GetWindow();
    msg.message = NM_MSG_SETCURSOR;
    NM_PutMessage(msg);
    env->game = SW_GAME_WORDLINE;
    return WordLineMainEntry(para);
}

NM_LONG NM_InstListenWords(unsigned char *para)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = NM_GetWindow();
    msg.message = NM_MSG_SETCURSOR;
    NM_PutMessage(msg);
    env->game = SW_GAME_LISTEN;
    return StudyWordListenWords(para);
}

NM_DWORD NM_GetBBSEnvSize()
{
    return sizeof(T_BBSEnv);
}

NM_LONG NM_GameWords(void *arg)
{
    T_StudyWordEnv *env = 0;
    unsigned char ret = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env) {
        puts("---------------enter NM_GameWords---------");
        return 1;
    }
    ret = NM_Task_Create(&env->task, 0, &NM_InstGameEnter, arg, 0, 80);
    if (ret)
        return 1;
    return 0;
}

NM_LONG NM_InstStudyWords(unsigned char *para)
{
    return 0;
}

NM_LONG NM_InstPokeWords(unsigned char *para)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = NM_GetWindow();
    msg.message = NM_MSG_SETCURSOR;
    NM_PutMessage(msg);
    env->game = SW_GAME_POKE;
    return StudyWordPokeWords(para);
}

NM_LONG NM_InstRichTextBBS(unsigned char *para)
{
    return 0;
}

NM_LONG NM_InstGalxysWords(unsigned char *para)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = NM_GetWindow();
    msg.message = NM_MSG_SETCURSOR;
    NM_PutMessage(msg);
    env->game = SW_GAME_STARSWAR;
    return StarsWarMainEntry(para);
}

NM_LONG NM_InstQlookWords(unsigned char *para)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = NM_GetWindow();
    msg.message = NM_MSG_SETCURSOR;
    usleep(125000);
    NM_PutMessage(msg);
    env->game = SW_GAME_QLOOK;
    return StudyWordQLookWords(para);
}

int NM_IsInBBS()
{
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (!env)
        return 0;
    return env->running;
}

NM_LONG NM_InstHandWriting100(unsigned char *para)
{
    unsigned char *data = 0;
    FILE *fp = 0;
    NM_LONG offset = 0;
    unsigned short id = 0;
    NM_DWORD size = 0;
    unsigned char ret = 0;
    id = NM_GETWORD(para);
    if (NM_GetResourcePtr(4, id, &fp, &offset, &size) || !size)
        return 100;
    data = (unsigned char *)malloc(size);
    memset(data, 0, size);
    NM_FileSeek(fp, offset, 0);
    if (NM_FileRead(data, 1, size, fp) < size)
        return 100;
    ret = InstHandWriting(data);
    SW_FREE(data)
    return ret;
}
