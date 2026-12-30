/*
 * wmglobal.cpp: see wmglobal.h.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qobject.h>
#include <metaengine.h>
#include <speakword.h>
#include "wmglobal.h"

WMGlobalVar *g_WM_ptGlobalVar;

static void WM_InitDictName()
{
    qDebug("Rainleaf***************WM_InitDictName()\n");
    g_WM_ptGlobalVar->dictName = new QMap<unsigned short, QString>;
    g_WM_ptGlobalVar->dictName->insert(0, QObject::tr("Primary Grd1 Up"));
    g_WM_ptGlobalVar->dictName->insert(1, QObject::tr("Primary Grd1 Down"));
    g_WM_ptGlobalVar->dictName->insert(2, QObject::tr("Primary Grd2 Up"));
    g_WM_ptGlobalVar->dictName->insert(3, QObject::tr("Primary Grd2 Down"));
    g_WM_ptGlobalVar->dictName->insert(4, QObject::tr("Primary Grd3 Up"));
    g_WM_ptGlobalVar->dictName->insert(5, QObject::tr("Primary Grd3 Down"));
    g_WM_ptGlobalVar->dictName->insert(6, QObject::tr("Primary Grd4 Up"));
    g_WM_ptGlobalVar->dictName->insert(7, QObject::tr("Primary Grd4 Down"));
    g_WM_ptGlobalVar->dictName->insert(8, QObject::tr("Primary Grd5 Up"));
    g_WM_ptGlobalVar->dictName->insert(9, QObject::tr("Primary Grd5 Down"));
    g_WM_ptGlobalVar->dictName->insert(10, QObject::tr("Primary Grd6 Up"));
    g_WM_ptGlobalVar->dictName->insert(11, QObject::tr("Primary Grd6 Down"));
    g_WM_ptGlobalVar->dictName->insert(12, QObject::tr("Junior Grd1 Up"));
    g_WM_ptGlobalVar->dictName->insert(13, QObject::tr("Junior Grd1 Down"));
    g_WM_ptGlobalVar->dictName->insert(14, QObject::tr("Junior Grd2 Up"));
    g_WM_ptGlobalVar->dictName->insert(15, QObject::tr("Junior Grd2 Down"));
    g_WM_ptGlobalVar->dictName->insert(16, QObject::tr("Junior Grd3 Up"));
    g_WM_ptGlobalVar->dictName->insert(17, QObject::tr("Junior Grd3 Down"));
    g_WM_ptGlobalVar->dictName->insert(18, QObject::tr("Senior Grd1 Up"));
    g_WM_ptGlobalVar->dictName->insert(19, QObject::tr("Senior Grd1 Down"));
    g_WM_ptGlobalVar->dictName->insert(20, QObject::tr("Senior Grd2 Up"));
    g_WM_ptGlobalVar->dictName->insert(21, QObject::tr("Senior Grd2 Down"));
    g_WM_ptGlobalVar->dictName->insert(22, QObject::tr("Senior Grd3 Up"));
    g_WM_ptGlobalVar->dictName->insert(23, QObject::tr("Senior Grd3 Down"));
    g_WM_ptGlobalVar->dictName->insert(24, QObject::tr("CET4"));
    g_WM_ptGlobalVar->dictName->insert(25, QObject::tr("CET6"));
#ifdef NOAH_HOST_PORT
    g_WM_ptGlobalVar->dictName->insert(26, "TOEFL");
#else
    g_WM_ptGlobalVar->dictName->insert(26, QObject::tr("TOELF"));      /* so (vendor) */
#endif
    g_WM_ptGlobalVar->dictName->insert(27, QObject::tr("GRE"));
    g_WM_ptGlobalVar->dictName->insert(28, QObject::tr("GMAT"));
    g_WM_ptGlobalVar->dictName->insert(29, QObject::tr("IELTS"));
    g_WM_ptGlobalVar->dictName->insert(30, QObject::tr("Postgraduate"));
    g_WM_ptGlobalVar->dictName->insert(31, QObject::tr("New Word"));
    qDebug("Rainleaf***************WM_InitDictName() end\n");
}

int WM_Init()
{
    char gradeFile[256];
    char indexFile[256];
    char learnFile[256];
    char configFile[256];
    char wordBookFile[256];

    memset(gradeFile, 0, sizeof(gradeFile));
    memset(indexFile, 0, sizeof(indexFile));
    memset(learnFile, 0, sizeof(learnFile));
    memset(configFile, 0, sizeof(configFile));
    memset(wordBookFile, 0, sizeof(wordBookFile));
    WM_PRINT("WM_Init()");
    g_WM_ptGlobalVar = (WMGlobalVar *)malloc(sizeof(WMGlobalVar));
    if (g_WM_ptGlobalVar == 0) {
        WM_PRINT("malloc global space fail!");
        return 0;
    }
    g_WM_ptGlobalVar->setting = (WMSetting *)malloc(sizeof(WMSetting));
    if (g_WM_ptGlobalVar->setting == 0) {
        WM_PRINT("malloc userset space fail!");
        free(g_WM_ptGlobalVar);
        g_WM_ptGlobalVar = 0;
        return 0;
    }
    WM_PRINT("ZNBDC_DictInit!");
#ifndef __mips__
    if (getenv("OPIEDIR") == 0 || strlen(getenv("OPIEDIR")) >= sizeof(g_WM_ptGlobalVar->opieDir) - 32) {
        WM_PRINT("OPIEDIR is not set!");
        free(g_WM_ptGlobalVar->setting);
        g_WM_ptGlobalVar->setting = 0;
        free(g_WM_ptGlobalVar);
        g_WM_ptGlobalVar = 0;
        return 0;
    }
#endif
    strcpy(g_WM_ptGlobalVar->opieDir, getenv("OPIEDIR"));
    WM_GetFileFullName("/data/", "FenJDict.bin", gradeFile);
    WM_GetFileFullName("/data/", "longman_index.bin", indexFile);
    WM_GetFileFullName("/data/", "GradeLearn.bin", learnFile);
    WM_GetFileFullName("/Settings/", "ZNBDCMemory.ini", configFile);
    if (ZNBDC_DictInit(gradeFile, 0, learnFile, configFile) == 0) {
        WM_PRINT("ZNBDC_DictInit fail!");
        free(g_WM_ptGlobalVar->setting);
        g_WM_ptGlobalVar->setting = 0;
        free(g_WM_ptGlobalVar);
        g_WM_ptGlobalVar = 0;
        return 0;
    }
    WM_PRINT("WBInit!");
    WM_GetFileFullName("/Settings/", "WordBook.bin", wordBookFile);
    if (WBInit(wordBookFile) != WB_OK) {
        WM_PRINT("WBInit fail!");
        ZNBDC_DictFinal();
        free(g_WM_ptGlobalVar->setting);
        g_WM_ptGlobalVar->setting = 0;
        free(g_WM_ptGlobalVar);
        g_WM_ptGlobalVar = 0;
        return 0;
    }
    WM_PRINT("Meta_DictInit!");
    QString dir = QString("%1%2").arg(QString(g_WM_ptGlobalVar->opieDir)).arg("/data/");
    char path[256];
    strcpy(path, dir.ascii());
    if (Meta_DictInit(path) != 0) {
        WM_PRINT("Meta_DictInit fail!");
        WBUnInit();
        ZNBDC_DictFinal();
        free(g_WM_ptGlobalVar->setting);
        g_WM_ptGlobalVar->setting = 0;
        free(g_WM_ptGlobalVar);
        g_WM_ptGlobalVar = 0;
        return 0;
    }
    if (Speakword_Init(dir.ascii()) == 0) {
        g_WM_ptGlobalVar->canSpeak = FALSE;
        qDebug("Rainleaf******************WARNING:Speakword_Init failed\n");
    } else {
        g_WM_ptGlobalVar->canSpeak = TRUE;
    }
    WM_InitDictName();
    WM_PRINT("Init end!");
    return 1;
}

/* dictName is not deleted (vendor). */
void WM_UnInit()
{
    WBUnInit();
    if (ZNBDC_DictFinal())
        WM_PRINT("反初始化成功!");
    else
        WM_PRINT("反初始化失败!");
    Meta_DictFinal();
    Speakword_Final();
    free(g_WM_ptGlobalVar->setting);
    g_WM_ptGlobalVar->setting = 0;
    free(g_WM_ptGlobalVar);
    g_WM_ptGlobalVar = 0;
}

/* Not used (vendor); the name is ours. */
const QByteArray &WM_FindPicture(const char *dir, const char *file)
{
    char acPicName[128];

    memset(acPicName, 0, sizeof(acPicName));
    strcpy(acPicName, dir);
    strcat(acPicName, file);
    qDebug("Rainleaf*****************acPicName = %s", acPicName);
    return WMqembed_findData(acPicName);
}

char *WM_GetFileFullName(const char *dir, const char *file, char *buf)
{
    strcpy(buf, g_WM_ptGlobalVar->opieDir);
    strcat(buf, dir);
    strcat(buf, file);
    return buf;
}
