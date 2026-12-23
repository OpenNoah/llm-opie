/*
 * main.cpp: 图解词典 (graphicdic) start-up: the list of the subjects, or,
 * without a data file, a notice where to get one.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "cclasslistwnd.h"
#include "cmessagewnd.h"
#include "gdglobal.h"
#include "madplayer.h"
#include "madplayerinit.h"

static char s_dataFile[256];
static bool s_bDataExist;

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
    InitGlobalDir();
    qInstallMsgHandler(MessageOutput);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    QTranslator tReadAfter(0);
    QTranslator tCapture(0);
    tReadAfter.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libreadafter.so.qm");
    tCapture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    a.installTranslator(&tReadAfter);
    a.installTranslator(&tCapture);
    InitMp3();

    strcpy(s_dataFile, GD_DATA_USRDISK);
    s_bDataExist = CheckFileIsExist(s_dataFile);
    if (!s_bDataExist) {
        strcpy(s_dataFile, GD_DATA_MMC);
        s_bDataExist = CheckFileIsExist(s_dataFile);
        if (!s_bDataExist) {
            strcpy(s_dataFile, GetAppPreDir());
            strcat(s_dataFile, GD_DATA_APP);
            s_bDataExist = CheckFileIsExist(s_dataFile);
        }
    }
    if (!s_bDataExist) {
#ifdef NOAH_HOST_PORT
        CMessageWnd msg;
#else
        static CMessageWnd msg;
#endif
        QString text;
        text = QString("请到诺亚舟相关网站：<br>  www.noahedu.com  <br> 下载相关词典库！");
        msg.show(text);
        a.exec();
    } else {
        /* Vendor bug: the static window is destroyed after main, when libqte's
           own statics are gone: ~QIconViewItem reads a null pointer, and the
           program ends with SIGSEGV each time. */
#ifdef NOAH_HOST_PORT
        CClassListWnd w(0, "Catalog", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
#else
        static CClassListWnd w(0, "Catalog", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
#endif
        a.exec();
    }
    DestroyMp3();
    return 0;
}
