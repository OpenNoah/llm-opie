/*
 * cwjldictfile.cpp: CWJL dictionary, the dictionary globals and CWJLDictInit /
 * CWJLDictUnload (vendor object 0x67d680..0x67e8d0, with its comdats).
 *
 * GetDictRoot and OpenDictFile are unexported (names are guesses) and
 * static.
 */
#include <stdio.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <stdlib.h>
#include <string.h>
#include <string>
#include "cwjldict.h"

static _CWJLDictFileHead *g_fileHead;
static void *g_unused1;
static void *g_unused2;
static char *g_fileName;
static bool g_dictLoaded;
static DataPackInfo g_dataPackInfo;
static FILE *g_fp;
static _CWJLDictDirectoryTable *g_dirTable;

FILE *CWJLGetGlobalFp()
{
    return g_fp;
}

_CWJLDictFileHead *CWJLGetGlobalFileHead()
{
    return g_fileHead;
}

_CWJLDictDirectoryTable *CWJLGetGlobalDirectoryTable()
{
    return g_dirTable;
}

char *CWJLGetGlobalFileName()
{
    return g_fileName;
}

unsigned int CWJLDictGetFileSize()
{
    return g_fileHead->fileLength;
}

static std::string GetDictRoot()
{
    std::string s;
    std::vector<_CWJLDictDirNodeItem> *nodes = &g_dirTable->nodes;
    _CWJLDictDirNodeItem &item = nodes->at(0);
    s = item.name;
    return s;
}

static int OpenDictFile(char *path)
{
    if (g_fp != NULL)
        return 0;
    g_fp = fopen(NOAH_PATH_C( path ), "rb");
    if (g_fp == NULL)
        return 0x80;
    return 0;
}

/* Vendor quirk: the directory table is malloc'ed and memset to zero, its
 * std::vector is never constructed. */
int CWJLDictInitImpl(char *path)
{
    int ret;
    CheckAndInitEndian();
    ret = OpenDictFile(path);
    if (ret != 0)
        return ret;
    g_fileName = (char *)malloc(strlen(path) + 1);
    g_fileHead = (_CWJLDictFileHead *)malloc(sizeof(_CWJLDictFileHead));
    g_dirTable = (_CWJLDictDirectoryTable *)malloc(sizeof(_CWJLDictDirectoryTable));
    if (g_fileHead == NULL || g_dirTable == NULL || g_fileName == NULL) {
        CWJLDictUnload();
        return 0x80000000;
    }
    strcpy(g_fileName, path);
    memset(g_dirTable, 0, sizeof(_CWJLDictDirectoryTable));
    memset(g_fileHead, 0, sizeof(_CWJLDictFileHead));
    ret = CWJLReadHeadInfo(g_fileHead);
    if (ret != 0)
        return ret;
    ret = CWJLReadDirectoryTable(g_dirTable, g_fileHead);
    if (ret != 0)
        return ret;
    return ret;
}

int CWJLDictInit(const char *path, DataPackInfo *info)
{
    int ret;
    std::string newPath(path);
    std::string oldPath(info->pathName);
    if (path == NULL)
        return 0x80;
    if (g_dictLoaded) {
        if (newPath == oldPath)
            return 0;
        fprintf(stderr, "Unload last engine before initializing this \n");
        return 0x1000;
    }
    if ((ret = CWJLDictInitImpl((char *)path)) != 0) {
        fprintf(stderr, "初始化失败 文件路径 %s\n", path);
        return ret;
    }
    strcpy(info->pathName, path);
    std::string root = GetDictRoot();
    strcpy(info->rootName, root.c_str());
    info->fileSize = CWJLDictGetFileSize();
    info->fileId = g_fileHead->fileId;
    info->createTime = g_fileHead->createTime;
    info->version = g_fileHead->version;
    info->wordCount = g_fileHead->indexWordCount;
    memcpy(&g_dataPackInfo, info, sizeof(DataPackInfo));
    g_dictLoaded = true;
    return 0;
}

/* Defined last: gcc 4.1 emits the file's static .bss variables in the order
 * of the last function referencing them, and the vendor layout (g_fileHead,
 * g_unused1, g_unused2, g_fileName, g_dictLoaded, g_dataPackInfo, g_fp,
 * g_dirTable) is this function's reference order.
 * Vendor quirk: the directory table (and the vector inside it) is never
 * freed. */
int CWJLDictUnload()
{
    if (g_fileHead != NULL) {
        free(g_fileHead);
        g_fileHead = NULL;
    }
    if (g_unused1 != NULL) {
        free(g_unused1);
        g_unused1 = NULL;
    }
    if (g_unused2 != NULL) {
        free(g_unused2);
        g_unused2 = NULL;
    }
    if (g_fileName != NULL) {
        free(g_fileName);
        g_fileName = NULL;
    }
    g_dictLoaded = false;
    memset(&g_dataPackInfo, 0, sizeof(DataPackInfo));
    if (g_fp != NULL) {
        fclose(g_fp);
        g_fp = NULL;
    }
    return 0;
}
