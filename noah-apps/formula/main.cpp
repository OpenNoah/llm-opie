#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "formula.h"

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          /* libqpe: Return is the device's OK key */
#endif
int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    QPEApplication a(argc, argv);
    NOAH_STAGE(320, 240)
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    NK2Formula w(0, "mainWindow");
    a.setMainWidget(&w);
    w.showMaximized();
    return a.exec();
}
