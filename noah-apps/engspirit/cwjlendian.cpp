/*
 * cwjlendian.cpp: CWJL dictionary, the endian translators selected by CheckAndInitEndian
 * (vendor object 0x67bf50..0x67c4b0).
 *
 * The six BigEndian/LittleEndian translators are unexported (names are
 * guesses) and static.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "cwjldict.h"

unsigned int (*T4Bytes)(unsigned char *);
unsigned int (*T3Bytes)(unsigned char *);
unsigned short (*T2Bytes)(unsigned char *);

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
/* Newer g++ emits no return at all without the statement. */
#if __GNUC__ > 4 || defined(__clang__)
    return T3Bytes(p);
#else
    T3Bytes(p);
#endif
}

/* Vendor quirk: no return statement, as above. */
unsigned short Translate2BytesToU16(unsigned char *p)
{
/* Newer g++ emits no return at all without the statement. */
#if __GNUC__ > 4 || defined(__clang__)
    return T2Bytes(p);
#else
    T2Bytes(p);
#endif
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
