// desktopsearch (np1501, 开放搜学): the full-text search of the files. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <SearchEngine.h>
#include "dsmainwindow.h"

QString g_pPath = getenv("OPIEDIR");
QString g_PicPath = g_pPath + "/pics/np1000/desktopsearch/";

void myMessageOutput(QtMsgType type, const char *msg)
{
    switch (type) {
    case QtDebugMsg:
        fprintf(stderr, "Debug: %s\n", msg);
        break;
    case QtWarningMsg:
        fprintf(stderr, "\x3f\xa1\xa5\x3f\xb9\xd7 %s\n", msg);      // vendor: a damaged "Warning"
        break;
    case QtFatalMsg:
        fprintf(stderr, "Fatal: %s\n", msg);
        abort();
    }
}

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    qInstallMsgHandler(myMessageOutput);
    QTranslator trans(0);
    trans.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/desktopsearch_cn.qm");
    app.installTranslator(&trans);
    DSMainWindow w(0, 0, 0, true);
    app.setMainWidget(&w);
    w.show();
    int ret = app.exec();
    puts("NSLD_Search_StopIndex()~~~~~");
    if (getIndexThreadState() != NSLD_THREAD_NONE) {
#ifndef NOAH_HOST_PORT           // no find here
        system("killall find");
#endif
        NSLD_Search_StopIndex();
        puts("NSLD_Search_StopIndex() end~~~~~");
    } else {
#ifndef NOAH_NO_SYNC     // host builds: no flush
        sync();
#endif
        puts("dsmain.cpp sync()----");
    }
    return ret;
}
