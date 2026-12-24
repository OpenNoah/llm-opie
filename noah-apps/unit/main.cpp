#include <stdlib.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "nk2unitconvert.h"

QString g_CJGS_Opie_Path(getenv("OPIEDIR"));    // not used

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    NK2unitConvert w(0, "mainWindow", Qt::WType_TopLevel | Qt::WStyle_Dialog | Qt::WStyle_ContextHelp);
    w.setFixedSize(320, 240);
    a.setMainWidget(&w);
    w.showMaximized();
    return a.exec();
}
