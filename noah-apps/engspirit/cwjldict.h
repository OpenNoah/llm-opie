/*
 * cwjldict.h: the CWJL dictionary file reader (C-style library linked into
 * engspirit; vendor address range 0x67bf50..0x68bde0).
 *
 * A CWJL file (.dic of the word library) starts with a 0x5c-byte header
 * (_CWJLDictFileHead) followed by the directory table, the A-Z index, the
 * sequential index, the main word library and the example / picture /
 * sentence / usage libraries.  All numbers are little-endian; the reader
 * still goes through endian-dependent translate functions
 * (CheckAndInitEndian()).
 *
 * Field and struct member names are guesses (from the vendor's DumpHeadInfo
 * messages and the use of each field); the layouts are the vendor's.
 */
#ifndef CWJLDICT_H
#define CWJLDICT_H

#include <stdio.h>
#include <string>
#include <vector>
#include <queue>

/* The file header, 0x5c bytes, read as one block. */
struct _CWJLDictFileHead
{
    unsigned char noahFlag[4];      /* +0x00 "NOAH标志" */
    unsigned char np880Flag[6];     /* +0x04 "NP880标志" */
    union {
        unsigned char versionFlag[2];   /* +0x0a "版本标识" */
        unsigned short version;
    };
    unsigned int fileId;            /* +0x0c "文件ID" */
    union {
        char createDate[4];         /* +0x10 month, day, year, hour */
        unsigned int createTime;
    };
    unsigned char typeFlag[4];      /* +0x14 "文件类型标志" ("CWJL") */
    unsigned int fileLength;        /* +0x18 */
    unsigned int dirTableAddr;      /* +0x1c 主库目录表地址 */
    unsigned int dirTableLength;    /* +0x20 */
    unsigned int azIndexAddr;       /* +0x24 主库az索引表地址 */
    unsigned int seqIndexAddr;      /* +0x28 主库序号索引表地址 */
    unsigned short indexWordCount;  /* +0x2c 主库索引单词个数 */
    unsigned short lastWordAddr;    /* +0x2e 主库中最后一个单词地址 */
    unsigned int mainLibAddr;       /* +0x30 */
    unsigned int mainLibLength;     /* +0x34 */
    unsigned int exampleLibAddr;    /* +0x38 例证库 */
    unsigned int exampleLibLength;  /* +0x3c */
    unsigned int picLibAddr;        /* +0x40 图片库 */
    unsigned int picLibLength;      /* +0x44 */
    unsigned int sentenceLibAddr;   /* +0x48 句型库 */
    unsigned int sentenceLibLength; /* +0x4c */
    unsigned int usageLibAddr;      /* +0x50 用法库 */
    unsigned int usageLibLength;    /* +0x54 */
    unsigned int reserved;          /* +0x58 */
};

/* One directory-table node (a directory or a word file), 24 bytes. */
struct _CWJLDictDirNodeItem
{
    unsigned int offset;            /* +0x00 directory: its offset in the table */
    std::string name;               /* +0x04 */
    std::string path;               /* +0x08 "/root/dir/file" */
    int type;                       /* +0x0c 1 = directory, 0 = word file */
    unsigned int wordCount;         /* +0x10 file: number of words */
    unsigned int firstWordId;       /* +0x14 file: id of its first word */
};

/* The whole directory table (malloc'ed and memset, never constructed). */
struct _CWJLDictDirectoryTable
{
    std::vector<_CWJLDictDirNodeItem> nodes;
};

/* A node while the table is read breadth-first, 32 bytes. */
struct CWJLDirContent
{
    unsigned int offset;            /* +0x00 */
    std::string name;               /* +0x04 */
    std::string path;               /* +0x08 */
    int type;                       /* +0x0c */
    unsigned int wordCount;         /* +0x10 */
    unsigned int firstWordId;       /* +0x14 */
    char flags[5];                  /* +0x18 */
};

/* DictInit()/DictIsType() output, 0x214 bytes. */
struct DataPackInfo
{
    char rootName[0x100];           /* +0x000 */
    char pathName[0x100];           /* +0x100 */
    int fileId;                     /* +0x200 */
    int version;                    /* +0x204 */
    int createTime;                 /* +0x208 */
    int fileSize;                   /* +0x20c */
    int wordCount;                  /* +0x210 */
};

/* One entry of a directory listing (GetDirContent), 0x24 bytes. */
struct DirItem
{
    int type;                       /* +0x00 1 = directory */
    char *name;                     /* +0x04 */
    int wordCount;                  /* +0x08 */
    unsigned int reserved;          /* +0x0c always 0 */
    int flags[5];                   /* +0x10 */
};

struct DirContent
{
    int type;                       /* +0x00 */
    int count;                      /* +0x04 */
    DirItem **items;                /* +0x08 */
};

/* A related word (synonym, antonym, ...), 8 bytes. */
struct WordRelate
{
    int id;                         /* +0x00 */
    char *word;                     /* +0x04 */
};

/* GetWordFlagsById(): bits 0..7 of a word entry's first flag byte. The
 * related-word lists: [2] synonyms (GetJinYiCi), [3] antonyms (GetFanYiCi),
 * [4] similar spellings (GetXiJinCi), [5] homophones (GetTongYinCi). */
struct CWJLWordFlags
{
    bool flags[8];
};

/* GetWordContentById(), 0x1c bytes. */
struct WordContent
{
    bool flags[8];                  /* +0x00 */
    char *word;                     /* +0x08 */
    char *field2;                   /* +0x0c */
    char *field3;                   /* +0x10 */
    char *field4;                   /* +0x14 */
    char *explanation;              /* +0x18 */
};

/* cwjldictfile.cpp */
extern unsigned int (*T4Bytes)(unsigned char *);
extern unsigned int (*T3Bytes)(unsigned char *);
extern unsigned short (*T2Bytes)(unsigned char *);

unsigned int Translate4BytesToU32(unsigned char *p);
unsigned int Translate3BytesToU32(unsigned char *p);
unsigned short Translate2BytesToU16(unsigned char *p);
int CheckAndInitEndian();
std::string ReadAndMoveFpUntilMark(FILE *fp, char mark);
int ReadAndMoveFpU8(FILE *fp, int *value);
int ReadAndMoveFpU8(FILE *fp, unsigned char *value);
int ReadBytesUntilMark(unsigned int offset, unsigned char mark, FILE *fp, char *buf);
int ReadBytesUntilMark(unsigned int offset, unsigned char mark, FILE *fp, std::string &s);
/* Vendor quirk: ReadNBytes(..., void *) is defined returning int, but the
 * A-Z index code (cwjlaz.cpp) was compiled against a prototype returning
 * bool (the return type is not part of the mangled name). */
#ifdef CWJL_READNBYTES_BOOL
bool ReadNBytes(unsigned int offset, int n, FILE *fp, void *buf);
#else
int ReadNBytes(unsigned int offset, int n, FILE *fp, void *buf);
#endif
int ReadNBytes(unsigned int offset, int n, FILE *fp, std::string &s);
int ReadU8(FILE *fp, unsigned char *value);
int ReadU8(unsigned int offset, FILE *fp, unsigned char *value);
int Read3Bytes(unsigned int offset, FILE *fp, unsigned int *value);
int ReadAndMoveFpU16(FILE *fp, unsigned short *value);
int ReadU16(FILE *fp, unsigned short *value);
int ReadU16(unsigned int offset, FILE *fp, unsigned short *value);
int ReadAndMoveFpU32(FILE *fp, unsigned int *value);
int ReadU32(FILE *fp, unsigned int *value);
int ReadU32(unsigned int offset, FILE *fp, unsigned int *value);
FILE *CWJLGetGlobalFp();
_CWJLDictFileHead *CWJLGetGlobalFileHead();
_CWJLDictDirectoryTable *CWJLGetGlobalDirectoryTable();
char *CWJLGetGlobalFileName();
unsigned int CWJLDictGetFileSize();
int CWJLDictUnload();
int CWJLDictInitImpl(char *path);
int CWJLDictInit(const char *path, DataPackInfo *info);

/* cwjldirtable.cpp */
void DumpHeadInfo(_CWJLDictFileHead *head);
int CWJLReadHeadInfo(_CWJLDictFileHead *head);
char *CWJLGetDictRootName();
unsigned int CWJLGetWordCountInFile(char *path);
unsigned int CWJLGetFileFirstWordId(char *path);
char *GetPathNameByID(int id);
int CWJLGetDirContent(const char *path, DirContent *dc);
int CWJLReadDirectoryTable(_CWJLDictDirectoryTable *table, _CWJLDictFileHead *head);

/* cwjlaz.cpp */
int GetMainLibIndexLen();
int CWJLReadAZIndexTable(unsigned int **table, _CWJLDictFileHead *head);
unsigned int *GetGlobalAZTable();
unsigned int GetAZIndexByID(int index);
int CWJLGetRightId(int index, char *word);
int CWJLGetLeftId(int index, char *word);
int FindFirstIDOfWord(char *word);
int CWJLFindWord(char *word, int *ids);
char *CWJLGetLiJu(int id);

/* cwjlword.cpp */
std::string CWJLReadEx(FILE *fp, char mark);
unsigned int CWJLGetWordRealAddr(int id);
CWJLWordFlags *CWJLGetWordFlagsById(int id);
char *CWJLGetMainWordById(int id);
std::string CWJLReadRelatedWord(FILE *fp, bool present);
int CWJLGetRelatedWord(int id, int *count, WordRelate ***words, int kind);
WordContent *CWJLGetWordContentById(int id);
unsigned char CWJLGetPicCount(int id);
unsigned char *CWJLGetPicContent(int id, int index, int *len);
int FindWord(char *word, int *ids);
char *GetLiJu(int id);
unsigned char *GetPicContent(int id, int index, int *len);
unsigned char GetPicCount(int id);
void FreeWordRelate(int count, WordRelate **words);
int FreeWordContent(WordContent *wc);
int FreeDirContent(DirContent *dc);
unsigned char GetTongYinCi(int id, int *count, WordRelate ***words);
unsigned char GetJinYiCi(int id, int *count, WordRelate ***words);
unsigned char GetFanYiCi(int id, int *count, WordRelate ***words);
unsigned char GetXiJinCi(int id, int *count, WordRelate ***words);
WordContent *GetWordContentById(int id);
char *GetMainWordById(int id);
CWJLWordFlags *GetWordFlagsById(int id);
unsigned int GetWordCountInFile(char *path);
unsigned int GetFileFirstWordId(char *path);
int GetDirContent(const char *path, DirContent *dc);
void DictUnload();
int DictInit(const char *path, DataPackInfo *info);
int DictIsType(const char *path, DataPackInfo *info);

#endif
