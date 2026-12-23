/*
 * pokewords.cpp: "playing card": up to twelve cards, words and their meanings; all are shown
 * once, then the pairs have to be found before the time is over.
 */
#include "studywords.h"

extern "C" {
/* the pictures of each style: the back of a card, a word, a meaning */
const char *atPokePic[5][3] = {
    { "dcards_card_fore1.png", "dcards_card_back_words1.png", "dcards_card_back_para1.png" },
    { "dcards_card_fore2.png", "dcards_card_back_words2.png", "dcards_card_back_para2.png" },
    { "dcards_card_fore3.png", "dcards_card_back_words3.png", "dcards_card_back_para3.png" },
    { "dcards_card_fore4.png", "dcards_card_back_words4.png", "dcards_card_back_para4.png" },
    { "dcards_card_fore5.png", "dcards_card_back_words5.png", "dcards_card_back_para5.png" }
};
}

void SWPokeWordsKyeNoDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->state = SW_STATE_SETTING;
        env->cur = env->words->next;
        env->done = 0;
        env->last = NM_FALSE;
        StopVoice();
        SWPokeWordsNoKeyDown();
        SWPokeWordsShowSeting(env->poke.dc);
    }
}

void SWPokeWordsSetWordsNodesState()
{
    unsigned short i = 0;
    T_Card *cards = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        cards = env->poke.cards;
        i = 0;
        while (i < env->poke.count) {
            cards->open = NM_FALSE;
            cards->done = NM_FALSE;
            cards++;
            i++;
        }
    }
}

void SWPokeWordsOnBrowserTimer(void *arg)
{
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = (QWidget *)arg;
    msg.message = SW_MSG_BROWSE;
    NM_PutMessage(msg);
}

NM_LONG GamePokeWords()
{
    QWidget *hwnd = NM_GetWindow();
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 103;
    env->poke.dc = (QPainter *)NM_GetDC(hwnd);
    SWInitData(env->poke.dc);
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
    env->poke.memDC = (QPainter *)NM_CreateCompatibleDCEx(env->poke.dc, 320, 240);
    NM_SelectFont(env->poke.memDC, env->font);
    NM_SetBkMode(env->poke.memDC, 0);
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
    NM_DeleteMemDC(env->poke.memDC);
    NM_ReleaseDC(env->poke.dc);
    FJXX_DictFinal();
    SWPokeWordsInitData();
    memset(NM_GetStudyWordEnvPtr(), 0, sizeof(T_StudyWordEnv));
    NM_ClearScreen();
    env->game = 0;
    NM_SendMessage(NM_GetWindow(), 1001, 0, 0);
    return 0;
}

NM_LONG StudyWordPokeWords(unsigned char *para)
{
    unsigned short id = 0;
    unsigned short count = 0;
    unsigned char text[30] = { 0 };
    QWidget *hwnd = NM_GetWindow();
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 103;
    CTRL_TR((char *)text, "Loading...")
    NM_Prompt(text, 1);
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = hwnd;
    msg.wParam = 142;
    msg.message = NM_MSG_KEYDOWN;
    env->poke.dc = (QPainter *)NM_GetDC(hwnd);
    SWInitData(env->poke.dc);
    SWGetWordsID(para, &id, &count);
    if (SWGetWordsList(id, count) != 0)
        return 103;
    env->cur = env->words->next;
    env->poke.memDC = (QPainter *)NM_CreateCompatibleDCEx(env->poke.dc, 320, 240);
    NM_SelectFont(env->poke.memDC, env->font);
    NM_SetBkMode(env->poke.memDC, 0);
    env->settingSel = 6;
    while (1) {
        if (env->quit == 1)
            break;
        if (NM_PeekAndGetMsg(&msg) == 0) {
            SWPokeWordsNoKeyDown();
            break;
        }
        NM_NeplayerProcess();
    }
    StopVoice();
    DestroyMp3();
    if (env->words)
        SWReleaseWordsList();
    NM_DestroyLogFont(env->font);
    NM_DeleteMemDC(env->poke.memDC);
    NM_ReleaseDC(env->poke.dc);
    SWPokeWordsInitData();
    memset(NM_GetStudyWordEnvPtr(), 0, sizeof(T_StudyWordEnv));
    NM_ClearScreen();
    env->game = 0;
    return 0;
}

void SWPokeWordsOnCountTimer(void *arg)
{
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = (QWidget *)arg;
    msg.message = SW_MSG_COUNT;
    NM_PutMessage(msg);
}

void SWPokeWordsShowSeting(QPainter *dc)
{
    unsigned char text5[10] = { 0 };
    unsigned char text4[10] = { 0 };
    unsigned char text3[10] = { 0 };
    unsigned char text2[10] = { 0 };
    char back[60] = { 0 };
    char style[60] = { 0 };
    unsigned char text[10] = { 0 };
    char level[60] = { 0 };
    NM_RECT rcLabel = { 33, 50, 93, 70 };
    NM_RECT rcBox = { 93, 48, 250, 68 };
    NM_RECT rcLabel2 = { 33, 100, 93, 210 };
    NM_RECT rcBox2 = { 93, 98, 250, 118 };
    NM_RECT rcLabel3 = { 33, 150, 93, 170 };
    NM_RECT rcBox3 = { 93, 148, 250, 168 };
    NM_RECT rcOk = { 80, 185, 125, 205 };
    NM_RECT rcCancel = { 180, 185, 225, 205 };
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
        node = *env->level;
        NM_JudgeSettingWord(node.word, (unsigned char *)level);
        CTRL_TR((char *)text5, "Background")
        CTRL_TR((char *)text4, "Style")
        CTRL_TR((char *)text, "Level")
        CTRL_TR((char *)text3, "OK")
        CTRL_TR((char *)text2, "Cancel")
        NM_FillBoxWithBitmap(env->poke.memDC, 0, 0, 320, 240, env->settingPic);
        GamesShowGameTitle(env->poke.memDC);
        NM_FillBoxWithBitmap(env->poke.memDC, rcBox.left, rcBox.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(env->poke.memDC, rcBox2.left, rcBox2.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(env->poke.memDC, rcBox3.left, rcBox3.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(env->poke.memDC, rcBox.right - 18, rcBox.top, 18, 20, env->rightPic);
        NM_FillBoxWithBitmap(env->poke.memDC, rcBox2.right - 18, rcBox2.top, 18, 20, env->rightPic);
        NM_FillBoxWithBitmap(env->poke.memDC, rcBox3.right - 18, rcBox3.top, 18, 20, env->rightPic);
        if (NM_GetWindow()->colorGroup().foreground().rgb() == 0xffffffff) {
            color = NM_SetTextColor(env->poke.memDC, 0xffffff);
        } else {
            color = NM_SetTextColor(env->poke.memDC, 0);
        }
        NM_DrawText(env->poke.memDC, (char *)text5, -1, &rcLabel, 9);
        NM_Rectangle(env->poke.memDC, rcBox.left, rcBox.top, rcBox.right, rcBox.bottom);
        NM_DrawText(env->poke.memDC, back, -1, &rcBox, 36);
        NM_DrawText(env->poke.memDC, (char *)text4, -1, &rcLabel2, 9);
        NM_Rectangle(env->poke.memDC, rcBox2.left, rcBox2.top, rcBox2.right, rcBox2.bottom);
        NM_DrawText(env->poke.memDC, style, -1, &rcBox2, 12);
        NM_DrawText(env->poke.memDC, (char *)text, -1, &rcLabel3, 9);
        NM_Rectangle(env->poke.memDC, rcBox3.left, rcBox3.top, rcBox3.right, rcBox3.bottom);
        NM_DrawText(env->poke.memDC, level, -1, &rcBox3, 12);
        NM_FillBoxWithBitmap(env->poke.memDC, rcOk.left, rcOk.top, 45, 20, env->buttonPic);
        NM_FillBoxWithBitmap(env->poke.memDC, rcCancel.left, rcCancel.top, 45, 20, env->buttonPic);
        NM_DrawText(env->poke.memDC, (char *)text3, -1, &rcOk, 12);
        NM_DrawText(env->poke.memDC, (char *)text2, -1, &rcCancel, 12);
        switch (env->settingSel) {
        case 0:
            NM_Rectangle(env->poke.memDC, rcBox.left + 1, rcBox.top + 1, rcBox.left + 18,
                rcBox.bottom - 1);
            break;
        case 1:
            NM_Rectangle(env->poke.memDC, rcBox.right - 18, rcBox.top + 1, rcBox.right - 1,
                rcBox.bottom - 1);
            break;
        case 2:
            NM_Rectangle(env->poke.memDC, rcBox2.left + 1, rcBox2.top + 1, rcBox2.left + 18,
                rcBox2.bottom - 1);
            break;
        case 3:
            NM_Rectangle(env->poke.memDC, rcBox2.right - 18, rcBox2.top + 1, rcBox2.right - 1,
                rcBox2.bottom - 1);
            break;
        case 4:
            NM_Rectangle(env->poke.memDC, rcBox3.left + 1, rcBox3.top + 1, rcBox3.left + 18,
                rcBox3.bottom - 1);
            break;
        case 5:
            NM_Rectangle(env->poke.memDC, rcBox3.right - 18, rcBox3.top + 1, rcBox3.right - 1,
                rcBox3.bottom - 1);
            break;
        case 6:
            NM_Rectangle(env->poke.memDC, rcOk.left, rcOk.top, rcOk.right, rcOk.bottom);
            break;
        case 7:
            NM_Rectangle(env->poke.memDC, rcCancel.left, rcCancel.top, rcCancel.right,
                rcCancel.bottom);
        }
        NM_BitBlt(env->poke.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
        NM_SetTextColor(env->poke.memDC, color);
    }
}

void SWPokeWordSettingLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
    NM_RECT rcBox = { 93, 48, 250, 68 };
    NM_RECT rcBox2 = { 93, 98, 250, 118 };
    NM_RECT rcBox3 = { 93, 148, 250, 168 };
    NM_RECT rcOk = { 80, 185, 125, 205 };
    NM_RECT rcCancel = { 180, 185, 225, 205 };
    NM_RECT rcClose = { 300, 3, 319, 22 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (x >= rcBox.left && x <= rcBox.left + 18 && y >= rcBox.top && y <= rcBox.bottom) {
            env->back = env->back->prev;
            env->settingSel = 0;
            SWPokeWordsShowSeting(env->poke.dc);
        }
        if (x >= rcBox.right - 18 && x <= rcBox.right && y >= rcBox.top && y <= rcBox.bottom) {
            env->back = env->back->next;
            env->settingSel = 1;
            SWPokeWordsShowSeting(env->poke.dc);
        }
        if (x >= rcBox2.left && x <= rcBox2.left + 18 && y >= rcBox2.top && y <= rcBox2.bottom) {
            env->style = env->style->prev;
            env->settingSel = 2;
            SWPokeWordsShowSeting(env->poke.dc);
        }
        if (x >= rcBox2.right - 18 && x <= rcBox2.right && y >= rcBox2.top && y <= rcBox2.bottom) {
            env->style = env->style->next;
            env->settingSel = 3;
            SWPokeWordsShowSeting(env->poke.dc);
        }
        if (x >= rcBox3.left && x <= rcBox3.left + 18 && y >= rcBox3.top && y <= rcBox3.bottom) {
            env->level = env->level->prev;
            env->settingSel = 4;
            SWPokeWordsShowSeting(env->poke.dc);
        }
        if (x >= rcBox3.right - 18 && x <= rcBox3.right && y >= rcBox3.top && y <= rcBox3.bottom) {
            env->level = env->level->next;
            env->settingSel = 5;
            SWPokeWordsShowSeting(env->poke.dc);
        }
        if (x >= rcOk.left && x <= rcOk.right && y >= rcOk.top && y <= rcOk.bottom) {
            env->state = SW_STATE_BROWSE;
            memset(&env->setting, 0, sizeof(env->setting));
            env->settingSel = 6;
            CS_NODE_STRUCT node = *env->back;
            env->setting.back = node.value;
            node = *env->style;
            env->setting.style = node.value;
            node = *env->level;
            env->setting.level = node.value;
            SWPokeWordsSetWordsList();
            SWPokeWordsBrowseWords(hwnd, env->poke.dc);
        }
        if ((x >= rcCancel.left && x <= rcCancel.right && y >= rcCancel.top &&
                y <= rcCancel.bottom) || (x >= rcClose.left && x <= rcClose.right &&
                y >= rcClose.top && y <= rcClose.bottom)) {
            if (env->byMenu == 1) {
                SWPokeWordsNoKeyDown();
                env->state = SW_STATE_DICT;
                GamesShowDictSel(env->poke.memDC, env->poke.dc);
                return;
            }
            SWPokeWordsStopKeyDown();
        }
    }
}

void SWPokeWordsSettingLeftKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!env->settingSel) {
            env->back = env->back->prev;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        }
        if (env->settingSel == 2) {
            env->style = env->style->prev;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        }
        if (env->settingSel == 4) {
            env->level = env->level->prev;
            SWPokeWordsShowSeting(env->poke.dc);
        }
    }
}

void SWPokeWordsSetWordsList()
{
    unsigned short cardSize = 0;
    unsigned short size = 0;
    unsigned short i = 0;
    NM_LONG len = 0;
    T_WordNode *cur = 0;
    T_Card *card = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!((env->words->index - 1) % 12)) {
            env->total = (env->words->index - 1) / 12;
        } else {
            env->total = (((env->words->index - 1) / 12) + 1);
        }
        env->left = env->words->index - env->cur->index;
        cardSize = sizeof(T_Card);
        if (env->left < env->poke.count)
            env->poke.count = env->left;
        size = env->poke.count * cardSize;
        if (env->poke.cards)
            SWPokeWordsFreeWordsNodes();
        env->poke.cards = (T_Card *)malloc(size);
        memset(env->poke.cards, 0, size);
        i = 0;
        while (i < (env->poke.count >> 1)) {
            len = strlen(env->cur->text);
            env->poke.cards->text = (unsigned char *)malloc(len + 1);
            memset(env->poke.cards->text, 0, len + 1);
            strcpy((char *)env->poke.cards->text, env->cur->text);
            env->cur = env->cur->next;
            card = env->poke.cards + (env->poke.count >> 1);
            len = strlen(env->cur->text);
            card->text = (unsigned char *)malloc(len + 1);
            memset(card->text, 0, len + 1);
            strcpy((char *)card->text, env->cur->text);
            cur = env->cur;
            env->cur = env->cur->next;
            env->poke.cards++;
            i++;
        }
        env->poke.cards -= (env->poke.count >> 1);
        SWGetRandomArray(env->poke.order, env->poke.count);
        if (env->words->index - cur->index == 1)
            env->last = NM_TRUE;
    }
}

void SWPokeWordsOnAnimateTimer(void *arg)
{
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = (QWidget *)arg;
    msg.message = SW_MSG_ANIMATE;
    NM_PutMessage(msg);
}

void SWPokeWordsSettingRightKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->settingSel == 1) {
            env->back = env->back->next;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        }
        if (env->settingSel == 3) {
            env->style = env->style->next;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        }
        if (env->settingSel == 5) {
            env->level = env->level->next;
            SWPokeWordsShowSeting(env->poke.dc);
        }
    }
}

void SWPokeWordsSettingUpKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!env->settingSel) {
            env->settingSel = 7;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        }
        env->settingSel--;
        SWPokeWordsShowSeting(env->poke.dc);
    }
}

void SWPokeWordsBrowseWords(QWidget *hwnd, QPainter *dc)
{
    NM_RECT rcCard = { 6, 31, 53, 107 };
    NM_RECT rcText = { 0, 200, 320, 240 };
    unsigned short style = 0;
    unsigned short level = 1;
    QPixmap pic;
    NM_LONG ret = 0;
    T_Card *cards = 0;
    unsigned char name[60] = { 0 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return;
    SWGetHardLevel(&level);
    if (level == 1 || level == 3) {
        env->poke.time = 99 / level;
    } else {
        env->poke.time = 66;
    }
    SWGetStyle(&style);
    strcpy((char *)name, atPokePic[style][0]);
    ret = InitBgPicture(&pic, name);
    cards = env->poke.cards;
    cards += env->poke.order[0];
    SWDrawBackGroundPic(env->poke.memDC);
    NM_FillBoxWithBitmap(env->poke.memDC, rcCard.left, rcCard.top, rcCard.right - rcCard.left,
        rcCard.bottom - rcCard.top, &pic);
    NM_UnloadBitmap(&pic);
    NM_Rectangle(env->poke.memDC, rcCard.left - 2, rcCard.top - 2, rcCard.right + 2,
        rcCard.bottom + 2);
    NM_Rectangle(env->poke.memDC, rcCard.left - 1, rcCard.top - 1, rcCard.right + 1,
        rcCard.bottom + 1);
    NM_DrawText(env->poke.memDC, (char *)cards->text, -1, &rcText, 1033);
    GamesShowGameTitle(env->poke.memDC);
    GamesShowGameTitleCount(env->poke.memDC);
    NM_BitBlt(env->poke.memDC, 0, 0, 320, 240, dc, 0, 0, 0);
    env->poke.browse = 1;
    NM_Create_Timer(&env->poke.browseTimer, SWPokeWordsOnBrowserTimer, hwnd, 1000, 1);
}

NM_LONG SWPokeWordsDisplayAnimate(QWidget *hwnd)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    NM_FillBoxWithBitmap(env->poke.memDC, 135, 73, 55, 72, &env->frame->pic);
    NM_BitBlt(env->poke.memDC, 0, 0, 320, 240, env->poke.dc, 0, 0, 0);
    env->frame = env->frame->next;
    if (env->frame == env->animate)
        env->rounds++;
    if (env->rounds == 2 || env->stopAnimate == 1) {
        if (env->animateTimer) {
            NM_Delete_Timer(env->animateTimer);
            env->animateTimer = 0;
        }
        env->rounds = 0;
        env->stopAnimate = NM_FALSE;
        if (env->animate) {
            FreeAnimateRes(env->animate);
            env->animate = 0;
        }
        env->state = SW_STATE_FINISHED;
        StopVoice();
        if (env->last) {
            if (env->byMenu == 1) {
                SWPokeWordsNoKeyDown();
                env->done = 0;
                env->last = NM_FALSE;
                env->state = SW_STATE_DICT;
                GamesShowDictSel(env->poke.memDC, env->poke.dc);
            } else {
                env->quit = NM_TRUE;
            }
        } else {
            env->state = SW_STATE_BROWSE;
            SWPokeWordsSetWordsList();
            SWPokeWordsBrowseWords(hwnd, env->poke.dc);
        }
    }
    return 1;
}

void SWPokeWordsBrowseTimer(QWidget *hwnd)
{
    NM_RECT rcCard = { 6, 31, 53, 107 };
    NM_RECT rcText = { 0, 200, 320, 240 };
    unsigned short style = 0;
    unsigned short browse = 0;
    unsigned short i = 0;
    QPixmap pic;
    NM_LONG ret = 0;
    T_Card *cards = 0;
    unsigned char name[60] = { 0 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return;
    SWGetStyle(&style);
    strcpy((char *)name, atPokePic[style][0]);
    ret = InitBgPicture(&pic, name);
    cards = env->poke.cards;
    SWDrawBackGroundPic(env->poke.memDC);
    browse = env->poke.browse;
    if (browse < 6) {
        i = 0;
        while (i <= browse) {
            NM_FillBoxWithBitmap(env->poke.memDC, rcCard.left + i * 52, rcCard.top,
                rcCard.right - rcCard.left, rcCard.bottom - rcCard.top, &pic);
            i++;
        }
        NM_UnloadBitmap(&pic);
        cards += env->poke.order[browse];
        NM_DrawText(env->poke.memDC, (char *)cards->text, -1, &rcText, 1033);
        NM_Rectangle(env->poke.memDC, rcCard.left + browse * 52 - 2, rcCard.top - 2,
            rcCard.right + browse * 52 + 2, rcCard.bottom + 2);
        NM_Rectangle(env->poke.memDC, rcCard.left + browse * 52 - 1, rcCard.top - 1,
            rcCard.right + browse * 52 + 1, rcCard.bottom + 1);
    } else {
        i = 0;
        while (i < 6) {
            NM_FillBoxWithBitmap(env->poke.memDC, rcCard.left + i * 52, rcCard.top,
                rcCard.right - rcCard.left, rcCard.bottom - rcCard.top, &pic);
            i++;
        }
        i = 0;
        while (i <= browse - 6) {
            NM_FillBoxWithBitmap(env->poke.memDC, rcCard.left + i * 52, rcCard.top + 86,
                rcCard.right - rcCard.left, rcCard.bottom - rcCard.top, &pic);
            i++;
        }
        NM_UnloadBitmap(&pic);
        cards += env->poke.order[browse];
        NM_DrawText(env->poke.memDC, (char *)cards->text, -1, &rcText, 1033);
        NM_Rectangle(env->poke.memDC, rcCard.left + browse * 52 - 314, rcCard.top + 84,
            rcCard.right + browse * 52 - 310, rcCard.bottom + 88);
        NM_Rectangle(env->poke.memDC, rcCard.left + browse * 52 - 313, rcCard.top + 85,
            rcCard.right + browse * 52 - 311, rcCard.bottom + 87);
    }
    GamesShowGameTitle(env->poke.memDC);
    GamesShowGameTitleCount(env->poke.memDC);
    NM_BitBlt(env->poke.memDC, 0, 0, 320, 240, env->poke.dc, 0, 0, 0);
    env->poke.browse++;
    if (env->poke.browse == env->poke.count) {
        if (env->poke.browseTimer) {
            NM_Delete_Timer(env->poke.browseTimer);
            env->poke.browseTimer = 0;
        }
        env->state = SW_STATE_PLAY;
        env->poke.sel = env->poke.count - 1;
        NM_Create_Timer(&env->poke.countTimer, SWPokeWordsOnCountTimer, hwnd, 1000, 1);
    }
}

void SWPokeWordsShowAllWords(QWidget *hwnd)
{
    NM_RECT rcCard = { 6, 31, 53, 107 };
    NM_RECT rcText = { 0, 200, 320, 240 };
    unsigned short style = 0;
    unsigned short i = 0;
    unsigned short opened = 0;
    unsigned short second = 0;
    unsigned short firstCard = 0;
    QPixmap pic;
    NM_LONG ret = 0;
    T_Card *cards = 0;
    unsigned char name[60] = { 0 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return;
    SWGetStyle(&style);
    SWDrawBackGroundPic(env->poke.memDC);
    cards = env->poke.cards;
    i = 0;
    while (i < env->poke.count) {
        cards += env->poke.order[i];
        if (!cards->done) {
            if (cards->open) {
                if (env->poke.order[i] < (env->poke.count >> 1)) {
                    strcpy((char *)name, atPokePic[style][1]);
                } else {
                    strcpy((char *)name, atPokePic[style][2]);
                }
                if (!cards->done) {
                    if (!opened) {
                        second = i;
                        opened++;
                    } else {
                        firstCard = i;
                        opened++;
                    }
                }
            } else {
                strcpy((char *)name, atPokePic[style][0]);
            }
            ret = InitBgPicture(&pic, name);
            if (i < 6) {
                NM_FillBoxWithBitmap(env->poke.memDC, rcCard.left + i * 52, rcCard.top,
                    rcCard.right - rcCard.left, rcCard.bottom - rcCard.top, &pic);
                NM_UnloadBitmap(&pic);
            } else {
                NM_FillBoxWithBitmap(env->poke.memDC, rcCard.left + i * 52 - 312, rcCard.top + 86,
                    rcCard.right - rcCard.left, rcCard.bottom - rcCard.top, &pic);
                NM_UnloadBitmap(&pic);
            }
        }
        cards = env->poke.cards;
        i++;
    }
    cards = env->poke.cards;
    cards += env->poke.order[env->poke.sel];
    if (!cards->done) {
        NM_DrawText(env->poke.memDC, (char *)cards->text, -1, &rcText, 1033);
        if (env->poke.sel < 6) {
            NM_Rectangle(env->poke.memDC, rcCard.left + env->poke.sel * 52 - 2, rcCard.top - 2,
                rcCard.right + env->poke.sel * 52 + 2, rcCard.bottom + 2);
            NM_Rectangle(env->poke.memDC, rcCard.left + env->poke.sel * 52 - 1, rcCard.top - 1,
                rcCard.right + env->poke.sel * 52 + 1, rcCard.bottom + 1);
        } else {
            NM_Rectangle(env->poke.memDC, rcCard.left + env->poke.sel * 52 - 314, rcCard.top + 84,
                rcCard.right + env->poke.sel * 52 - 310, rcCard.bottom + 88);
            NM_Rectangle(env->poke.memDC, rcCard.left + env->poke.sel * 52 - 313, rcCard.top + 85,
                rcCard.right + env->poke.sel * 52 - 311, rcCard.bottom + 87);
        }
    }
    GamesShowGameTitle(env->poke.memDC);
    GamesShowGameTitleCount(env->poke.memDC);
    NM_BitBlt(env->poke.memDC, 0, 0, 320, 240, env->poke.dc, 0, 0, 0);
    if (opened == 2)
        SWPokeWordJudge(hwnd, second, firstCard);
}

void SWPokeWordsFreeWordsNodes()
{
    unsigned short i = 0;
    T_Card *cards = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env && env->poke.cards) {
        cards = env->poke.cards;
        i = 0;
        while (i < env->poke.count) {
            free(cards->text);
            cards->text = 0;
            cards++;
            i++;
        }
        free(env->poke.cards);
        env->poke.cards = 0;
    }
}

NM_LONG SWPokeWordsMainProc(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam)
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
            GamesShowDictSel(env->poke.memDC, env->poke.dc);
            break;
        }
        env->state = SW_STATE_SETTING;
        SWPokeWordsShowSeting(env->poke.dc);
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
                GamesDictSelectUpKeyDown(env->poke.memDC, env->poke.dc);
                break;
            case SW_STATE_SETTING:
                SWPokeWordsSettingUpKeyDown();
                break;
            case SW_STATE_PLAY:
                SWPokeWordsUpKeyDown(hwnd);
                break;
            }
            break;
        case CTRL_KEY_DOWN:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectDownKeyDown(env->poke.memDC, env->poke.dc);
                break;
            case SW_STATE_SETTING:
                SWPokeWordsSettingDownKeyDown();
                break;
            case SW_STATE_PLAY:
                SWPokeWordsDownKeyDown(hwnd);
                break;
            }
            break;
        case CTRL_KEY_RIGHT:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectRightKeyDown(env->poke.memDC, env->poke.dc);
                break;
            case SW_STATE_SETTING:
                SWPokeWordsSettingRightKeyDown();
                break;
            case SW_STATE_PLAY:
                SWPokeWordsRightKeyDown(hwnd);
                break;
            }
            break;
        case CTRL_KEY_LEFT:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectLeftKeyDown(env->poke.memDC, env->poke.dc);
                break;
            case SW_STATE_SETTING:
                SWPokeWordsSettingLeftKeyDown();
                break;
            case SW_STATE_PLAY:
                SWPokeWordsLeftKeyDown(hwnd);
                break;
            }
            break;
        case CTRL_KEY_OK:
            switch (env->state) {
            case SW_STATE_DICT:
                GamesDictSelectSoftKey1KeyDown(env->poke.memDC, env->poke.dc);
                break;
            case SW_STATE_SETTING:
                SWPokeWordsSettingSoftKey1KeyDown(hwnd);
                break;
            case SW_STATE_PLAY:
                SWPokeWordsOkKeyorSoftKey1Down(hwnd);
                break;
            }
            break;
        case CTRL_KEY_NO:
            if (env->byMenu != 1)
                break;
            SWPokeWordsNoKeyDown();
            switch (env->state) {
            case SW_STATE_DICT:
                env->quit = NM_TRUE;
                break;
            case SW_STATE_SETTING:
                env->state = SW_STATE_DICT;
                GamesShowDictSel(env->poke.memDC, env->poke.dc);
                break;
            case SW_STATE_PROMPT:
            case SW_STATE_PLAY:
            case SW_STATE_BROWSE:
                SWPokeWordsKyeNoDown();
                break;
            }
        }
        break;
    case NM_MSG_LBUTTONDOWN:
        switch (env->state) {
        case SW_STATE_DICT:
            GamesDictSelectLButtonDown(env->poke.memDC, env->poke.dc, lParam);
            break;
        case SW_STATE_SETTING:
            SWPokeWordSettingLButtonDown(hwnd, wParam, lParam);
            break;
        case SW_STATE_PLAY:
            SWPokeWordsAnswerLButtonDown(hwnd, wParam, lParam);
            break;
        case SW_STATE_PROMPT:
        case SW_STATE_FINISH:
        case SW_STATE_BROWSE:
            SWPokeWordsPrompLButtonDown(hwnd, wParam, lParam);
        }
        GamesHelpLButtonDown(lParam);
        break;
    case SW_MSG_BROWSE:
        switch (env->state) {
        case SW_STATE_BROWSE:
        SWPokeWordsBrowseTimer(hwnd);
        }
        break;
    case SW_MSG_COUNT:
        switch (env->state) {
        case SW_STATE_PLAY:
        SWPokeWordsTimeCount(hwnd);
        }
        break;
    case SW_MSG_ANIMATE:
        switch (env->state) {
        case SW_STATE_FINISH:
        SWPokeWordsDisplayAnimate(hwnd);
        }
        break;
    case NM_MSG_COMMAND:
    case SW_MSG_2155: {
        NM_LONG x = (short)wParam;
        switch (x) {
        case 1002:
        case 1006:
        case 1007:
        case 1008:
        case 1009:
            SWPokeWordsStopKeyDown();
            break;
        case 1013:
            SWPokeWordsPlayKeyDown();
            env->paused = NM_FALSE;
            break;
        case 1012:
            SWPokeWordsPauseKeyDown();
            env->paused = NM_TRUE;
        }
    }
    }
    return 0;
}

void SWPokeWordsOnPromptTimer(void *arg)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env)
        env->poke.prompting = NM_FALSE;
}

void SWPokeWordsDrawFinishPic(QWidget *hwnd, unsigned short right, unsigned short total)
{
    unsigned short pass = 0;
    short kind = 0;
    pass = total * 80 / 100;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (right >= pass) {
            kind = 0;
            PlayCheerMusic();
        } else if (right && right < pass) {
            kind = 1;
            PlayGameHappyMusic();
        } else {
            kind = 2;
            PlayGameFailMusic();
        }
        InitAnimate(kind);
        NM_Create_Timer(&env->animateTimer, SWPokeWordsOnAnimateTimer, hwnd, 100, 1);
    }
}

void SWPokeWordsSettingDownKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->settingSel == 7) {
            env->settingSel = 0;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        }
        env->settingSel++;
        SWPokeWordsShowSeting(env->poke.dc);
    }
}

void SWPokeWordsTimeLoss(QWidget *hwnd)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->poke.countTimer) {
            NM_Delete_Timer(env->poke.countTimer);
            env->poke.countTimer = 0;
        }
        SWPokeWordsShowAllWords(hwnd);
        env->poke.losses++;
        env->poke.pairs = 0;
        env->poke.sel = 0;
        if (env->poke.losses == 3) {
            env->state = SW_STATE_FINISH;
            env->last = NM_TRUE;
            env->poke.losses = 0;
            SWPokeWordsFreeWordsNodes();
            SWPokeWordsShowFinishPic(hwnd);
            return;
        }
        env->state = SW_STATE_PROMPT;
        if (SWPokeWordsShowPrompt(NM_FALSE) != 0)
            return;
        {
            env->state = SW_STATE_BROWSE;
            SWPokeWordsSetWordsNodesState();
            SWGetRandomArray(env->poke.order, env->poke.count);
            SWPokeWordsBrowseWords(hwnd, env->poke.dc);
        }
    }
}

void SWPokeWordsSettingSoftKey1KeyDown(QWidget *hwnd)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        switch (env->settingSel) {
        case 0:
            env->back = env->back->prev;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        case 1:
            env->back = env->back->next;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        case 2:
            env->style = env->style->prev;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        case 3:
            env->style = env->style->next;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        case 4:
            env->level = env->level->prev;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        case 5:
            env->level = env->level->next;
            SWPokeWordsShowSeting(env->poke.dc);
            return;
        case 6: {
            env->state = SW_STATE_BROWSE;
            memset(&env->setting, 0, sizeof(env->setting));
            CS_NODE_STRUCT node = *env->back;
            env->setting.back = node.value;
            node = *env->style;
            env->setting.style = node.value;
            node = *env->level;
            env->setting.level = node.value;
            SWPokeWordsSetWordsList();
            SWPokeWordsBrowseWords(hwnd, env->poke.dc);
            return;
        }
        case 7:
            if (env->byMenu == 1) {
                SWPokeWordsNoKeyDown();
                env->state = SW_STATE_DICT;
                GamesShowDictSel(env->poke.memDC, env->poke.dc);
                return;
            }
            SWPokeWordsStopKeyDown();
        }
    }
}

void SWPokeWordJudge(QWidget *hwnd, unsigned short first, unsigned short second)
{
    T_Card *order = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env && (env->poke.order[first] > env->poke.order[second] ||
            env->poke.order[first] < env->poke.order[second])) {
        if (env->poke.order[first] - env->poke.order[second] == (env->poke.count >> 1) ||
                env->poke.order[second] - env->poke.order[first] == (env->poke.count >> 1)) {
            env->poke.pairs++;
            order = env->poke.cards + env->poke.order[first];
            order->done = NM_TRUE;
            order = env->poke.cards + env->poke.order[second];
            order->done = NM_TRUE;
            if (env->poke.pairs == (env->poke.count >> 1)) {
                env->done++;
                SWPokeWordsShowAllWords(hwnd);
                env->poke.pairs = 0;
                env->poke.sel = 0;
                env->poke.losses = 0;
                env->state = SW_STATE_FINISH;
                if (env->poke.countTimer) {
                    NM_Delete_Timer(env->poke.countTimer);
                    env->poke.countTimer = 0;
                }
                SWPokeWordsFreeWordsNodes();
                SWPokeWordsShowFinishPic(hwnd);
                return;
            }
            do {
                if (!env->poke.sel) {
                    env->poke.sel = env->poke.count - 1;
                } else {
                    env->poke.sel--;
                }
                order = env->poke.cards;
                order += env->poke.order[env->poke.sel];
            } while (order->done);
            return;
        }
        order = env->poke.cards + env->poke.order[first];
        order->open = NM_FALSE;
        order = env->poke.cards + env->poke.order[second];
        order->open = NM_FALSE;
        usleep(200000);
        SWPokeWordsShowAllWords(hwnd);
    }
}

void SWPokeWordsAnswerLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
    unsigned short i = 0;
    unsigned short left = 0;
    unsigned short right = 0;
    unsigned short hit = 0;
    NM_RECT rcCard = { 6, 31, 53, 107 };
    NM_RECT rcClose = { 300, 3, 319, 22 };
    T_Card *cards = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (x >= rcClose.left && x <= rcClose.right && y >= rcClose.top && y <= rcClose.bottom) {
            SWPokeWordsKyeNoDown();
            return;
        }
        i = 0;
        while (i < env->poke.count) {
            if (i < 6) {
                left = rcCard.left + (i * 52);
                right = rcCard.right + (i * 52);
                if (y >= rcCard.top && y <= rcCard.bottom && x >= left && x <= right) {
                    hit = 0;
                    break;
                }
                hit = 1;
            } else {
                left = (rcCard.left + (i * 52)) - 312;
                right = (rcCard.right + (i * 52)) - 312;
                if (y >= rcCard.top + 86 && y <= rcCard.bottom + 86 && x >= left && x <= right) {
                    hit = 0;
                    break;
                }
                hit = 1;
            }
            i++;
        }
        if (hit != 1) {
            env->poke.sel = i;
            cards = env->poke.cards;
            cards += env->poke.order[env->poke.sel];
            if (!cards->open) {
                cards->open = NM_TRUE;
                if (!env->poke.counting) {
                    env->poke.selecting = NM_TRUE;
                    SWPokeWordsShowAllWords(hwnd);
                    env->poke.selecting = NM_FALSE;
                }
            }
        }
    }
}

void SWPokeWordsPrompLButtonDown(QWidget *hwnd, NM_WPARAM wParam, NM_LPARAM lParam)
{
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
    NM_RECT rcClose = { 300, 3, 319, 22 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->state == SW_STATE_PROMPT || env->state == SW_STATE_BROWSE) {
            if (x >= rcClose.left && x <= rcClose.right && y >= rcClose.top && y <= rcClose.bottom)
                SWPokeWordsKyeNoDown();
            return;
        }
        env->stopAnimate = NM_TRUE;
    }
}

void SWPokeWordsUpKeyDown(QWidget *hwnd)
{
    unsigned short count = 0;
    T_StudyWordEnv *env = 0;
    T_Card *cards = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        count = env->poke.count - 1;
        if (env->poke.sel < 6) {
            if (!env->poke.sel) {
                env->poke.sel = count;
            } else if (env->poke.sel + 5 > count) {
                env->poke.sel = count;
            } else {
                env->poke.sel += 5;
            }
        } else {
            env->poke.sel -= 6;
        }
        cards = env->poke.cards;
        cards += env->poke.order[env->poke.sel];
        while (cards->done) {
            if (!env->poke.sel) {
                env->poke.sel = count;
            } else {
                env->poke.sel--;
            }
            cards = env->poke.cards;
            cards += env->poke.order[env->poke.sel];
        }
        if (!env->poke.counting) {
            env->poke.selecting = NM_TRUE;
            SWPokeWordsShowAllWords(hwnd);
            env->poke.selecting = NM_FALSE;
        }
    }
}

void SWPokeWordsDownKeyDown(QWidget *hwnd)
{
    unsigned short count = 0;
    T_StudyWordEnv *env = 0;
    T_Card *cards = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        count = env->poke.count - 1;
        if (env->poke.sel < 6) {
            if (env->poke.sel + 6 > count) {
                env->poke.sel = count;
            } else {
                env->poke.sel += 6;
            }
        } else if (count == env->poke.sel) {
            env->poke.sel = 0;
        } else {
            env->poke.sel -= 5;
        }
        cards = env->poke.cards;
        cards += env->poke.order[env->poke.sel];
        while (cards->done) {
            if (count == env->poke.sel) {
                env->poke.sel = 0;
            } else {
                env->poke.sel++;
            }
            cards = env->poke.cards;
            cards += env->poke.order[env->poke.sel];
        }
        if (!env->poke.counting) {
            env->poke.selecting = NM_TRUE;
            SWPokeWordsShowAllWords(hwnd);
            env->poke.selecting = NM_FALSE;
        }
    }
}

void SWPokeWordsTimeCount(QWidget *hwnd)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->poke.time--;
        if (!env->poke.time) {
            SWPokeWordsTimeLoss(hwnd);
            return;
        }
        if (!env->poke.selecting) {
            env->poke.counting = NM_TRUE;
            SWPokeWordsShowAllWords(hwnd);
            env->poke.counting = NM_FALSE;
        }
    }
}

void SWPokeWordsLeftKeyDown(QWidget *hwnd)
{
    T_StudyWordEnv *env = 0;
    T_Card *cards = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!env->poke.sel) {
            env->poke.sel = env->poke.count - 1;
        } else {
            env->poke.sel--;
        }
        cards = env->poke.cards;
        cards += env->poke.order[env->poke.sel];
        while (cards->done) {
            if (!env->poke.sel) {
                env->poke.sel = env->poke.count - 1;
            } else {
                env->poke.sel--;
            }
            cards = env->poke.cards;
            cards += env->poke.order[env->poke.sel];
        }
        if (!env->poke.counting) {
            env->poke.selecting = NM_TRUE;
            SWPokeWordsShowAllWords(hwnd);
            env->poke.selecting = NM_FALSE;
        }
    }
}

void SWPokeWordsShowFinishPic(QWidget *hwnd)
{
    unsigned short level = 1;
    unsigned short total = 0;
    NM_RECT rcText = { 0, 195, 320, 240 };
    unsigned char text[100] = { 0 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->poke.time) {
            CTRL_TR((char *)text, "Congratulation! Please Go On!")
            NM_DrawText(env->poke.memDC, (char *)text, -1, &rcText, 9);
        }
        SWGetHardLevel(&level);
        if (level == 1 || level == 3) {
            total = 99 / level;
        } else {
            total = 66;
        }
        NM_BitBlt(env->poke.memDC, 0, 0, 320, 240, env->poke.dc, 0, 0, 0);
        SWPokeWordsDrawFinishPic(hwnd, env->poke.time, total);
    }
}

NM_LONG SWPokeWordsShowPrompt(NM_BOOL good)
{
    T_StudyWordEnv *env = 0;
    NM_RECT rcText = { 0, 195, 320, 240 };
    unsigned char textGood[100] = { 0 };
    unsigned char textBad[100] = { 0 };
    unsigned char ret = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    CTRL_TR((char *)textGood, "Congratulation! Please Go On!")
    CTRL_TR((char *)textBad, "Don't Discouragement! Please Try Again!")
    if (env->poke.promptTimer) {
        NM_Delete_Timer(env->poke.promptTimer);
        env->poke.promptTimer = 0;
    }
    env->poke.prompting = NM_TRUE;
    ret = NM_Create_Timer(&env->poke.promptTimer, SWPokeWordsOnPromptTimer, 0, 2000, 1);
    SWDrawBackGroundPic(env->poke.memDC);
    if (good) {
        NM_DrawText(env->poke.memDC, (char *)textGood, -1, &rcText, 9);
    } else {
        NM_DrawText(env->poke.memDC, (char *)textBad, -1, &rcText, 9);
    }
    GamesShowGameTitle(env->poke.memDC);
    GamesShowGameTitleCount(env->poke.memDC);
    NM_BitBlt(env->poke.memDC, 0, 0, 320, 240, env->poke.dc, 0, 0, 0);
    while (1) {
        if (!env->poke.prompting)
            break;
        if (env->quit)
            return 1;
        if (NM_GetEngineStatus() != 1) {
            NM_NeplayerProcess();
            continue;
        }
        NM_NeplayerProcess();
    }
    if (env->poke.promptTimer) {
        NM_Delete_Timer(env->poke.promptTimer);
        env->poke.promptTimer = 0;
    }
    return ret;
}

void SWPokeWordsRightKeyDown(QWidget *hwnd)
{
    T_StudyWordEnv *env = 0;
    T_Card *cards = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->poke.sel == env->poke.count - 1) {
            env->poke.sel = 0;
        } else {
            env->poke.sel++;
        }
        cards = env->poke.cards;
        cards += env->poke.order[env->poke.sel];
        while (cards->done) {
            if (env->poke.sel == env->poke.count - 1) {
                env->poke.sel = 0;
            } else {
                env->poke.sel++;
            }
            cards = env->poke.cards;
            cards += env->poke.order[env->poke.sel];
        }
        if (!env->poke.counting) {
            env->poke.selecting = NM_TRUE;
            SWPokeWordsShowAllWords(hwnd);
            env->poke.selecting = NM_FALSE;
        }
    }
}

void SWPokeWordsPauseKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        GamePauseMp3Play();
        if (env->poke.browseTimer)
            NM_Control_Timer(env->poke.browseTimer, 0);
        if (env->poke.countTimer)
            NM_Control_Timer(env->poke.countTimer, 0);
        if (env->animateTimer)
            NM_Control_Timer(env->animateTimer, 0);
        if (env->poke.promptTimer)
            NM_Control_Timer(env->poke.promptTimer, 0);
    }
}

void SWPokeWordsOkKeyorSoftKey1Down(QWidget *hwnd)
{
    T_Card *cards = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        cards = env->poke.cards;
        cards += env->poke.order[env->poke.sel];
        if (!cards->open) {
            cards->open = NM_TRUE;
            if (!env->poke.counting) {
                env->poke.selecting = NM_TRUE;
                SWPokeWordsShowAllWords(hwnd);
                env->poke.selecting = NM_FALSE;
            }
        }
    }
}

void SWPokeWordsNoKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->poke.cards)
            SWPokeWordsFreeWordsNodes();
        if (env->poke.browseTimer) {
            NM_Delete_Timer(env->poke.browseTimer);
            env->poke.browseTimer = 0;
        }
        if (env->poke.countTimer) {
            NM_Delete_Timer(env->poke.countTimer);
            env->poke.countTimer = 0;
        }
        if (env->animateTimer) {
            NM_Delete_Timer(env->animateTimer);
            env->animateTimer = 0;
        }
        if (env->poke.promptTimer) {
            NM_Delete_Timer(env->poke.promptTimer);
            env->poke.promptTimer = 0;
        }
        if (env->animate) {
            FreeAnimateRes(env->animate);
            env->animate = 0;
        }
    }
}

void SWPokeWordsPlayKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        GameContinueMp3Play();
        if (env->poke.browseTimer)
            NM_Control_Timer(env->poke.browseTimer, 1);
        if (env->poke.countTimer)
            NM_Control_Timer(env->poke.countTimer, 1);
        if (env->animateTimer)
            NM_Control_Timer(env->animateTimer, 1);
        if (env->poke.promptTimer)
            NM_Control_Timer(env->poke.promptTimer, 1);
    }
}

void SWPokeWordsStopKeyDown()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        SWPokeWordsNoKeyDown();
        env->quit = NM_TRUE;
    }
}

void SWPokeWordsInitData()
{
    unsigned short i = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->poke.cards = 0;
        i = 0;
        while (i < 12) {
            env->poke.order[i] = 0;
            i++;
        }
        env->poke.count = 12;
        env->poke.sel = 0;
        env->poke.pairs = 0;
        env->poke.time = 0;
        env->poke.losses = 0;
        env->poke.browse = 0;
        env->poke.countTimer = 0;
        env->poke.browseTimer = 0;
        env->poke.counting = NM_FALSE;
        env->poke.selecting = NM_FALSE;
        env->poke.memDC = 0;
        env->poke.dc = 0;
        SWUnloadPicture();
    }
}
