#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "formula.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    NOAH_STAGE(320, 240)
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    NK2Formula w(0, "mainWindow");
    a.setMainWidget(&w);
    w.showMaximized();
    return a.exec();
}
