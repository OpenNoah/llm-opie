/*
 * exepath.cpp: the path of the running executable (see mulglobal.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "mulglobal.h"

char *getexename(char *buf, size_t size)
{
    char link[64];
    if (snprintf(link, sizeof(link), "/proc/%i/exe", getpid()) < 0)
        abort();
    int ret = readlink(link, buf, size);
    if (ret == -1)
        return 0;
    if ((size_t)ret >= size) {
        errno = ERANGE;
        return 0;
    }
    buf[ret] = '\0';
    return buf;
}

/* Vendor quirk: the result of getexename is not checked (buf is zeroed by
   the caller). */
char *NMGetExePath(char *buf, int size)
{
    getexename(buf, size);
    char *p = buf + strlen(buf) - 1;
    while (*p != '/' && p != buf) {
        *p = '\0';
        p--;
    }
    return buf;
}
