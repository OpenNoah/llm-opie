// prg (函数编程): programs and calculations in the language of the computer algebra system Giac.

#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <qtranslator.h>

#ifndef NK2_CAS
#include <iostream>
#endif

#include "ccmainwindow.h"

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;        // libqpe
#endif

int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT           // the PC's Return key is not the device's, which goes back
    noahReturnIsEnter = true;
#endif
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("GBK"));

    QTranslator *translator = new QTranslator(qApp);
    if (translator->load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        app.installTranslator(translator);
    else
        delete translator;

    QString file("");
    if (argc == 2)
        file = argv[1];
    CCMainWindow *w = new CCMainWindow(file);
    if (!w)
        return -1;
    app.setMainWidget(w);
    w->showMaximized();
    int result = app.exec();
    delete w;
    return result;
}
