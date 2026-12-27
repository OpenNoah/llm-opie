#include "MyMainWindow.h"

#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "libpassword.h"

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          /* libqpe: Return is the device's OK key */
#endif
int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    QPEApplication app(argc, argv);
    QTextCodec *codec = app.defaultCodec();
    app.setDefaultCodec(QTextCodec::codecForName("gb2312"));
    if (!judgePassword(GamePassword, 0))
        return 0;
    app.setDefaultCodec(codec);
    MyMainWindow *w = new MyMainWindow;
    app.setMainWidget(w);
    NOAH_STAGE(320, 240)
    NOAH_VIEW_SCALED(w)
    w->show();
    QObject::connect(&app, SIGNAL(lastWindowClosed()), w, SLOT(fileQuit()));
    return app.exec();
}
