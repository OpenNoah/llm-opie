/*
 * wordline.cpp: "word line", its start from a movie or the menu, messages and settings.
 */
#include "studywords.h"

extern "C" {
QPainter *g_WordLinehdc;
QPainter *pWordMatchMemDC;
}

NM_LONG WordLineMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    switch (message) {
    case NM_MSG_TIMER:
        switch (env->state) {
        case SW_STATE_PLAY:
            WMGM_InitRes();
        }
        return 0;
    case NM_MSG_SETCURSOR:
        switch (env->state) {
        case SW_STATE_LOAD:
            if (env->byMenu == 1) {
                env->state = SW_STATE_DICT;
                GamesShowDictSel(pWordMatchMemDC, g_WordLinehdc);
                break;
            }
            env->state = SW_STATE_SETTING;
            WMGameSetting(g_WordLinehdc, hwnd, wParam, lParam);
            break;
        case SW_STATE_SETTING:
            WMGameSetting(g_WordLinehdc, hwnd, wParam, lParam);
            break;
        case SW_STATE_PLAY:
            WMDrawGameplayWindow(hwnd, g_WordLinehdc, lParam);
        }
        return 0;
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_NO:
            if (env->byMenu != 1)
                break;
            SWWordLineNoKeyDown();
            switch (env->state) {
            case SW_STATE_DICT:
                env->quit = NM_TRUE;
                break;
            case SW_STATE_SETTING:
                env->state = SW_STATE_DICT;
                GamesShowDictSel(pWordMatchMemDC, g_WordLinehdc);
                break;
            case SW_STATE_PLAY:
                env->cur = env->words->next;
                env->state = SW_STATE_SETTING;
                env->done = 0;
                env->right = 0;
                env->wrong = 0;
                WMGameSetting(g_WordLinehdc, hwnd, wParam, lParam);
                break;
            }
            break;
        default:
            switch (env->state) {
            case SW_STATE_DICT:
                switch (wParam) {
                case CTRL_KEY_UP:
                    GamesDictSelectUpKeyDown(pWordMatchMemDC, g_WordLinehdc);
                    break;
                case CTRL_KEY_DOWN:
                    GamesDictSelectDownKeyDown(pWordMatchMemDC, g_WordLinehdc);
                    break;
                case CTRL_KEY_RIGHT:
                    GamesDictSelectRightKeyDown(pWordMatchMemDC, g_WordLinehdc);
                    break;
                case CTRL_KEY_LEFT:
                    GamesDictSelectLeftKeyDown(pWordMatchMemDC, g_WordLinehdc);
                    break;
                case CTRL_KEY_OK:
                    GamesDictSelectSoftKey1KeyDown(pWordMatchMemDC, g_WordLinehdc);
                    break;
                }
                break;
            case SW_STATE_SETTING:
                WMGameSettingKeyDown(hwnd, message, wParam, lParam);
                break;
            case SW_STATE_PLAY:
                WMGameplayProcNavigateKeyDown(hwnd, message, wParam, lParam);
                break;
            }
        }
        break;
    case NM_MSG_KEYUP:
        break;
    case NM_MSG_LBUTTONDOWN:
        switch (env->state) {
        case SW_STATE_DICT:
            GamesDictSelectLButtonDown(pWordMatchMemDC, g_WordLinehdc, lParam);
            break;
        case SW_STATE_SETTING:
            WMGameSettingLButtonDown(hwnd, message, wParam, lParam);
            break;
        case SW_STATE_PLAY:
            WMGameplayProcLButtonDown(hwnd, message, wParam, lParam);
        }
        GamesHelpLButtonDown(lParam);
        return 0;
    case NM_MSG_COMMAND: {
        NM_LONG x = (short)wParam;
        switch (x) {
        case 1002:
        case 1006:
        case 1007:
        case 1008:
        case 1009:
            SWWordMatchStopKeyDown();
            break;
        case 1013:
            GameContinueMp3Play();
            break;
        case 1012:
            GamePauseMp3Play();
        }
    }
    }
    return 0;
}

void SWWordLineNoKeyDown()
{
    StopVoice();
}

void SWWordMatchStopKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        StopVoice();
        env->quit = NM_TRUE;
    }
}

NM_LONG WordLineMainEntry(unsigned char *para)
{
    unsigned short id = 0;
    unsigned short count = 0;
    unsigned char text[30] = { 0 };
    QWidget *hwnd = NM_GetWindow();
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 102;
    CTRL_TR((char *)text, "Loading...")
    NM_Prompt(text, 1);
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = hwnd;
    msg.wParam = 142;
    msg.message = NM_MSG_KEYDOWN;
    g_WordLinehdc = (QPainter *)NM_GetDC(hwnd);
    SWInitData(g_WordLinehdc);
    SWGetWordsID(para, &id, &count);
    if (SWGetWordsList(id, count) != 0)
        return 102;
    env->cur = env->words->next;
    pWordMatchMemDC = (QPainter *)NM_CreateCompatibleDCEx(g_WordLinehdc, 320, 240);
    NM_SelectFont(pWordMatchMemDC, env->font);
    NM_SetBkMode(pWordMatchMemDC, 0);
    env->settingSel = 2;
    while (1) {
        if (env->quit == 1)
            break;
        if (NM_PeekAndGetMsg(&msg) == 0) {
            SWWordLineNoKeyDown();
            break;
        }
        NM_NeplayerProcess();
    }
    if (ptHeadWordList) {
        FreeMyWordList(ptHeadWordList);
        ptHeadWordList = 0;
    }
    ReleaseScrStruct();
    if (env->words)
        SWReleaseWordsList();
    NM_DestroyLogFont(env->font);
    NM_DeleteMemDC(pWordMatchMemDC);
    NM_ReleaseDC(g_WordLinehdc);
    SWUnloadPicture();
    pWordMatchMemDC = 0;
    g_WordLinehdc = 0;
    StopVoice();
    DestroyMp3();
    NM_ClearScreen();
    memset(NM_GetStudyWordEnvPtr(), 0, sizeof(T_StudyWordEnv));
    env->game = 0;
    return 0;
}

NM_LONG GameWordLineMainEntry()
{
    QWidget *hwnd = NM_GetWindow();
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 102;
    g_WordLinehdc = (QPainter *)NM_GetDC(hwnd);
    SWInitData(g_WordLinehdc);
    char dict[100] = { 0 };
    char index[100] = { 0 };
    char grade[100] = { 0 };
    char memory[100] = { 0 };
    SWGetDictDataPath(dict, index, grade, memory);
    if (FJXX_DictInit(grade) == 0) {
        puts("DictInit error");
        return 102;
    }
    GamesGetDictGroupNum(1);
    pWordMatchMemDC = (QPainter *)NM_CreateCompatibleDCEx(g_WordLinehdc, 320, 240);
    NM_SelectFont(pWordMatchMemDC, env->font);
    NM_SetBkMode(pWordMatchMemDC, 0);
    env->dictSel = 4;
    while (1) {
        if (env->quit == 1)
            break;
        NM_NeplayerProcess();
    }
    if (ptHeadWordList) {
        FreeMyWordList(ptHeadWordList);
        ptHeadWordList = 0;
    }
    ReleaseScrStruct();
    if (env->words)
        SWReleaseWordsList();
    NM_DestroyLogFont(env->font);
    NM_DeleteMemDC(pWordMatchMemDC);
    NM_ReleaseDC(g_WordLinehdc);
    FJXX_DictFinal();
    SWUnloadPicture();
    pWordMatchMemDC = 0;
    g_WordLinehdc = 0;
    StopVoice();
    DestroyMp3();
    NM_ClearScreen();
    memset(NM_GetStudyWordEnvPtr(), 0, sizeof(T_StudyWordEnv));
    env->game = 0;
    NM_SendMessage(NM_GetWindow(), 1001, 0, 0);
    return 0;
}
