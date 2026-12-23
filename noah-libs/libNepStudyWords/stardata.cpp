/*
 * stardata.cpp: the words of "star war" and of "word line": lists of them, the ring that
 * StarsWar goes round.
 */
#include "studywords.h"

extern "C" {
T_WordAndGroup g_tWordAndGroup = { -1, -1, -1 };
T_QueueItem *g_ptQueueHeadPtr;
T_QueueItem *g_ptQueueTailPtr;
T_StarFormation g_tStarFormation;
T_QueueItem *g_ptQueueItemPool;     /* a node without a word, for rows not in use */
}

static T_Difficulty s_tDifficulty = { -1, -1 };
static tagWordList_ *s_ptItemWord = 0;

NM_LONG NM_SetupWordAndGrp(T_WordAndGroup *group)
{
    if (!group)
        return 0;
    g_tWordAndGroup.group = group->group;
    g_tWordAndGroup.lib = group->lib;
    g_tWordAndGroup.beginChar = group->beginChar;
    return 1;
}

NM_LONG NM_GetGlbWordLibID()
{
    return g_tWordAndGroup.lib;
}

NM_LONG NM_GetGlbGroupID()
{
    return g_tWordAndGroup.group;
}

NM_LONG NM_GetGlbBeginChar()
{
    return g_tWordAndGroup.beginChar;
}

NM_LONG NM_SetupDifficultyAndBgPic(T_Difficulty *difficulty)
{
    if (!difficulty)
        return 0;
    s_tDifficulty.level = difficulty->level;
    s_tDifficulty.back = difficulty->back;
    return 1;
}

NM_LONG NM_GetGlbDiffculty()
{
    return s_tDifficulty.level;
}

NM_LONG NM_GetGlbBgPicID()
{
    return s_tDifficulty.back;
}

void NM_AdjustStarSkyline(NM_BOOL *top, NM_BOOL *mid, NM_BOOL *bot)
{
    T_QueueItem *item = 0;
    NM_BOOL topStart = *top;
    NM_BOOL midStart = *mid;
    NM_BOOL botStart = *bot;
    if (!botStart && !midStart) {
        g_tStarFormation.bot = g_tStarFormation.mid;
        *bot = NM_TRUE;
        if (!g_tStarFormation.bot->word->next)
            *bot = NM_FALSE;
    }
    if (!midStart && !topStart) {
        g_tStarFormation.mid = g_tStarFormation.top;
        *mid = NM_TRUE;
        if (!g_tStarFormation.mid->word->next)
            *mid = NM_FALSE;
    }
    if (!topStart && !midStart) {
        item = g_tStarFormation.top;
        item = item->next;
        while (!item->word->next) {
            item = item->next;
        }
        if (g_tStarFormation.mid != item && g_tStarFormation.bot != item) {
            g_tStarFormation.top = item;
            *top = NM_TRUE;
        }
    }
    if (g_tStarFormation.mid == g_tStarFormation.bot && *mid)
        *mid = NM_FALSE;
}

/* Vendor: item->word is written after free(item), and g_ptQueueItemPool is used before it is
 * tested. */
NM_LONG FreeQueueList()
{
    T_QueueItem *item = 0;
    T_QueueItem *next = 0;
    if (!g_ptQueueHeadPtr)
        return 1;
    item = g_ptQueueHeadPtr;
    next = item->next;
    while (g_ptQueueHeadPtr != next) {
        free(item->word);
        free(item);
#ifndef NOAH_HOST_PORT
        item->word = 0;
#endif
        item = 0;
        item = next;
        next = item->next;
    }
    free(item->word);
    free(item);
#ifndef NOAH_HOST_PORT
    item->word = 0;
#endif
    item = 0;
    g_ptQueueHeadPtr = 0;
#ifdef NOAH_HOST_PORT
    if (!g_ptQueueItemPool)
        return 1;
#endif
    if (g_ptQueueItemPool->word) {
        free(g_ptQueueItemPool->word);
        g_ptQueueItemPool->word = 0;
    }
    if (g_ptQueueItemPool) {
        free(g_ptQueueItemPool);
        g_ptQueueItemPool = 0;
    }
    return 1;
}

static NM_LONG SW_InitFormation()
{
    g_ptQueueItemPool = (T_QueueItem *)malloc(sizeof(T_QueueItem));
    if (!g_ptQueueItemPool)
        return 0;
    s_ptItemWord = (tagWordList_ *)malloc(sizeof(tagWordList_));
    if (!s_ptItemWord) {
        free(g_ptQueueItemPool);
        g_ptQueueItemPool = 0;
        return 0;
    }
    memset(g_ptQueueItemPool, 0, sizeof(T_QueueItem));
    memset(s_ptItemWord, 0, sizeof(tagWordList_));
    g_ptQueueItemPool->word = s_ptItemWord;
    g_ptQueueItemPool->next = 0;
    g_tStarFormation.top = g_ptQueueHeadPtr;
    g_tStarFormation.mid = g_ptQueueItemPool;
    g_tStarFormation.bot = g_ptQueueItemPool;
    return 1;
}

/* Vendor: tests and sets lib twice, beginChar is left at -1. */
NM_LONG NM_InitGlobalData(QWidget *hwnd, NM_LONG *removed)
{
    g_ptQueueHeadPtr = 0;
    g_ptQueueTailPtr = 0;
    if (g_tWordAndGroup.lib == -1 || g_tWordAndGroup.beginChar == -1 || g_tWordAndGroup.lib == -1) {
        g_tWordAndGroup.lib = 0;
        g_tWordAndGroup.group = 0;
        g_tWordAndGroup.lib = 0;
    }
    if (s_tDifficulty.level == -1 || s_tDifficulty.back == -1) {
        s_tDifficulty.level = 0;
        s_tDifficulty.back = 0;
    }
    g_tStarFormation.top = 0;
    g_tStarFormation.mid = 0;
    g_tStarFormation.bot = 0;
    if (InitStarQueueData(removed) == 0)
        return 0;
    SW_InitFormation();
    return 1;
}
