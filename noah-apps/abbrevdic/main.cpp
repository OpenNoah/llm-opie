/*
 * main.cpp: 缩略语词典 (abbrevdic) start-up: the translators and the message
 * receiver, then the start window, or (started with -EXT by the dictionary
 * query server) no window until a message arrives.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <string.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "wndcontroller.h"
#include "eedictextmsg.h"
#include "abbrevengine.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv, QPEApplication::GuiClient);
    EEDictExtMsg extMsg(0, 0);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));

    QTranslator tRead(0, 0);
    QTranslator tCapture(0, 0);
    QTranslator tApp(0, 0);
    QTranslator tStudy(0, 0);
    tRead.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libreadafter.so.qm");
    tCapture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    tApp.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/abbrevdic.qm");
    tStudy.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libStudyEngine.so.qm");
    a.installTranslator(&tRead);
    a.installTranslator(&tCapture);
    a.installTranslator(&tApp);
    a.installTranslator(&tStudy);

    if (argc == 2 && strcmp(argv[1], "-EXT") == 0)
        printf("engeng waiting for query message....\n");
    else
        WndController::Instance(FALSE)->SetActiveWnd(WND_MAINENTRY, 0);
    a.exec();
    ABBREV_EngineUninit();
    return 0;
}
