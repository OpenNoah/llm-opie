/*
 * cwjlword.cpp: CWJL dictionary word entries (flags, main word, related
 * words, explanation, pictures) and the public Dict* / Get* API
 * (vendor 0x6880f0..0x68bde0).
 *
 * A word entry starts with two flag bytes (bit 0..7 of the first one:
 * entry flags; bit 7: a picture table follows), then four 0x08-terminated
 * strings, five related-word lists (present when flag bit 1..5 is set), and
 * the explanation up to a 0x00 / 0x04 byte.
 *
 * Unexported functions (no vendor symbol; names are guesses): ReadWordFlags,
 * ReadMainWord, ReadRelated, ReadWordContent and ReadPic are static (called
 * only here); IsCurrentDict is never called.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <bitset>
#include "cwjldict.h"

static int ReadWordFlags(CWJLWordFlags *wf, unsigned int addr)
{
    FILE *fp = CWJLGetGlobalFp();
    long pos = ftell(fp);
    unsigned char buf[2];
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    if (fread(buf, 1, 2, fp) == 0)
        return 0;
    std::bitset<16> bits(buf[0]);
    if (bits[0])
        wf->flags[0] = 1;
    if (bits[1])
        wf->flags[1] = 1;
    if (bits[2])
        wf->flags[2] = 1;
    if (bits[3])
        wf->flags[3] = 1;
    if (bits[4])
        wf->flags[4] = 1;
    if (bits[5])
        wf->flags[5] = 1;
    if (bits[6])
        wf->flags[6] = 1;
    if (bits[7])
        wf->flags[7] = 1;
    rewind(fp);
    fseek(fp, pos, SEEK_SET);
    return 1;
}

/* Vendor quirk: `mark' is ignored; reads up to a 0x00 or 0x04 byte. */
std::string CWJLReadEx(FILE *fp, char mark)
{
    std::string s;
    unsigned char c;
    for (;;) {
        fread(&c, 1, 1, fp);
        if (c == 0 || c == 4)
            break;
        s += (char)c;
    }
    return s;
}

static int ReadMainWord(unsigned int addr, FILE *fp, std::string &word)
{
    long pos = ftell(fp);
    unsigned char buf[2];
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    if (fread(buf, 1, 2, fp) == 0)
        return 0;
    std::bitset<16> bits(buf[0]);
    if (bits[7]) {
        int n;
        ReadAndMoveFpU8(fp, &n);
        for (; n > 0; n--) {
            unsigned short a;
            ReadAndMoveFpU16(fp, &a);
            unsigned int b;
            ReadAndMoveFpU32(fp, &b);
        }
    }
    word = ReadAndMoveFpUntilMark(fp, 8);
    rewind(fp);
    fseek(fp, pos, SEEK_SET);
    return 1;
}

unsigned int CWJLGetWordRealAddr(int id)
{
    _CWJLDictFileHead *head = CWJLGetGlobalFileHead();
    _CWJLDictDirectoryTable *table = CWJLGetGlobalDirectoryTable();
    unsigned int base = head->seqIndexAddr + 4;
    unsigned int addr = base + (id - 1) * 4;
    unsigned int off;
    std::string unused;
    ReadU32(addr, CWJLGetGlobalFp(), &off);
    unsigned int ret = head->mainLibAddr + off;
    return ret;
}

CWJLWordFlags *CWJLGetWordFlagsById(int id)
{
    unsigned int addr = CWJLGetWordRealAddr(id);
    CWJLWordFlags *flags = (CWJLWordFlags *)malloc(8);
    memset(flags, 0, 8);
    if (flags == NULL)
        return 0;
    ReadWordFlags(flags, addr);
    return flags;
}

char *CWJLGetMainWordById(int id)
{
    unsigned int addr = CWJLGetWordRealAddr(id);
    std::string word;
    ReadMainWord(addr, CWJLGetGlobalFp(), word);
    char *p = (char *)malloc(word.size() + 1);
    memset(p, 0, word.size() + 1);
    strcpy(p, word.c_str());
    return p;
}

/* Vendor quirk: skips a related-word list and always returns "". */
std::string CWJLReadRelatedWord(FILE *fp, bool present)
{
    std::string s;
    if (present) {
        int i;
        unsigned char n;
        ReadAndMoveFpU8(fp, &n);
        int count = n;
        for (i = 0; i < count; i++) {
            unsigned short id;
            ReadAndMoveFpU16(fp, &id);
        }
        for (i = 0; i < count - 1; i++) {
            std::string w = ReadAndMoveFpUntilMark(fp, 9);
        }
        std::string last = ReadAndMoveFpUntilMark(fp, 8);
    } else {
        s += "";
        char c;
        fread(&c, 1, 1, fp);
    }
    return s;
}

/* Reads related-word list number `kind' (1..5) of the entry at `addr'. */
static int ReadRelated(unsigned int addr, int *count, WordRelate ***words, unsigned char kind)
{
    FILE *fp = CWJLGetGlobalFp();
    long pos = ftell(fp);
    unsigned char buf[2];
    int skip;
    int i;
    WordRelate **list;
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    if (fread(buf, 1, 2, fp) == 0)
        return 0;
    std::bitset<16> bits(buf[0]);
    if (bits[kind] == false) {
        *words = 0;
        *count = 0;
        return 0;
    }
    /* Vendor quirk: bit 0 is tested and the result dropped. */
    (bool)bits[0];
    if (bits[7]) {
        int n;
        ReadAndMoveFpU8(fp, &n);
        for (; n > 0; n--) {
            unsigned short a;
            ReadAndMoveFpU16(fp, &a);
            unsigned int b;
            ReadAndMoveFpU32(fp, &b);
        }
    }
    std::string s1 = ReadAndMoveFpUntilMark(fp, 8);
    std::string s2 = ReadAndMoveFpUntilMark(fp, 8);
    std::string s3 = ReadAndMoveFpUntilMark(fp, 8);
    std::string s4 = ReadAndMoveFpUntilMark(fp, 8);
    skip = kind - 1;
    for (i = 0; i < skip; i++) {
        bool present;
        if (bits[i + 1])
            present = true;
        else
            present = false;
        CWJLReadRelatedWord(fp, present);
    }
    std::string unused;
    int n;
    ReadAndMoveFpU8(fp, &n);
    list = (WordRelate **)malloc(n * sizeof(WordRelate *));
    for (i = 0; i < n; i++)
        list[i] = (WordRelate *)malloc(sizeof(WordRelate));
    *words = list;
    *count = n;
    for (i = 0; i < n; i++) {
        unsigned short id;
        ReadAndMoveFpU16(fp, &id);
        list[i]->id = id;
    }
    for (i = 0; i < n - 1; i++) {
        std::string w = ReadAndMoveFpUntilMark(fp, 9);
        list[i]->word = (char *)malloc(w.size() + 1);
        strcpy(list[i]->word, w.c_str());
    }
    std::string last = ReadAndMoveFpUntilMark(fp, 8);
    list[n - 1]->word = (char *)malloc(last.size() + 1);
    strcpy(list[n - 1]->word, last.c_str());
    rewind(fp);
    fseek(fp, pos, SEEK_SET);
    return 1;
}

int CWJLGetRelatedWord(int id, int *count, WordRelate ***words, int kind)
{
    unsigned int addr = CWJLGetWordRealAddr(id);
    return ReadRelated(addr, count, words, kind);
}

static int ReadWordContent(unsigned int addr, FILE *fp, WordContent *wc)
{
    long pos = ftell(fp);
    unsigned char buf[2];
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    if (fread(buf, 1, 2, fp) == 0)
        return 0;
    std::bitset<16> bits(buf[0]);
    if (bits[0])
        wc->flags[0] = 1;
    if (bits[1])
        wc->flags[1] = 1;
    if (bits[2])
        wc->flags[2] = 1;
    if (bits[3])
        wc->flags[3] = 1;
    if (bits[4])
        wc->flags[4] = 1;
    if (bits[5])
        wc->flags[5] = 1;
    if (bits[6])
        wc->flags[6] = 1;
    if (bits[7])
        wc->flags[7] = 1;
    /* Vendor quirk: bit 0 is tested and the result dropped. */
    (bool)bits[0];
    if (bits[7]) {
        int n;
        ReadAndMoveFpU8(fp, &n);
        for (; n > 0; n--) {
            unsigned short a;
            ReadAndMoveFpU16(fp, &a);
            unsigned int b;
            ReadAndMoveFpU32(fp, &b);
        }
    }
    std::string s1 = ReadAndMoveFpUntilMark(fp, 8);
    std::string s2 = ReadAndMoveFpUntilMark(fp, 8);
    std::string s3 = ReadAndMoveFpUntilMark(fp, 8);
    std::string s4 = ReadAndMoveFpUntilMark(fp, 8);
    std::string r1 = CWJLReadRelatedWord(fp, wc->flags[1]);
    std::string r2 = CWJLReadRelatedWord(fp, wc->flags[2]);
    std::string r3 = CWJLReadRelatedWord(fp, wc->flags[3]);
    std::string r4 = CWJLReadRelatedWord(fp, wc->flags[4]);
    std::string r5 = CWJLReadRelatedWord(fp, wc->flags[5]);
    std::string ex = CWJLReadEx(fp, 0);
    wc->word = (char *)malloc(s1.size() + 1);
    memset(wc->word, 0, s1.size() + 1);
    strcpy(wc->word, s1.c_str());
    wc->field2 = (char *)malloc(s2.size() + 1);
    memset(wc->field2, 0, s2.size() + 1);
    strcpy(wc->field2, s2.c_str());
    wc->field3 = (char *)malloc(s3.size() + 1);
    memset(wc->field3, 0, s3.size() + 1);
    strcpy(wc->field3, s3.c_str());
    wc->field4 = (char *)malloc(s4.size() + 1);
    memset(wc->field4, 0, s4.size() + 1);
    strcpy(wc->field4, s4.c_str());
    wc->explanation = (char *)malloc(ex.size() + 1);
    memset(wc->explanation, 0, ex.size() + 1);
    strcpy(wc->explanation, ex.c_str());
    rewind(fp);
    fseek(fp, pos, SEEK_SET);
    return 1;
}

WordContent *CWJLGetWordContentById(int id)
{
    unsigned int addr = CWJLGetWordRealAddr(id);
    WordContent *wc = (WordContent *)malloc(sizeof(WordContent));
    memset(wc, 0, sizeof(WordContent));
    ReadWordContent(addr, CWJLGetGlobalFp(), wc);
    return wc;
}

unsigned char CWJLGetPicCount(int id)
{
    unsigned int addr = CWJLGetWordRealAddr(id);
    FILE *fp = CWJLGetGlobalFp();
    long pos = ftell(fp);
    unsigned char buf[2];
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    if (fread(buf, 1, 2, fp) == 0)
        return 0;
    std::bitset<16> bits(buf[0]);
    if (bits[7] == false) {
        rewind(fp);
        fseek(fp, pos, SEEK_SET);
        return 0;
    }
    unsigned char count;
    if (fread(&count, 1, 1, fp) == 0)
        return 0;
    rewind(fp);
    fseek(fp, pos, SEEK_SET);
    return count;
}

/* Vendor quirk: the saved file position is not restored; the file is left
 * at `addr'. */
static unsigned char *ReadPic(unsigned int addr, int len, FILE *fp)
{
    unsigned char *data = (unsigned char *)malloc(len);
    long pos = ftell(fp);
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    for (int i = 0; i < len; i++)
        fread(data + i, 1, 1, fp);
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    return data;
}

unsigned char *CWJLGetPicContent(int id, int index, int *len)
{
    unsigned int addr = CWJLGetWordRealAddr(id);
    _CWJLDictFileHead *head = CWJLGetGlobalFileHead();
    FILE *fp = CWJLGetGlobalFp();
    long pos = ftell(fp);
    unsigned char buf[2];
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    if (fread(buf, 1, 2, fp) == 0)
        return 0;
    std::bitset<16> bits(buf[0]);
    if (bits[7] == false) {
        rewind(fp);
        fseek(fp, pos, SEEK_SET);
        return 0;
    }
    unsigned char count;
    ReadAndMoveFpU8(fp, &count);
    if (count < index)
        return 0;
    unsigned short size;
    unsigned int off;
    for (int i = 0; i <= index; i++) {
        ReadAndMoveFpU16(fp, &size);
        ReadAndMoveFpU32(fp, &off);
    }
    *len = size;
    /* Vendor quirk: the file position is not restored on this path. */
    unsigned char *data = ReadPic(head->picLibAddr + off, size, fp);
    return data;
}

int FindWord(char *word, int *ids)
{
    return CWJLFindWord(word, ids);
}

char *GetLiJu(int id)
{
    return CWJLGetLiJu(id);
}

unsigned char *GetPicContent(int id, int index, int *len)
{
    return CWJLGetPicContent(id, index, len);
}

unsigned char GetPicCount(int id)
{
    return CWJLGetPicCount(id);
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

unsigned char GetTongYinCi(int id, int *count, WordRelate ***words)
{
    unsigned char ret = CWJLGetRelatedWord(id, count, words, 5);
    return ret;
}

unsigned char GetJinYiCi(int id, int *count, WordRelate ***words)
{
    unsigned char ret = CWJLGetRelatedWord(id, count, words, 2);
    return ret;
}

unsigned char GetFanYiCi(int id, int *count, WordRelate ***words)
{
    unsigned char ret = CWJLGetRelatedWord(id, count, words, 3);
    return ret;
}

unsigned char GetXiJinCi(int id, int *count, WordRelate ***words)
{
    unsigned char ret = CWJLGetRelatedWord(id, count, words, 4);
    return ret;
}

WordContent *GetWordContentById(int id)
{
    return CWJLGetWordContentById(id);
}

char *GetMainWordById(int id)
{
    return CWJLGetMainWordById(id);
}

CWJLWordFlags *GetWordFlagsById(int id)
{
    return CWJLGetWordFlagsById(id);
}

unsigned int GetWordCountInFile(char *path)
{
    unsigned int ret = CWJLGetWordCountInFile(path);
    return ret;
}

unsigned int GetFileFirstWordId(char *path)
{
    unsigned int ret = CWJLGetFileFirstWordId(path);
    return ret;
}

/* never called */
char *IsCurrentDict(char *path)
{
    char *name = CWJLGetGlobalFileName();
    if (strcmp(name, path) != 0)
        return 0;
    return CWJLGetDictRootName();
}

int GetDirContent(const char *path, DirContent *dc)
{
    if (CWJLGetDirContent(path, dc) == 0)
        return 1;
    return 0;
}

void DictUnload()
{
    CWJLDictUnload();
}

int DictInit(const char *path, DataPackInfo *info)
{
    return CWJLDictInit(path, info);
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
    fp = fopen(path, "rb");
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
