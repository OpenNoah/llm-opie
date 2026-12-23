/*
 * global.cpp: graphicdic's directories (see gdglobal.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <qlist.h>
#include <qpe/noahrootfs.h>
#include "gdglobal.h"

static char s_picDir[256];
static char s_appPreDir[256];
static char s_exePath[256];

void InitGlobalDir()
{
    memset(s_exePath, 0, sizeof(s_exePath));
    NMGetExePath(s_exePath, sizeof(s_exePath) - 1);
    memset(s_appPreDir, 0, sizeof(s_appPreDir));
    strcpy(s_appPreDir, s_exePath);
    strcat(s_appPreDir, "../");
    memset(s_picDir, 0, sizeof(s_picDir));
    strcpy(s_picDir, s_appPreDir);
    strcat(s_picDir, "pics/np1000/dict/");
}

/* Vendor quirk: a read-only file counts as missing. */
bool CheckFileIsExist(char *file)
{
#ifdef NOAH_HOST_PORT
    if (access(NOAH_PATH_C(file), R_OK) == 0) {
#else
    if (access(file, W_OK) == 0) {
#endif
        printf("=======%s exist!=====\n", file);
        return TRUE;
    }
    printf("=======%s not exist!=====\n", file);
    return FALSE;
}

char *GetAppPreDir()
{
    return s_appPreDir;
}

char *GetPicDir()
{
    return s_picDir;
}
