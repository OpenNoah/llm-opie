/*
 * main.cpp: 新英汉 (newecdic) start-up: the dictionary data, the GBK codec,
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
#include "necmainwnd.h"
#include "necextmsg.h"

/* Definition order = the vendor's .bss order (g_isAddEngineFlag first). */
bool g_isAddEngineFlag;
QString NEC_opiepath = getenv("OPIEDIR");

bool isEntryByDesktop = TRUE;
bool isEntryByList = TRUE;
bool g_isListWndFlag = TRUE;
unsigned short NEC_g_inputmethod;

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

    /* Not identical (fdiff 82 lines, same instructions; as cedict's main):
       the vendor lays this early return out after the main path and gives
       three address spills other stack slots. Tried without effect: a bool
       local for the result, calling through a bool-returning prototype.
       The result is kept int (cedict decision). */
    if (NEC_DictInit((NEC_opiepath + "/data/" + "NewNec.bin").ascii(),
                     (NEC_opiepath + "/data/" + "NecSpd.bin").ascii()) != 0)
        return 0;

    NECExtMsg extMsg(0, 0);
    qDebug("init succeed*************!\n");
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

    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        /* Started by the dictionary query server: no window until a
           message arrives (NECExtMsg). */
        isEntryByDesktop = FALSE;
        g_isAddEngineFlag = FALSE;
        qDebug("Rainleaf*************Query!\n");
        return a.exec();
    } else {
        qDebug("enter by desktop********!\n");
        NECMainWnd w(0, "Initial", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        a.setMainWidget(&w);
        w.show();
        return a.exec();
    }
}
