#include "msmainwindow.h"
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <iostream>

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("GBK"));
    MSMainWindow w(0, "MSMainWindow");
    a.setMainWidget(&w);
    w.hide();
    if (argc > 1)
        w.m_strFile = QString(argv[1]);
    return a.exec();
}
