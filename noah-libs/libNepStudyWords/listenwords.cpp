/*
 * listenwords.cpp: "smash egg": a word is spoken, one of four eggs has its meaning. Click an
 * egg to see what it has, once more to smash it.
 */
#include "studywords.h"

extern "C" {
/* the pictures of each style: closed, open, smashed and wrong, smashed and right */
const char *atEggPic[5][4] = {
    { "zjd_egg1.png", "help.png", "zjd_danke1.png", "zjd_jinhua1.png" },
    { "zjd_egg2.png", "help.png", "zjd_danke2.png", "zjd_jinhua2.png" },
    { "zjd_egg3.png", "help.png", "zjd_danke3.png", "zjd_jinhua3.png" },
    { "zjd_egg4.png", "help.png", "zjd_danke4.png", "zjd_jinhua4.png" },
    { "zjd_egg5.png", "help.png", "zjd_danke5.png", "zjd_jinhua5.png" }
};
}

NM_LONG GameListenWords()
{
    QWidget *hwnd = NM_GetWindow();
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 102;
    env->listen.dc = (QPainter *)NM_GetDC(hwnd);
    SWInitData(env->listen.dc);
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
    env->listen.memDC = (QPainter *)NM_CreateCompatibleDCEx(env->listen.dc, 320, 240);
    NM_SelectFont(env->listen.memDC, env->font);
    NM_SetBkMode(env->listen.memDC, 0);
    char voicePath[100] = { 0 };
    strcpy(voicePath, getenv("OPIEDIR"));
    strcat(voicePath, "/data/");
    Speakword_Init(voicePath);
    env->dictSel = 4;
    while (1) {
        if (env->quit == 1)
            break;
        NM_NeplayerProcess();
    }
    StopVoice();
    DestroyMp3();
    Speakword_Final();
    if (env->words)
        SWReleaseWordsList();
    NM_DestroyLogFont(env->font);
    NM_DeleteMemDC(env->listen.memDC);
    NM_ReleaseDC(env->listen.dc);
    FJXX_DictFinal();
    SWUnloadPicture();
    memset(NM_GetStudyWordEnvPtr(), 0, sizeof(T_StudyWordEnv));
    NM_ClearScreen();
    env->game = 0;
    NM_SendMessage(NM_GetWindow(), 1001, 0, 0);
    return 0;
}

void SWListenWordsRightKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->listen.sel == 3) {
            env->listen.sel = 0;
            SWListenWordsShowAllWords();
            return;
        }
        env->listen.sel++;
        SWListenWordsShowAllWords();
    }
}

NM_LONG StudyWordListenWords(unsigned char *para)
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
    env->listen.dc = (QPainter *)NM_GetDC(hwnd);
    SWInitData(env->listen.dc);
    SWGetWordsID(para, &id, &count);
    if (SWGetWordsList(id, count) != 0)
        return 102;
    env->cur = env->words->next;
    env->listen.memDC = (QPainter *)NM_CreateCompatibleDCEx(env->listen.dc, 320, 240);
    NM_SelectFont(env->listen.memDC, env->font);
    NM_SetBkMode(env->listen.memDC, 0);
    char voicePath[100] = { 0 };
    strcpy(voicePath, getenv("OPIEDIR"));
    strcat(voicePath, "/data/");
    Speakword_Init(voicePath);
    env->settingSel = 4;
    while (1) {
        if (env->quit == 1)
            break;
        if (NM_PeekAndGetMsg(&msg) == 0) {
            SWListenWordsNoKeyDown();
            break;
        }
        NM_NeplayerProcess();
    }
    StopVoice();
    DestroyMp3();
    Speakword_Final();
    if (env->words)
        SWReleaseWordsList();
    NM_DestroyLogFont(env->font);
    NM_DeleteMemDC(env->listen.memDC);
    NM_ReleaseDC(env->listen.dc);
    env->listen.dc = 0;
    SWUnloadPicture();
    memset(NM_GetStudyWordEnvPtr(), 0, sizeof(T_StudyWordEnv));
    NM_ClearScreen();
    env->game = 0;
    return 0;
}

void SWListenWordsplayAnimateLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env)
        env->stopAnimate = NM_TRUE;
}

void SWListenWordsShowSeting(QPainter *dc)
{
    unsigned char text4[10] = { 0 };
    unsigned char text3[10] = { 0 };
    unsigned char text2[10] = { 0 };
    unsigned char text[10] = { 0 };
    char back[60] = { 0 };
    char style[60] = { 0 };
    NM_RECT rcLabel = { 33, 60, 93, 80 };
    NM_RECT rcBox = { 93, 58, 250, 78 };
    NM_RECT rcLabel2 = { 33, 110, 93, 130 };
    NM_RECT rcBox2 = { 93, 108, 250, 128 };
    NM_RECT rcOk = { 80, 160, 125, 180 };
    NM_RECT rcCancel = { 180, 160, 225, 180 };
    NM_DWORD color = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->settingFirst)
            env->settingFirst = NM_FALSE;
        CS_NODE_STRUCT node = *env->back;
        NM_JudgeSettingWord(node.word, (unsigned char *)back);
        node = *env->style;
        NM_JudgeSettingWord(node.word, (unsigned char *)style);
        CTRL_TR((char *)text4, "Background")
        CTRL_TR((char *)text3, "Style")
        CTRL_TR((char *)text2, "OK")
        CTRL_TR((char *)text, "Cancel")
        NM_FillBoxWithBitmap(env->listen.memDC, 0, 0, 320, 240, env->settingPic);
        GamesShowGameTitle(env->listen.memDC);
        NM_FillBoxWithBitmap(env->listen.memDC, rcBox.left, rcBox.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(env->listen.memDC, rcBox2.left, rcBox2.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(env->listen.memDC, rcBox.right - 18, rcBox.top, 18, 20, env->rightPic);
        NM_FillBoxWithBitmap(env->listen.memDC, rcBox2.right - 18, rcBox2.top, 18, 20,
            env->rightPic);
        if (NM_GetWindow()->colorGroup().foreground().rgb() == 0xffffffff) {
            color = NM_SetTextColor(env->listen.memDC, 0xffffff);
        } else {
            color = NM_SetTextColor(env->listen.memDC, 0);
        }
        NM_DrawText(env->listen.memDC, (char *)text4, -1, &rcLabel, 9);
        NM_Rectangle(env->listen.memDC, rcBox.left, rcBox.top, rcBox.right, rcBox.bottom);
        NM_DrawText(env->listen.memDC, back, -1, &rcBox, 36);
        NM_DrawText(env->listen.memDC, (char *)text3, -1, &rcLabel2, 9);
        NM_Rectangle(env->listen.memDC, rcBox2.left, rcBox2.top, rcBox2.right, rcBox2.bottom);
        NM_DrawText(env->listen.memDC, style, -1, &rcBox2, 12);
        NM_FillBoxWithBitmap(env->listen.memDC, rcOk.left, rcOk.top, 45, 20, env->buttonPic);
        NM_FillBoxWithBitmap(env->listen.memDC, rcCancel.left, rcCancel.top, 45, 20,
            env->buttonPic);
        NM_DrawText(env->listen.memDC, (char *)text2, -1, &rcOk, 12);
        NM_DrawText(env->listen.memDC, (char *)text, -1, &rcCancel, 12);
        switch (env->settingSel) {
        case 0:
            NM_Rectangle(env->listen.memDC, rcBox.left + 1, rcBox.top + 1, rcBox.left + 18,
                rcBox.bottom - 1);
            break;
        case 1:
            NM_Rectangle(env->listen.memDC, rcBox.right - 18, rcBox.top + 1, rcBox.right - 1,
                rcBox.bottom - 1);
            break;
        case 2:
            NM_Rectangle(env->listen.memDC, rcBox2.left + 1, rcBox2.top + 1, rcBox2.left + 18,
                rcBox2.bottom - 1);
            break;
        case 3:
            NM_Rectangle(env->listen.memDC, rcBox2.right - 18, rcBox2.top + 1, rcBox2.right - 1,
                rcBox2.bottom - 1);
            break;
        case 4:
            NM_Rectangle(env->listen.memDC, rcOk.left, rcOk.top, rcOk.right, rcOk.bottom);
            break;
        case 5:
            NM_Rectangle(env->listen.memDC, rcCancel.left, rcCancel.top, rcCancel.right,
                rcCancel.bottom);
        }
        NM_BitBlt(env->listen.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
        NM_SetTextColor(env->listen.memDC, color);
    }
}

void SWListenWordsKyeNoDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->state = SW_STATE_SETTING;
        env->cur = env->words->next;
        env->done = 0;
        env->right = 0;
        env->last = NM_FALSE;
        StopVoice();
        SWListenWordsShowSeting(env->listen.dc);
    }
}

void SWListenWordsSetWordsList()
{
    unsigned short cardSize = 0;
    unsigned short size = 0;
    unsigned short i = 0;
    NM_LONG len = 0;
    char utf8[400] = { 0 };
    T_WordNode *cur = 0;
    T_WordNode *cur2 = 0;
    RandomWordNode *first = 0;
    RandomWordNode *tail = 0;
    RandomWordNode *last = 0;
    unsigned char mean[101] = { 0 };
    tempEntry *entry = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        entry = (tempEntry *)malloc(sizeof(tempEntry));
        memset(entry, 0, sizeof(tempEntry));
        first = (RandomWordNode *)malloc(sizeof(RandomWordNode));
        memset(first, 0, sizeof(RandomWordNode));
        tail = first;
        i = 0;
        while (i < 2) {
            RandomWordNode *node = 0;
            node = (RandomWordNode *)malloc(sizeof(RandomWordNode));
            memset(node, 0, sizeof(RandomWordNode));
            tail->next = node;
            tail = node;
            i++;
        }
        cardSize = sizeof(T_Card);
        cur = env->cur;
        size = cardSize * 5;
        if (env->listen.cards)
            SWListenWordsFreeWordsNodes();
        env->listen.cards = (T_Card *)malloc(size);
        memset(env->listen.cards, 0, size);
        i = 0;
        while (i < 2) {
            len = strlen(env->cur->text);
            env->listen.cards->text = (unsigned char *)malloc(len + 1);
            memset(env->listen.cards->text, 0, len + 1);
            strcpy((char *)env->listen.cards->text, env->cur->text);
            cur2 = env->cur;
            env->cur = env->cur->next;
            env->listen.cards++;
            i++;
        }
        GetRandomWordsList((unsigned char *)cur->text, first, 3);
        tail = first;
        i = 0;
        while (i < 3) {
            if (tail->word.head[0])
                DispatchWordContent(entry, (unsigned char *)tail);
            if (strlen(entry->mean) >= 101) {
                memset(mean, 0, sizeof(mean));
                strncpy((char *)mean, entry->mean, 100);
                memset(entry->mean, 0, sizeof(entry->mean));
                strcpy(entry->mean, (char *)mean);
            }
            NM_gb2312_conv_to_utf8((unsigned char *)entry->mean, (unsigned char *)utf8);
            len = strlen(utf8);
            env->listen.cards->text = (unsigned char *)malloc(len + 1);
            memset(env->listen.cards->text, 0, len + 1);
            strcpy((char *)env->listen.cards->text, utf8);
            memset(utf8, 0, sizeof(utf8));
            memset(entry, 0, sizeof(tempEntry));
            env->listen.cards++;
            tail = tail->next;
            i++;
        }
        env->listen.cards -= 5;
        SWGetRandomArray(env->listen.order, 4);
        if (env->words->index - cur2->index == 1)
            env->last = NM_TRUE;
        i = 0;
        while (i < 2) {
            tail = first;
            while (tail->next) {
                last = tail;
                tail = tail->next;
            }
            free(tail);
            tail = 0;
            last->next = 0;
            i++;
        }
        free(first);
        first = 0;
        free(entry);
        entry = 0;
    }
}

void SWListenWordsSettingLButtonDown(NM_WPARAM wParam, NM_LPARAM lParam)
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
            SWListenWordsShowSeting(env->listen.dc);
        }
        if (x >= rcBox.right - 18 && x <= rcBox.right && y >= rcBox.top && y <= rcBox.bottom) {
            env->back = env->back->next;
            env->settingSel = 1;
            SWListenWordsShowSeting(env->listen.dc);
        }
        if (x >= rcBox2.left && x <= rcBox2.left + 18 && y >= rcBox2.top && y <= rcBox2.bottom) {
            env->style = env->style->prev;
            env->settingSel = 2;
            SWListenWordsShowSeting(env->listen.dc);
        }
        if (x >= rcBox2.right - 18 && x <= rcBox2.right && y >= rcBox2.top && y <= rcBox2.bottom) {
            env->style = env->style->next;
            env->settingSel = 3;
            SWListenWordsShowSeting(env->listen.dc);
        }
        if (x >= rcOk.left && x <= rcOk.right && y >= rcOk.top && y <= rcOk.bottom) {
            env->settingSel = 4;
            env->state = SW_STATE_PLAY;
            CS_NODE_STRUCT node = *env->back;
            env->setting.back = node.value;
            node = *env->style;
            env->setting.style = node.value;
            env->total = (env->words->index - 1) / 2;
            SWListenWordsSetWordsList();
            if (SpeakwordExistsByHeadword((char *)env->listen.cards->text) != 0) {
                SpeakwordByHeadword((char *)env->listen.cards->text);
                SWListenWordsShowAllWords();
            } else {
                env->state = SW_STATE_ANSWER;
                env->listen.noVoice = NM_TRUE;
                SWListenWordsShowRightAnswer();
            }
        }
        if ((x >= rcCancel.left && x <= rcCancel.right && y >= rcCancel.top &&
                y <= rcCancel.bottom) || (x >= rcClose.left && x <= rcClose.right &&
                y >= rcClose.top && y <= rcClose.bottom)) {
            if (env->byMenu == 1) {
                SWListenWordsNoKeyDown();
                env->state = SW_STATE_DICT;
                GamesShowDictSel(env->listen.memDC, env->listen.dc);
                return;
            }
            SWListenWordsStopKeyDown();
        }
    }
}

void SWListenWordsShowNext(QWidget *hwnd)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        SWListenWordsFreeWordsNodes();
        env->listen.sel = 0;
        if (env->last) {
            env->state = SW_STATE_FINISH;
            SWListenWordsShowFinishPic(hwnd);
            return;
        }
        SWListenWordsSetWordsList();
        if (SpeakwordExistsByHeadword((char *)env->listen.cards->text) != 0) {
            SpeakwordByHeadword((char *)env->listen.cards->text);
            SWListenWordsShowAllWords();
            return;
        }
        env->state = SW_STATE_ANSWER;
        env->listen.noVoice = NM_TRUE;
        SWListenWordsShowRightAnswer();
    }
}

void SWListenWordsShowAllWords()
{
    NM_RECT rcEgg = { 7, 34, 80, 130 };
    NM_RECT rcArea = { 1, 148, 320, 166 };
    unsigned char name[60] = { 0 };
    unsigned short top = 0;
    unsigned short bottom = 0;
    unsigned short style = 0;
    unsigned short i = 0;
    QPixmap pic2;
    NM_LONG ret = 0;
    T_Card *cards = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return;
    top = rcArea.top;
    bottom = rcArea.bottom;
    SWDrawBackGroundPic(env->listen.memDC);
    SWGetStyle(&style);
    cards = env->listen.cards + 1;
    i = 0;
    while (i < 4) {
        cards += env->listen.order[i];
        if (cards->open) {
            if (cards->done) {
                env->done++;
                if (!env->listen.order[i]) {
                    strcpy((char *)name, atEggPic[style][3]);
                    env->right++;
                    env->listen.hit = NM_TRUE;
                } else {
                    strcpy((char *)name, atEggPic[style][2]);
                    env->listen.missed = NM_TRUE;
                }
            } else {
                strcpy((char *)name, atEggPic[style][1]);
            }
        } else {
            strcpy((char *)name, atEggPic[style][0]);
        }
        ret = InitBgPicture(&pic2, name);
        NM_FillBoxWithBitmap(env->listen.memDC, rcEgg.left + i * 76 + 2, rcEgg.top + 3,
            rcEgg.right - rcEgg.left - 4, rcEgg.bottom - rcEgg.top - 6, &pic2);
        NM_UnloadBitmap(&pic2);
        NM_Rectangle(env->listen.memDC, rcEgg.left + i * 76, rcEgg.top, rcEgg.right + i * 76,
            rcEgg.bottom);
        rcArea.top = top + i * 20;
        rcArea.bottom = bottom + i * 20;
        if (cards->open) {
            NM_LONG brush = NM_SetBrushColor(env->listen.memDC, 0xc0c0c0);
            NM_FillBox(env->listen.memDC, rcArea.left, rcArea.top, 320, 20);
        }
        NM_DrawText(env->listen.memDC, (char *)cards->text, -1, &rcArea, 1033);
        cards = env->listen.cards + 1;
        i++;
    }
    NM_Rectangle(env->listen.memDC, rcEgg.left + env->listen.sel * 76 + 1, rcEgg.top + 1,
        rcEgg.right + env->listen.sel * 76 - 1, rcEgg.bottom - 1);
    GamesShowGameTitle(env->listen.memDC);
    GamesShowGameTitleCount(env->listen.memDC);
    {
    QPixmap pic;
    char path[100];
    memset(path, 0, sizeof(path));
    strcpy(path, getenv("OPIEDIR"));
    strcat(path, "/pics/np1000/Acsync/volume.png");
    if (NM_LoadBitmap(0, &pic, path) != 0)
        printf("----------------PicPath=%s---------------------\n", path);
    NM_FillBoxWithBitmap(env->listen.memDC, 260, 3, 19, 19, &pic);
    NM_UnloadBitmap(&pic);
    }
    NM_BitBlt(env->listen.memDC, 0, 0, 320, 240, env->listen.dc, 0, 0, 0);
}

void SWListenWordsAnswerLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
    NM_RECT rcEgg = { 7, 34, 80, 130 };
    NM_RECT rcClose = { 300, 3, 319, 22 };
    NM_RECT rcVoice = { 260, 3, 279, 22 };
    unsigned short i = 0;
    unsigned short left = 0;
    unsigned short right = 0;
    unsigned short hit = 0;
    T_Card *cards = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (x >= rcClose.left && x <= rcClose.right && y >= rcClose.top && y <= rcClose.bottom) {
            SWListenWordsKyeNoDown();
            return;
        }
        if (x >= rcVoice.left && x <= rcVoice.right && y >= rcVoice.top && y <= rcVoice.bottom) {
            if (env->state == SW_STATE_PLAY) {
                if (SpeakwordExistsByHeadword((char *)env->listen.cards->text) != 0)
                    SpeakwordByHeadword((char *)env->listen.cards->text);
            }
            return;
        }
        i = 0;
        while (i < 4) {
            left = rcEgg.left + (i * 76);
            right = rcEgg.right + (i * 76);
            if (y >= rcEgg.top && y <= rcEgg.bottom && x >= left && x <= right) {
                hit = 0;
                break;
            }
            hit = 1;
            i++;
        }
        if (hit != 1) {
            env->listen.sel = i;
            cards = env->listen.cards + 1;
            cards += env->listen.order[env->listen.sel];
            if (cards->open) {
                cards->done = NM_TRUE;
                SWListenWordsShowAllWords();
            } else {
                cards->open = NM_TRUE;
                cards->done = NM_FALSE;
                cards = env->listen.cards + 1;
                i = 0;
                while (i < 4) {
                    cards += env->listen.order[i];
                    if (i != env->listen.sel)
                        cards->open = NM_FALSE;
                    cards = env->listen.cards + 1;
                    i++;
                }
                SWListenWordsShowAllWords();
                PlayGameSmashEgg();
            }
        }
        if (env->listen.hit) {
            env->listen.hit = NM_FALSE;
            usleep(500000);
            SWListenWordsShowNext(hwnd);
        }
        if (env->listen.missed) {
            env->listen.missed = NM_FALSE;
            env->state = SW_STATE_ANSWER;
            SWListenWordsShowRightAnswer();
        }
    }
}

void SWListenWordsSettingLeftKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!env->settingSel) {
            env->back = env->back->prev;
            SWListenWordsShowSeting(env->listen.dc);
            return;
        }
        if (env->settingSel == 2) {
            env->style = env->style->prev;
            SWListenWordsShowSeting(env->listen.dc);
        }
    }
}

void SWListenWordsLeftKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!env->listen.sel) {
            env->listen.sel = 3;
            SWListenWordsShowAllWords();
            return;
        }
        env->listen.sel--;
        SWListenWordsShowAllWords();
    }
}

NM_LONG SWListenWordsMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam)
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
            GamesShowDictSel(env->listen.memDC, env->listen.dc);
            break;
        }
        env->state = SW_STATE_SETTING;
        SWListenWordsShowSeting(env->listen.dc);
        }
        break;
    case NM_MSG_KEYDOWN:
        if (env->state == SW_STATE_FINISH && wParam != 176) {
            env->stopAnimate = NM_TRUE;
            break;
        }
        switch (wParam) {
        case 144:
            if (env->state == SW_STATE_PLAY) {
                if (SpeakwordExistsByHeadword((char *)env->listen.cards->text) != 0)
                    SpeakwordByHeadword((char *)env->listen.cards->text);
            }
            break;
        case CTRL_KEY_UP:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectUpKeyDown(env->listen.memDC, env->listen.dc);
                break;
            case SW_STATE_SETTING:
                SWListenWordsSettingUpKeyDown();
                break;
            }
            break;
        case CTRL_KEY_DOWN:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectDownKeyDown(env->listen.memDC, env->listen.dc);
                break;
            case SW_STATE_SETTING:
                SWListenWordsSettingDownKeyDown();
                break;
            }
            break;
        case CTRL_KEY_RIGHT:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectRightKeyDown(env->listen.memDC, env->listen.dc);
                break;
            case SW_STATE_SETTING:
                SWListenWordsSettingRightKeyDown();
                break;
            case SW_STATE_PLAY:
                SWListenWordsRightKeyDown();
                break;
            }
            break;
        case CTRL_KEY_LEFT:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectLeftKeyDown(env->listen.memDC, env->listen.dc);
                break;
            case SW_STATE_SETTING:
                SWListenWordsSettingLeftKeyDown();
                break;
            case SW_STATE_PLAY:
                SWListenWordsLeftKeyDown();
                break;
            }
            break;
        case CTRL_KEY_OK:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectSoftKey1KeyDown(env->listen.memDC, env->listen.dc);
                break;
            case SW_STATE_SETTING:
                SWListenWordsSettingSoftKey1KeyDown();
                break;
            case SW_STATE_PLAY:
                SWListenWordsOkKeyorSoftKey1Down(hwnd);
                break;
            case SW_STATE_ANSWER:
                SWListenWordsRightAnwserKeyDown(hwnd, wParam, lParam);
                break;
            }
            break;
        case CTRL_KEY_NO:
            if (env->byMenu != 1)
                break;
            SWListenWordsNoKeyDown();
            switch (env->state) {
            case SW_STATE_DICT:
                env->quit = NM_TRUE;
                break;
            case SW_STATE_SETTING:
                env->state = SW_STATE_DICT;
                GamesShowDictSel(env->listen.memDC, env->listen.dc);
                break;
            case SW_STATE_PLAY:
                SWListenWordsKyeNoDown();
                break;
            case SW_STATE_ANSWER:
                SWListenWordsRightAnwserKeyDown(hwnd, wParam, lParam);
                break;
            }
        }
        break;
    case NM_MSG_LBUTTONDOWN:
        switch (env->state) {
        case SW_STATE_DICT:
            GamesDictSelectLButtonDown(env->listen.memDC, env->listen.dc, lParam);
            break;
        case SW_STATE_SETTING:
            SWListenWordsSettingLButtonDown(wParam, lParam);
            break;
        case SW_STATE_PLAY:
            SWListenWordsAnswerLButtonDown(hwnd, wParam, lParam);
            break;
        case SW_STATE_ANSWER:
            SWListenWordsRightAnwserKeyDown(hwnd, wParam, lParam);
            break;
        case SW_STATE_FINISH:
            SWListenWordsplayAnimateLButtonDown(hwnd, wParam, lParam);
        }
        GamesHelpLButtonDown(lParam);
        return 0;
    case SW_MSG_ANIMATE:
        switch (env->state) {
        case SW_STATE_FINISH:
        SWDisplayAnimate(env->listen.memDC, env->listen.dc);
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
            SWListenWordsStopKeyDown();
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

void SWListenWordsShowRightAnswer()
{
    QPixmap pic;
    NM_RECT rcArea = { 0, 30, 320, 50 };
    NM_RECT rcArea2 = { 10, 60, 50, 80 };
    NM_RECT rcArea3 = { 53, 60, 320, 100 };
    NM_RECT rcArea4 = { 10, 105, 60, 130 };
    NM_RECT rcArea5 = { 63, 105, 320, 240 };
    NM_RECT rcArea6 = { 10, 105, 320, 130 };
    unsigned char text[1536] = { 0 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return;
    SWDrawBackGroundPic(env->listen.memDC);
    GamesShowGameTitle(env->listen.memDC);
    GamesShowGameTitleCount(env->listen.memDC);
    CTRL_TR((char *)text, "Word Information")
    NM_DrawText(env->listen.memDC, (char *)text, -1, &rcArea, 12);
    memset(text, 0, sizeof(text));
    CTRL_TR((char *)text, "Word:")
    NM_DrawText(env->listen.memDC, (char *)text, -1, &rcArea2, 9);
    memset(text, 0, sizeof(text));
    strcpy((char *)text, (char *)env->listen.cards->text);
    NM_DrawText(env->listen.memDC, (char *)text, -1, &rcArea3, 1033);
    memset(text, 0, sizeof(text));
    env->listen.cards++;
    if (env->listen.noVoice) {
        rcArea4.top += 20;
        rcArea4.bottom += 20;
        rcArea5.top += 20;
        NM_SetTextColor(env->listen.memDC, 0xff0000);
        CTRL_TR((char *)text, "Attention:The word has no voice !")
        NM_DrawText(env->listen.memDC, (char *)text, -1, &rcArea6, 1033);
        env->listen.noVoice = NM_FALSE;
        NM_SetTextColor(env->listen.memDC, 0);
        memset(text, 0, sizeof(text));
    }
    CTRL_TR((char *)text, "Expatiation")
    NM_DrawText(env->listen.memDC, (char *)text, -1, &rcArea4, 9);
    memset(text, 0, sizeof(text));
    strcpy((char *)text, (char *)env->listen.cards->text);
    NM_DrawText(env->listen.memDC, (char *)text, -1, &rcArea5, 1033);
    memset(text, 0, sizeof(text));
    env->listen.cards--;
    NM_BitBlt(env->listen.memDC, 0, 0, 320, 240, env->listen.dc, 0, 0, 0);
    SWListenWordsFreeWordsNodes();
    env->listen.sel = 0;
}

void SWListenWordsSettingRightKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->settingSel == 1) {
            env->back = env->back->next;
            SWListenWordsShowSeting(env->listen.dc);
            return;
        }
        if (env->settingSel == 3) {
            env->style = env->style->next;
            SWListenWordsShowSeting(env->listen.dc);
        }
    }
}

void SWListenWordsShowFinishPic(QWidget *hwnd)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        SWDrawBackGroundPic(env->listen.memDC);
        GamesShowGameTitle(env->listen.memDC);
        GamesShowGameTitleCount(env->listen.memDC);
        NM_BitBlt(env->listen.memDC, 0, 0, 320, 240, env->listen.dc, 0, 0, 0);
        SWDrawFinishPic(hwnd, env->right, env->total);
    }
}

void SWListenWordsRightAnwserKeyDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
    T_StudyWordEnv *env = 0;
    NM_RECT rcClose = { 300, 3, 319, 22 };
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!NM_PtInRect(&rcClose, x, y) && ((x != 0) & (y != 0)))
            return;
        if (env->last) {
            env->state = SW_STATE_FINISH;
            SWListenWordsShowFinishPic(hwnd);
            return;
        }
        env->state = SW_STATE_PLAY;
        SWListenWordsSetWordsList();
        if (SpeakwordExistsByHeadword((char *)env->listen.cards->text) != 0) {
            SpeakwordByHeadword((char *)env->listen.cards->text);
            SWListenWordsShowAllWords();
            return;
        }
        env->state = SW_STATE_ANSWER;
        env->listen.noVoice = NM_TRUE;
        SWListenWordsShowRightAnswer();
    }
}

void SWListenWordsSettingUpKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!env->settingSel) {
            env->settingSel = 5;
            SWListenWordsShowSeting(env->listen.dc);
            return;
        }
        env->settingSel--;
        SWListenWordsShowSeting(env->listen.dc);
    }
}

void SWListenWordsSettingDownKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->settingSel == 5) {
            env->settingSel = 0;
            SWListenWordsShowSeting(env->listen.dc);
            return;
        }
        env->settingSel++;
        SWListenWordsShowSeting(env->listen.dc);
    }
}

void SWListenWordsNoKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->listen.cards)
            SWListenWordsFreeWordsNodes();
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

void SWListenWordsOkKeyorSoftKey1Down(QWidget *hwnd)
{
    unsigned short i = 0;
    T_Card *cards = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        cards = env->listen.cards + 1;
        cards += env->listen.order[env->listen.sel];
        if (cards->open) {
            cards->done = NM_TRUE;
            SWListenWordsShowAllWords();
        } else {
            cards->open = NM_TRUE;
            cards->done = NM_FALSE;
            cards = env->listen.cards + 1;
            i = 0;
            while (i < 4) {
                cards += env->listen.order[i];
                if (i != env->listen.sel)
                    cards->open = NM_FALSE;
                cards = env->listen.cards + 1;
                i++;
            }
            SWListenWordsShowAllWords();
            PlayGameSmashEgg();
        }
        if (env->listen.hit) {
            env->listen.hit = NM_FALSE;
            usleep(500000);
            SWListenWordsShowNext(hwnd);
        }
        if (env->listen.missed) {
            env->listen.missed = NM_FALSE;
            env->state = SW_STATE_ANSWER;
            SWListenWordsShowRightAnswer();
        }
    }
}

void SWListenWordsFreeWordsNodes()
{
    unsigned short i = 0;
    T_Card *cards = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env && env->listen.cards) {
        cards = env->listen.cards;
        i = 0;
        while (i < 5) {
            free(cards->text);
            cards->text = 0;
            cards++;
            i++;
        }
        free(env->listen.cards);
        env->listen.cards = 0;
    }
}

void SWListenWordsStopKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        SWListenWordsNoKeyDown();
        env->quit = NM_TRUE;
    }
}

void SWListenWordsSettingSoftKey1KeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        switch (env->settingSel) {
        case 0:
            env->back = env->back->prev;
            SWListenWordsShowSeting(env->listen.dc);
            return;
        case 1:
            env->back = env->back->next;
            SWListenWordsShowSeting(env->listen.dc);
            return;
        case 2:
            env->style = env->style->prev;
            SWListenWordsShowSeting(env->listen.dc);
            return;
        case 3:
            env->style = env->style->next;
            SWListenWordsShowSeting(env->listen.dc);
            return;
        case 4: {
            env->state = SW_STATE_PLAY;
            CS_NODE_STRUCT node = *env->back;
            env->setting.back = node.value;
            node = *env->style;
            env->setting.style = node.value;
            env->total = (env->words->index - 1) / 2;
            SWListenWordsSetWordsList();
            if (SpeakwordExistsByHeadword((char *)env->listen.cards->text) != 0) {
                SpeakwordByHeadword((char *)env->listen.cards->text);
                SWListenWordsShowAllWords();
                return;
            }
            env->state = SW_STATE_ANSWER;
            env->listen.noVoice = NM_TRUE;
            SWListenWordsShowRightAnswer();
            return;
        }
        case 5:
            if (env->byMenu == 1) {
                SWListenWordsNoKeyDown();
                env->state = SW_STATE_DICT;
                GamesShowDictSel(env->listen.memDC, env->listen.dc);
                return;
            }
            SWListenWordsStopKeyDown();
        }
    }
}
