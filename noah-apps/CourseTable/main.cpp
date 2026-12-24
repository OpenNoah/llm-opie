/*
 * main.cpp: CourseTable (学习课表).
 *
 * Reconstructed from the vendor binary.
 */
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "ctpublic.h"
#include "ctmainwindow.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    qDebug("local: %s", QTextCodec::locale());
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    CTMainWindow w(0, "CourseTable");
    a.setMainWidget(&w);
    w.setFixedSize(320, 214);
    w.showMaximized();
    return a.exec();
}
