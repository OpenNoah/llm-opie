/*
 * cwjldictapi.cpp: CWJL dictionary, the public Dict* / Get* API (vendor object
 * 0x68aed0..0x68bde0).
 *
 * IsCurrentDict is unexported (name is a guess) and never called.
 */
#include <stdio.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <stdlib.h>
#include <string.h>
#include <string>
#include <bitset>
#include "cwjldict.h"

/* Vendor quirk: the items array itself is not freed. */
int FreeDirContent(DirContent *dc)
{
    if (dc == NULL)
        return 0;
    int count = dc->count;
    int i;
    for (i = 0; i < count; i++) {
        DirItem *item = dc->items[i];
        free(item->name);
        item->name = 0;
    }
    for (i = 0; i < count; i++) {
        DirItem *p = dc->items[i];
        free(p);
        p = 0;
    }
    return 1;
}

/* Checks the CWJL signature of `path' and fills `info' from its header
 * without loading the dictionary. */
int DictIsType(const char *path, DataPackInfo *info)
{
    std::string sPath(path);
    char sig[5] = "CWJL";
    FILE *fp;
    int diff = 0;
    int i;
    if (path == NULL)
        return 0x80;
    fp = fopen(NOAH_PATH_C( path ), "rb");
    if (fp == NULL)
        return 0x80;
    _CWJLDictFileHead head;
    if (fread(&head, sizeof(head), 1, fp) == 0) {
        fclose(fp);
        return 0x80;
    }
    for (i = 0; i < 4; i++) {
        if (sig[i] != head.typeFlag[i])
            diff++;
    }
    if (diff != 0) {
        fclose(fp);
        return 0x100;
    }
    {
        unsigned int addr = head.dirTableAddr;
        std::string root;
        addr++;
        ReadBytesUntilMark(addr, 8, fp, root);
        strcpy(info->rootName, root.c_str());
        printf("RootName : %s\n", info->rootName);
        strcpy(info->pathName, path);
        printf("PathName: %s\n", info->pathName);
        info->fileId = head.fileId;
        info->createTime = head.createTime;
        info->version = head.version;
        info->fileSize = head.fileLength;
        info->wordCount = head.indexWordCount;
    }
    fclose(fp);
    return 0;
}

int DictInit(const char *path, DataPackInfo *info)
{
    return CWJLDictInit(path, info);
}

void DictUnload()
{
    CWJLDictUnload();
}

int GetDirContent(const char *path, DirContent *dc)
{
    if (CWJLGetDirContent(path, dc) == 0)
        return 1;
    return 0;
}

/* never called */
char *IsCurrentDict(char *path)
{
    char *name = CWJLGetGlobalFileName();
    if (strcmp(name, path) != 0)
        return 0;
    return CWJLGetDictRootName();
}

unsigned char GetXiJinCi(int id, int *count, WordRelate ***words)
{
    unsigned char ret = CWJLGetRelatedWord(id, count, words, 4);
    return ret;
}

unsigned char GetFanYiCi(int id, int *count, WordRelate ***words)
{
    unsigned char ret = CWJLGetRelatedWord(id, count, words, 3);
    return ret;
}

unsigned int GetFileFirstWordId(char *path)
{
    unsigned int ret = CWJLGetFileFirstWordId(path);
    return ret;
}

unsigned int GetWordCountInFile(char *path)
{
    unsigned int ret = CWJLGetWordCountInFile(path);
    return ret;
}

CWJLWordFlags *GetWordFlagsById(int id)
{
    return CWJLGetWordFlagsById(id);
}

char *GetMainWordById(int id)
{
    return CWJLGetMainWordById(id);
}

int FreeWordContent(WordContent *wc)
{
    if (wc->word != NULL) {
        free(wc->word);
        wc->word = 0;
    }
    if (wc->field4 != NULL) {
        free(wc->field4);
        wc->field4 = 0;
    }
    if (wc->explanation != NULL) {
        free(wc->explanation);
        wc->explanation = 0;
    }
    if (wc->field3 != NULL) {
        free(wc->field3);
        wc->field3 = 0;
    }
    if (wc->field2 != NULL) {
        free(wc->field2);
        wc->field2 = 0;
    }
    return 1;
}

WordContent *GetWordContentById(int id)
{
    return CWJLGetWordContentById(id);
}

unsigned char GetJinYiCi(int id, int *count, WordRelate ***words)
{
    unsigned char ret = CWJLGetRelatedWord(id, count, words, 2);
    return ret;
}

unsigned char GetTongYinCi(int id, int *count, WordRelate ***words)
{
    unsigned char ret = CWJLGetRelatedWord(id, count, words, 5);
    return ret;
}

/* Vendor quirk: frees only the words, not the WordRelate items nor the
 * list. */
void FreeWordRelate(int count, WordRelate **words)
{
    if (words != NULL) {
        for (int i = 0; i < count; i++) {
            if (words[i]->word != NULL)
                free(words[i]->word);
        }
    }
}

unsigned char GetPicCount(int id)
{
    return CWJLGetPicCount(id);
}

unsigned char *GetPicContent(int id, int index, int *len)
{
    return CWJLGetPicContent(id, index, len);
}

char *GetLiJu(int id)
{
    return CWJLGetLiJu(id);
}

int FindWord(char *word, int *ids)
{
    return CWJLFindWord(word, ids);
}
