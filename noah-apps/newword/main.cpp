/*
 * main.cpp: 生词库 (newword) start-up: opens the word book file and shows the
 * window that asks for the language. With -EXT (started by a dictionary's
 * message) it only waits for messages.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "wbentrywnd.h"
#include "wbextmsg.h"
#include "wbglobal.h"

void NM_MessageOutput(QtMsgType type, const char *msg)
{
    switch (type) {
    case QtDebugMsg:
        fprintf(stderr, "\033[42;37m XX-调试:\033[0m %s\n", msg);
        break;
    case QtWarningMsg:
        fprintf(stderr, "\033[43;37m XX-警告:\033[0m %s\n", msg);
        break;
    case QtFatalMsg:
        fprintf(stderr, "\033[41;37m XX-错误:\033[0m %s\n", msg);
        abort();
    }
}

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    qInstallMsgHandler(NM_MessageOutput);
    if (WBInit((WB_opiepath + "/Settings/" + "WordBook.bin").latin1()) == WB_OK) {
        WBExtMsg msg;
        qDebug("init succeed*************!\n");
        QString dir = getenv("OPIEDIR");
        a.setDefaultCodec(QTextCodec::codecForName("gbk"));
        if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
            qDebug("Rainleaf*************Query!\n");
            return a.exec();
        }
        qDebug("enter by desktop********!\n");
        WBEntryWnd w(0, "Language", Qt::WType_TopLevel | Qt::WStyle_Dialog, FALSE);
        a.setMainWidget(&w);
        w.show();
        return a.exec();
    }
    /* else 0 (the vendor has no return here) */
#ifdef NOAH_HOST_PORT
    return 0;
#endif
}
