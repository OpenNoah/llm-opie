// WDJK (句子搜学): with "-EXT" the program only waits for a query from another one.

#include <qpe/qpeapplication.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <string.h>
#include "wdjksearcherwin.h"
#include "jzsxextmsg.h"
#ifdef NOAH_HOST_PORT
#include "wdjkglobal.h"
#endif

class WDJKTextView;

QString DATAPATH = QPEApplication::qpeDir();
WDJKTextView *g_pTextView = 0;          // the window with the sentences found
int transferNum = 0;                    // it is open

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    JZSXExtMsg extMsg;
#ifdef NOAH_HOST_PORT           // the vendor's start as zeros
    sem_init(&SemSearchStop, 0, 0);
    sem_init(&TTSThreadStop, 0, 0);
#endif
    app.setDefaultCodec(QTextCodec::codecForName("gbk"));

    QTranslator wordTranslator(0);
    wordTranslator.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    app.installTranslator(&wordTranslator);
    QTranslator uiTranslator(0);
    uiTranslator.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm");
    app.installTranslator(&uiTranslator);

    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        printf("waiting for query message....\n");
    } else {
        WDJKSearcherWin *mainWin = new WDJKSearcherWin;
        if (mainWin == 0)
            printf("mainWin constuced Failed\n");
        app.setMainWidget(mainWin);
        mainWin->showMaximized();
    }
    return app.exec();
}
