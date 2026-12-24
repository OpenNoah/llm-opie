/***************************************************************************
 *                                                                         *
 *   DrawPad - a drawing program for Opie Environment                      *
 *                                                                         *
 *   (C) 2002 by S. Prud'homme <prudhomme@laposte.net>                     *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 ***************************************************************************/

#include "nk2artist.h"

#include <qpe/qpeapplication.h>

#include <qstring.h>
#include <qtextcodec.h>
#include <qtranslator.h>

#include <stdio.h>
#include <stdlib.h>

// np1501: a program with main(), not a quicklauncher plug-in
void myMessageOutput(QtMsgType type, const char* msg)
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

int main(int argc, char** argv)
{
    QPEApplication a(argc, argv);

    qInstallMsgHandler(myMessageOutput);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));

    QTranslator* translator = new QTranslator(qApp);
    if (translator->load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        a.installTranslator(translator);
    else
        delete translator;

    if (argc == 2) {
        printf("run here\n");
        NK2Artist artist(argv[1], 0, "mainWindow");
        artist.resize(320, 200);
        a.setMainWidget(&artist);
        artist.showMaximized();
        return a.exec();
    } else {
        NK2Artist artist(0, "mainWindow");
        artist.resize(320, 200);
        a.setMainWidget(&artist);
        artist.showMaximized();
        return a.exec();
    }
}
