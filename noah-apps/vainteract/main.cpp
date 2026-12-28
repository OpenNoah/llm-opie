#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>
#include <time.h>
#include "mainwnd.h"

static mainWnd *s_wnd;          // not used

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    QTranslator uitr(qApp);
    if (uitr.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        app.installTranslator(&uitr);
    QTranslator tr(0);
    tr.load("vainteract.qm", QPEApplication::qpeDir().append("i18n/zh_CN/"));
    app.installTranslator(&tr);
    srand(time(0));
#ifdef NOAH_HOST_PORT
    extern bool noahReturnIsEnter;
    noahReturnIsEnter = true;
#endif
    mainWnd w(0, 0, Qt::WType_TopLevel);
    s_wnd = &w;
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
