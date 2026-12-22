/*
 * main.cpp: 朗文当代 (lmdd_dict) start-up: the query-service receiver, the
 * shared state (Lmdd_Init: the dictionary data Data/longmandd.bin,
 * speakword and TTS), the GBK codec and the translators, then the start
 * window; with -EXT (started by the dictionary query service) only the
 * receiver. Also the font-size, headword and TTS helpers the windows share.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "dictsetup.h"
#include "tts.h"
#include "speakword.h"
#include "dictengine.h"
#include "lmddengine.h"
#include "mainwindow.h"
#include "extmsg.h"

LmddGlobalVar *g_LMDD_GlobalVar;

/* Not called anywhere (so not in the vendor's dynamic symbols; the name is
   ours): newtech's NTTTSSetMode. */
void LmddTTSSetMode(const char *text)
{
    TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
    param->volume = 0;
    param->speed = 0;
    param->tone = 0;
    param->language = 0;
    param->role = 0;
    Config cfg(QString("tts"), Config::User);
    cfg.setGroup(QString("config"));
    param->volume = cfg.readNumEntry(QString("Volume"), 0);
    param->speed = cfg.readNumEntry(QString("VoiceSpeed"), 0);
    param->tone = cfg.readNumEntry(QString("VoiceTone"), 0);
    param->language = cfg.readNumEntry(QString("Language"), 2);
    param->role = cfg.readNumEntry(QString("Role"), 19);
    TTS_PlaySound(param, text);
    free(param);
}

int Lmdd_Init()
{
    g_LMDD_GlobalVar = new LmddGlobalVar;
    g_LMDD_GlobalVar->opiepath = getenv("OPIEDIR");
    g_LMDD_GlobalVar->bTTS = FALSE;
    if (LmddInit((g_LMDD_GlobalVar->opiepath + "/data/" + "longmandd.bin").ascii()) == 0) {
        delete g_LMDD_GlobalVar;
        g_LMDD_GlobalVar = 0;
        return 0;
    }
    if (Speakword_Init((g_LMDD_GlobalVar->opiepath + "/data/").ascii()) == 0) {
        qDebug("Rainleaf******************WARNING:Speakword_Init failed");
        g_LMDD_GlobalVar->bSpeakword = FALSE;
    } else
        g_LMDD_GlobalVar->bSpeakword = TRUE;
    if (TTS_Init((g_LMDD_GlobalVar->opiepath + "/data/tts/" + "Resource.dat").ascii()) == 0)
        g_LMDD_GlobalVar->bTTS = TRUE;
    else
        g_LMDD_GlobalVar->bTTS = FALSE;
    return 1;
}

void procLmddString(QString &s, const char *in)
{
    if (in == 0)
        return;
    int len = strlen(in) + 1;
    char *buf = (char *)malloc(len);
    memset(buf, 0, len);
    memcpy(buf, in, len);
    int option = GetSortHeadWordOption();
    SetSortHeadWordOption(0x200);
    PreprocHeadword(buf);
    SetSortHeadWordOption(option);
    s = QString(buf);
    s = s.replace(QRegExp(QString("[0-9]"), TRUE, FALSE), QString(""));
    free(buf);
}

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    LmddExtMsg ext(0, 0);
    if (Lmdd_Init() == 0) {
        puts("init failed!");
        exit(0);
    }
    puts("init success!");
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));

    QTranslator tNmui(0);
    tNmui.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm");
    a.installTranslator(&tNmui);
    QTranslator tReadAfter(0);
    tReadAfter.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libreadafter.so.qm");
    a.installTranslator(&tReadAfter);
    QTranslator tCapture(0);
    tCapture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    a.installTranslator(&tCapture);
    QTranslator tStudy(0);
    tStudy.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libStudyEngine.so.qm");
    a.installTranslator(&tStudy);
    QTranslator tApp(0);
    tApp.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/lmdddict_zh_CN.qm");
    a.installTranslator(&tApp);

    int ret;
    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        g_LMDD_GlobalVar->bQueryFlag = 1;
        ret = a.exec();
    } else {
        g_LMDD_GlobalVar->bQueryFlag = 0;
        LmddMainWindow w(0, "Initial", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        a.setMainWidget(&w);
        w.showMaximized();
        ret = a.exec();
    }
    Lmdd_UnInit();
    return ret;
}

void Lmdd_UnInit()
{
    TTS_Uninit();
    Speakword_Final();
    LmddUnInit();
    delete g_LMDD_GlobalVar;
    g_LMDD_GlobalVar = 0;
}

/* Not called anywhere (unexported; the name is ours): newtech's NT_Loadbmp. */
QString Lmdd_Loadbmp(const char *dir, const char *file)
{
    char path[128];
    memset(path, 0, sizeof(path));
    strcpy(path, dir);
    strcat(path, file);
    return Dict_qembed_findData(path);
}

unsigned short CHSGetFontSize()
{
    CDictSetup setup;
    int size = setup.GetFontSize();
    if (size == FONTSIZE_SMALL)
        return 12;
    else if (size == FONTSIZE_MEDIUM)
        return 16;
    else
        return 24;
}

void CHSSetFontSize(unsigned short size)
{
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE f;
    if (size == 12)
        f = FONTSIZE_SMALL;
    else if (size == 16)
        f = FONTSIZE_MEDIUM;
    else
        f = FONTSIZE_LARGE;
    setup.SetFontSize(f);
}
