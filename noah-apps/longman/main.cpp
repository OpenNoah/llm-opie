/*
 * main.cpp: 朗文双解 (longman) start-up: the dictionary data, the GBK codec,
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
#include "lmecengine.h"
#include "lmecmainwnd.h"
#include "lmecextmsg.h"

QString Lmec_opiepath = getenv("OPIEDIR");

/* Set when a list window opens an entry; the entry window then records it
   in the history once (LmecDetailWnd::initTextView). */
bool isEntryByDesktop = FALSE;
bool g_isListWndFlag = TRUE;
unsigned short Lmec_g_inputmethod;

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

    QString path = Lmec_opiepath + "/data/";
    path += QString("longman.bin");
    /* Not identical (same instructions, as newecdic's and cedict's main): the
       vendor places this early return and some address spills differently. */
    if (Lmec_DictInit(path.ascii()) != 1)
        return 0;

    LmecExtMsg extMsg(0, 0);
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
    QTranslator tLongman(0);
    tLongman.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/longman.qm");
    a.installTranslator(&tLongman);
    QTranslator tStudy(0);
    tStudy.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libStudyEngine.so.qm");
    a.installTranslator(&tStudy);

    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        /* Started by the dictionary query server: no window until a
           message arrives (LmecExtMsg). */
        isEntryByDesktop = FALSE;
        qDebug("Rainleaf*************Query!\n");
        return a.exec();
    } else {
        qDebug("enter by desktop********!\n");
        LmecMainWnd w(0, "Initial", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        a.setMainWidget(&w);
        w.show();
        return a.exec();
    }
}
