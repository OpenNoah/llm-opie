/*
 * main.cpp: 新科技词典 (newtech) start-up: the query-service receiver,
 * the shared state (NT_Init: the dictionary data Data/NTechCE.bin,
 * speakword and TTS), the GBK codec and the translators, then the start
 * window; with -EXT (started by the dictionary query service) only the
 * receiver. Also the font-size, picture and TTS helpers the windows share.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "dictsetup.h"
#include "tts.h"
#include "speakword.h"
#include "dictengine.h"
#include "mainwindow.h"
#include "extmsg.h"

NTGlobalVar *g_NT_ptGlobalVar;

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    NTExtMsg ext(0, 0);
    if (NT_Init() == 0)
        exit(0);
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

    int ret;
    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        g_NT_ptGlobalVar->bQueryFlag = 1;
        ret = a.exec();
    } else {
        g_NT_ptGlobalVar->bQueryFlag = 0;
        NTMainWindow *w = new NTMainWindow(0, "Initial", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        w->showMaximized();
        ret = a.exec();
    }
    NT_UnInit();
    return ret;
}

QString NT_Loadbmp(const char *dir, const char *file)
{
    char path[128];
    memset(path, 0, sizeof(path));
    strcpy(path, dir);
    strcat(path, file);
    return Dict_qembed_findData(path);
}

void NTTTSSetMode(const char *text)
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

void NT_UnInit()
{
    NTUnInit();
    Speakword_Final();
    TTS_Uninit();
    delete g_NT_ptGlobalVar;
    g_NT_ptGlobalVar = 0;
}

int NT_Init()
{
    g_NT_ptGlobalVar = new NTGlobalVar;
    g_NT_ptGlobalVar->opiepath = getenv("OPIEDIR");
    g_NT_ptGlobalVar->direction = 0;
    g_NT_ptGlobalVar->bSpeakword = FALSE;
    g_NT_ptGlobalVar->bTTS = FALSE;
    g_NT_ptGlobalVar->bQueryFlag = 0;
    if (NTInit((g_NT_ptGlobalVar->opiepath + "/data/" + "NTechCE.bin").ascii()) == 0) {
        delete g_NT_ptGlobalVar;
        g_NT_ptGlobalVar = 0;
        return 0;
    }
    if (Speakword_Init((g_NT_ptGlobalVar->opiepath + "/data/").ascii()) == 0)
        g_NT_ptGlobalVar->bSpeakword = FALSE;
    else
        g_NT_ptGlobalVar->bSpeakword = TRUE;
    if (TTS_Init((g_NT_ptGlobalVar->opiepath + "/data/tts/" + "Resource.dat").ascii()) == 0)
        g_NT_ptGlobalVar->bTTS = TRUE;
    else
        g_NT_ptGlobalVar->bTTS = FALSE;
    return 1;
}

int NTGetFontSize()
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

void NTSetFontSize(unsigned short size)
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
