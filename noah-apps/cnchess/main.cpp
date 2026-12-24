#include "MyMainWindow.h"

#include <qtextcodec.h>
#include <qpe/qpeapplication.h>

extern "C" int judgePassword(int, int);     // libpassword: 0 if the user may not play

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    QTextCodec *codec = app.defaultCodec();
    app.setDefaultCodec(QTextCodec::codecForName("gb2312"));
    if (!judgePassword(1, 0))
        return 0;
    app.setDefaultCodec(codec);
    MyMainWindow *w = new MyMainWindow;
    app.setMainWidget(w);
    w->show();
    QObject::connect(&app, SIGNAL(lastWindowClosed()), w, SLOT(fileQuit()));
    return app.exec();
}
