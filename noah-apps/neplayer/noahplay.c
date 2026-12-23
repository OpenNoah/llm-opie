/*
 * noahplay.c: the functions libNeplayerEngine calls to read a movie.
 */
#include "noahplay.h"
#include "noahtables.h"

T_NFI nfi;

int createNePlay(NOAH_READ read, unsigned int len, char *id, void *arg)
{
    return createNePlayProgMips(read, len, id, arg) != 0;
}

int noah_decrypt(unsigned int pos, unsigned int len, unsigned char *buf, unsigned int *done)
{
    return noah_decryptProg(nfi.read, nfi.pArg, nfi.dwLength, pos, len, buf, &nfi, done);
}

/* not used */
int noah_decrypt_resource_area(unsigned char *buf, unsigned int pos, unsigned int len)
{
    return noah_decrypt_resource_area_mips(buf, pos, len);
}

int noah_validate_play(unsigned int a, unsigned int b, unsigned int c)
{
    return noah_validate_play_prog_mips(a, b, c) != 0;
}

int noah_dvd_resouce_setup(NOAH_READ read, void *arg, NOAH_WRITE write, void *writeArg, unsigned int total,
                           char *serial, char *mark)
{
    return noah_dvd_resouce_setup_prog(read, arg, write, writeArg, total, serial, mark);
}

int getXorValueForPlay(unsigned char *key)
{
    return getXorValueForPlayProg(key);
}
