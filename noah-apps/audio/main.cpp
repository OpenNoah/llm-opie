#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include <string.h>
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "mainwnd.h"

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    QTranslator tr(0);
    tr.load("audio.qm", QPEApplication::qpeDir().append("i18n/") + QTextCodec::locale());
    app.installTranslator(&tr);
    QTranslator uitr(qApp);
    if (uitr.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        app.installTranslator(&uitr);
#ifdef NOAH_HOST_PORT           // the PC's Return as the device's Enter
    extern bool noahReturnIsEnter;
    noahReturnIsEnter = true;
#endif
    NOAH_STAGE(320, 240)
    mainWnd w(0, 0, Qt::WStyle_Customize);
    app.setMainWidget(&w);
    app.installEventFilter(&w);
    w.show();
    if (argc == 2) {
        if (argv[1][strlen(argv[1]) - 1] == '"')
            argv[1][strlen(argv[1]) - 1] = 0;
        w.play(argv[1][0] == '"' ? argv[1] + 1 : argv[1], false);
    }
    QPEApplication::grabKeyboard();
    return app.exec();
}
