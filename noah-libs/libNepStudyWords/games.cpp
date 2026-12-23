/*
 * games.cpp: what the games have in common: settings, choice of dictionary and unit, the
 * lists of words, pictures and the animation at the end.
 */
#include "studywords.h"

/* the dictionary and one of its units, as GetEntryByGradTeamIndex() takes them */
struct T_GradeGroup {
    unsigned char dict : 8;
    unsigned short group : 16;
} __attribute__((packed));

/* the animations at the end: all right, passed, failed */
static const char s_acAnimate[12][3][40] = {
    { "game_perfect1.JPG", "game_success1.JPG", "game_failure1.JPG" },
    { "game_perfect2.JPG", "game_success2.JPG", "game_failure2.JPG" },
    { "game_perfect3.JPG", "game_success3.JPG", "game_failure3.JPG" },
    { "game_perfect4.JPG", "game_success4.JPG", "game_failure4.JPG" },
    { "game_perfect5.JPG", "game_success5.JPG", "game_failure5.JPG" },
    { "game_perfect6.JPG", "game_success6.JPG", "game_failure6.JPG" },
    { "game_perfect7.JPG", "game_success7.JPG", "game_failure7.JPG" },
    { "game_perfect8.JPG", "game_success8.JPG", "game_failure8.JPG" },
    { "game_perfect9.JPG", "game_success9.JPG", "game_failure9.JPG" },
    { "game_perfect10.JPG", "game_success10.JPG", "game_failure10.JPG" },
    { "game_perfect11.JPG", "game_success11.JPG", "game_failure11.JPG" },
    { "game_perfect12.JPG", "game_success12.JPG", "game_failure12.JPG" }
};

void SWGetWordsID(unsigned char *para, unsigned short *id, unsigned short *count)
{
    if (para) {
        *id = NM_GETWORD(para);
        *count = NM_GETWORD(para + 2);
    }
}

void SWInitSelectItem()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->level = 0;
        env->back = 0;
        env->style = 0;
        env->dict = 0;
        memset(env->items, 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[1], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[2], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[3], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[4], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[5], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[6], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[7], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[8], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[9], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[10], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[11], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[12], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[13], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[14], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[15], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[16], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[17], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[18], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[19], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[20], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[21], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[22], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[23], 0, sizeof(CS_NODE_STRUCT));
        memset(&env->items[24], 0, sizeof(CS_NODE_STRUCT));
        env->items[0].word = SW_EASY;
        env->items[1].word = SW_MIDDLE;
        env->items[2].word = SW_HARD;
        env->items[3].word = SW_PICTURE_1;
        env->items[4].word = SW_PICTURE_2;
        env->items[5].word = SW_PICTURE_3;
        env->items[6].word = SW_PICTURE_4;
        env->items[7].word = SW_PICTURE_5;
        env->items[8].word = SW_STYLE_1;
        env->items[9].word = SW_STYLE_2;
        env->items[10].word = SW_STYLE_3;
        env->items[11].word = SW_STYLE_4;
        env->items[12].word = SW_STYLE_5;
        env->items[13].word = SW_PRIMARY_F_G1;
        env->items[14].word = SW_PRIMARY_S_G1;
        env->items[15].word = SW_PRIMARY_F_G2;
        env->items[16].word = SW_PRIMARY_S_G2;
        env->items[17].word = SW_PRIMARY_F_G3;
        env->items[18].word = SW_PRIMARY_S_G3;
        env->items[19].word = SW_PRIMARY_F_G4;
        env->items[20].word = SW_PRIMARY_S_G4;
        env->items[21].word = SW_PRIMARY_F_G5;
        env->items[22].word = SW_PRIMARY_S_G5;
        env->items[23].word = SW_PRIMARY_F_G6;
        env->items[24].word = SW_PRIMARY_S_G6;
        env->items[25].word = SW_JUNIOR_F_G1;
        env->items[26].word = SW_JUNIOR_S_G1;
        env->items[27].word = SW_JUNIOR_F_G2;
        env->items[28].word = SW_JUNIOR_S_G2;
        env->items[29].word = SW_JUNIOR_F_G3;
        env->items[30].word = SW_JUNIOR_S_G3;
        env->items[31].word = SW_HIGH_F_G1;
        env->items[32].word = SW_HIGH_S_G1;
        env->items[33].word = SW_HIGH_F_G2;
        env->items[34].word = SW_HIGH_S_G2;
        env->items[35].word = SW_HIGH_F_G3;
        env->items[36].word = SW_HIGH_S_G3;
        env->items[37].word = SW_CET4;
        env->items[38].word = SW_CET6;
        env->items[39].word = SW_TOEFL;
        env->items[40].word = SW_GRE;
        env->items[41].word = SW_GMAT;
        env->items[42].word = SW_IELTS;
        env->items[43].word = SW_POSTGRADUATE;
        env->items[0].value = 1;
        env->items[1].value = 2;
        env->items[2].value = 3;
        env->items[3].value = 0;
        env->items[4].value = 1;
        env->items[5].value = 2;
        env->items[6].value = 3;
        env->items[7].value = 4;
        env->items[8].value = 301;
        env->items[9].value = 302;
        env->items[10].value = 303;
        env->items[11].value = 304;
        env->items[12].value = 305;
        env->items[13].value = 1;
        env->items[14].value = 2;
        env->items[15].value = 3;
        env->items[16].value = 4;
        env->items[17].value = 5;
        env->items[18].value = 6;
        env->items[19].value = 7;
        env->items[20].value = 8;
        env->items[21].value = 9;
        env->items[22].value = 10;
        env->items[23].value = 11;
        env->items[24].value = 12;
        env->items[25].value = 13;
        env->items[26].value = 14;
        env->items[27].value = 15;
        env->items[28].value = 16;
        env->items[29].value = 17;
        env->items[30].value = 18;
        env->items[31].value = 19;
        env->items[32].value = 20;
        env->items[33].value = 21;
        env->items[34].value = 22;
        env->items[35].value = 23;
        env->items[36].value = 24;
        env->items[37].value = 25;
        env->items[38].value = 26;
        env->items[39].value = 27;
        env->items[40].value = 28;
        env->items[41].value = 29;
        env->items[42].value = 30;
        env->items[43].value = 31;
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->level, env->items);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->level, &env->items[1]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->level, &env->items[2]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->back, &env->items[3]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->back, &env->items[4]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->back, &env->items[5]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->back, &env->items[6]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->back, &env->items[7]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->style, &env->items[8]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->style, &env->items[9]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->style, &env->items[10]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->style, &env->items[11]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->style, &env->items[12]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[13]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[14]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[15]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[16]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[17]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[18]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[19]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[20]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[21]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[22]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[23]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[24]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[25]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[26]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[27]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[28]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[29]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[30]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[31]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[32]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[33]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[34]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[35]);
        CSC_Place_On_List((CS_NODE_STRUCT **)&env->dict, &env->items[36]);
    }
}

void SWReleaseWordsList()
{
    T_WordNode *next = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env && env->words) {
        while (env->words->next) {
            next = env->words->next;
            free(next->text);
            next->text = 0;
            env->words->next = next->next;
            free(next);
            next = 0;
        }
        free(env->words->text);
        env->words->text = 0;
        free(env->words);
        env->words = 0;
    }
}

NM_LONG SWGetWordsList(unsigned short id, unsigned short count)
{
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_DWORD size = 0;
    unsigned char ret = 1;
    unsigned short i = 0;
    NM_DWORD len = 0;
    NM_DWORD len2 = 0;
    unsigned char *data = 0;
    T_StudyWordEnv *env = 0;
    T_WordNode *words = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    env->words = 0;
    ret = NM_GetResourcePtr(4, id, &fp, &offset, &size);
    if (ret || !size)
        return 100;
    data = (unsigned char *)malloc(size);
    memset(data, 0, size);
    NM_FileSeek(fp, offset, 0);
    if (NM_FileRead(data, 1, size, fp) < size) {
        free(data);
        data = 0;
        return 100;
    }
    env->words = (T_WordNode *)malloc(sizeof(T_WordNode));
    memset(env->words, 0, sizeof(T_WordNode));
    env->words->text = (char *)malloc(10);
    memset(env->words->text, 0, 10);
    strcpy(env->words->text, "Header");
    env->words->index++;
    words = env->words;
    i = 0;
    while (i < count) {
        T_WordNode *node = 0;
        len = strlen((char *)(data + NM_GETWORD(data + i * 2)));
        node = (T_WordNode *)malloc(sizeof(T_WordNode));
        memset(node, 0, sizeof(T_WordNode));
        node->text = (char *)malloc(len + 1);
        memset(node->text, 0, len + 1);
        memcpy(node->text, data + NM_GETWORD(data + i * 2), len);
        node->index = env->words->index;
        words->next = node;
        words = node;
        env->words->index++;
        node = (T_WordNode *)malloc(sizeof(T_WordNode));
        memset(node, 0, sizeof(T_WordNode));
        if (i != count - 1) {
            len2 = NM_GETWORD(data + i * 2 + 2) - NM_GETWORD(data + i * 2) - len - 2;
        } else {
            len2 = size - NM_GETWORD(data + i * 2) - len - 2;
        }
        node->text = (char *)malloc(len2 + 1);
        memset(node->text, 0, len2 + 1);
        memcpy(node->text, data + NM_GETWORD(data + i * 2) + len + 1, len2);
        node->index = env->words->index;
        words->next = node;
        words = node;
        env->words->index++;
        i++;
    }
    if (data) {
        free(data);
        data = 0;
    }
    return 0;
}

void SWGetHardLevel(unsigned short *level)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        switch (env->setting.level) {
        case 1:
            *level = 1;
            return;
        case 2:
            *level = 2;
            return;
        case 3:
            *level = 3;
        }
    }
}

NM_LONG SWGetQLookWordsList(unsigned short id, unsigned short count)
{
    FILE *fp = 0;
    NM_LONG offset = 0;
    NM_DWORD size = 0;
    unsigned char ret = 1;
    unsigned short i = 0;
    NM_DWORD len = 0;
    unsigned char *data = 0;
    T_StudyWordEnv *env = 0;
    T_WordNode *words = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    env->words = 0;
    ret = NM_GetResourcePtr(4, id, &fp, &offset, &size);
    if (ret || !size)
        return 100;
    data = (unsigned char *)malloc(size);
    memset(data, 0, size);
    NM_FileSeek(fp, offset, 0);
    if (NM_FileRead(data, 1, size, fp) < size) {
        free(data);
        data = 0;
        return 100;
    }
    env->words = (T_WordNode *)malloc(sizeof(T_WordNode));
    memset(env->words, 0, sizeof(T_WordNode));
    env->words->text = (char *)malloc(10);
    memset(env->words->text, 0, 10);
    strcpy(env->words->text, "Header");
    env->words->index++;
    words = env->words;
    i = 0;
    while (i < count) {
        T_WordNode *node = 0;
        len = strlen((char *)(data + NM_GETWORD(data + i * 2)));
        node = (T_WordNode *)malloc(sizeof(T_WordNode));
        memset(node, 0, sizeof(T_WordNode));
        node->text = (char *)malloc(len + 1);
        memset(node->text, 0, len + 1);
        memcpy(node->text, data + NM_GETWORD(data + i * 2), len);
        node->index = env->words->index;
        words->next = node;
        words = node;
        env->words->index++;
        i++;
    }
    free(data);
    data = 0;
    return 0;
}

void SWInitData(QPainter *dc)
{
    NM_LONG i = 0;
    QFont font;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return;
    env->state = SW_STATE_LOAD;
    env->cur = 0;
    env->left = 0;
    env->last = NM_FALSE;
    env->quit = NM_FALSE;
    env->total = 0;
    env->done = 0;
    env->right = 0;
    env->wrong = 0;
    env->settingSel = 0;
    env->dictSel = 0;
    env->group = 1;
    env->groups = 0;
    env->font = (QFont *)NM_CreateLogFont(0, font.family().ascii(), font.charSet(), 114, 114, 110,
        99, 110, 110, 16, 0);
    SWInitSelectItem();
    SWInitPicture();
    env->stopAnimate = NM_FALSE;
    env->animate = 0;
    env->frame = 0;
    env->animateTimer = 0;
    env->rounds = 0;
    env->paused = NM_FALSE;
    env->listen.cards = 0;
    i = 0;
    while (i < 4) {
        env->listen.order[i] = 0;
        i++;
    }
    env->listen.sel = 0;
    env->listen.hit = NM_FALSE;
    env->listen.missed = NM_FALSE;
    env->listen.memDC = 0;
    env->listen.noVoice = NM_FALSE;
    env->settingFirst = NM_TRUE;
    env->dictFirst = NM_TRUE;
    env->look.words = 0;
    env->look.sel = 0;
    i = 0;
    while (i < 6) {
        env->look.order[i] = 0;
        i++;
    }
    env->look.memDC = 0;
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
    env->poke.promptTimer = 0;
    env->poke.counting = NM_FALSE;
    env->poke.selecting = NM_FALSE;
    env->poke.prompting = NM_FALSE;
    env->poke.memDC = 0;
}

void BBSInitData()
{
    T_BBSEnv *env = 0;
    env = (T_BBSEnv *)NM_GetBBSEnvPtr();
    if (env) {
        env->sem = 0;
        env->tags = 0;
        env->dc = 0;
        env->memDC = 0;
        env->leap = NM_FALSE;
        env->stop = NM_FALSE;
        env->busy = NM_FALSE;
        env->running = NM_FALSE;
    }
}

NM_LONG DispatchWordContent(tempEntry *to, unsigned char *from)
{
    memcpy(to->word, from, 256);
    memcpy(to->mean, from + 512, sizeof(to->mean));
    return 1;
}

NM_LONG GamesGetWordsList(unsigned short dict, unsigned short group)
{
    NM_LONG count = 0;
    NM_LONG i = 0;
    NM_DWORD len = 0;
    char mean[2971] = { 0 };
    T_WordNode *words = 0;
    T_StudyWordEnv *env = 0;
    char entry[3481];
    memset(entry, 0, sizeof(entry));
    T_GradeGroup which;
    memset(&which, 0, sizeof(which));
    which.dict = dict;
    which.group = group;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    if (group == env->groups) {
        count = env->lastGroup;
    } else {
        count = 30;
    }
    SWReleaseWordsList();
    env->words = (T_WordNode *)malloc(sizeof(T_WordNode));
    memset(env->words, 0, sizeof(T_WordNode));
    env->words->text = (char *)malloc(10);
    memset(env->words->text, 0, 10);
    strcpy(env->words->text, "Header");
    env->words->index++;
    words = env->words;
    i = 1;
    while (i <= count) {
        T_WordNode *node = 0;
        if (GetEntryByGradTeamIndex(&which, i, entry) == 0)
            return 1;
        GamesFilterWord(entry);
        len = strlen(entry);
        node = (T_WordNode *)malloc(sizeof(T_WordNode));
        memset(node, 0, sizeof(T_WordNode));
        node->text = (char *)malloc(len + 1);
        memset(node->text, 0, len + 1);
        memcpy(node->text, entry, len);
        node->index = env->words->index;
        words->next = node;
        words = node;
        env->words->index++;
        node = (T_WordNode *)malloc(sizeof(T_WordNode));
        memset(node, 0, sizeof(T_WordNode));
        NM_gb2312_conv_to_utf8((unsigned char *)(entry + 512), (unsigned char *)mean);
        len = strlen(mean);
        node->text = (char *)malloc(len + 1);
        memset(node->text, 0, len + 1);
        memcpy(node->text, mean, len);
        node->index = env->words->index;
        words->next = node;
        words = node;
        env->words->index++;
        memset(entry, 0, sizeof(tempEntry));
        memset(mean, 0, 2971);
        i++;
    }
    return 0;
}

void NM_JudgeSettingWord(E_WordsStings id, unsigned char *text)
{
    switch (id) {
    case 0:
        CTRL_TR(text, "Easy")
        return;
    case 1:
        CTRL_TR(text, "Middle")
        return;
    case 2:
        CTRL_TR(text, "Hard")
        return;
    case 3:
        CTRL_TR(text, "Picture 1")
        return;
    case 4:
        CTRL_TR(text, "Picture 2")
        return;
    case 5:
        CTRL_TR(text, "Picture 3")
        return;
    case 6:
        CTRL_TR(text, "Picture 4")
        return;
    case 7:
        CTRL_TR(text, "Picture 5")
        return;
    case 8:
        CTRL_TR(text, "Style 1")
        return;
    case 9:
        CTRL_TR(text, "Style 2")
        return;
    case 10:
        CTRL_TR(text, "Style 3")
        return;
    case 11:
        CTRL_TR(text, "Style 4")
        return;
    case 12:
        CTRL_TR(text, "Style 5")
        return;
    case 13:
        CTRL_TR(text, "Primary_F_G1")
        return;
    case 14:
        CTRL_TR(text, "Primary_S_G1")
        return;
    case 15:
        CTRL_TR(text, "Primary_F_G2")
        return;
    case 16:
        CTRL_TR(text, "Primary_S_G2")
        return;
    case 17:
        CTRL_TR(text, "Primary_F_G3")
        return;
    case 18:
        CTRL_TR(text, "Primary_S_G3")
        return;
    case 19:
        CTRL_TR(text, "Primary_F_G4")
        return;
    case 20:
        CTRL_TR(text, "Primary_S_G4")
        return;
    case 21:
        CTRL_TR(text, "Primary_F_G5")
        return;
    case 22:
        CTRL_TR(text, "Primary_S_G5")
        return;
    case 23:
        CTRL_TR(text, "Primary_F_G6")
        return;
    case 24:
        CTRL_TR(text, "Primary_S_G6")
        return;
    case 25:
        CTRL_TR(text, "Junior_F_G1")
        return;
    case 26:
        CTRL_TR(text, "Junior_S_G1")
        return;
    case 27:
        CTRL_TR(text, "Junior_F_G2")
        return;
    case 28:
        CTRL_TR(text, "Junior_S_G2")
        return;
    case 29:
        CTRL_TR(text, "Junior_F_G3")
        return;
    case 30:
        CTRL_TR(text, "Junior_S_G3")
        return;
    case 31:
        CTRL_TR(text, "Highforeq_F_G1")
        return;
    case 32:
        CTRL_TR(text, "Highforeq_s_G1")
        return;
    case 33:
        CTRL_TR(text, "Highforeq_F_G2")
        return;
    case 34:
        CTRL_TR(text, "Highforeq_S_G2")
        return;
    case 35:
        CTRL_TR(text, "Highforeq_F_G3")
        return;
    case 36:
        CTRL_TR(text, "Highforeq_S_G3")
        return;
    case 37:
        CTRL_TR(text, "CET4")
        return;
    case 38:
        CTRL_TR(text, "CET6")
        return;
    case 39:
        CTRL_TR(text, "TOELF")
        return;
    case 40:
        CTRL_TR(text, "GRE")
        return;
    case 41:
        CTRL_TR(text, "GMAT")
        return;
    case 42:
        CTRL_TR(text, "IELTS")
        return;
    case 43:
        CTRL_TR(text, "POSTGRADUATE")
    }
}

void SWOnAnimateTimer(void *arg)
{
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = (QWidget *)arg;
    msg.message = SW_MSG_ANIMATE;
    NM_PutMessage(msg);
}

void SWGetRandomArray(unsigned short *order, unsigned short count)
{
    unsigned short i = 0;
    unsigned short j = 0;
    srand(time(0));
    i = 0;
    while (i < count) {
        order[i] = 0;
        i++;
    }
    i = 0;
    while (i < count) {
        order[i] = rand() % count;
        do {
            j = 0;
            while (j < i) {
                if (order[j] == order[i]) {
                    order[i] = rand() % count;
                    break;
                }
                j++;
            }
        } while (j < i);
        i++;
    }
}

void SWDrawBackGroundPic(QPainter *dc)
{
    NM_LONG ret = 0;
    QPixmap pic;
    char name[60] = { 0 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return;
    switch (env->setting.back) {
    case 0:
        strcpy(name, "ws_game_back1.png");
        break;
    case 1:
        strcpy(name, "ws_game_back2.png");
        break;
    case 2:
        strcpy(name, "ws_game_back3.png");
        break;
    case 3:
        strcpy(name, "ws_game_back4.png");
        break;
    case 4:
        strcpy(name, "ws_game_back5.png");
    }
    ret = InitBgPicture(&pic, (unsigned char *)name);
    NM_FillBoxWithBitmap(dc, 0, 0, 320, 240, &pic);
    NM_UnloadBitmap(&pic);
}

void CSC_Place_On_List(CS_NODE_STRUCT **list, CS_NODE_STRUCT *node)
{
    if (list[0]) {
        node->prev = list[0]->prev;
        node->prev->next = node;
        node->next = list[0];
        node->next->prev = node;
        return;
    }
    list[0] = node;
    node->prev = node;
    node->next = node;
}

void SWDrawFinishPic(QWidget *hwnd, unsigned short right, unsigned short total)
{
    unsigned short pass = 0;
    short kind = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        pass = total * 60 / 100;
        if (right >= pass) {
            if (right == total) {
                kind = 0;
                InitAnimate(kind);
                PlayCheerMusic();
            } else {
                kind = 1;
                InitAnimate(kind);
                PlayGameHappyMusic();
            }
        } else {
            kind = 2;
            InitAnimate(kind);
            PlayGameFailMusic();
        }
        NM_Create_Timer(&env->animateTimer, SWOnAnimateTimer, hwnd, 100, 1);
    }
}

NM_LONG InitBgPicture(QPixmap *pic, unsigned char *name)
{
    if (!pic)
        return 0;
    char path[100];
    memset(path, 0, sizeof(path));
    strcpy(path, getenv("OPIEDIR"));
    strcat(path, "/pics/np1000/neplayer/");
    strcat(path, (char *)name);
    if (NM_LoadBitmap(0, pic, path) != 0) {
        printf("----------------PicPath=%s---------------------\n", path);
        return 0;
    }
    return 1;
}

NM_LONG InitAnimate(int kind)
{
    NM_LONG i = 0;
    tagAnimateFrame *frame = 0;
    tagAnimateFrame *animate = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    if (kind < 0 || kind >= 3)
        return 0;
    i = 0;
    while (i < 12) {
        frame = new tagAnimateFrame;
        if (!frame && env->animate) {
            FreeAnimateRes(env->animate);
            env->animate = 0;
        }
        if (InitBgPicture(&frame->pic, (unsigned char *)s_acAnimate[i][kind]) == 0) {
#ifndef NOAH_HOST_PORT                  /* an empty picture, the list is still needed */
            FreeAnimateRes(env->animate);
            env->animate = 0;
#endif
        }
        if (!env->animate) {
            env->animate = frame;
            animate = env->animate;
            animate->next = 0;
        } else {
            animate->next = frame;
            animate = animate->next;
            animate->next = 0;
        }
        i++;
    }
    animate->next = env->animate;
    env->frame = env->animate;
    return 1;
}

void SWPutMessage(QWidget *hwnd, int message, NM_WPARAM wParam, NM_LPARAM lParam)
{
    T_MSG msg;
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = hwnd;
    msg.lParam = lParam;
    msg.wParam = wParam;
    msg.message = message;
    NM_PutMessage(msg);
}

void GamesShowGameTitle(QPainter *dc)
{
    unsigned char title[100] = { 0 };
    NM_RECT rcArea = { 1, 3, 105, 26 };
    NM_DWORD color = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        NM_FillBoxWithBitmap(dc, 0, 0, 320, 26, env->titlePic);
        NM_FillBoxWithBitmap(dc, 300, 3, 19, 19, env->closePic);
        NM_FillBoxWithBitmap(dc, 280, 3, 19, 19, env->helpPic);
        NM_DWORD game;
        game = env->game;
        switch (game) {
        case SW_GAME_QLOOK:
            CTRL_TR((char *)title, "Read Rapidly")
            break;
        case SW_GAME_LISTEN:
            CTRL_TR((char *)title, "Smash Egg")
            break;
        case SW_GAME_POKE:
            CTRL_TR((char *)title, "Playing Card")
            break;
        case SW_GAME_STARSWAR:
            CTRL_TR((char *)title, "Star War")
            break;
        case SW_GAME_WORDLINE:
            CTRL_TR((char *)title, "Word Link")
        }
        if (NM_GetWindow()->colorGroup().foreground().rgb() == 0xffffffff) {
            color = NM_SetTextColor(dc, 0xffffff);
        } else {
            color = NM_SetTextColor(dc, 0);
        }
        NM_DrawText(dc, (char *)title, -1, &rcArea, 9);
        NM_SetTextColor(dc, color);
    }
}

NM_LONG SWDisplayAnimate(QPainter *memDC, QPainter *dc)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    NM_FillBoxWithBitmap(memDC, 135, 73, 55, 72, &env->frame->pic);
    NM_BitBlt(memDC, 0, 0, 320, 240, dc, 0, 0, 0);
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
        if (env->byMenu == 1) {
            NM_LONG game = env->game;
            env->last = NM_FALSE;
            env->state = SW_STATE_DICT;
            switch (game) {
            case SW_GAME_QLOOK:
                SWQLookWordsNoKeyDown();
                env->done = 0;
                env->right = 0;
                env->wrong = 0;
                break;
            case SW_GAME_LISTEN:
                SWListenWordsNoKeyDown();
                env->done = 0;
                env->right = 0;
            }
            GamesShowDictSel(memDC, dc);
        } else {
            env->quit = NM_TRUE;
        }
    }
    return 1;
}

void GamesDictSelectUpKeyDown(QPainter *memDC, QPainter *dc)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (!env->dictSel) {
            env->dictSel = 5;
            GamesShowDictSel(memDC, dc);
            return;
        }
        env->dictSel--;
        GamesShowDictSel(memDC, dc);
    }
}

/* Not used. Vendor: the second strcpy() should be a strcat(), OPIEDIR is lost. */
NM_LONG LoadAnimateRes(QPixmap *pic, char *name)
{
    char path[100];
    if (!pic || !name)
        return 0;
    strcpy(path, getenv("OPIEDIR"));
    strcpy(path, "/pics/np1000/neplayer/");
    strcat(path, name);
    if (NM_LoadBitmap(0, pic, path) != 0)
        return 0;
    return 1;
}

NM_LONG FreeAnimateRes(tagAnimateFrame *first)
{
    if (!first)
        return 1;
    tagAnimateFrame *next = first->next;
    if (!next) {
        NM_UnloadBitmap(&first->pic);
        delete first;
        first = 0;
        return 1;
    }
    tagAnimateFrame *last = next->next;
    if (!last) {
        NM_UnloadBitmap(&first->pic);
        delete first;
        NM_UnloadBitmap(&next->pic);
        delete next;
        first = 0;
        next = 0;
        return 1;
    }
    while (last->next != first) {
        if (!last->next)
            break;
        NM_UnloadBitmap(&next->pic);
        delete next;
        next = last;
        last = last->next;
    }
    NM_UnloadBitmap(&first->pic);
    delete first;
    NM_UnloadBitmap(&last->pic);
    delete last;
    NM_UnloadBitmap(&next->pic);
    delete next;
    first = 0;
    next = 0;
    last = 0;
    return 1;
}

void GamesGetDictGroupNum(unsigned short dict)
{
    T_StudyWordEnv *env = 0;
    unsigned short last = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->groups = znbdc_GetFenzuCountIndex(dict, &last);
        env->lastGroup = last;
    }
}

void SWGetStyle(unsigned short *style)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        switch (env->setting.style) {
        case 301:
            *style = 0;
            return;
        case 302:
            *style = 1;
            return;
        case 303:
            *style = 2;
            return;
        case 304:
            *style = 3;
            return;
        case 305:
            *style = 4;
        }
    }
}

void GamesDictSelectSoftKey1KeyDown(QPainter *memDC, QPainter *dc)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        switch (env->dictSel) {
        case 0: {
            CS_NODE_STRUCT node2;
            memset(&node2, 0, sizeof(node2));
            env->dict = env->dict->prev;
            node2 = *env->dict;
            GamesGetDictGroupNum(node2.value);
            env->group = 1;
            GamesShowDictSel(memDC, dc);
            return;
        }
        case 1: {
            CS_NODE_STRUCT node;
            memset(&node, 0, sizeof(node));
            env->dict = env->dict->next;
            node = *env->dict;
            GamesGetDictGroupNum(node.value);
            env->group = 1;
            GamesShowDictSel(memDC, dc);
            return;
        }
        case 2:
            if (env->group == 1) {
                env->group = env->groups;
            } else {
                env->group--;
            }
            GamesShowDictSel(memDC, dc);
            return;
        case 3:
            if (env->group == env->groups) {
                env->group = 1;
            } else {
                env->group++;
            }
            GamesShowDictSel(memDC, dc);
            return;
        case 4:
            GamesDictSelectOKDown(dc);
            return;
        case 5:
            env->quit = NM_TRUE;
        }
    }
}

NM_U32 NM_InstGameEnter(void *arg)
{
    T_StudyWordEnv *env = 0;
    NM_LONG game = 0;
    T_MSG msg;
    unsigned char text[30] = { 0 };
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    env->byMenu = NM_TRUE;
    if (!arg) {
        game = 2;
    } else {
        game = atoi((char *)arg);
    }
    memset(&msg, 0, sizeof(msg));
    msg.hwnd = NM_GetWindow();
    msg.message = NM_MSG_SETCURSOR;
    usleep(375000);
    NM_PutMessage(msg);
    CTRL_TR((char *)text, "Loading...")
    NM_Prompt(text, 1);
    switch (game) {
    case 0:
        env->game = SW_GAME_LISTEN;
        return GameListenWords();
    case 1:
        env->game = SW_GAME_POKE;
        return GamePokeWords();
    case 2:
        env->game = SW_GAME_QLOOK;
        return GameQLookWords();
    case 3:
        env->game = SW_GAME_WORDLINE;
        return GameWordLineMainEntry();
    case 4:
        env->game = SW_GAME_STARSWAR;
        return StarsWarGameMainEntry();
    }
    return 0;
}

void GamesFilterWord(char *word)
{
    unsigned short len = 0;
    unsigned short i = 0;
    unsigned short n = 0;
    len = strlen(word);
    i = 0;
    n = 0;
    while (i < len) {
        char c = word[i];
        word[n] = c;
        switch (c) {
        case 28:
        case 39:
        case 45:
        case 46:
        case 47:
            n--;
            break;
        default:
            if (c >= 11 && c <= 18)
                n--;
        }
        i++;
        n++;
    }
    word[n] = 0;
}

void GamesDictSelectDownKeyDown(QPainter *memDC, QPainter *dc)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->dictSel == 5) {
            env->dictSel = 0;
            GamesShowDictSel(memDC, dc);
            return;
        }
        env->dictSel++;
        GamesShowDictSel(memDC, dc);
    }
}

void GamesDictSelectRightKeyDown(QPainter *memDC, QPainter *dc)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        switch (env->dictSel) {
        case 1: {
            CS_NODE_STRUCT node;
            memset(&node, 0, sizeof(node));
            env->dict = env->dict->next;
            node = *env->dict;
            GamesGetDictGroupNum(node.value);
            env->group = 1;
            GamesShowDictSel(memDC, dc);
            return;
        }
        case 3:
            if (env->group == env->groups) {
                env->group = 1;
            } else {
                env->group++;
            }
            GamesShowDictSel(memDC, dc);
        }
    }
}

void GamesShowGameTitleCount(QPainter *dc)
{
    QFont font;
    NM_DWORD color = 0;
    CS_NODE_STRUCT node;
    char dict[100] = { 0 };
    unsigned char count[100] = { 0 };
    unsigned char text6[20] = { 0 };
    char line[100] = { 0 };
    unsigned char text5[15] = { 0 };
    unsigned char textAll[15] = { 0 };
    unsigned char text4[15] = { 0 };
    unsigned char textTime[15] = { 0 };
    unsigned char text3[15] = { 0 };
    unsigned char textUnit[15] = { 0 };
    unsigned char text2[20] = { 0 };
    unsigned char text[20] = { 0 };
    NM_RECT rcArea = { 120, 0, 276, 13 };
    NM_RECT rcArea2 = { 120, 13, 276, 26 };
    NM_RECT rcArea3 = { 120, 0, 276, 26 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return;
    CTRL_TR((char *)textUnit, "Unit")
    CTRL_TR((char *)text5, "Rights:")
    CTRL_TR((char *)textAll, "All:")
    CTRL_TR((char *)text4, "Complete:")
    CTRL_TR((char *)text6, "Dictionary:")
    CTRL_TR((char *)textTime, "Time:")
    CTRL_TR((char *)text3, "Fault:")
    CTRL_TR((char *)text2, "life value")
    CTRL_TR((char *)text, "remain")
    node = *env->dict;
    NM_JudgeSettingWord(node.word, (unsigned char *)dict);
    sprintf(line, "%s%s", text6, dict);
    NM_DWORD game;
    game = env->game;
    switch (game) {
    case SW_GAME_QLOOK:
        sprintf((char *)count, "%s%d/%d %s%d", text4, env->done, env->total, text5, env->right);
        break;
    case SW_GAME_LISTEN:
        sprintf((char *)count, "%s%d/%d %s%d ", text4, env->done, env->total, text5, env->right);
        break;
    case SW_GAME_POKE:
        sprintf((char *)count, "%s%d/%d %s%d ", text4, env->done, env->total, textTime,
            env->poke.time);
        break;
    case SW_GAME_STARSWAR:
        sprintf((char *)count, "%s%d %s ", text, env->left, text2);
        break;
    case SW_GAME_WORDLINE:
        sprintf((char *)count, "%s%d %s%d/%d ", textUnit, env->done, text5, env->right, env->total);
    }
    font = NM_GetCurFont(dc);
    NM_SetFontSize(&font, 12);
    NM_SelectFont(dc, &font);
    if (NM_GetWindow()->colorGroup().foreground().rgb() == 0xffffffff) {
        color = NM_SetTextColor(dc, 0xffffff);
    } else {
        color = NM_SetTextColor(dc, 0);
    }
    if (env->byMenu) {
        NM_DrawText(dc, line, -1, &rcArea, 9);
        NM_DrawText(dc, (char *)count, -1, &rcArea2, 9);
    } else {
        NM_DrawText(dc, (char *)count, -1, &rcArea3, 33);
    }
    NM_SetTextColor(dc, color);
    NM_SetFontSize(&font, 16);
    NM_SelectFont(dc, &font);
}

void GamesDictSelectOKDown(QPainter *dc)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->state = SW_STATE_SETTING;
        memset(&env->setting, 0, sizeof(env->setting));
        NM_LONG game = env->game;
        CS_NODE_STRUCT node = *env->dict;
        StopVoice();
        switch (game) {
        case SW_GAME_QLOOK:
            GamesQLookGetWordsList(node.value, env->group);
            env->cur = env->words->next;
            env->settingSel = 4;
            SWQLookWordsShowSeting(dc);
            return;
        case SW_GAME_LISTEN:
            GamesGetWordsList(node.value, env->group);
            env->cur = env->words->next;
            env->settingSel = 4;
            SWListenWordsShowSeting(dc);
            return;
        case SW_GAME_POKE:
            GamesGetWordsList(node.value, env->group);
            env->cur = env->words->next;
            env->settingSel = 6;
            SWPokeWordsShowSeting(dc);
            return;
        case SW_GAME_STARSWAR:
            GamesGetWordsList(node.value, env->group);
            env->cur = env->words->next;
            env->settingSel = 4;
            GameSetting(dc, 0, 0, 0);
            return;
        case SW_GAME_WORDLINE:
            GamesGetWordsList(node.value, env->group);
            env->cur = env->words->next;
            env->settingSel = 2;
            WMGameSetting(dc, 0, 0, 0);
        }
    }
}

void GamesShowDictSel(QPainter *memDC, QPainter *dc)
{
    unsigned char text6[10] = { 0 };
    unsigned char text5[10] = { 0 };
    char dict[100] = { 0 };
    unsigned char group[60] = { 0 };
    unsigned char text4[10] = { 0 };
    unsigned char text3[10] = { 0 };
    unsigned char text2[10] = { 0 };
    unsigned char text[10] = { 0 };
    QRgb color = 0;
    NM_RECT rcLabel = { 33, 60, 93, 80 };
    NM_RECT rcBox = { 93, 58, 250, 78 };
    NM_RECT rcLabel2 = { 33, 110, 93, 130 };
    NM_RECT rcBox2 = { 93, 108, 250, 128 };
    NM_RECT rcOk = { 80, 160, 125, 180 };
    NM_RECT rcCancel = { 180, 160, 225, 180 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        if (env->dictFirst) {
            env->dictFirst = NM_FALSE;
            env->settingFirst = NM_FALSE;
        }
        CS_NODE_STRUCT node = *env->dict;
        NM_JudgeSettingWord(node.word, (unsigned char *)dict);
        CTRL_TR(text6, "Dict")
        CTRL_TR(text5, "Unit")
        CTRL_TR(text4, "OK")
        CTRL_TR(text2, "Group")
        CTRL_TR(text, "The")
        CTRL_TR(text3, "Cancel")
        sprintf((char *)group, "%s%d%s", text, env->group, text2);
        NM_FillBoxWithBitmap(memDC, 0, 0, 320, 240, env->settingPic);
        NM_FillBoxWithBitmap(memDC, rcBox.left, rcBox.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(memDC, rcBox2.left, rcBox2.top, 18, 20, env->leftPic);
        NM_FillBoxWithBitmap(memDC, rcBox.right - 18, rcBox.top, 18, 20, env->rightPic);
        NM_FillBoxWithBitmap(memDC, rcBox2.right - 18, rcBox2.top, 18, 20, env->rightPic);
        if (NM_GetWindow()->colorGroup().foreground().rgb() == 0xffffffff) {
            color = NM_SetTextColor(memDC, 0xffffff);
        } else {
            color = NM_SetTextColor(memDC, 0);
        }
        NM_DrawText(memDC, (char *)text6, -1, &rcLabel, 9);
        NM_Rectangle(memDC, rcBox.left, rcBox.top, rcBox.right, rcBox.bottom);
        NM_DrawText(memDC, dict, -1, &rcBox, 36);
        NM_DrawText(memDC, (char *)text5, -1, &rcLabel2, 9);
        NM_Rectangle(memDC, rcBox2.left, rcBox2.top, rcBox2.right, rcBox2.bottom);
        NM_DrawText(memDC, (char *)group, -1, &rcBox2, 12);
        NM_FillBoxWithBitmap(memDC, rcOk.left, rcOk.top, 45, 20, env->buttonPic);
        NM_FillBoxWithBitmap(memDC, rcCancel.left, rcCancel.top, 45, 20, env->buttonPic);
        NM_DrawText(memDC, (char *)text4, -1, &rcOk, 12);
        NM_DrawText(memDC, (char *)text3, -1, &rcCancel, 12);
        GamesShowGameTitle(memDC);
        switch (env->dictSel) {
        case 0:
            NM_Rectangle(memDC, rcBox.left + 1, rcBox.top + 1, rcBox.left + 18, rcBox.bottom - 1);
            break;
        case 1:
            NM_Rectangle(memDC, rcBox.right - 18, rcBox.top + 1, rcBox.right - 1, rcBox.bottom - 1);
            break;
        case 2:
            NM_Rectangle(memDC, rcBox2.left + 1, rcBox2.top + 1, rcBox2.left + 18,
                rcBox2.bottom - 1);
            break;
        case 3:
            NM_Rectangle(memDC, rcBox2.right - 18, rcBox2.top + 1, rcBox2.right - 1,
                rcBox2.bottom - 1);
            break;
        case 4:
            NM_Rectangle(memDC, rcOk.left, rcOk.top, rcOk.right, rcOk.bottom);
            break;
        case 5:
            NM_Rectangle(memDC, rcCancel.left, rcCancel.top, rcCancel.right, rcCancel.bottom);
        }
        NM_BitBlt(memDC, 0, 0, 320, 240, dc, 0, 0, 0);
        NM_SetTextColor(memDC, color);
    }
}

NM_LONG GamesQLookGetWordsList(unsigned short dict, unsigned short group)
{
    NM_LONG count = 0;
    NM_LONG i = 0;
    NM_DWORD len = 0;
    char word[256] = { 0 };
    T_WordNode *words = 0;
    T_StudyWordEnv *env = 0;
    char entry[3481];
    memset(entry, 0, sizeof(entry));
    T_GradeGroup which;
    memset(&which, 0, sizeof(which));
    which.dict = dict;
    which.group = group;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 1;
    if (group == env->groups) {
        count = env->lastGroup;
    } else {
        count = 30;
    }
    SWReleaseWordsList();
    env->words = (T_WordNode *)malloc(sizeof(T_WordNode));
    memset(env->words, 0, sizeof(T_WordNode));
    env->words->text = (char *)malloc(10);
    memset(env->words->text, 0, 10);
    strcpy(env->words->text, "Header");
    env->words->index++;
    words = env->words;
    i = 1;
    while (i <= count) {
        T_WordNode *node = 0;
        if (GetEntryByGradTeamIndex(&which, i, entry) == 0)
            return 1;
        strcpy(word, entry);
        GamesFilterWord(word);
        len = strlen(word);
        node = (T_WordNode *)malloc(sizeof(T_WordNode));
        memset(node, 0, sizeof(T_WordNode));
        node->text = (char *)malloc(len + 1);
        memset(node->text, 0, len + 1);
        memcpy(node->text, word, len);
        node->index = env->words->index;
        words->next = node;
        words = node;
        env->words->index++;
        memset(word, 0, 256);
        memset(entry, 0, sizeof(tempEntry));
        i++;
    }
    return 0;
}

void GamesDictSelectLeftKeyDown(QPainter *memDC, QPainter *dc)
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        switch (env->dictSel) {
        case 0: {
            CS_NODE_STRUCT node;
            memset(&node, 0, sizeof(node));
            env->dict = env->dict->prev;
            node = *env->dict;
            GamesGetDictGroupNum(node.value);
            env->group = 1;
            GamesShowDictSel(memDC, dc);
            return;
        }
        case 2:
            if (env->group == 1) {
                env->group = env->groups;
            } else {
                env->group--;
            }
            GamesShowDictSel(memDC, dc);
        }
    }
}

void GamesHelpLButtonDown(NM_LPARAM lParam)
{
    unsigned short x = (short)lParam;
    unsigned short y = lParam >> 16;
    NM_RECT rcHelp = { 280, 3, 299, 22 };
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env && x >= rcHelp.left && x <= rcHelp.right && y >= rcHelp.top && y <= rcHelp.bottom) {
        NM_DWORD game;
        game = env->game;
        switch (game) {
        case SW_GAME_QLOOK:
            NM_SendMessage(NM_GetWindow(), 1020, (NM_WPARAM)"ReadRapidly-QLookWords.html", 0);
            return;
        case SW_GAME_LISTEN:
            NM_SendMessage(NM_GetWindow(), 1020, (NM_WPARAM)"SmashEgg-ListenWords.html", 0);
            return;
        case SW_GAME_POKE:
            NM_SendMessage(NM_GetWindow(), 1020, (NM_WPARAM)"PlayingCard-PokeWords.html", 0);
            return;
        case SW_GAME_STARSWAR:
            NM_SendMessage(NM_GetWindow(), 1020, (NM_WPARAM)"StarWar-StarsWar.html", 0);
            return;
        case SW_GAME_WORDLINE:
            NM_SendMessage(NM_GetWindow(), 1020, (NM_WPARAM)"WordLink-WordLine.html", 0);
        }
    }
}

void GamesDictSelectLButtonDown(QPainter *memDC, QPainter *dc, NM_LPARAM lParam)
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
            CS_NODE_STRUCT node2;
            memset(&node2, 0, sizeof(node2));
            env->dict = env->dict->prev;
            node2 = *env->dict;
            GamesGetDictGroupNum(node2.value);
            env->group = 1;
            env->dictSel = 0;
            GamesShowDictSel(memDC, dc);
        }
        if (x >= rcBox.right - 18 && x <= rcBox.right && y >= rcBox.top && y <= rcBox.bottom) {
            CS_NODE_STRUCT node;
            memset(&node, 0, sizeof(node));
            env->dict = env->dict->next;
            node = *env->dict;
            GamesGetDictGroupNum(node.value);
            env->group = 1;
            env->dictSel = 1;
            GamesShowDictSel(memDC, dc);
        }
        if (x >= rcBox2.left && x <= rcBox2.left + 18 && y >= rcBox2.top && y <= rcBox2.bottom) {
            if (env->group == 1) {
                env->group = env->groups;
            } else {
                env->group--;
            }
            env->dictSel = 2;
            GamesShowDictSel(memDC, dc);
        }
        if (x >= rcBox2.right - 18 && x <= rcBox2.right && y >= rcBox2.top && y <= rcBox2.bottom) {
            if (env->group == env->groups) {
                env->group = 1;
            } else {
                env->group++;
            }
            env->dictSel = 3;
            GamesShowDictSel(memDC, dc);
        }
        if (x >= rcOk.left && x <= rcOk.right && y >= rcOk.top && y <= rcOk.bottom)
            GamesDictSelectOKDown(dc);
        if (x >= rcCancel.left && x <= rcCancel.right && y >= rcCancel.top && y <= rcCancel.bottom)
            env->quit = NM_TRUE;
        if (x >= rcClose.left && x <= rcClose.right && y >= rcClose.top && y <= rcClose.bottom)
            env->quit = NM_TRUE;
    }
}

void SWInitPicture()
{
    char setting[] = "ws_choice_back.png";
    char left[] = "SCRUP_H.png";
    char right[] = "SCRDN_H.png";
    char button[] = "BTN_BG_MAC.png";
    char title[] = "TITLEBAR_BG.png";
    char close[] = "BTN_CLOSE.png";
    char help[] = "help1.png";
    NM_LONG ret = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        env->titlePic = new QPixmap;
        env->closePic = new QPixmap;
        env->leftPic = new QPixmap;
        env->rightPic = new QPixmap;
        env->buttonPic = new QPixmap;
        env->settingPic = new QPixmap;
        env->helpPic = new QPixmap;
        ret = InitBgPicture(env->titlePic, (unsigned char *)title);
        ret = InitBgPicture(env->closePic, (unsigned char *)close);
        ret = InitBgPicture(env->leftPic, (unsigned char *)left);
        ret = InitBgPicture(env->rightPic, (unsigned char *)right);
        ret = InitBgPicture(env->buttonPic, (unsigned char *)button);
        ret = InitBgPicture(env->settingPic, (unsigned char *)setting);
        ret = InitBgPicture(env->helpPic, (unsigned char *)help);
    }
}

void SWGetDictDataPath(char *dict, char *index, char *grade, char *memory)
{
    strcpy(dict, getenv("OPIEDIR"));
    strcat(dict, "/data/longman.bin");
    strcpy(index, getenv("OPIEDIR"));
    strcat(index, "/data/longman_index.bin");
    strcpy(grade, getenv("OPIEDIR"));
    strcat(grade, "/data/GradeLearn.bin");
    strcpy(memory, getenv("OPIEDIR"));
    strcat(memory, "/Settings/ZNBDCMemory.ini");
}

void SWUnloadPicture()
{
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (env) {
        NM_UnloadBitmap(env->titlePic);
        NM_UnloadBitmap(env->closePic);
        NM_UnloadBitmap(env->leftPic);
        NM_UnloadBitmap(env->rightPic);
        NM_UnloadBitmap(env->buttonPic);
        NM_UnloadBitmap(env->settingPic);
        NM_UnloadBitmap(env->helpPic);
        SW_DELETE(env->titlePic)
        SW_DELETE(env->closePic)
        SW_DELETE(env->leftPic)
        SW_DELETE(env->rightPic)
        SW_DELETE(env->buttonPic)
        SW_DELETE(env->settingPic)
        SW_DELETE(env->helpPic)
    }
}
