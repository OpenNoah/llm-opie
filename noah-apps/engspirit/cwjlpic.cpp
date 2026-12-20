/*
 * cwjlpic.cpp: CWJL dictionary, word pictures (vendor object 0x68a7b0..0x68aed0).
 *
 * ReadPic is unexported (name is a guess) and static.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <bitset>
#include "cwjldict.h"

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
