#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "mainwnd.h"

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    QTranslator uitr(qApp);
    if (uitr.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        app.installTranslator(&uitr);
    QTranslator tr(0);
    tr.load("cinema.qm", QPEApplication::qpeDir().append("i18n/zh_CN/"));
    app.installTranslator(&tr);
#ifdef NOAH_HOST_PORT           // not from the list window
    extern bool noahReturnIsEnter;
    noahReturnIsEnter = true;
#endif
    mainWnd w(0, 0, Qt::WType_TopLevel);
    app.setMainWidget(&w);
    app.installEventFilter(&w);
    w.showMaximized();
    QPEApplication::grabKeyboard();
    if (argv[1])
        w.playFile(argv[1]);
    else
        w.openList();
    return app.exec();
}
