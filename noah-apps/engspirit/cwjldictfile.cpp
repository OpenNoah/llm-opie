/*
 * cwjldictfile.cpp: CWJL dictionary file access: endian translation, the
 * positioned read helpers, the dictionary globals and CWJLDictInit /
 * CWJLDictUnload (vendor 0x67bf50..0x67e8d0).
 *
 * Unexported functions (no vendor symbol; names are guesses): the six
 * endian translators, SaveFpPos/RestoreFpPos, GetDictRoot and OpenDictFile
 * are static (called or referenced only here); ReadNBytes(..., string&),
 * ReadU8(FILE*, ...), ReadU16(...) and ReadU32(FILE*, ...) are never called.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "cwjldict.h"

unsigned int (*T4Bytes)(unsigned char *);
unsigned int (*T3Bytes)(unsigned char *);
unsigned short (*T2Bytes)(unsigned char *);

static _CWJLDictFileHead *g_fileHead;
static void *g_unused1;
static void *g_unused2;
static char *g_fileName;
static bool g_dictLoaded;
static DataPackInfo g_dataPackInfo;
static FILE *g_fp;
static _CWJLDictDirectoryTable *g_dirTable;

/* Vendor quirk: the big-endian translators store byte i at [n - i]
 * instead of [n - 1 - i] (one byte past the value, and the low byte is
 * never set).  They are only selected on a big-endian CPU. */
union U32Bytes
{
    unsigned char b[4];
    unsigned int v;
};

union U16Bytes
{
    unsigned char b[2];
    unsigned short v;
};

static unsigned int BigEndian4BytesToU32(unsigned char *p)
{
    int i;
    U32Bytes u;
    for (i = 0; i < 4; i++)
        u.b[4 - i] = p[i];
    return u.v;
}

static unsigned int LittleEndian4BytesToU32(unsigned char *p)
{
    int i;
    U32Bytes u;
    for (i = 0; i < 4; i++)
        u.b[i] = p[i];
    return u.v;
}

static unsigned int BigEndian3BytesToU32(unsigned char *p)
{
    U32Bytes u;
    int i;
    u.v = 0;
    for (i = 0; i < 3; i++)
        u.b[4 - i] = p[i];
    return u.v;
}

static unsigned int LittleEndian3BytesToU32(unsigned char *p)
{
    U32Bytes u;
    int i;
    u.v = 0;
    for (i = 0; i < 3; i++)
        u.b[i] = p[i];
    return u.v;
}

static unsigned short BigEndian2BytesToU16(unsigned char *p)
{
    U16Bytes u;
    int i;
    u.v = 0;
    for (i = 0; i < 2; i++)
        u.b[2 - i] = p[i];
    return u.v;
}

/* (its union holds an unsigned int) */
static unsigned short LittleEndian2BytesToU16(unsigned char *p)
{
    U32Bytes u;
    int i;
    u.v = 0;
    for (i = 0; i < 2; i++)
        u.b[i] = p[i];
    return u.v;
}

unsigned int Translate4BytesToU32(unsigned char *p)
{
    unsigned int v = T4Bytes(p);
    return v;
}

/* Vendor quirk: no return statement (the result of T3Bytes happens to be
 * left in v0). */
unsigned int Translate3BytesToU32(unsigned char *p)
{
    T3Bytes(p);
}

/* Vendor quirk: no return statement, as above. */
unsigned short Translate2BytesToU16(unsigned char *p)
{
    T2Bytes(p);
}

int CheckAndInitEndian()
{
    int endian;
    unsigned int test = 0x11223344;
    if (*(char *)&test == 0x11)
        endian = 1;
    else
        endian = 2;
    if (endian == 1) {
        T4Bytes = BigEndian4BytesToU32;
        T3Bytes = BigEndian3BytesToU32;
        T2Bytes = BigEndian2BytesToU16;
    } else {
        T4Bytes = LittleEndian4BytesToU32;
        T3Bytes = LittleEndian3BytesToU32;
        T2Bytes = LittleEndian2BytesToU16;
    }
    return 1;
}

/* Vendor quirk: loops forever at end of file (fread's result is ignored). */
std::string ReadAndMoveFpUntilMark(FILE *fp, char mark)
{
    char c;
    std::string s;
    while (true) {
        fread(&c, 1, 1, fp);
        if (c == mark)
            break;
        s += c;
    }
    return s;
}

int ReadAndMoveFpU8(FILE *fp, int *value)
{
    char c;
    if (fread(&c, 1, 1, fp) == 0)
        return 0;
    *value = c;
    return 1;
}

int ReadAndMoveFpU8(FILE *fp, unsigned char *value)
{
    if (fread(value, 1, 1, fp) == 0)
        return 0;
    return 1;
}

static long SaveFpPos(FILE *fp)
{
    long pos = ftell(fp);
    rewind(fp);
    return pos;
}

static void RestoreFpPos(long pos, FILE *fp)
{
    rewind(fp);
    fseek(fp, pos, SEEK_SET);
}

/* Vendor quirk: no bound on buf and loops forever at end of file. */
int ReadBytesUntilMark(unsigned int offset, unsigned char mark, FILE *fp, char *buf)
{
    long pos = SaveFpPos(fp);
    int i = 0;
    unsigned char c;
    fseek(fp, offset, SEEK_SET);
    while (true) {
        fread(&c, 1, 1, fp);
        if (c == mark) {
            buf[i] = 0;
            RestoreFpPos(pos, fp);
            return 1;
        }
        buf[i] = c;
        i++;
    }
}

int ReadBytesUntilMark(unsigned int offset, unsigned char mark, FILE *fp, std::string &s)
{
    long pos = SaveFpPos(fp);
    unsigned char c;
    fseek(fp, offset, SEEK_SET);
    while (true) {
        if (fread(&c, 1, 1, fp) == 0) {
            RestoreFpPos(pos, fp);
            return 0;
        }
        if (c == mark) {
            RestoreFpPos(pos, fp);
            return 1;
        }
        s += c;
    }
}

int ReadNBytes(unsigned int offset, int n, FILE *fp, void *buf)
{
    long pos = SaveFpPos(fp);
    fseek(fp, offset, SEEK_SET);
    if (fread(buf, n, 1, fp) == 0) {
        RestoreFpPos(pos, fp);
        return 0;
    }
    RestoreFpPos(pos, fp);
    return 1;
}

/* Unexported (never called). */
int ReadNBytes(unsigned int offset, int n, FILE *fp, std::string &s)
{
    long pos = SaveFpPos(fp);
    int i;
    unsigned char c;
    fseek(fp, offset, SEEK_SET);
    for (i = 0; i < n; i++) {
        if (fread(&c, 1, 1, fp) == 0) {
            RestoreFpPos(pos, fp);
            return 0;
        }
        s += c;
    }
    RestoreFpPos(pos, fp);
    return 1;
}

/* Unexported (never called). */
int ReadU8(FILE *fp, unsigned char *value)
{
    long pos = SaveFpPos(fp);
    unsigned char c;
    if (fread(&c, 1, 1, fp) == 0) {
        RestoreFpPos(pos, fp);
        return 0;
    }
    *value = c;
    RestoreFpPos(pos, fp);
    return 1;
}

int ReadU8(unsigned int offset, FILE *fp, unsigned char *value)
{
    long pos = SaveFpPos(fp);
    unsigned char c;
    fseek(fp, offset, SEEK_SET);
    if (fread(&c, 1, 1, fp) == 0) {
        RestoreFpPos(pos, fp);
        return 0;
    }
    *value = c;
    RestoreFpPos(pos, fp);
    return 1;
}

int Read3Bytes(unsigned int offset, FILE *fp, unsigned int *value)
{
    long pos = SaveFpPos(fp);
    unsigned char buf[3];
    fseek(fp, offset, SEEK_SET);
    if (fread(buf, 3, 1, fp) == 0) {
        RestoreFpPos(pos, fp);
        return 0;
    }
    *value = Translate3BytesToU32(buf);
    RestoreFpPos(pos, fp);
    return 1;
}

int ReadAndMoveFpU16(FILE *fp, unsigned short *value)
{
    unsigned char buf[2];
    if (fread(buf, 2, 1, fp) == 0)
        return 0;
    *value = Translate2BytesToU16(buf);
    return 1;
}

/* Unexported (never called). */
int ReadU16(FILE *fp, unsigned short *value)
{
    long pos = SaveFpPos(fp);
    unsigned char buf[2];
    if (fread(buf, 2, 1, fp) == 0) {
        RestoreFpPos(pos, fp);
        return 0;
    }
    *value = Translate2BytesToU16(buf);
    RestoreFpPos(pos, fp);
    return 1;
}

/* Unexported (never called). */
int ReadU16(unsigned int offset, FILE *fp, unsigned short *value)
{
    long pos = SaveFpPos(fp);
    unsigned char buf[2];
    fseek(fp, offset, SEEK_SET);
    if (fread(buf, 2, 1, fp) == 0) {
        RestoreFpPos(pos, fp);
        return 0;
    }
    *value = Translate2BytesToU16(buf);
    RestoreFpPos(pos, fp);
    return 1;
}

int ReadAndMoveFpU32(FILE *fp, unsigned int *value)
{
    unsigned char buf[2];
    if (fread(buf, 4, 1, fp) == 0)
        return 0;
    *value = Translate4BytesToU32(buf);
    return 1;
}

/* Unexported (never called). */
int ReadU32(FILE *fp, unsigned int *value)
{
    long pos = SaveFpPos(fp);
    unsigned char buf[4];
    if (fread(buf, 4, 1, fp) == 0) {
        RestoreFpPos(pos, fp);
        return 0;
    }
    *value = Translate4BytesToU32(buf);
    RestoreFpPos(pos, fp);
    return 1;
}

int ReadU32(unsigned int offset, FILE *fp, unsigned int *value)
{
    long pos = SaveFpPos(fp);
    unsigned char buf[4];
    fseek(fp, offset, SEEK_SET);
    if (fread(buf, 4, 1, fp) == 0) {
        RestoreFpPos(pos, fp);
        return 0;
    }
    *value = Translate4BytesToU32(buf);
    RestoreFpPos(pos, fp);
    return 1;
}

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
    g_fp = fopen(path, "rb");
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
