/*
 * main.cpp: shorthand (速记秘书).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <stdio.h>
#include <stdlib.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "nk2shorthand.h"

void myMessageOutput(QtMsgType type, const char *msg)
{
    switch (type) {
    case QtDebugMsg:
        fprintf(stderr, "Debug: %s\n", msg);
        break;
    case QtWarningMsg:
        fprintf(stderr, "警告： %s\n", msg);
        break;
    case QtFatalMsg:
        fprintf(stderr, "Fatal: %s\n", msg);
        abort();
    }
}

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    NOAH_STAGE(320, 240)
    qInstallMsgHandler(myMessageOutput);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    NK2ShortHand w(0, "mainWindow", 0, true);
    a.setMainWidget(&w);
    w.show();
    return a.exec();
}
