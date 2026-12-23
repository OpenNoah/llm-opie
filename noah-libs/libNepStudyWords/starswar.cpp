/*
 * starswar.cpp: "star war", its start from a movie or the menu, messages and pictures.
 */
#include "studywords.h"

extern "C" {
QPixmap *pMissilePic;
QPixmap *pBarrierPic;
QPixmap *pBackGroudPic;
QPixmap *pImeBkPic;             /* the keyboard */
QPixmap *pImeClkBkPic;          /* the same with the keys pressed */
QPainter *pStarsWarMemDC;
QPainter *g_StarsWarhdc;
}

void SWOnStarsWarTimer(void *arg)
{
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = (QWidget *)arg;
    msg.message = SW_MSG_STARS;
    NM_PutMessage(msg);
}

void SWStarsWarStopKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        SWStarsWarNoKeyDown();
        env->quit = NM_TRUE;
    }
}

void SWStarsWarKyeNoDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->cur = env->words->next;
        env->state = SW_STATE_SETTING;
        SWStarsWarNoKeyDown();
        GameSetting(g_StarsWarhdc, hwnd, wParam, lParam);
    }
}

NM_LONG StarsWarMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    switch (message) {
    case NM_MSG_SETCURSOR:
        switch (env->state) {
        case SW_STATE_LOAD:
            if (env->byMenu == 1) {
                env->state = SW_STATE_DICT;
                GamesShowDictSel(pStarsWarMemDC, g_StarsWarhdc);
                break;
            }
            env->state = SW_STATE_SETTING;
            GameSetting(g_StarsWarhdc, hwnd, wParam, lParam);
            break;
        case SW_STATE_SETTING:
            GameSetting(g_StarsWarhdc, hwnd, wParam, lParam);
            break;
        case SW_STATE_PLAY:
            NM_BitBlt(pStarsWarMemDC, 0, 0, 320, 240, g_StarsWarhdc, 0, 0, 0);
            break;
        }
        break;
    case NM_MSG_KEYDOWN:
        switch (wParam) {
        case CTRL_KEY_NO:
            if (env->byMenu != 1)
                break;
            SWStarsWarNoKeyDown();
            switch (env->state) {
            case SW_STATE_DICT:
                env->quit = NM_TRUE;
                break;
            case SW_STATE_SETTING:
                env->state = SW_STATE_DICT;
                GamesShowDictSel(pStarsWarMemDC, g_StarsWarhdc);
                break;
            case SW_STATE_PLAY:
                SWStarsWarKyeNoDown(hwnd, wParam, lParam);
                break;
            }
            break;
        default:
            switch (env->state) {
            case SW_STATE_DICT:
                switch (wParam) {
                case CTRL_KEY_UP:
                    GamesDictSelectUpKeyDown(pStarsWarMemDC, g_StarsWarhdc);
                    break;
                case CTRL_KEY_DOWN:
                    GamesDictSelectDownKeyDown(pStarsWarMemDC, g_StarsWarhdc);
                    break;
                case CTRL_KEY_RIGHT:
                    GamesDictSelectRightKeyDown(pStarsWarMemDC, g_StarsWarhdc);
                    break;
                case CTRL_KEY_LEFT:
                    GamesDictSelectLeftKeyDown(pStarsWarMemDC, g_StarsWarhdc);
                    break;
                case CTRL_KEY_OK:
                    GamesDictSelectSoftKey1KeyDown(pStarsWarMemDC, g_StarsWarhdc);
                    break;
                }
                break;
            case SW_STATE_SETTING:
                GameSettingKeyDown(hwnd, message, wParam, lParam);
                break;
            case SW_STATE_PLAY:
                GameKeyDown(hwnd, message, wParam, lParam);
                break;
            }
        }
        break;
    case NM_MSG_LBUTTONDOWN:
        switch (env->state) {
        case SW_STATE_DICT:
            GamesDictSelectLButtonDown(pStarsWarMemDC, g_StarsWarhdc, lParam);
            break;
        case SW_STATE_SETTING:
            GameSettingLButtonDown(hwnd, message, wParam, lParam);
            break;
        case SW_STATE_PLAY:
            GamePlayingLButtonDown(hwnd, wParam, lParam);
        }
        GamesHelpLButtonDown(lParam);
        break;
    case SW_MSG_STARS:
        switch (env->state) {
        case SW_STATE_PLAY:
            GameplayWndProc(hwnd, message, wParam, lParam);
        }
        break;
    case SW_MSG_PROMPT:
        switch (env->state) {
        case SW_STATE_PLAY:
            SWOnPromtTime(0);
        }
        break;
    case NM_MSG_COMMAND: {
        NM_LONG x = (short)wParam;
        switch (x) {
        case 1002:
        case 1006:
        case 1007:
        case 1008:
        case 1009:
            SWStarsWarStopKeyDown();
            break;
        case 1013:
            GameContinueMp3Play();
            if (hStarsWar)
                NM_Control_Timer(hStarsWar, 1);
            if (!hPrompt)
                break;
            NM_Control_Timer(hPrompt, 1);
            break;
        case 1012:
            GamePauseMp3Play();
            if (hStarsWar)
                NM_Control_Timer(hStarsWar, 0);
            if (hPrompt)
                NM_Control_Timer(hPrompt, 0);
        }
    }
    }
    return 0;
}

void SWStarWarInitPic()
{
    char missile[] = "fkzz_missile.png";
    char barrier[] = "organizer.png";
    char keys[] = "eng_lc_1_kb.png";
    char keysClk[] = "eng_lc_1_kb_clk.png";
    NM_LONG ret = 0;
    pMissilePic = new QPixmap;
    ret = InitBgPicture(pMissilePic, (unsigned char *)missile);
    pBarrierPic = new QPixmap;
    ret = InitBgPicture(pBarrierPic, (unsigned char *)barrier);
    pImeBkPic = new QPixmap;
    ret = InitBgPicture(pImeBkPic, (unsigned char *)keys);
    pImeClkBkPic = new QPixmap;
    ret = InitBgPicture(pImeClkBkPic, (unsigned char *)keysClk);
}

void SWStarWarUnlodePic()
{
    NM_UnloadBitmap(pMissilePic);
    NM_UnloadBitmap(pBarrierPic);
    NM_UnloadBitmap(pImeBkPic);
    if (pBackGroudPic)
        NM_UnloadBitmap(pBackGroudPic);
    SW_DELETE(pMissilePic)
    SW_DELETE(pBarrierPic)
    SW_DELETE(pBackGroudPic)
    SW_DELETE(pImeBkPic)
    SW_DELETE(pImeClkBkPic)
}

NM_LONG StarsWarMainEntry(unsigned char *para)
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
    g_StarsWarhdc = (QPainter *)NM_GetDC(hwnd);
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = hwnd;
    msg.wParam = 142;
    msg.message = NM_MSG_KEYDOWN;
    SWStarWarInitPic();
    SWInitData(g_StarsWarhdc);
    SWGetWordsID(para, &id, &count);
    if (SWGetWordsList(id, count) != 0)
        return 102;
    pStarsWarMemDC = (QPainter *)NM_CreateCompatibleDCEx(g_StarsWarhdc, 320, 240);
    NM_SelectFont(pStarsWarMemDC, env->font);
    NM_SetBkMode(pStarsWarMemDC, 0);
    env->cur = env->words->next;
    env->settingSel = 4;
    while (1) {
        if (env->quit == 1)
            break;
        if (NM_PeekAndGetMsg(&msg) == 0) {
            SWStarsWarNoKeyDown();
            break;
        }
        NM_NeplayerProcess();
    }
    SWStarWarUnlodePic();
    FreeQueueList();
    if (env->words)
        SWReleaseWordsList();
    NM_DestroyLogFont(env->font);
    NM_DeleteMemDC(pStarsWarMemDC);
    NM_ReleaseDC(g_StarsWarhdc);
    g_StarsWarhdc = 0;
    pStarsWarMemDC = 0;
    StopVoice();
    DestroyMp3();
    if (hStarsWar) {
        NM_Delete_Timer(hStarsWar);
        hStarsWar = 0;
    }
    if (hPrompt) {
        NM_Delete_Timer(hPrompt);
        hPrompt = 0;
    }
    bStarsWarFirstEntry = NM_TRUE;
    NM_ClearScreen();
    memset(NM_GetStudyWordEnvPtr(), 0, sizeof(T_StudyWordEnv));
    env->game = 0;
    return 0;
}

void SWStarsWarNoKeyDown()
{
    StopVoice();
    if (hStarsWar) {
        NM_Delete_Timer(hStarsWar);
        hStarsWar = 0;
    }
    if (hPrompt) {
        NM_Delete_Timer(hPrompt);
        hPrompt = 0;
    }
}

NM_LONG StarsWarGameMainEntry()
{
    QWidget *hwnd = NM_GetWindow();
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 102;
    g_StarsWarhdc = (QPainter *)NM_GetDC(hwnd);
    SWStarWarInitPic();
    SWInitData(g_StarsWarhdc);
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
    pStarsWarMemDC = (QPainter *)NM_CreateCompatibleDCEx(g_StarsWarhdc, 320, 240);
    NM_SelectFont(pStarsWarMemDC, env->font);
    NM_SetBkMode(pStarsWarMemDC, 0);
    env->dictSel = 4;
    while (1) {
        if (env->quit == 1)
            break;
        NM_NeplayerProcess();
    }
    SWStarWarUnlodePic();
    FreeQueueList();
    if (env->words)
        SWReleaseWordsList();
    NM_DestroyLogFont(env->font);
    NM_DeleteMemDC(pStarsWarMemDC);
    NM_ReleaseDC(g_StarsWarhdc);
    g_StarsWarhdc = 0;
    pStarsWarMemDC = 0;
    StopVoice();
    DestroyMp3();
    FJXX_DictFinal();
    SWUnloadPicture();
    if (hStarsWar) {
        NM_Delete_Timer(hStarsWar);
        hStarsWar = 0;
    }
    if (hPrompt) {
        NM_Delete_Timer(hPrompt);
        hPrompt = 0;
    }
    bStarsWarFirstEntry = NM_TRUE;
    NM_ClearScreen();
    memset(NM_GetStudyWordEnvPtr(), 0, sizeof(T_StudyWordEnv));
    env->game = 0;
    NM_SendMessage(NM_GetWindow(), 1001, 0, 0);
    return 0;
}
