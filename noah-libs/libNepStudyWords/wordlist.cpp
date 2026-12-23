/*
 * wordlist.cpp: the words of the unit as a list of its own, and by fives for "word line".
 */
#include "studywords.h"

extern "C" {
tagWordList_ tDispUnit[5];          /* the words on the screen, the meanings in another order */
tagWordList_ *ptHeadWordList;
}

static NM_LONG s_anOrder[5] = { 0 };

static NM_LONG SW_Shuffle(tagWordList_ *list, NM_LONG count);

static NM_LONG SW_Shuffle(tagWordList_ *list, NM_LONG count)
{
    NM_LONG n = 0;
    NM_LONG i = 0;
    NM_LONG order = 0;
    memset(s_anOrder, 0, sizeof(s_anOrder));
    srand(time(0));
    while (1) {
        order = rand() % count;
        for (i = 0; i < n; i++) {
            if (s_anOrder[i] == order)
                break;
        }
        if (i == n) {
            s_anOrder[i] = order;
            n++;
        }
        if (count == n)
            break;
    }
    for (i = 0; i < count; i++) {
        strcpy(tDispUnit[i].word, list->word);
        strcpy(tDispUnit[s_anOrder[i]].mean, list->mean);
        tDispUnit[i].id = s_anOrder[i];
        list = list->next;
    }
    return 1;
}

NM_LONG GetNextGroupLemma(NM_LONG start, NM_LONG *rest)
{
    tagWordList_ *word = 0;
    NM_LONG count = 0;
    if (!ptHeadWordList) {
        if (CreateWordInfoList(&ptHeadWordList) == 0)
            return 0;
    }
    if (!*rest) {
        FreeMyWordList(ptHeadWordList);
        ptHeadWordList = 0;
        return 0;
    }
    word = ptHeadWordList;
    while (start-- > 0)
        word = word->next;
    count = *rest > 5 ? 5 : *rest;
    *rest -= count;
    if (SW_Shuffle(word, count) == 0)
        return 0;
    return 1;
}
