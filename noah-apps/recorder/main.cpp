#include <stdlib.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "global.h"
#include "nk2recorder.h"

QString g_Opie = getenv("OPIEDIR");
QString g_Opie_Pic_Path = g_Opie + QString("/pics/np1000/recorder/");
QString g_Param_FileName = "";

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("GBK"));
    if (argc == 2)
        g_Param_FileName = QTextCodec::codecForName("GBK")->toUnicode(argv[1]);
    NK2Recorder w(0, "mainwindow", 0, false);
    app.setMainWidget(&w);
    return app.exec();
}
