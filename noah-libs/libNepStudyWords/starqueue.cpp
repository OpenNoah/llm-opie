/*
 * starqueue.cpp: the ring of words that "star war" goes round.
 */
#include "studywords.h"

static NM_LONG SW_AddItem(T_QueueItem *item);
static NM_LONG SW_FilterWords(tagWordList_ **list, NM_LONG *removed);

static NM_LONG SW_AddItem(T_QueueItem *item)
{
    if (!item)
        return 0;
    if (!g_ptQueueHeadPtr) {
        g_ptQueueHeadPtr = item;
        g_ptQueueTailPtr = g_ptQueueHeadPtr;
        return 1;
    }
    g_ptQueueTailPtr->next = item;
    g_ptQueueTailPtr = item;
    item->next = 0;
    return 1;
}

/* Takes the words out that can not be typed: with something else than letters, "," and " ".
 * Vendor: the first one of the list is neither freed nor counted, so the game waits for more
 * words than there are. */
static NM_LONG SW_FilterWords(tagWordList_ **list, NM_LONG *removed)
{
    char *p = 0;
    NM_LONG last = 0;
    tagWordList_ *item = 0;
    tagWordList_ *next = 0;
    if (!list || !removed)
        return 0;
    item = *list;
    while (item) {
        p = item->word;
        next = item->next;
        while (*p) {
            if ((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || *p == ',' || *p == ' ') {
                p++;
                continue;
            }
            if (*list == item) {
                *list = item->next;
                next = *list;
#ifdef NOAH_HOST_PORT
                free(item);
                (*removed)++;
                item = next;
                if (item)
                    p = item->word;
                next = item ? item->next : 0;
                if (item)
                    continue;
#endif
                break;
            }
            if (!next) {
                next = *list;
                while (next->next != item) {
                    next = next->next;
                }
                free(item);
                item = 0;
                (*removed)++;
                item = 0;
                next->next = 0;
                last = 1;
                break;
            }
            next = *list;
            while (next->next != item) {
                next = next->next;
            }
            next->next = item->next;
            free(item);
            (*removed)++;
            item = 0;
            next = next->next;
            break;
        }
        if (last)
            break;
        item = next;
        if (!next)
            break;
        next = next->next;
    }
    return 1;
}

NM_LONG InitStarQueueData(NM_LONG *removed)
{
    NM_LONG len = 0;
    int fit = 0;
    NM_SIZE size = { 0, 0 };
    tagWordList_ *word = 0;
    T_QueueItem *item = 0;
    tagWordList_ *list = 0;
    tagWordList_ *first = 0;
    char text[1024];
    memset(text, 0, sizeof(text));
    GetOneGroupLemma(&list);
    SW_FilterWords(&list, removed);
    first = list;
    if (!list)
        return 0;
    while (list) {
        word = (tagWordList_ *)malloc(sizeof(tagWordList_));
        if (!word)
            return 0;
        memset(word, 0, sizeof(tagWordList_));
        item = (T_QueueItem *)malloc(sizeof(T_QueueItem));
        if (!item) {
            free(word);
            return 0;
        }
        memset(item, 0, sizeof(T_QueueItem));
        len = strlen(list->word);
        memset(word->word, 0, sizeof(word->word));
        memcpy(word->word, list->word, len);
        len = strlen(list->mean);
        memset(word->mean, 0, sizeof(word->mean));
        if (len > 100) {
            memcpy(word->mean, list->mean, 100);
            len = 100;
        } else {
            memcpy(word->mean, list->mean, len);
        }
        NM_GetTextExtentPoint(g_StarsWarhdc, word->mean, len, 0x7fffffff, &fit, 0, 0, &size);
        word->width = size.cx;
        item->word = word;
        item->next = 0;
        if (SW_AddItem(item) == 0)
            return 0;
        list = list->next;
    }
    if (g_ptQueueTailPtr)
        g_ptQueueTailPtr->next = g_ptQueueHeadPtr;
    FreeMyWordList(first);
    list = 0;
    return 1;
}
