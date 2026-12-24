#include <stdio.h>
#include <stdlib.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "global.h"
#include "worldtimewidget.h"

QString g_Path(getenv("OPIEDIR"));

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

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    qInstallMsgHandler(myMessageOutput);
    a.setDefaultCodec(QTextCodec::codecForName("Gbk"));
    WorldTimeWidget w;
    a.setMainWidget(&w);
    w.show();
    return a.exec();
}
