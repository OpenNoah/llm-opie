/*
 * global.cpp: cartondic's directories and engines (see dmglobal.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <qpe/noahrootfs.h>
#include "dmglobal.h"
#include "nmdengine.h"
#include "speakword.h"
#include "tts.h"

static char s_picDir[256];
static char s_appPreDir[256];
static char s_exePath[256];

void InitGlobalDir()
{
    memset(s_exePath, 0, sizeof(s_exePath));
    NMGetExePath(s_exePath, sizeof(s_exePath));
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

int CheckFileIsExist(char *file)
{
    if (access(NOAH_PATH_C(file), W_OK) == 0) {
        printf("=======%s exist!=====\n", file);
        return 1;
    }
    printf("=======%s not exist!=====\n", file);
    return 0;
}

int InitDataEngeine()
{
    char dataDir[128] = "";
    char ttsFile[128] = "";
    char dictFile[128] = "";
    strcpy(dataDir, getenv("OPIEDIR"));
    strcpy(ttsFile, getenv("OPIEDIR"));
    strcat(dataDir, "/data/");
    strcat(ttsFile, "/data/tts/");
    strcat(ttsFile, "Resource.dat");
    Speakword_Init(dataDir);
    printf("==3333333333===Speakword_Init===%s==\n", ttsFile);
    strcpy(dictFile, DM_DATA_USRDISK);
    if (!CheckFileIsExist(dictFile)) {
        strcpy(dictFile, DM_DATA_MMC);
        if (!CheckFileIsExist(dictFile)) {
            strcpy(dictFile, GetAppPreDir());
            strcat(dictFile, DM_DATA_LIB);
            CheckFileIsExist(dictFile);
        }
    }
    NMD_EngineInit(dictFile);
    TTS_Init(ttsFile);
    printf("==3333333333===TTS_Init===%s==\n", ttsFile);
    return 1;
}

void UnInitDataEngeine()
{
    NMD_EngineUninit();
    Speakword_Final();
    TTS_Uninit();
}
