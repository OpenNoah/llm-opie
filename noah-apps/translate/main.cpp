/*
 * main.cpp: 双向翻译 (translate) start-up: libnmui's translator, the external
 * message receiver, and the window with the three choices unless the dictionary
 * query server started the program with -EXT.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <string.h>
#include <iostream>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "mainwindow.h"
#include "transextmsg.h"

int main(int argc, char **argv)
{
    QString unused;             /* vendor: never used */
    QPEApplication a(argc, argv);

    QTranslator *translator = new QTranslator(qApp);
    if (translator->load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        a.installTranslator(translator);
    else
        delete translator;

    TransExtMsg extMsg(0, 0);
    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        printf("waiting for query message....\n");
    } else {
        MainWindow *w = new MainWindow(320, 200, 0, "MainWindow", Qt::WType_TopLevel, TRUE);
        a.setMainWidget(w);
        w->showMaximized();
    }
    return a.exec();
}
