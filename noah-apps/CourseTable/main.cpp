/*
 * main.cpp: CourseTable (学习课表).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "ctpublic.h"
#include "ctmainwindow.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    NOAH_STAGE(320, 240)
    qDebug("local: %s", QTextCodec::locale());
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    CTMainWindow w(0, "CourseTable");
    a.setMainWidget(&w);
    w.setFixedSize(320, 214);
    w.showMaximized();
    return a.exec();
}
