/*
 * main.cpp: 古汉语词典 (ancientchi) start-up: the query-service receiver,
 * the GBK codec, the translators, the dictionary data (Data/GuChnDic.bin)
 * and TTS, then the start window; with -EXT (started by the dictionary
 * query service) only the receiver. Also the font-size and TTS helpers the
 * windows share.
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
#include "dictengine.h"
#include "dictdataparser.h"
#include "mainwindow.h"
#include "extmsg.h"

bool g_GC_bQueryFlag;
QString g_GC_opiepath = getenv("OPIEDIR");
bool g_GC_bTTSFlag;
UINT32 g_GC_dwWordIndex;
int g_GC_EnterMethod;

int GCGetFontSize()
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

void GCSetFontSize(unsigned short size)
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

void GCTTSSetMode(const char *text)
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

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    GCExtMsg ext(0, 0);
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

    if (GCInit((g_GC_opiepath + "/data/GuChnDic.bin").ascii()) == 0)
        exit(0);
    if (TTS_Init((g_GC_opiepath + "/data/tts/" + "Resource.dat").ascii()) == 0)
        g_GC_bTTSFlag = TRUE;
    else
        g_GC_bTTSFlag = FALSE;

    int ret;
    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        g_GC_bQueryFlag = TRUE;
        g_GC_EnterMethod = 1;
        ret = a.exec();
    } else {
        g_GC_bQueryFlag = FALSE;
        g_GC_EnterMethod = 0;
        GCMainWindow w(0, "Initial", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        w.show();
        ret = a.exec();
    }
    TTS_Uninit();
    GCUnInit();
    return ret;
}
