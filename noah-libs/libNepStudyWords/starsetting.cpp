/*
 * starsetting.cpp: "star war", its settings and the keyboard on the screen.
 */
#include "studywords.h"

void GameInitImeangle(NM_RECT *rects)
{
    NM_RECT *rc = rects;
    rc[0].left = 5;
    rc[0].top = 5;
    rc[0].right = 32;
    rc[0].bottom = 22;
    rc[1].left = 5;
    rc[1].top = 24;
    rc[1].right = 32;
    rc[1].bottom = 41;
    rc[2].left = 5;
    rc[2].top = 43;
    rc[2].right = 38;
    rc[2].bottom = 60;
    rc[3].left = 34;
    rc[3].top = 5;
    rc[3].right = 60;
    rc[3].bottom = 22;
    rc[4].left = 34;
    rc[4].top = 24;
    rc[4].right = 60;
    rc[4].bottom = 41;
    rc[5].left = 40;
    rc[5].top = 43;
    rc[5].right = 73;
    rc[5].bottom = 60;
    rc[6].left = 62;
    rc[6].top = 5;
    rc[6].right = 88;
    rc[6].bottom = 22;
    rc[7].left = 62;
    rc[7].top = 24;
    rc[7].right = 88;
    rc[7].bottom = 41;
    rc[8].left = 75;
    rc[8].top = 43;
    rc[8].right = 108;
    rc[8].bottom = 60;
    rc[9].left = 90;
    rc[9].top = 5;
    rc[9].right = 116;
    rc[9].bottom = 22;
    rc[10].left = 90;
    rc[10].top = 24;
    rc[10].right = 116;
    rc[10].bottom = 41;
    rc[11].left = 118;
    rc[11].top = 5;
    rc[11].right = 144;
    rc[11].bottom = 22;
    rc[12].left = 118;
    rc[12].top = 24;
    rc[12].right = 144;
    rc[12].bottom = 41;
    rc[13].left = 110;
    rc[13].top = 43;
    rc[13].right = 142;
    rc[13].bottom = 60;
    rc[14].left = 146;
    rc[14].top = 5;
    rc[14].right = 172;
    rc[14].bottom = 22;
    rc[15].left = 146;
    rc[15].top = 24;
    rc[15].right = 172;
    rc[15].bottom = 41;
    rc[16].left = 144;
    rc[16].top = 43;
    rc[16].right = 176;
    rc[16].bottom = 60;
    rc[17].left = 174;
    rc[17].top = 5;
    rc[17].right = 200;
    rc[17].bottom = 22;
    rc[18].left = 174;
    rc[18].top = 24;
    rc[18].right = 200;
    rc[18].bottom = 41;
    rc[19].left = 178;
    rc[19].top = 43;
    rc[19].right = 210;
    rc[19].bottom = 60;
    rc[20].left = 202;
    rc[20].top = 5;
    rc[20].right = 228;
    rc[20].bottom = 22;
    rc[21].left = 202;
    rc[21].top = 24;
    rc[21].right = 228;
    rc[21].bottom = 41;
    rc[22].left = 212;
    rc[22].top = 43;
    rc[22].right = 244;
    rc[22].bottom = 60;
    rc[23].left = 230;
    rc[23].top = 5;
    rc[23].right = 256;
    rc[23].bottom = 22;
    rc[24].left = 230;
    rc[24].top = 24;
    rc[24].right = 256;
    rc[24].bottom = 41;
    rc[25].left = 246;
    rc[25].top = 43;
    rc[25].right = 278;
    rc[25].bottom = 60;
    rc[26].left = 258;
    rc[26].top = 5;
    rc[26].right = 284;
    rc[26].bottom = 22;
    rc[27].left = 258;
    rc[27].top = 24;
    rc[27].right = 284;
    rc[27].bottom = 41;
    rc[28].left = 286;
    rc[28].top = 5;
    rc[28].right = 312;
    rc[28].bottom = 22;
    rc[29].left = 286;
    rc[29].top = 24;
    rc[29].right = 312;
    rc[29].bottom = 41;
    rc[30].left = 280;
    rc[30].top = 43;
    rc[30].right = 312;
    rc[30].bottom = 60;
}

void GameSetting(QPainter *dc, QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned char text4[10] = { 0 };
    unsigned char text3[10] = { 0 };
    unsigned char text2[10] = { 0 };
    unsigned char text[10] = { 0 };
    char back[60] = { 0 };
    char level[60] = { 0 };
    NM_RECT rcLabel = { 33, 60, 93, 80 };
    NM_RECT rcBox = { 93, 58, 250, 78 };
    NM_RECT rcLabel2 = { 33, 110, 93, 130 };
    NM_RECT rcBox2 = { 93, 108, 250, 128 };
    NM_RECT rcOk = { 80, 160, 125, 180 };
    NM_RECT rcCancel = { 180, 160, 225, 180 };
    T_StudyWordEnv *env = 0;
    QRgb color = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->settingFirst)
            env->settingFirst = NM_FALSE;
        CS_NODE_STRUCT node = *env->back;
        NM_JudgeSettingWord(node.word, (unsigned char *)back);
        node = *env->level;
        NM_JudgeSettingWord(node.word, (unsigned char *)level);
        CTRL_TR((char *)text4, "Background")
        CTRL_TR((char *)text3, "Level")
        CTRL_TR((char *)text2, "OK")
        CTRL_TR((char *)text, "Cancel")
        NM_FillBoxWithBitmap(pStarsWarMemDC, 0, 0, 320, 240, env->settingPic);
        GamesShowGameTitle(pStarsWarMemDC);
        NM_FillBoxWithBitmap(pStarsWarMemDC, rcBox.left, rcBox.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(pStarsWarMemDC, rcBox2.left, rcBox2.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(pStarsWarMemDC, rcBox.right - 18, rcBox.top, 18, 20, env->rightPic);
        NM_FillBoxWithBitmap(pStarsWarMemDC, rcBox2.right - 18, rcBox2.top, 18, 20, env->rightPic);
        if (NM_GetWindow()->colorGroup().foreground().rgb() == 0xffffffff) {
            color = NM_SetTextColor(pStarsWarMemDC, 0xffffff);
        } else {
            color = NM_SetTextColor(pStarsWarMemDC, 0);
        }
        NM_DrawText(pStarsWarMemDC, (char *)text4, -1, &rcLabel, 9);
        NM_Rectangle(pStarsWarMemDC, rcBox.left, rcBox.top, rcBox.right, rcBox.bottom);
        NM_DrawText(pStarsWarMemDC, back, -1, &rcBox, 12);
        NM_DrawText(pStarsWarMemDC, (char *)text3, -1, &rcLabel2, 9);
        NM_Rectangle(pStarsWarMemDC, rcBox2.left, rcBox2.top, rcBox2.right, rcBox2.bottom);
        NM_DrawText(pStarsWarMemDC, level, -1, &rcBox2, 12);
        NM_FillBoxWithBitmap(pStarsWarMemDC, rcOk.left, rcOk.top, 45, 20, env->buttonPic);
        NM_FillBoxWithBitmap(pStarsWarMemDC, rcCancel.left, rcCancel.top, 45, 20, env->buttonPic);
        NM_DrawText(pStarsWarMemDC, (char *)text2, -1, &rcOk, 12);
        NM_DrawText(pStarsWarMemDC, (char *)text, -1, &rcCancel, 12);
        switch (env->settingSel) {
        case 0:
            NM_Rectangle(pStarsWarMemDC, rcBox.left + 1, rcBox.top + 1, rcBox.left + 18,
                rcBox.bottom - 1);
            break;
        case 1:
            NM_Rectangle(pStarsWarMemDC, rcBox.right - 18, rcBox.top + 1, rcBox.right - 1,
                rcBox.bottom - 1);
            break;
        case 2:
            NM_Rectangle(pStarsWarMemDC, rcBox2.left + 1, rcBox2.top + 1, rcBox2.left + 18,
                rcBox2.bottom - 1);
            break;
        case 3:
            NM_Rectangle(pStarsWarMemDC, rcBox2.right - 18, rcBox2.top + 1, rcBox2.right - 1,
                rcBox2.bottom - 1);
            break;
        case 4:
            NM_Rectangle(pStarsWarMemDC, rcOk.left, rcOk.top, rcOk.right, rcOk.bottom);
            break;
        case 5:
            NM_Rectangle(pStarsWarMemDC, rcCancel.left, rcCancel.top, rcCancel.right,
                rcCancel.bottom);
        }
        NM_BitBlt(pStarsWarMemDC, 0, 0, 320, 240, dc, 0, 0, 0);
        NM_SetTextColor(pStarsWarMemDC, color);
    }
}

void InputKey(NM_LONG key)
{
    char rest[258] = { 0 };
#ifdef NOAH_HOST_PORT
    if (key != 27 && strlen(acInputWords) > sizeof(acInputWords) - 3)
        return;
#endif
    switch (key) {
    case 0:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "q");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "q");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 1:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "a");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "a");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 2:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "z");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "z");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 3:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "w");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "w");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 4:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "s");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "s");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 5:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "x");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "x");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 6:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "e");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "e");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 7:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "d");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "d");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 8:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "c");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "c");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 9:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "r");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "r");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 10:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "f");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "f");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 11:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "t");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "t");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 12:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "g");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "g");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 13:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "v");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "v");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 14:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "y");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "y");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 15:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "h");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "h");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 16:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "b");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "b");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 17:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "u");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "u");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 18:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "j");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "j");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 19:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "n");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "n");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 20:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "i");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "i");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 21:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "k");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "k");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 22:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "m");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "m");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 23:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "o");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "o");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 24:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "l");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "l");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 25:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, " ");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, " ");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 26:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, "p");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, "p");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 27:
        if (acInputWords[0] && uiPrompState) {
#ifdef NOAH_HOST_PORT                   /* they overlap */
            memmove(&acInputWords[uiPrompState - 1], acInputWords + uiPrompState,
                strlen(acInputWords + uiPrompState) + 1);
#else
            strcpy(&acInputWords[uiPrompState - 1], acInputWords + uiPrompState);
#endif
            uiPrompState--;
        }
        return;
    case 28:
        if (uiPrompState == strlen(acInputWords)) {
            strcat(acInputWords, ",");
        } else {
            strcpy(rest, acInputWords + uiPrompState);
            strcpy(acInputWords + uiPrompState, ",");
            strcpy(&acInputWords[uiPrompState + 1], rest);
        }
        uiPrompState++;
        return;
    case 29:
        if (acInputWords[0] && uiPrompState < strlen(acInputWords))
            strcpy(acInputWords + uiPrompState, &acInputWords[uiPrompState + 1]);
        return;
    case 30:
        GameKeyDown(0, 16, 134, 0);
    }
}

void GameSettingLButtonDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
    T_Difficulty difficulty;
    NM_RECT rcBox = { 93, 58, 250, 78 };
    NM_RECT rcBox2 = { 93, 108, 250, 128 };
    NM_RECT rcOk = { 80, 160, 125, 180 };
    NM_RECT rcCancel = { 180, 160, 225, 180 };
    NM_RECT rcClose = { 300, 3, 319, 22 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (x >= rcBox.left && x <= rcBox.left + 18 && y >= rcBox.top && y <= rcBox.bottom) {
            env->back = env->back->prev;
            env->settingSel = 0;
            SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
            return;
        }
        if (x >= rcBox.right - 18 && x <= rcBox.right && y >= rcBox.top && y <= rcBox.bottom) {
            env->settingSel = 1;
            env->back = env->back->next;
            SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
            return;
        }
        if (x >= rcBox2.left && x <= rcBox2.left + 18 && y >= rcBox2.top && y <= rcBox2.bottom) {
            env->settingSel = 2;
            env->level = env->level->prev;
            SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
            return;
        }
        if (x >= rcBox2.right - 18 && x <= rcBox2.right && y >= rcBox2.top && y <= rcBox2.bottom) {
            env->settingSel = 3;
            env->level = env->level->next;
            SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
            return;
        }
        if (x >= rcOk.left && x <= rcOk.right && y >= rcOk.top && y <= rcOk.bottom) {
            CS_NODE_STRUCT node = *env->back;
            difficulty.back = node.value;
            node = *env->level;
            difficulty.level = node.value;
            NM_SetupDifficultyAndBgPic(&difficulty);
            env->settingSel = 4;
            env->state = SW_STATE_PLAY;
            GM_InitRes(hwnd);
            DrawGameplayWindow(hwnd, g_StarsWarhdc, 0);
            return;
        }
        if ((x >= rcCancel.left && x <= rcCancel.right && y >= rcCancel.top &&
                y <= rcCancel.bottom) || (x >= rcClose.left && x <= rcClose.right &&
                y >= rcClose.top && y <= rcClose.bottom)) {
            env->settingSel = 5;
            if (env->byMenu == 1) {
                SWStarsWarNoKeyDown();
                env->state = SW_STATE_DICT;
                GamesShowDictSel(pStarsWarMemDC, g_StarsWarhdc);
                return;
            }
            SWStarsWarStopKeyDown();
        }
    }
}

void GameSettingKeyDown(QWidget *hwnd, NM_LONG message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        switch (wParam) {
        case CTRL_KEY_DOWN:
            env->settingSel = env->settingSel != 5 ? (env->settingSel + 1) : 0;
            break;
        case CTRL_KEY_UP:
            env->settingSel = env->settingSel ? (env->settingSel - 1) : 5;
            break;
        case CTRL_KEY_LEFT:
            switch (env->settingSel) {
            case 0:
                env->back = env->back->prev;
                break;
            case 2:
                env->level = env->level->prev;
                break;
            }
            break;
        case CTRL_KEY_RIGHT:
            switch (env->settingSel) {
            case 1:
                env->back = env->back->next;
                break;
            case 3:
                env->level = env->level->next;
                break;
            }
            break;
        case CTRL_KEY_OK:
            switch (env->settingSel) {
            case 1:
                env->back = env->back->next;
                break;
            case 3:
                env->level = env->level->next;
                break;
            case 0:
                env->back = env->back->prev;
                break;
            case 2:
                env->level = env->level->prev;
                break;
            case 4: {
                T_Difficulty difficulty;
                CS_NODE_STRUCT node = *env->back;
                difficulty.back = node.value;
                node = *env->level;
                difficulty.level = node.value;
                NM_SetupDifficultyAndBgPic(&difficulty);
                env->state = SW_STATE_PLAY;
                GM_InitRes(NM_GetWindow());
                DrawGameplayWindow(NM_GetWindow(), g_StarsWarhdc, 0);
                return;
            }
            case 5:
                if (env->byMenu == 1) {
                    SWStarsWarNoKeyDown();
                    env->state = SW_STATE_DICT;
                    GamesShowDictSel(pStarsWarMemDC, g_StarsWarhdc);
                    return;
                }
                SWStarsWarStopKeyDown();
                return;
            }
            break;
        default:
            return;
        }
        SWPutMessage(hwnd, NM_MSG_SETCURSOR, 0, 0);
    }
}

void GamePlayingLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
    unsigned short i = 0;
    char text[258] = { 0 };
    NM_RECT rcClose = { 300, 3, 319, 22 };
    NM_RECT rcArea = { 2, 177, 318, 240 };
    int fit = 0;
    NM_SIZE size = { 0, 0 };
    if (x >= rcClose.left && x <= rcClose.right && y >= rcClose.top && y <= rcClose.bottom) {
        puts("---------------GamePlayingLButtonDown----------");
        SWStarsWarKyeNoDown(hwnd, wParam, lParam);
        return;
    }
    if (x >= rcArea.left && x <= rcArea.right && y >= rcArea.top && y <= rcArea.bottom) {
        NM_RECT rects[37];
        GameInitImeangle(rects);
        i = 0;
        while (i < 31) {
            if (x >= rects[i].left + 2 && x <= rects[i].right + 2 && y >= rects[i].top + 177 &&
                    y <= rects[i].bottom + 177) {
                NM_GetTextExtentPoint(pStarsWarMemDC, acInputWords, strlen(acInputWords), 0x7fffffff,
                    &fit, 0, 0, &size);
                if (i != 27 && i != 29 && i != 30 && size.cx >= 247)
                    return;
                InputKey(i);
                iImeCurStation = i;
                return;
            }
            i++;
        }
    }
}
