/*
 * main.cpp: 动漫词典 (cartondic) start-up. Without a data file: a notice
 * where to get one. Else the query-service receiver and the start window;
 * with -EXT (started by the dictionary query service) only the receiver.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "dmglobal.h"
#include "dmextmsg.h"
#include "dmmainwnd.h"
#include "dmmessagewnd.h"

static char s_dataFile[256];
static bool s_bDataExist;           /* never read elsewhere (vendor) */

void MessageOutput(QtMsgType type, const char *msg)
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
        break;
    }
}

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    QTranslator tReadAfter(0);
    QTranslator tCapture(0);
    tReadAfter.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libreadafter.so.qm");
    tCapture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    a.installTranslator(&tReadAfter);
    a.installTranslator(&tCapture);
    InitGlobalDir();
    qInstallMsgHandler(MessageOutput);

    strcpy(s_dataFile, GetAppPreDir());
    strcat(s_dataFile, DM_DATA_LIB);
    s_bDataExist = CheckFileIsExist(DM_DATA_USRDISK) | CheckFileIsExist(s_dataFile)
                   | CheckFileIsExist(DM_DATA_MMC);
    if (!s_bDataExist) {
        static DMMessageWnd msg;
        QString text;
        text = QString("请到诺亚舟相关网站：<br>  www.noahedu.com  <br> 下载相关词典库！");
        a.setMainWidget(&msg);
        msg.show(text);
        QObject::connect(qApp, SIGNAL(lastWindowClosed()), qApp, SLOT(quit()));
        return a.exec();
    } else {
        if (InitDataEngeine() == 0)
            UnInitDataEngeine();
        static DMExtMsg ext;
        if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
            QObject::connect(qApp, SIGNAL(lastWindowClosed()), qApp, SLOT(quit()));
        } else {
            static DMMainWnd w(0, "Initial", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
            a.setMainWidget(&w);
            w.show();
            QObject::connect(qApp, SIGNAL(lastWindowClosed()), qApp, SLOT(quit()));
        }
        int ret = a.exec();
        UnInitDataEngeine();
        return ret;
    }
}
