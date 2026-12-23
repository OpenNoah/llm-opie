#include "studywords.h"

NM_LONG GameQLookWords()
{
    QWidget *hwnd = NM_GetWindow();
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 101;
    env->look.dc = (QPainter *)NM_GetDC(hwnd);
    SWInitData(env->look.dc);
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
    env->look.memDC = (QPainter *)NM_CreateCompatibleDCEx(env->look.dc, 320, 240);
    NM_SelectFont(env->look.memDC, env->font);
    NM_SetBkMode(env->look.memDC, 0);
    env->dictSel = 4;
    while (1) {
        if (env->quit == 1)
            break;
        NM_NeplayerProcess();
    }
    StopVoice();
    DestroyMp3();
    if (env->words)
        SWReleaseWordsList();
    NM_DestroyLogFont(env->font);
    NM_DeleteMemDC(env->look.memDC);
    NM_ReleaseDC(env->look.dc);
    FJXX_DictFinal();
    SWQLookWordsInitData();
    memset(NM_GetStudyWordEnvPtr(), 0, sizeof(T_StudyWordEnv));
    NM_ClearScreen();
    env->game = 0;
    NM_SendMessage(NM_GetWindow(), 1001, 0, 0);
    return 0;
}

void SWQLookWordsOkKeyorSoftKey1Down()
{
    unsigned short i = 0;
    unsigned short chosen = 0;
    unsigned short left = 1;
    T_LookWord *words = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        words = env->look.words;
        SWGetHardLevel(&left);
        if (env->left < left)
            left = env->left;
        env->done += left;
        i = 0;
        while (i < left * 2) {
            words += i;
            if (words->marked)
                chosen++;
            words = env->look.words;
            i++;
        }
        if (!chosen || left < chosen) {
            env->wrong += left;
        } else {
            i = 0;
            while (i < left) {
                words += i;
                if (words->marked) {
                    env->right++;
                } else {
                    env->wrong++;
                }
                words = env->look.words;
                i++;
            }
        }
        if (env->look.words) {
            free(env->look.words);
            env->look.words = 0;
        }
        env->look.sel = 0;
        if (env->last) {
            env->state = SW_STATE_FINISH;
            SWQLookWordsShowFinishPic(env->look.dc);
            return;
        }
        env->state = SW_STATE_PROMPT;
        SWQLookWordsShowPrompt(env->look.dc);
    }
}

void SWQLookWordsKyeNoDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->state = SW_STATE_SETTING;
        env->cur = env->words->next;
        env->done = 0;
        env->right = 0;
        env->wrong = 0;
        env->last = NM_FALSE;
        StopVoice();
        SWQLookWordsShowSeting(env->look.dc);
    }
}

void SWQLookWordsStopKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        SWQLookWordsNoKeyDown();
        env->quit = NM_TRUE;
    }
}

NM_LONG StudyWordQLookWords(unsigned char *para)
{
    unsigned short id = 0;
    unsigned short count = 0;
    unsigned char text[30] = { 0 };
    QWidget *hwnd = NM_GetWindow();
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 101;
    CTRL_TR((char *)text, "Loading...")
    NM_Prompt(text, 1);
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = hwnd;
    msg.wParam = 142;
    msg.message = NM_MSG_KEYDOWN;
    env->look.dc = (QPainter *)NM_GetDC(hwnd);
    SWInitData(env->look.dc);
    SWGetWordsID(para, &id, &count);
    if (SWGetQLookWordsList(id, count) != 0)
        return 101;
    env->cur = env->words->next;
    env->look.memDC = (QPainter *)NM_CreateCompatibleDCEx(env->look.dc, 320, 240);
    NM_SelectFont(env->look.memDC, env->font);
    NM_SetBkMode(env->look.memDC, 0);
    env->settingSel = 4;
    while (1) {
        if (env->quit == 1)
            break;
        if (NM_PeekAndGetMsg(&msg) == 0) {
            SWQLookWordsNoKeyDown();
            break;
        }
        NM_NeplayerProcess();
    }
    StopVoice();
    DestroyMp3();
    if (env->words)
        SWReleaseWordsList();
    NM_DestroyLogFont(env->font);
    NM_DeleteMemDC(env->look.memDC);
    NM_ReleaseDC(env->look.dc);
    SWQLookWordsInitData();
    memset(NM_GetStudyWordEnvPtr(), 0, sizeof(T_StudyWordEnv));
    NM_ClearScreen();
    env->game = 0;
    return 0;
}

void SWQLookWordsplayAnimateLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env)
        env->stopAnimate = NM_TRUE;
}

void SWQLookWordsShowSeting(QPainter *dc)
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
    NM_DWORD fit = 0;
    T_StudyWordEnv *env = 0;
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
        NM_FillBoxWithBitmap(env->look.memDC, 0, 0, 320, 240, env->settingPic);
        GamesShowGameTitle(env->look.memDC);
        NM_FillBoxWithBitmap(env->look.memDC, rcBox.left, rcBox.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(env->look.memDC, rcBox2.left, rcBox2.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(env->look.memDC, rcBox.right - 18, rcBox.top, 18, 20, env->rightPic);
        NM_FillBoxWithBitmap(env->look.memDC, rcBox2.right - 18, rcBox2.top, 18, 20, env->rightPic);
        if (NM_GetWindow()->colorGroup().foreground().rgb() == 0xffffffff) {
            fit = NM_SetTextColor(env->look.memDC, 0xffffff);
        } else {
            fit = NM_SetTextColor(env->look.memDC, 0);
        }
        NM_DrawText(env->look.memDC, (char *)text4, -1, &rcLabel, 9);
        NM_Rectangle(env->look.memDC, rcBox.left, rcBox.top, rcBox.right, rcBox.bottom);
        NM_DrawText(env->look.memDC, back, -1, &rcBox, 12);
        NM_DrawText(env->look.memDC, (char *)text3, -1, &rcLabel2, 9);
        NM_Rectangle(env->look.memDC, rcBox2.left, rcBox2.top, rcBox2.right, rcBox2.bottom);
        NM_DrawText(env->look.memDC, level, -1, &rcBox2, 12);
        NM_FillBoxWithBitmap(env->look.memDC, rcOk.left, rcOk.top, 45, 20, env->buttonPic);
        NM_FillBoxWithBitmap(env->look.memDC, rcCancel.left, rcCancel.top, 45, 20, env->buttonPic);
        NM_DrawText(env->look.memDC, (char *)text2, -1, &rcOk, 12);
        NM_DrawText(env->look.memDC, (char *)text, -1, &rcCancel, 12);
        switch (env->settingSel) {
        case 0:
            NM_Rectangle(env->look.memDC, rcBox.left + 1, rcBox.top + 1, rcBox.left + 18,
                rcBox.bottom - 1);
            break;
        case 1:
            NM_Rectangle(env->look.memDC, rcBox.right - 18, rcBox.top + 1, rcBox.right - 1,
                rcBox.bottom - 1);
            break;
        case 2:
            NM_Rectangle(env->look.memDC, rcBox2.left + 1, rcBox2.top + 1, rcBox2.left + 18,
                rcBox2.bottom - 1);
            break;
        case 3:
            NM_Rectangle(env->look.memDC, rcBox2.right - 18, rcBox2.top + 1, rcBox2.right - 1,
                rcBox2.bottom - 1);
            break;
        case 4:
            NM_Rectangle(env->look.memDC, rcOk.left, rcOk.top, rcOk.right, rcOk.bottom);
            break;
        case 5:
            NM_Rectangle(env->look.memDC, rcCancel.left, rcCancel.top, rcCancel.right,
                rcCancel.bottom);
        }
        NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
        NM_SetTextColor(env->look.memDC, fit);
    }
}

void SWQLookWordsShowPromptPic(QPainter *dc)
{
    QPixmap pic;
    NM_LONG ret = 0;
    unsigned short fit = 0;
    unsigned char name[] = "sawfish-tooltips.png";
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return;
    ret = InitBgPicture(&pic, name);
    fit = 0;
    while (!fit) {
        NM_FillBoxWithBitmap(env->look.memDC, 150, 65, 47, 47, &pic);
        NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
        usleep(100000);
        NM_SetBrushColor(env->look.memDC, 0xffffff);
        NM_FillBox(env->look.memDC, 150, 65, 47, 47);
        NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
        usleep(100000);
        fit++;
    }
    NM_FillBoxWithBitmap(env->look.memDC, 150, 65, 47, 47, &pic);
    NM_UnloadBitmap(&pic);
    NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
}

void SWQLookWordSettingLButtonDown(NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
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
            SWQLookWordsShowSeting(env->look.dc);
        }
        if (x >= rcBox.right - 18 && x <= rcBox.right && y >= rcBox.top && y <= rcBox.bottom) {
            env->back = env->back->next;
            env->settingSel = 1;
            SWQLookWordsShowSeting(env->look.dc);
        }
        if (x >= rcBox2.left && x <= rcBox2.left + 18 && y >= rcBox2.top && y <= rcBox2.bottom) {
            env->level = env->level->prev;
            env->settingSel = 2;
            SWQLookWordsShowSeting(env->look.dc);
        }
        if (x >= rcBox2.right - 18 && x <= rcBox2.right && y >= rcBox2.top && y <= rcBox2.bottom) {
            env->level = env->level->next;
            env->settingSel = 3;
            SWQLookWordsShowSeting(env->look.dc);
        }
        if (x >= rcOk.left && x <= rcOk.right && y >= rcOk.top && y <= rcOk.bottom) {
            env->settingSel = 4;
            env->state = SW_STATE_PROMPT;
            memset(&env->setting, 0, sizeof(env->setting));
            CS_NODE_STRUCT node = *env->back;
            env->setting.back = node.value;
            node = *env->level;
            env->setting.level = node.value;
            SWQLookWordsShowPrompt(env->look.dc);
        }
        if ((x >= rcCancel.left && x <= rcCancel.right && y >= rcCancel.top &&
                y <= rcCancel.bottom) || (x >= rcClose.left && x <= rcClose.right &&
                y >= rcClose.top && y <= rcClose.bottom)) {
            if (env->byMenu == 1) {
                SWQLookWordsNoKeyDown();
                env->state = SW_STATE_DICT;
                GamesShowDictSel(env->look.memDC, env->look.dc);
                return;
            }
            SWQLookWordsStopKeyDown();
        }
    }
}

void SWQLookWordsSettingLeftKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!env->settingSel) {
            env->back = env->back->prev;
            SWQLookWordsShowSeting(env->look.dc);
            return;
        }
        if (env->settingSel == 2) {
            env->level = env->level->prev;
            SWQLookWordsShowSeting(env->look.dc);
        }
    }
}

void SWQLookWordsShowPrompt(QPainter *dc)
{
    NM_RECT rcArea = { 40, 50, 130, 100 };
    unsigned char text[100] = { 0 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        SWQLookWordsSetWordsList();
        NM_SetBrushColor(env->look.memDC, 0xffffff);
        NM_FillBox(env->look.memDC, 0, 0, 320, 240);
        GamesShowGameTitle(env->look.memDC);
        GamesShowGameTitleCount(env->look.memDC);
        NM_SetBrushColor(env->look.memDC, 0xc0c0c0);
        NM_FillBox(env->look.memDC, 40, 50, 110, 100);
        NM_SetTextColor(env->look.memDC, 0xff0000);
        CTRL_TR((char *)text, "Attention:The Word will appear soon.")
        NM_DrawText(env->look.memDC, (char *)text, -1, &rcArea, 1033);
        NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
        NM_SetTextColor(env->look.memDC, 0);
        SWQLookWordsShowPromptPic(dc);
        env->state = SW_STATE_SHOW;
        SWQLookWordsShowTestWords(dc);
    }
}

void SWQLookWordsSetWordsList()
{
    unsigned short wordSize = 0;
    unsigned short size = 0;
    unsigned short i = 0;
    unsigned short j = 0;
    unsigned short k = 0;
    unsigned short left = 1;
    char text[65] = { 0 };
    char word1[66] = { 0 };
    char word2[66] = { 0 };
    RandomWordNode *first = 0;
    RandomWordNode *tail = 0;
    RandomWordNode *fit = 0;
    T_WordNode *cur = 0;
    T_WordNode *cur2 = 0;
    T_WordNode *cur3 = 0;
    tempEntry *entry = 0;
    NM_LONG again = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        entry = (tempEntry *)malloc(sizeof(tempEntry));
        memset(entry, 0, sizeof(tempEntry));
        env->total = env->words->index - 1;
        env->left = env->words->index - env->cur->index;
        first = (RandomWordNode *)malloc(sizeof(RandomWordNode));
        memset(first, 0, sizeof(RandomWordNode));
        tail = first;
        i = 0;
        while (i < 4) {
            RandomWordNode *node = 0;
            node = (RandomWordNode *)malloc(sizeof(RandomWordNode));
            memset(node, 0, sizeof(RandomWordNode));
            tail->next = node;
            tail = node;
            i++;
        }
        SWGetHardLevel(&left);
        wordSize = sizeof(T_LookWord);
        if (env->left < left)
            left = env->left;
        size = wordSize * left * 2;
        if (env->look.words) {
            free(env->look.words);
            env->look.words = 0;
        }
        env->look.words = (T_LookWord *)malloc(size);
        memset(env->look.words, 0, size);
        cur = env->cur;
        i = 0;
        while (i < left) {
            if (strlen(env->cur->text) >= 61) {
                /* the cast only for the vendor's order of instructions */
                strncpy(text, (char *)*(unsigned char **)&env->cur->text, 60);
                strcpy((char *)env->look.words, text);
            } else {
                strcpy((char *)env->look.words, env->cur->text);
            }
            env->cur = env->cur->next;
            env->look.words++;
            memset(text, 0, sizeof(text));
            i++;
        }
        env->cur = cur;
        cur2 = env->cur;
        cur3 = env->cur;
        i = 0;
        while (i < left) {
            GetRandomWordsList((unsigned char *)env->cur->text, first, 5);
            if (!i) {
                tail = first;
                j = 0;
                while (j < 5) {
                    if (tail->word.head[0]) {
                        DispatchWordContent(entry, (unsigned char *)tail);
                        GamesFilterWord(entry->word);
                        k = 0;
                        while (k < left) {
                            if (!strcmp(cur2->text, entry->word)) {
                                tail = tail->next;
                                cur2 = cur3;
                                break;
                            }
                            cur2 = cur2->next;
                            k++;
                        }
                        if (k == left)
                            break;
                    }
                    j++;
                }
                cur2 = cur3;
                strcpy(word1, entry->word);
            }
            if (i == 1) {
                tail = first;
                j = 0;
                while (j < 5) {
                    if (tail->word.head[0]) {
                        DispatchWordContent(entry, (unsigned char *)tail);
                        GamesFilterWord(entry->word);
                        if (!strcmp(word1, entry->word)) {
                            tail = tail->next;
                        } else {
                            k = 0;
                            while (k < left) {
                                if (!strcmp(cur2->text, entry->word)) {
                                    tail = tail->next;
                                    cur2 = cur3;
                                    again = 1;
                                    break;
                                }
                                cur2 = cur2->next;
                                again = 0;
                                k++;
                            }
                            if (!again) {
                                strcpy(word2, entry->word);
                                break;
                            }
                        }
                    }
                    j++;
                }
                cur2 = cur3;
            }
            if (i == 2) {
                tail = first;
                j = 0;
                while (j < 5) {
                    if (tail->word.head[0]) {
                        DispatchWordContent(entry, (unsigned char *)tail);
                        GamesFilterWord(entry->word);
                        if (!strcmp(word1, entry->word) || !strcmp(word2, entry->word)) {
                            tail = tail->next;
                        } else {
                            k = 0;
                            while (k < left) {
                                if (!strcmp(cur2->text, entry->word)) {
                                    tail = tail->next;
                                    cur2 = cur3;
                                    again = 1;
                                    break;
                                }
                                cur2 = cur2->next;
                                again = 0;
                                k++;
                            }
                            if (!again)
                                break;
                        }
                    }
                    j++;
                }
            }
            strcpy((char *)env->look.words, entry->word);
            cur = env->cur;
            env->cur = env->cur->next;
            memset(entry, 0, 632);      /* vendor: not all of it */
            tail = first;
            j = 0;
            while (j < 5) {
                memset(&tail->word, 0, sizeof(tail->word));
                tail = tail->next;
                j++;
            }
            env->look.words++;
            i++;
        }
        env->look.words -= left * 2;
        left = left * 2;
        SWGetRandomArray(env->look.order, left);
        if (env->words->index - cur->index == 1)
            env->last = NM_TRUE;
        i = 0;
        while (i < 4) {
            tail = first;
            while (tail->next) {
                fit = tail;
                tail = tail->next;
            }
            free(tail);
            tail = 0;
            fit->next = 0;
            i++;
        }
        free(first);
        first = 0;
        if (entry) {
            free(entry);
            entry = 0;
        }
    }
}

void SWQLookWordsSettingRightKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->settingSel == 1) {
            env->back = env->back->next;
            SWQLookWordsShowSeting(env->look.dc);
            return;
        }
        if (env->settingSel == 3) {
            env->level = env->level->next;
            SWQLookWordsShowSeting(env->look.dc);
        }
    }
}

void SWQLookWordUpKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env && env->look.sel) {
        env->look.sel--;
        SWQLookWordsShowAllWords();
    }
}

void SWQLookWordsRandomShowTestWords(QPainter *dc, unsigned char *word, unsigned short bottom,
    unsigned short top)
{
    short len = 0;
    unsigned short posX = 0;
    unsigned short posY = 0;
    int fit = 0;
    NM_SIZE size = { 0, 0 };
    char text[61] = { 0 };
    unsigned short height = 0;
    NM_RECT rcArea = { 0, 0, 0, 0 };
    unsigned short limit = 0;
    len = strlen((char *)word);
    if (len >= 51) {
        strncpy(text, (char *)word, 50);
        len = 50;
    } else {
        strcpy(text, (char *)word);
    }
    NM_GetTextExtentPoint(dc, text, len, 0x7fffffff, &fit, 0, 0, &size);
    height = size.cy;
    limit = (bottom - height) + 1;
    SWQLookWordsGetWordPositon(320, limit, top, &posX, &posY);
    if (size.cx + posX >= 321) {
        if (size.cx >= 641 && size.cx < 960) {
            limit = (bottom - (height * 3)) + 1;
            SWQLookWordsGetWordPositon(320, limit, top, &posX, &posY);
            rcArea.left = 0;
            rcArea.top = posY;
            rcArea.right = 320;
            rcArea.bottom = posY + height * 3;
            NM_DrawText(dc, text, -1, &rcArea, 1033);
        }
        if (size.cx >= 321 && size.cx < 640) {
            limit = (bottom - (height * 2)) + 1;
            SWQLookWordsGetWordPositon(320, limit, top, &posX, &posY);
            rcArea.left = 0;
            rcArea.top = posY;
            rcArea.right = 320;
            rcArea.bottom = posY + height * 2;
            NM_DrawText(dc, text, -1, &rcArea, 1033);
        }
        if (size.cx >= 320)
            return;
        limit = (bottom - height) + 1;
        SWQLookWordsGetWordPositon(320, limit, top, &posX, &posY);
        rcArea.left = 0;
        rcArea.top = posY;
        rcArea.right = 320;
        rcArea.bottom = posY + height;
        NM_DrawText(dc, text, -1, &rcArea, 1033);
        return;
    }
    rcArea.left = posX;
    rcArea.top = posY;
    rcArea.right = 320;
    rcArea.bottom = posY + height;
    NM_DrawText(dc, text, -1, &rcArea, 1033);
}

void SWQLookWordDownKeyDown()
{
    T_StudyWordEnv *env = 0;
    unsigned short left = 1;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        SWGetHardLevel(&left);
        if (env->left < left)
            left = env->left;
        if (env->look.sel != left * 2 - 1) {
            env->look.sel++;
            SWQLookWordsShowAllWords();
        }
    }
}

void SWQLookWordsGetWordPositon(unsigned short w, unsigned short h, unsigned short top,
    unsigned short *x, unsigned short *y)
{
    srand(time(0));
    *x = (unsigned short)rand() % w;
    do {
        *y = (unsigned short)rand() % h;
    } while (*y < top);
}

void SWQLookWordsShowAllWords()
{
    unsigned short i = 0;
    unsigned short top = 0;
    unsigned short bottom = 0;
    unsigned short left2 = 0;
    unsigned short left = 1;
    NM_RECT rcArea = { 25, 57, 40, 72 };
    NM_RECT rcArea2 = { 22, 54, 298, 74 };
    T_LookWord *words = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        top = rcArea2.top;
        bottom = rcArea2.bottom;
        left2 = rcArea2.left;
        SWDrawBackGroundPic(env->look.memDC);
        SWGetHardLevel(&left);
        if (env->left < left)
            left = env->left;
        words = env->look.words;
        i = 0;
        while (i < left * 2) {
            NM_Rectangle(env->look.memDC, rcArea.left, rcArea.top + i * 26, rcArea.right,
                rcArea.bottom + i * 26);
            words += env->look.order[i];
            rcArea2.top = top + i * 26;
            rcArea2.bottom = bottom + i * 26;
            rcArea2.left = rcArea.right + 5;
            NM_DrawText(env->look.memDC, (char *)words->text, -1, &rcArea2, 1033);
            if (words->marked) {
                NM_MoveTo(env->look.memDC, rcArea.left, rcArea.top + i * 26 + 7);
                NM_LineTo(env->look.memDC, rcArea.left + 8, rcArea.bottom + i * 26);
                NM_MoveTo(env->look.memDC, rcArea.left + 8, rcArea.bottom + i * 26);
                NM_LineTo(env->look.memDC, rcArea.right, rcArea.bottom + i * 26 - 15);
            }
            words = env->look.words;
            i++;
        }
        NM_Rectangle(env->look.memDC, left2, top + env->look.sel * 26, rcArea2.right,
            bottom + env->look.sel * 26);
        GamesShowGameTitle(env->look.memDC);
        GamesShowGameTitleCount(env->look.memDC);
        NM_BitBlt(env->look.memDC, 0, 0, 320, 240, env->look.dc, 0, 0, 0);
    }
}

void SWQLookWordsSettingUpKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!env->settingSel) {
            env->settingSel = 5;
            SWQLookWordsShowSeting(env->look.dc);
            return;
        }
        env->settingSel--;
        SWQLookWordsShowSeting(env->look.dc);
    }
}

void SWQLookWordAnswerLButtonDown(NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short i = 0;
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
    unsigned short rowTop = 0;
    unsigned short rowBottom = 0;
    unsigned short hit = 0;
    unsigned short left = 1;
    NM_RECT rcArea = { 22, 54, 298, 76 };
    NM_RECT rcClose = { 300, 3, 319, 22 };
    T_LookWord *words = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (x >= rcClose.left && x <= rcClose.right && y >= rcClose.top && y <= rcClose.bottom) {
            SWQLookWordsKyeNoDown();
            return;
        }
        SWGetHardLevel(&left);
        if (env->left < left)
            left = env->left;
        i = 0;
        while (i < left * 2) {
            rowTop = rcArea.top + (i * 26);
            rowBottom = rcArea.bottom + (i * 26);
            if (x >= rcArea.left && x <= rcArea.right && y >= rowTop && y <= rowBottom) {
                hit = 0;
                break;
            }
            hit = 1;
            i++;
        }
        if (hit != 1) {
            env->look.sel = i;
            words = env->look.words;
            words += env->look.order[env->look.sel];
            if (words->marked) {
                words->marked = NM_FALSE;
            } else {
                words->marked = NM_TRUE;
            }
            SWQLookWordsShowAllWords();
        }
    }
}

void SWQLookWordsShowFinishPic(QPainter *dc)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        SWDrawBackGroundPic(env->look.memDC);
        GamesShowGameTitle(env->look.memDC);
        GamesShowGameTitleCount(env->look.memDC);
        NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
        SWDrawFinishPic(NM_GetWindow(), env->right, env->total);
    }
}

void SWQLookWordsNoKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->look.words) {
            free(env->look.words);
            env->look.words = 0;
        }
        if (env->animateTimer) {
            NM_Delete_Timer(env->animateTimer);
            env->animateTimer = 0;
        }
        if (env->animate) {
            FreeAnimateRes(env->animate);
            env->animate = 0;
        }
    }
}

void SWQLookWordRightKeyDown()
{
    T_LookWord *words = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        words = env->look.words;
        words += env->look.order[env->look.sel];
        if (words->marked) {
            words->marked = NM_FALSE;
        } else {
            words->marked = NM_TRUE;
        }
        SWQLookWordsShowAllWords();
    }
}

void SWQLookWordsInitData()
{
    unsigned short i = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->look.words = 0;
        env->look.sel = 0;
        i = 0;
        while (i < 6) {
            env->look.order[i] = 0;
            i++;
        }
        env->look.memDC = 0;
        env->look.dc = 0;
        SWUnloadPicture();
    }
}

void SWQLookWordsSettingDownKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->settingSel == 5) {
            env->settingSel = 0;
            SWQLookWordsShowSeting(env->look.dc);
            return;
        }
        env->settingSel++;
        SWQLookWordsShowSeting(env->look.dc);
    }
}

void SWQLookWordsSettingSoftKey1KeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        switch (env->settingSel) {
        case 0:
            env->back = env->back->prev;
            SWQLookWordsShowSeting(env->look.dc);
            return;
        case 1:
            env->back = env->back->next;
            SWQLookWordsShowSeting(env->look.dc);
            return;
        case 2:
            env->level = env->level->prev;
            SWQLookWordsShowSeting(env->look.dc);
            return;
        case 3:
            env->level = env->level->next;
            SWQLookWordsShowSeting(env->look.dc);
            return;
        case 4: {
            env->state = SW_STATE_PROMPT;
            memset(&env->setting, 0, sizeof(env->setting));
            CS_NODE_STRUCT node = *env->back;
            env->setting.back = node.value;
            node = *env->level;
            env->setting.level = node.value;
            SWQLookWordsShowPrompt(env->look.dc);
            return;
        }
        case 5:
            if (env->byMenu == 1) {
                SWQLookWordsNoKeyDown();
                env->state = SW_STATE_DICT;
                GamesShowDictSel(env->look.memDC, env->look.dc);
                return;
            }
            SWQLookWordsStopKeyDown();
        }
    }
}

NM_LONG SWQLookWordsMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam)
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
            GamesShowDictSel(env->look.memDC, env->look.dc);
            break;
        }
        env->state = SW_STATE_SETTING;
        SWQLookWordsShowSeting(env->look.dc);
        }
        break;
    case NM_MSG_KEYDOWN:
        if (env->state == SW_STATE_FINISH && wParam != 176) {
            env->stopAnimate = NM_TRUE;
            break;
        }
        switch (wParam) {
        case CTRL_KEY_UP:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectUpKeyDown(env->look.memDC, env->look.dc);
                break;
            case SW_STATE_SETTING:
                SWQLookWordsSettingUpKeyDown();
                break;
            case SW_STATE_PLAY:
                SWQLookWordUpKeyDown();
                break;
            }
            break;
        case CTRL_KEY_DOWN:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectDownKeyDown(env->look.memDC, env->look.dc);
                break;
            case SW_STATE_SETTING:
                SWQLookWordsSettingDownKeyDown();
                break;
            case SW_STATE_PLAY:
                SWQLookWordDownKeyDown();
                break;
            }
            break;
        case CTRL_KEY_LEFT:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectLeftKeyDown(env->look.memDC, env->look.dc);
                break;
            case SW_STATE_SETTING:
                SWQLookWordsSettingLeftKeyDown();
                break;
            }
            break;
        case CTRL_KEY_RIGHT:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectRightKeyDown(env->look.memDC, env->look.dc);
                break;
            case SW_STATE_SETTING:
                SWQLookWordsSettingRightKeyDown();
                break;
            case SW_STATE_PLAY:
                SWQLookWordRightKeyDown();
                break;
            }
            break;
        case CTRL_KEY_OK:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectSoftKey1KeyDown(env->look.memDC, env->look.dc);
                break;
            case SW_STATE_SETTING:
                SWQLookWordsSettingSoftKey1KeyDown();
                break;
            case SW_STATE_PLAY:
                SWQLookWordsOkKeyorSoftKey1Down();
                break;
            }
            break;
        case CTRL_KEY_NO:
            if (env->byMenu != 1)
                break;
            SWQLookWordsNoKeyDown();
            switch (env->state) {
            case SW_STATE_DICT:
                env->quit = NM_TRUE;
                break;
            case SW_STATE_SETTING:
                env->state = SW_STATE_DICT;
                GamesShowDictSel(env->look.memDC, env->look.dc);
                break;
            case SW_STATE_PROMPT:
            case SW_STATE_PLAY:
                SWQLookWordsKyeNoDown();
                break;
            }
        }
        break;
    case NM_MSG_KEYUP:
        break;
    case NM_MSG_LBUTTONUP:
        break;
    case NM_MSG_LBUTTONDOWN:
        switch (env->state) {
        case SW_STATE_DICT:
            GamesDictSelectLButtonDown(env->look.memDC, env->look.dc, lParam);
            break;
        case SW_STATE_SETTING:
            SWQLookWordSettingLButtonDown(wParam, lParam);
            break;
        case SW_STATE_PLAY:
            SWQLookWordAnswerLButtonDown(wParam, lParam);
            break;
        case SW_STATE_FINISH:
            SWQLookWordsplayAnimateLButtonDown(hwnd, wParam, lParam);
        }
        GamesHelpLButtonDown(lParam);
        break;
    case SW_MSG_ANIMATE:
        switch (env->state) {
        case SW_STATE_FINISH:
        SWDisplayAnimate(env->look.memDC, env->look.dc);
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
            SWQLookWordsStopKeyDown();
            break;
        case 1013:
            GameContinueMp3Play();
            if (env->animateTimer)
                NM_Control_Timer(env->animateTimer, 1);
            env->paused = NM_FALSE;
            break;
        case 1012:
            GamePauseMp3Play();
            if (env->animateTimer)
                NM_Control_Timer(env->animateTimer, 0);
            env->paused = NM_TRUE;
        }
    }
    }
    return 0;
}

void SWQLookWordsShowTestWords(QPainter *dc)
{
    unsigned short left = 1;
    T_LookWord *words = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        NM_SetBrushColor(env->look.memDC, 0xffffff);
        NM_FillBox(env->look.memDC, 0, 0, 320, 240);
        words = env->look.words;
        SWGetHardLevel(&left);
        if (env->left < left)
            left = env->left;
        GamesShowGameTitle(env->look.memDC);
        GamesShowGameTitleCount(env->look.memDC);
        switch (left) {
        case 1:
            SWQLookWordsRandomShowTestWords(env->look.memDC, (unsigned char *)words, 240, 26);
            NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
            usleep(300000);
            break;
        case 2:
            SWQLookWordsRandomShowTestWords(env->look.memDC, (unsigned char *)words, 122, 26);
            NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
            words++;
            usleep(300000);
            SWQLookWordsRandomShowTestWords(env->look.memDC, (unsigned char *)words, 240, 122);
            NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
            usleep(300000);
            break;
        case 3:
            SWQLookWordsRandomShowTestWords(env->look.memDC, (unsigned char *)words, 90, 26);
            NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
            words++;
            usleep(300000);
            SWQLookWordsRandomShowTestWords(env->look.memDC, (unsigned char *)words, 154, 90);
            NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
            words++;
            usleep(300000);
            SWQLookWordsRandomShowTestWords(env->look.memDC, (unsigned char *)words, 240, 154);
            NM_BitBlt(env->look.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
            usleep(300000);
        }
        env->state = SW_STATE_PLAY;
        StopVoice();
        SWQLookWordsShowAllWords();
    }
}
