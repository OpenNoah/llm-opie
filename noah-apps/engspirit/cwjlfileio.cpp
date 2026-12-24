/*
 * cwjlfileio.cpp: CWJL dictionary, the positioned read helpers (vendor object
 * 0x67c4b0..0x67d680).
 *
 * SaveFpPos/RestoreFpPos are unexported (names are guesses) and static;
 * ReadNBytes(..., string&), ReadU8(FILE*, ...), ReadU16(...) and
 * ReadU32(FILE*, ...) are never called.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "cwjldict.h"

int ReadAndMoveFpU8(FILE *fp, unsigned char *value)
{
    if (fread(value, 1, 1, fp) == 0)
        return 0;
    return 1;
}

int ReadAndMoveFpU8(FILE *fp, int *value)
{
    char c;
    if (fread(&c, 1, 1, fp) == 0)
        return 0;
    *value = c;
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

int ReadAndMoveFpU32(FILE *fp, unsigned int *value)
{
    unsigned char buf[2];
    if (fread(buf, 4, 1, fp) == 0)
        return 0;
    *value = Translate4BytesToU32(buf);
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

int ReadAndMoveFpU16(FILE *fp, unsigned short *value)
{
    unsigned char buf[2];
    if (fread(buf, 2, 1, fp) == 0)
        return 0;
    *value = Translate2BytesToU16(buf);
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

/* Vendor quirk: no bound on buf and loops forever at end of file. */
int ReadBytesUntilMark(unsigned int offset, unsigned char mark, FILE *fp, char *buf)
{
    long pos = SaveFpPos(fp);
    int i = 0;
    unsigned char c;
    fseek(fp, offset, SEEK_SET);
    while (true) {
#ifdef NOAH_HOST_PORT
        if (fread(&c, 1, 1, fp) != 1)
            c = mark;           /* the end of a damaged file */
#else
        fread(&c, 1, 1, fp);
#endif
        if (c == mark) {
            buf[i] = 0;
            RestoreFpPos(pos, fp);
            return 1;
        }
        buf[i] = c;
        i++;
    }
}

/* Vendor quirk: loops forever at end of file (fread's result is ignored). */
std::string ReadAndMoveFpUntilMark(FILE *fp, char mark)
{
    char c;
    std::string s;
    while (true) {
#ifdef NOAH_HOST_PORT
        if (fread(&c, 1, 1, fp) != 1)
            break;
#else
        fread(&c, 1, 1, fp);
#endif
        if (c == mark)
            break;
        s += c;
    }
    return s;
}
