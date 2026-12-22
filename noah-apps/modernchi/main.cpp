/*
 * main.cpp: modernchi (现代汉语), the Modern Chinese dictionary: the
 * translators, the XH engine over data/NewXHSJ.bin and the start window.
 * Started with -EXT (by the dictionary query service) it shows no window;
 * XHSYExtMsg opens the word list for the queried word.
 *
 * Reconstructed from the vendor binary.
 */
#include <string.h>
#include <stdlib.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "xhsyglobal.h"
#include "xhsyengine.h"
#include "mainwindow.h"
#include "extmsg.h"

/* Whether the word list window is up when an entry window closes (the
   entry windows set it, the word list reads it). */
bool g_isListWndFlag = TRUE;

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv, QPEApplication::GuiClient);
    a.setDefaultCodec(QTextCodec::codecForName("gb2312"));

    QTranslator tApp(0, 0);
    tApp.load(QString("modernchi.qm"), QString("."));
    a.installTranslator(&tApp);
    QTranslator tCapture(0, 0);
    tCapture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    a.installTranslator(&tCapture);
    QTranslator tStudy(0, 0);
    tStudy.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libStudyEngine.so.qm");
    a.installTranslator(&tStudy);

    XHSYExtMsg ext(0, 0);
    XH_EngineInit((QString(getenv("OPIEDIR")) + "/data/" + "NewXHSJ.bin").ascii(), 1);
    int ret;
    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        ret = a.exec();
    } else {
        XHSYMainWindow w(0, "Initial", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        a.setMainWidget(&w);
        w.show();
        ret = a.exec();
    }
    XH_EngineUninit(FALSE, 1);
    return ret;
}
