/*
 * main.cpp: oxforddict start-up: the query-service receiver, the GBK codec
 * and the translators, then the dictionary (the file named by the first
 * argument, by default the Oxford dictionary on the user disk) and the
 * word list. Also the font-size, picture and TTS helpers the windows
 * share.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "dictsetup.h"
#include "tts.h"
#include "dictengine.h"
#include "oxglobal.h"
#include "wordlist.h"
#include "extmsg.h"

OXGlobalVar *g_OX_ptGlobalVar;

/* The local QString is never used (vendor). */
int OX_Init(QString file)
{
    QString unused;
    g_OX_ptGlobalVar = new OXGlobalVar;
    g_OX_ptGlobalVar->opiepath = getenv("OPIEDIR");
    g_OX_ptGlobalVar->bTTS = FALSE;
    g_OX_ptGlobalVar->bQueryFlag = 0;
    int ret;
    if (OXInit(file.latin1()) == 0) {
        delete g_OX_ptGlobalVar;
        g_OX_ptGlobalVar = 0;
        ret = 0;
    } else {
        g_OX_ptGlobalVar->dwWordCount = OXGetWordCount();
        if (g_OX_ptGlobalVar->dwWordCount == 0) {
            delete g_OX_ptGlobalVar;
            g_OX_ptGlobalVar = 0;
            ret = 0;
        } else {
            if (TTS_Init((g_OX_ptGlobalVar->opiepath + "/data/tts/" + "Resource.dat").ascii()) == 0)
                g_OX_ptGlobalVar->bTTS = TRUE;
            else
                g_OX_ptGlobalVar->bTTS = FALSE;
            ret = 1;
        }
    }
    return ret;
}

QString OX_Loadbmp(const char *dir, const char *file)
{
    char path[128];
    memset(path, 0, sizeof(path));
    strcpy(path, dir);
    strcat(path, file);
    return Dict_qembed_findData(path);
}

void OXTTSSetMode(const char *text)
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

void OX_UnInit()
{
    OXUnInit();
    TTS_Uninit();
    delete g_OX_ptGlobalVar;
    g_OX_ptGlobalVar = 0;
}

/* With -EXT (started by the dictionary query service) main neither opens
   the dictionary nor runs the event loop, and returns an uninitialised
   value (vendor). */
int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    OXExtMsg ext(0, 0);
    if (argv[1] == 0)
        argv[1] = "/mnt/UsrDisk/辞典/用户词典/oxford.ox";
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
    QTranslator tOxford(0);
    tOxford.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/oxford.qm");
    a.installTranslator(&tOxford);

    printf("DictPath========%s\n", argv[1]);
#ifdef __mips__
    int ret;
#else
    int ret = 0;
#endif
    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
    } else {
        if (OX_Init(QString(argv[1])) == 0)
            exit(0);
        g_OX_ptGlobalVar->bQueryFlag = 0;
        OXWordList *w = new OXWordList(0, "FollowList", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        QPEApplication::setInputMethodHint(w, QPEApplication::AlwaysOff);
        w->move(-1, -1);
        w->show();
        ret = a.exec();
    }
    OX_UnInit();
    return ret;
}

int OXGetFontSize()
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

void OXSetFontSize(unsigned short size)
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
