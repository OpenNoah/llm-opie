/*
 * file.cpp: file functions of libAbstractLayer (see nmal.h).
 */
#include <qlist.h>

#include "nmal.h"
#include <qpe/noahrootfs.h>  /* NOAH_PATH_C: host builds */

FILE *NM_FileOpen(const char *name, const char *mode)
{
    return fopen(NOAH_PATH_C(name), mode);
}

int NM_FileClose(FILE *fp)
{
    return fclose(fp);
}

int NM_FileGetChar(FILE *fp)
{
    int c = 0;
    NM_FileReadSimple(&c, 1, 1, fp);    /* little-endian */
    return c;
}

unsigned int NM_FileReadSimple(void *buf, unsigned int size, unsigned int n, FILE *fp)
{
    return fread(buf, size, n, fp);
}

unsigned int NM_FileWrite(const void *buf, unsigned int size, unsigned int n, FILE *fp)
{
    return fwrite(buf, size, n, fp);
}

int NM_GetFileLen(FILE *fp)
{
    int n = 0;
    n = NM_FileSeek(fp, 0, SEEK_END);
    if (n != 0)
        return -1;
    n = NM_FileTell(fp);
    return n;
}

int NM_FileSeek(FILE *fp, int offset, int whence)
{
    return fseek(fp, offset, whence);
}

int NM_FileTell(FILE *fp)
{
    return ftell(fp);
}

int NM_FileFlush(FILE *fp)
{
    return fflush(fp);
}

int NM_DeleteFile(const char *name)
{
    return remove(NOAH_PATH_C(name));
}

int NM_RenameFile(const char *from, const char *to)
{
    return rename(NOAH_PATH_C(from), NOAH_PATH_C(to));
}

int NM_FileEof(FILE *fp)
{
    return feof(fp);
}

#ifdef NOAH_HOST_PORT
#include <qdir.h>
#include <qpe/noahfileops.h>
#include "../libOSAL/noahgui.h"

void noahRemoveTmp(const char *names)
{
    QDir dir("/tmp", names, QDir::Name, QDir::Files | QDir::NoSymLinks);
    for (unsigned int i = 0; i < dir.count(); i++)
        dir.remove(dir[i]);
}

static void unsupported(void *)
{
    noahNotSupported();
}

void noahUnsupported()
{
    noahGuiCall(unsupported, 0);
}
#endif
