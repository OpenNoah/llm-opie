/*
 * cwjlaz.cpp: the CWJL dictionary A-Z index (word lookup by binary search)
 * and the example sentence ("LiJu") reader (vendor 0x6865e0..0x6880f0).
 *
 * Unexported functions (no vendor symbol; names are guesses): FreeAZTable
 * and ReadSeqIndexTable are never called; ReadLiJu and GetLiJuText are
 * static (called only here).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <bitset>
#define CWJL_READNBYTES_BOOL
#include "cwjldict.h"

/* .bss 0x73b2b0 */
static unsigned int *g_azTable;

int GetMainLibIndexLen()
{
    _CWJLDictFileHead *head = CWJLGetGlobalFileHead();
    int len = head->indexWordCount;
    return len;
}

/* never called */
void FreeAZTable()
{
    free(g_azTable);
    g_azTable = 0;
}

/* Never called.  Vendor quirk: the table is read into a local buffer that
 * is neither stored through `out' nor freed. */
int ReadSeqIndexTable(unsigned int **out, _CWJLDictFileHead *head)
{
    FILE *fp = CWJLGetGlobalFp();
    unsigned int *table = *out;
    unsigned int addr = head->seqIndexAddr;
    int count = head->indexWordCount;
    table = (unsigned int *)malloc(count * 4);
    if (table == NULL)
        return 0x200;
    if (ReadNBytes(addr, count * 4, fp, table))
        return 0;
    return 0x80;
}

int CWJLReadAZIndexTable(unsigned int **out, _CWJLDictFileHead *head)
{
    FILE *fp = CWJLGetGlobalFp();
    unsigned int *table = *out;
    unsigned int addr = head->azIndexAddr;
    int count = head->indexWordCount;
    table = (unsigned int *)malloc(count * 4);
    *out = table;
    if (table == NULL)
        return 0x200;
    if (ReadNBytes(addr, count * 4, fp, table))
        return 0;
    return 0x80;
}

unsigned int *GetGlobalAZTable()
{
    if (g_azTable == NULL) {
        _CWJLDictFileHead *head = CWJLGetGlobalFileHead();
        CWJLReadAZIndexTable(&g_azTable, head);
        return g_azTable;
    }
    return g_azTable;
}

unsigned int GetAZIndexByID(int index)
{
    unsigned int *table = GetGlobalAZTable();
    return table[index];
}

/* The last index after `index' whose word is still `word'.  Reads its own
 * copy of the A-Z table (and frees it). */
int CWJLGetRightId(int index, char *word)
{
    int i = index + 1;
    _CWJLDictFileHead *head = CWJLGetGlobalFileHead();
    unsigned int count = head->indexWordCount;
    int cmp;
    unsigned int *table;
    CWJLReadAZIndexTable(&table, head);
    for (; i < count && i >= 0; i++) {
        cmp = strcmp(GetMainWordById(table[i]), word);
        if (cmp != 0)
            break;
    }
    free(table);
    return i - 1;
}

/* The first index before `index' whose word is still `word'. */
int CWJLGetLeftId(int index, char *word)
{
    int i = index - 1;
    _CWJLDictFileHead *head = CWJLGetGlobalFileHead();
    unsigned int count = head->indexWordCount;
    int cmp;
    unsigned int *table;
    CWJLReadAZIndexTable(&table, head);
    for (; i < count && i >= 0; i--) {
        cmp = strcmp(GetMainWordById(table[i]), word);
        if (cmp != 0)
            break;
    }
    free(table);
    return i + 1;
}

/* Binary search in the A-Z table.  Returns the word id when found (and
 * then the leftmost index of an equal word), else the insert position.
 * Vendor quirk: when found, the id is overwritten with that index. */
int FindFirstIDOfWord(char *word)
{
    unsigned int *table;
    int mid;
    int low = 0;
    int high;
    int cmp;
    int result = 0;
    char *w;
    _CWJLDictFileHead *head = CWJLGetGlobalFileHead();
    int count = head->indexWordCount;
    table = GetGlobalAZTable();
    high = count - 1;
    while (low <= high) {
        mid = (low + high) / 2;
        w = GetMainWordById(table[mid]);
        cmp = strcmp(w, word);
        if (cmp == 0) {
            result = table[mid];
            break;
        }
        if (cmp > 0)
            high = mid - 1;
        if (cmp < 0)
            low = mid + 1;
    }
    if (cmp > 0)
        result = high + 1;
    if (cmp < 0)
        result = low;
    if (cmp == 0) {
        int left = CWJLGetLeftId(mid, word);
        int k = 0;
        result = left;
    }
    return result;
}

/* Stores the ids of all entries equal to `word' in ids[] and returns their
 * number. */
int CWJLFindWord(char *word, int *ids)
{
    int mid;
    int low = 0;
    int high;
    int cmp;
    int id = 0;
    int n = 0;
    char *w;
    _CWJLDictFileHead *head = CWJLGetGlobalFileHead();
    int count = head->indexWordCount;
    unsigned int *table;
    CWJLReadAZIndexTable(&table, head);
    high = count - 1;
    while (low <= high) {
        mid = (low + high) / 2;
        w = GetMainWordById(table[mid]);
        cmp = strcmp(w, word);
        if (cmp == 0) {
            id = table[mid];
            break;
        }
        if (cmp > 0)
            high = mid - 1;
        if (cmp < 0)
            low = mid + 1;
    }
    if (cmp == 0) {
        int left = CWJLGetLeftId(mid, word);
        int right = CWJLGetRightId(mid, word);
        int k = 0;
        for (int i = left; i <= right; i++) {
            ids[k] = table[i];
            k++;
            n++;
        }
    }
    free(table);
    return n;
}

/* Reads the 0-terminated text at `addr' into a malloc'ed string.
 * Vendor quirk: the saved file position is not restored; the file is left
 * at `addr'. */
static char *ReadLiJu(unsigned int addr, FILE *fp)
{
    std::string s;
    char *text;
    long pos = ftell(fp);
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    s = ReadAndMoveFpUntilMark(fp, 0);
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    text = (char *)malloc(s.size() + 1);
    strcpy(text, s.c_str());
    return text;
}

/* Skips a word entry at `addr' up to its example-sentence reference and
 * returns that sentence (or 0). */
static char *GetLiJuText(unsigned int addr, FILE *fp)
{
    long pos = ftell(fp);
    char *text;
    unsigned char flags[2];
    rewind(fp);
    fseek(fp, addr, SEEK_SET);
    if (fread(flags, 1, 2, fp) == 0)
        return 0;
    std::bitset<16> bits(flags[0]);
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
    std::string r1 = CWJLReadRelatedWord(fp, bits[1]);
    std::string r2 = CWJLReadRelatedWord(fp, bits[2]);
    std::string r3 = CWJLReadRelatedWord(fp, bits[3]);
    std::string r4 = CWJLReadRelatedWord(fp, bits[4]);
    std::string r5 = CWJLReadRelatedWord(fp, bits[5]);
    unsigned char c;
    do {
        fread(&c, 1, 1, fp);
    } while (c != 0 && c != 4);
    switch (c) {
    case 0:
        rewind(fp);
        fseek(fp, pos, SEEK_SET);
        return 0;
    }
    unsigned int off;
    if (c == 4)
        ReadAndMoveFpU32(fp, &off);
    text = ReadLiJu(CWJLGetGlobalFileHead()->exampleLibAddr + off, fp);
    rewind(fp);
    fseek(fp, pos, SEEK_SET);
    return text;
}

char *CWJLGetLiJu(int id)
{
    unsigned int addr = CWJLGetWordRealAddr(id);
    return GetLiJuText(addr, CWJLGetGlobalFp());
}
