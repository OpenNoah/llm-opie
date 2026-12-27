#include <stdio.h>
#include <stdlib.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "global.h"
#include "inversecountday.h"

QString g_pPath(getenv("OPIEDIR"));

void myMessageOutput(QtMsgType type, const char *msg)
{
    switch (type) {
    case QtDebugMsg:
        fprintf(stderr, "Debug: %s\n", msg);
        break;
    case QtWarningMsg:
        // the vendor's bytes: a Chinese word that a conversion had already spoilt in the source
        fprintf(stderr, "?ˉ?棺 %s\n", msg);
        break;
    case QtFatalMsg:
        fprintf(stderr, "Fatal: %s\n", msg);
        abort();
    }
}

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          /* libqpe: Return is the device's OK key */
#endif
int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    QPEApplication a(argc, argv);
    qInstallMsgHandler(myMessageOutput);
    a.setDefaultCodec(QTextCodec::codecForName("Gbk"));
    InverseCountDay w;
    a.setMainWidget(&w);
    w.show();
    return a.exec();
}
