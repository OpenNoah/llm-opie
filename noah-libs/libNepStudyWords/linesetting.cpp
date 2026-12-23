/*
 * linesetting.cpp: "word line", its settings.
 */
#include "studywords.h"

void WMGameSetting(QPainter *dc, QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned char text3[10] = { 0 };
    unsigned char text2[10] = { 0 };
    char back[60] = { 0 };
    unsigned char text[10] = { 0 };
    NM_RECT rcLabel = { 33, 70, 93, 90 };
    NM_RECT rcBox = { 93, 68, 250, 88 };
    NM_RECT rcOk = { 80, 150, 125, 170 };
    NM_RECT rcCancel = { 180, 150, 225, 170 };
    QRgb color = 0;
    QPainter *dc2 = 0;
    dc2 = pWordMatchMemDC;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->settingFirst)
            env->settingFirst = NM_FALSE;
        CS_NODE_STRUCT node = *env->back;
        NM_JudgeSettingWord(node.word, (unsigned char *)back);
        CTRL_TR((char *)text3, "Background")
        CTRL_TR((char *)text2, "OK")
        CTRL_TR((char *)text, "Cancel")
        NM_FillBoxWithBitmap(dc2, 0, 0, 320, 240, env->settingPic);
        NM_FillBoxWithBitmap(dc2, rcBox.left, rcBox.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(dc2, rcBox.right - 18, rcBox.top, 18, 20, env->rightPic);
        if (NM_GetWindow()->colorGroup().foreground().rgb() == 0xffffffff) {
            color = NM_SetTextColor(dc2, 0xffffff);
        } else {
            color = NM_SetTextColor(dc2, 0);
        }
        NM_DrawText(dc2, (char *)text3, -1, &rcLabel, 9);
        NM_Rectangle(dc2, rcBox.left, rcBox.top, rcBox.right, rcBox.bottom);
        NM_DrawText(dc2, back, -1, &rcBox, 12);
        NM_FillBoxWithBitmap(dc2, rcOk.left, rcOk.top, 45, 20, env->buttonPic);
        NM_FillBoxWithBitmap(dc2, rcCancel.left, rcCancel.top, 45, 20, env->buttonPic);
        NM_DrawText(dc2, (char *)text2, -1, &rcOk, 12);
        NM_DrawText(dc2, (char *)text, -1, &rcCancel, 12);
        switch (env->settingSel) {
        case 0:
            NM_Rectangle(dc2, rcBox.left + 1, rcBox.top + 1, rcBox.left + 18, rcBox.bottom - 1);
            break;
        case 1:
            NM_Rectangle(dc2, rcBox.right - 18, rcBox.top + 1, rcBox.right - 1, rcBox.bottom - 1);
            break;
        case 2:
            NM_Rectangle(dc2, rcOk.left, rcOk.top, rcOk.right, rcOk.bottom);
            break;
        case 3:
            NM_Rectangle(dc2, rcCancel.left, rcCancel.top, rcCancel.right, rcCancel.bottom);
        }
        GamesShowGameTitle(dc2);
        NM_BitBlt(dc2, 0, 0, 320, 240, dc, 0, 0, 0);
        NM_SetTextColor(dc2, color);
    }
}

/* Vendor: difficulty.level is not set; "word line" does not read it. */
void WMGameSettingLButtonDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    T_Difficulty difficulty;
    NM_RECT rcClose = { 300, 3, 319, 22 };
    NM_RECT rcBox = { 93, 68, 250, 88 };
    NM_RECT rcOk = { 80, 150, 125, 170 };
    NM_RECT rcCancel = { 180, 150, 225, 170 };
    if (env) {
        if (x >= rcBox.left && x <= rcBox.left + 18 && y >= rcBox.top && y <= rcBox.bottom) {
            env->settingSel = 0;
            env->back = env->back->prev;
            SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
            return;
        }
        if (x >= rcBox.right - 18 && x <= rcBox.right && y >= rcBox.top && y <= rcBox.bottom) {
            env->settingSel = 1;
            env->back = env->back->next;
            SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
            return;
        }
        if (x >= rcOk.left && x <= rcOk.right && y >= rcOk.top && y <= rcOk.bottom) {
            CS_NODE_STRUCT node = *env->back;
            difficulty.back = node.value;
            NM_SetupDifficultyAndBgPic(&difficulty);
            env->state = SW_STATE_PLAY;
            SWPutMessage(hwnd, NM_MSG_TIMER, 0, 0);
            SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
            return;
        }
        if ((x >= rcCancel.left && x <= rcCancel.right && y >= rcCancel.top &&
                y <= rcCancel.bottom) || (x >= rcClose.left && x <= rcClose.right &&
                y >= rcClose.top && y <= rcClose.bottom)) {
            if (env->byMenu == 1) {
                StopVoice();
                env->state = SW_STATE_DICT;
                GamesShowDictSel(pWordMatchMemDC, g_WordLinehdc);
                return;
            }
            StopVoice();
            env->quit = NM_TRUE;
        }
    }
}

void WMGameSettingKeyDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        switch (wParam) {
        case CTRL_KEY_DOWN:
            env->settingSel = env->settingSel != 3 ? (env->settingSel + 1) : 0;
            break;
        case CTRL_KEY_UP:
            env->settingSel = env->settingSel ? (env->settingSel - 1) : 3;
            break;
        case CTRL_KEY_LEFT:
            switch (env->settingSel) {
            case 0:
                env->back = env->back->next;
            }
            break;
        case CTRL_KEY_RIGHT:
            switch (env->settingSel) {
            case 1:
                env->back = env->back->prev;
            }
            break;
        case CTRL_KEY_OK:
        case 176:
            switch (env->settingSel) {
            case 1:
                env->back = env->back->next;
                break;
            case 0:
                env->back = env->back->prev;
                break;
            case 2: {
                T_Difficulty difficulty;
                CS_NODE_STRUCT node = *env->back;
                difficulty.back = node.value;
                NM_SetupDifficultyAndBgPic(&difficulty);
                env->state = SW_STATE_PLAY;
                SWPutMessage(hwnd, NM_MSG_TIMER, 0, 0);
                SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
                return;
            }
            case 3:
                if (env->byMenu == 1) {
                    StopVoice();
                    env->state = SW_STATE_DICT;
                    GamesShowDictSel(pWordMatchMemDC, g_WordLinehdc);
                    return;
                }
                StopVoice();
                env->quit = NM_TRUE;
                return;
            }
        }
        SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
    }
}
