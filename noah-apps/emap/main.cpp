#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <qdir.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "elecmap.h"

/* Not called. */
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
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("gbk"));
    NK2ElecMap w(0, "mainwindow");
    QString dir = QDir::currentDirPath();
    app.setMainWidget(&w);
    return app.exec();
}
