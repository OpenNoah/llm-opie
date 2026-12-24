#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "formula.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    NK2Formula w(0, "mainWindow");
    a.setMainWidget(&w);
    w.showMaximized();
    return a.exec();
}
