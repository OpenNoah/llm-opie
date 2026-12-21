/*
 * main.cpp: 常备词典 (standingdic) start-up: the GBK codec, the translators,
 * then the start window with the six lists. The dictionary files are opened
 * by the start window, one list at a time.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "cbentrywnd.h"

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
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));

    QTranslator tNmui(0);
    tNmui.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm");
    a.installTranslator(&tNmui);
    QTranslator tCapture(0);
    tCapture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    a.installTranslator(&tCapture);
    QTranslator tStudy(0);
    tStudy.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libStudyEngine.so.qm");
    a.installTranslator(&tStudy);

    CBEntryWnd w(0, "Catalog", Qt::WType_TopLevel | Qt::WStyle_Dialog, FALSE);
    a.setMainWidget(&w);
    w.show();
    return a.exec();
}
