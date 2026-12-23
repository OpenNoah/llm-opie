/*
 * noahplaymips.c: between noahplay.c and noahplayprog.c.
 */
#include <string.h>
#include "noahplay.h"
#include "noahtables.h"

#define NOAH_FAIL { \
        noahFree(&p); \
        return 0; \
    }

int createNePlayProgMips(NOAH_READ read, unsigned int len, char *id, void *arg)
{
    return createNePlayProg(read, arg, len, id, &nfi);
}

/* not used, as noah_validate_play_prog_mips() and what follows getXorValueForPlayProg() */
int noah_decrypt_prog_mips(NOAH_READ read, void *arg, unsigned int total, unsigned int pos, unsigned int len,
                           unsigned char *buf, unsigned int *done)
{
    return noah_decryptProg(read, arg, total, pos, len, buf, &nfi, done);
}

int noah_validate_play_prog_mips(unsigned int a, unsigned int b, unsigned int c)
{
    return noah_validate_play_prog(a, b, c, &nfi);
}

int getXorValueForPlayProg(unsigned char *key)
{
    *key = nfi.aucXor[0] ^ nfi.aucXor[1];
    return 1;
}

/* Checks the mark of a disc and hands its resources to write(). */
int noah_dvd_resouce_setup_prog(NOAH_READ read, void *arg, NOAH_WRITE write, void *writeArg, unsigned int total,
                                char *serial, char *mark)
{
    char key1[9];
    char key2[9];
    unsigned char ours[32];
    unsigned char *p = 0;
    unsigned int done = 0;
    unsigned int pos;
    unsigned int len;

    if (!noahMalloc(&p, 0x80001))
        return 0;
    memset(key1, 0, 9);
    memset(key2, 0, 9);
    memset(ours, 0, 32);
    if (!Get3desKeyForDVD(read, arg, total, key1, key2, aucKeyTable)
        || !deryptDvdResource(read, arg, total, key1, key2, 0, 4096, &done, p))
        NOAH_FAIL
    if (!noah_format_login_mark(p, total, serial, ours, aucAlphabet))
        NOAH_FAIL
    if (strcmp(mark, (char *)ours))
        NOAH_FAIL
    pos = 0;
    while (pos < total) {
        if (total - pos > 0x80000)
            len = 0x80000;
        else
            len = total - pos;
        if (!deryptDvdResource(read, arg, total, key1, key2, pos, len, &done, p))
            NOAH_FAIL
        if (!write(pos, p, done, writeArg))
            NOAH_FAIL
        pos += done;
    }
    noahFree(&p);
    return 1;
}

/* decrypts resources that are in memory already */
int noah_decrypt_resource_area_mips(unsigned char *buf, unsigned int pos, unsigned int len)
{
    unsigned int i;
    unsigned char key;

    if (nfi.dwLength < pos || nfi.dwLength < pos + len || pos < nfi.dwResource)
        return 0;
    switch (nfi.nStatus) {
    case NOAH_PLAIN:
        break;
    case NOAH_FIRST:
    case NOAH_FIRST_SOUND:
        key = nfi.aucXor[0];
        if (nfi.nStatus == NOAH_FIRST_SOUND)
            key ^= nfi.aucXor[1];
        for (i = 0; i < len; i++)
            buf[i] ^= key;
        break;
    case NOAH_SECOND:
        key = nfi.aucXor[0];
        for (i = 0; i < len; i++)
            buf[i] ^= key;
        for (i = 0; i < nfi.dwPlaces; i++)
            if (nfi.adwPlace[i] >= pos && nfi.adwPlace[i] < pos + len)
                buf[nfi.adwPlace[i] - pos] ^= key;
        break;
    default:
        return 0;
    }
    return 1;
}
