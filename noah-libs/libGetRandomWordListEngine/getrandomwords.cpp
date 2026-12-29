/*
 * getrandomwords.cpp: libGetRandomWordListEngine.
 *
 * Nothing here is random: the entries are the ones that follow word in the
 * dictionary and, if there are too few up to the next letter, the ones before.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wctype.h>

#include "../libDictEngine/lmecengine.h"
#include "getrandomwords.h"

/* The first letters of from: up to three, and only letters, ' ' and '-'. */
static void getKey(const char *from, char *to)
{
    int i;
    for (i = 0; i < strlen(from); i++) {
        if (i == 3)
            break;
        char c = from[i];
        wint_t l = towlower(c);
        if (l >= 'a') {
            if (l > 'z')
                break;
        } else if (l != ' ' && l != '-') {
            break;
        }
        to[i] = c;
    }
    to[i] = 0;
}

/* Takes the control codes out of a definition: 1, 4, 5, 7 and 8, and all that
   stands between two 6. */
static int cleanText(char *text)
{
    char buf[sizeof(((struct RandomWord *)0)->text)];
    char out[sizeof(((struct RandomWord *)0)->text)];
    int i, j;
    memset(buf, 0, sizeof(buf));
    memset(out, 0, sizeof(out));
    memcpy(buf, text, sizeof(buf));
    for (i = 0, j = 0; i < (int)sizeof(buf); i++, j++) {
        if (!buf[i])
            break;
        while (buf[i] == 7 || buf[i] == 8 || buf[i] == 1 || buf[i] == 4 || buf[i] == 5)
            i++;
        out[j] = buf[i];
    }
    memset(buf, 0, sizeof(buf));
    memcpy(buf, out, sizeof(buf));
    memset(out, 0, sizeof(out));
    for (i = 0, j = 0; i < (int)sizeof(buf); i++, j++) {
        if (!buf[i])
            break;
        if (buf[i] == 6) {
            i++;
            while (buf[i++] != 6)
                ;
            if (buf[i] == 9)
                i++;
            if (out[j] == 9)    /* vendor: always 0 here; j - 1 was meant */
                j--;
        }
        out[j] = buf[i];
    }
    memset(text, 0, sizeof(buf));
    memcpy(text, out, sizeof(buf));
    return 1;
}

/* The number of control codes 14 to 18 in s.
   codes is not used. s must be shorter than 100 bytes (vendor: not checked). */
static short countCodes(const char *s, const char *codes)
{
    char buf[100];
    memset(buf, 0, sizeof(buf));
#ifdef __mips__
    short len = strlen(s);
    memcpy(buf, s, strlen(s));
#else
    short len = strlen(s) < sizeof(buf) ? strlen(s) : sizeof(buf);
    memcpy(buf, s, len);
#endif
    short n = 0;
    for (short i = 0; i < len; i++)
        if (buf[i] >= 14 && buf[i] <= 18)
            n++;
    return n;
}

void SWGetDictDataPath(char *path, char *index)
{
    strcat(path, getenv("OPIEDIR"));
    strcat(index, getenv("OPIEDIR"));
    strcat(path, "/data/longman.bin");
    strcat(index, "/data/longman_index.bin");
}

/* vendor: the dictionary is opened and never closed (Lmec_DictFinal). */
short GetRandomWordsList(const unsigned char *word, struct RandomWordNode *list, unsigned short count)
{
    char path[100] = { 0 };
    char index[100] = { 0 };
    char codes[6] = { 14, 15, 16, 17, 18 };
    char first[5] = { 0 };
    char next[5] = { 0 };
    char key[128];
    char cur[128];
    struct LmecEntry *entry;
    unsigned short got;
    unsigned int last;
    struct RandomWordNode *node = list;
    unsigned int place;
    unsigned short n;
    unsigned int start, at, end;
    struct RandomWord *rec;
    SWGetDictDataPath(path, index);
    if (!word || !list || strlen((const char *)word) == 0)
        return 0;
    if (!Lmec_DictInit(path)) {
        printf("初始化失败!\n");
        return 0;
    }
    last = Lmec_GetEntryCount() - 1;
    key[0] = 0;
    getKey((const char *)word, key);
    place = Lmec_GetEntryIndexByHeadword(key, 1);
    if (place == 0xffffffff) {
        printf("根据词头:%s取索引失败,该词头没有找到!index ==UINT_MAX\n", word);
        return 0;
    }
    first[0] = word[0];
    start = Lmec_GetEntryIndexByHeadword(first, 0);
    if (start == 0xffffffff) {
        printf("根据词头:%s取索引失败,该词头没有找到!index_start == 0 || index_start == -1\n", first);
        return 0;
    }
    if (word[0] == 'z' || word[0] == 'Z') {
        end = last;
    } else {
        next[0] = word[0] + 1;
        end = Lmec_GetEntryIndexByHeadword(next, 0) - 1;
    }
    n = count;
    if (n > 10)
        n = 10;
    rec = (struct RandomWord *)malloc(sizeof(struct RandomWord));
    entry = (struct LmecEntry *)malloc(sizeof(struct LmecEntry));
    at = place;
    for (got = 0; got < n; got++) {
        memset(rec, 0, sizeof(struct RandomWord));
        memset(entry, 0, sizeof(struct LmecEntry));
        while (at <= end) {
            Lmec_GetEntryByIndex(++at, entry);
            if (!entry->text[0])
                continue;
            cur[0] = 0;
            getKey(entry->head, cur);
            unsigned short i;
            for (i = 0; i < strlen(key) && i < strlen(cur); i++)
                if (towlower(key[i]) != towlower(cur[i]))
                    break;
            if (i == strlen(key) && i == strlen(cur))
                continue;
            if (countCodes(entry->head, codes) == 0) {
                printf("该词条符合要求!\n");
                break;
            }
        }
        /* vendor: also taken when the last entry, end, would do; and if at was
           above end from the start, an empty entry is handed out. */
        if (at == end)
            break;
        memcpy(rec->head, entry->head, sizeof(rec->head));
        memcpy(rec->phonetic, entry->phonetic, sizeof(rec->phonetic));
        memcpy(rec->text, entry->text, sizeof(rec->text));
        cleanText(rec->text);
        memset(node, 0, sizeof(struct RandomWord));
        memcpy(node, rec, sizeof(struct RandomWord));
        node = node->next;
    }
    if (got == n) {
        free(rec);
        free(entry);
        return n;
    }
    at = place;
    for (; got < n; got++) {
        memset(rec, 0, sizeof(struct RandomWord));
        memset(entry, 0, sizeof(struct LmecEntry));
        /* The key is not compared here, so words of the same key may come. */
        while (at >= start) {
            Lmec_GetEntryByIndex(--at, entry);
            if (countCodes(entry->head, codes) == 0) {
                printf("该词条符合要求!\n");
                break;
            }
        }
        memcpy(rec->head, entry->head, sizeof(rec->head));
        memcpy(rec->phonetic, entry->phonetic, sizeof(rec->phonetic));
        memcpy(rec->text, entry->text, sizeof(rec->text));
        cleanText(rec->text);
        memset(node, 0, sizeof(struct RandomWord));
        memcpy(node, rec, sizeof(struct RandomWord));
        node = node->next;
        if (at == start) {
            printf("取得的词条个数不够!\n");
            free(rec);
            free(entry);
            return got + 1;
        }
    }
    free(rec);
    free(entry);
    return got;
}
