/*
 * lemma.cpp: the words of the unit, a word and its meaning in turn (T_WordNode), as a list of
 * tagWordList_.
 */
#include "studywords.h"

NM_LONG FreeMyWordList(tagWordList_ *list)
{
    tagWordList_ *item = 0;
    tagWordList_ *next = 0;
    if (!list)
        return 1;
    item = list;
    while (item->next) {
        next = item->next;
        free(item);
        item = next;
    }
    free(item);
    item = 0;
    return 1;
}

NM_LONG GetOneGroupLemma(tagWordList_ **list)
{
    tagWordList_ *last = 0;
    tagWordList_ *word = 0;
    T_StudyWordEnv *env = 0;
    env = (T_StudyWordEnv *)NM_GetStudyWordEnvPtr();
    if (!env)
        return 0;
    T_WordNode *cur = 0;
    cur = env->cur;
    while (cur) {
        word = (tagWordList_ *)malloc(sizeof(tagWordList_));
        if (!word) {
            FreeMyWordList(*list);
            return 0;
        }
        memset(word, 0, sizeof(tagWordList_));
        strcpy(word->word, cur->text);
        cur = cur->next;
        strcpy(word->mean, cur->text);
        cur = cur->next;
        if (!*list) {
            last = word;
            *list = last;
            continue;
        }
        last->next = word;
        last = last->next;
    }
    return 1;
}

NM_LONG CreateWordInfoList(tagWordList_ **list)
{
    return GetOneGroupLemma(list);
}
