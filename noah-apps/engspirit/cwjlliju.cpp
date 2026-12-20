/*
 * cwjlliju.cpp: CWJL dictionary, the example sentence ("LiJu") reader (vendor object
 * 0x687260..0x6880f0, with its comdats).
 *
 * ReadLiJu and GetLiJuText are unexported (names are guesses) and static.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <bitset>
#define CWJL_READNBYTES_BOOL
#include "cwjldict.h"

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
