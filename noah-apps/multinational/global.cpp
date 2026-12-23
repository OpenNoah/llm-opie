/*
 * global.cpp: multinational's directories and engines (see mulglobal.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mulglobal.h"
#include "madplayer.h"
#include "madplayerinit.h"
#include "tts.h"

static char s_picDir[256];
static char s_appPreDir[256];
static char s_exePath[256];

/* The position of c in str, searched from pos on; -1: not found. Unused
   (vendor). */
int FindChar(const char *str, int pos, char c)
{
    const char *p = str + pos;
    int n = strchr(p, c) - p;
    if (n < 0)
        return -1;
    return pos + n;
}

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

char *GetAppPreDir()
{
    return s_appPreDir;
}

char *GetPicDir()
{
    return s_picDir;
}

int InitDataEngeine()
{
    char ttsFile[128] = "";
    strcpy(ttsFile, getenv("OPIEDIR"));
    strcat(ttsFile, "/data/tts/");
    strcat(ttsFile, "Resource.dat");
    TTS_Init(ttsFile);
    InitMp3();
    return 1;
}

void UnInitDataEngeine()
{
    TTS_Uninit();
    StopMp3();
    DestroyMp3();
}
