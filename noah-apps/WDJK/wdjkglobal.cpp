#include <iostream>
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
#include <qpe/noahrootfs.h>
#include "read_zip.h"
#include "tqcrypt.h"
#include "wdjkglobal.h"

std::vector<VTSentence *> SentencePages;
unsigned long MaxPages = 0;
unsigned long MaxLines = 0;
unsigned long resultNum = 0;
unsigned long pagesNum = 0;
pthread_mutex_t recmutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
int gs_dataOffset = -1;                 // of "topic.math/data" in the library
sem_t SemSearchStop;
sem_t TTSThreadStop;
void *ghandle = dlopen("libbtsoft.so", RTLD_LAZY);
SearchQuestion *(*BTCreate)() = (SearchQuestion *(*)())dlsym(ghandle, "create");
void (*BTDestroy)(SearchQuestion *) = (void (*)(SearchQuestion *))dlsym(ghandle, "destroy");
SearchQuestion *sqSearch = 0;

// Not called (vendor)
void init_threadvariable()
{
    sem_init(&SemSearchStop, 0, 0);
    sem_init(&TTSThreadStop, 0, 1);
}

void destory_threadvariable()
{
    pthread_mutex_destroy(&recmutex);
    sem_destroy(&SemSearchStop);
    sem_destroy(&TTSThreadStop);
}

// text: "...<![CDATA[sentence<br/>translation]]>..."
bool parse(const char *text, int size, Tag_Sentence *sentence)
{
    if (text == 0)
        return FALSE;
    const char *first = strstr(text, "<![CDATA[");
    if (first == 0)
        return FALSE;
    first += 9;
    const char *second = strstr(first, "<br/>");
    if (second == 0)
        return FALSE;
    int len1 = second - first;
    second += 5;
    const char *end = strstr(second, "]]>");
    if (end == 0)
        return FALSE;
    int len2 = end - second;
    sentence->sentence = new char[len1 + 1];
    sentence->translation = new char[len2 + 1];
    memset(sentence->sentence, 0, len1 + 1);
    memset(sentence->translation, 0, len2 + 1);
    strncpy(sentence->sentence, first, len1);
    strncpy(sentence->translation, second, len2);
    sentence->sentence[len1] = 0;
    sentence->translation[len2] = 0;
    return TRUE;
}

bool GetContent(int offset, int size, Tag_Sentence *sentence, QString path)
{
    bool ret = FALSE;
    FILE *fp = fopen(NOAH_PATH_C(path.local8Bit()), "rb");
    if (fp == 0)
        return FALSE;
    if (fseek(fp, offset, SEEK_SET) == 0) {
        char *buf = new char[size + 1];
        int len = fread(buf, 1, size, fp);
        if (len > 0) {
            buf[len] = 0;
            if (decrypt_one_tq((unsigned char *)buf, offset - gs_dataOffset, len) == 1)
                ret = parse(buf, size, sentence);
        }
        if (buf)
            delete[] buf;
    }
    fclose(fp);
    return ret;
}

// Reads the next page out of the running search.
void getNext10()
{
    int offset = 0, size = 0;
    Tag_Sentence sentence;
    int more = sqSearch->NextResult(&offset, &size);
    MaxLines = 0;
    VTSentence *page = 0;
    while (more) {
        if (page == 0)
            page = new VTSentence;
        if (GetContent(offset, size, &sentence, DICTPATH))
            page->push_back(sentence);
        if (page->size() == 10) {
            pthread_mutex_lock(&recmutex);
            SentencePages.push_back(page);
            pagesNum++;
            page = 0;
            pthread_mutex_unlock(&recmutex);
            break;
        }
        more = sqSearch->NextResult(&offset, &size);
    }
    if (page) {
        pthread_mutex_lock(&recmutex);
        SentencePages.push_back(page);
        pagesNum++;
        page = 0;
        pthread_mutex_unlock(&recmutex);
    }
}
