/*
 * main.cpp: 汉英大辞典 (cedict) start-up: the dictionary data, the GBK codec,
 * the translators, then either the start window or (started with -EXT by
 * the dictionary query server) only the external message receiver.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "dictengine.h"
#include "hydcdmainwnd.h"
#include "hydcdextmsg.h"

QString path = QPEApplication::qpeDir();
QString g_imageDir = path + "/pics/np1000/dict/";
QString HYDCD_opiepath = getenv("OPIEDIR");

bool g_bEntryByDesktop = TRUE;
bool g_bEntryByList = TRUE;

void NM_MessageOutput(QtMsgType type, const char *msg)
{
    switch (type) {
    case QtDebugMsg:
        fprintf(stderr, "\033[42;37m XX-调试:\033[0m %s\n", msg);
        break;
    case QtWarningMsg:
        fprintf(stderr, "\033[43;37m XX-警告:\033[0m %s\n", msg);
        break;
    case QtFatalMsg:
        fprintf(stderr, "\033[41;37m XX-错误:\033[0m %s\n", msg);
        abort();
    }
}

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    qInstallMsgHandler(NM_MessageOutput);

    /* Not identical yet (fdiff 76 lines, same instructions): the vendor lays
       this early return out after the main path and gives the address
       spills of extMsg/tNmui/tReadAfter other stack slots. Every source form
       tried with an int result lays it out inline (opcode heuristic); a
       bool declaration matches the layout but Lmce_DictInit returns error
       codes 2..6, so it is not used. */
    if (Lmce_DictInit((HYDCD_opiepath + "/data/" + "hydcd.bin").ascii()) != 0)
        return 0;

    HYDCDExtMsg extMsg(0, 0);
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
    QTranslator tApp(0);
    tApp.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/cedict.qm");
    a.installTranslator(&tApp);
    QTranslator tStudy(0);
    tStudy.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libStudyEngine.so.qm");
    a.installTranslator(&tStudy);

    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        /* Started by the dictionary query server: no window until a
           message arrives (HYDCDExtMsg). */
        g_bEntryByDesktop = FALSE;
        extMsg.m_bExtEntry = TRUE;
        extMsg.startTimer();
        return a.exec();
    } else {
        HYDCDMainWnd w(0, "Initial", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        a.setMainWidget(&w);
        w.move(-1, -1);     /* the constructor already did move + show */
        w.show();
        return a.exec();
    }
}
