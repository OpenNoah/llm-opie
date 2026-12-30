/*
 * main.cpp: 智能背单词 (recite), the word trainer.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#ifdef NOAH_HOST_PORT
#include <string.h>
#include <qmessagebox.h>
#endif
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "wmmainwidget.h"
#include "wmglobal.h"
#include "nmcommonwidget.h"
#ifdef NOAH_HOST_PORT
#include "wmwordrecite.h"
#include "wmreviewlist.h"
#include "wmhistorylist.h"

/* The np1501's launchers start the program as wmstudy, wmreview, wmhistory or wmwordlib, once links to it. This
   version of the program (np1380) does not look at its name; here each name opens its window, as the icons of
   WMMainWidget do. *known: name is one of the four; returns 0 if its list is empty,
   which it tells. */
static QWidget *startWindow(const char *path, bool *known)
{
    const char *name = strrchr(path, '/') ? strrchr(path, '/') + 1 : path;
    QWidget *w = 0;
    *known = TRUE;
    if (strcmp(name, "wmstudy") == 0) {
        g_WM_ptGlobalVar->mode = WM_STUDY;
        w = new WMWordRecite;
        w->setName("recite-wmstudy");
    } else if (strcmp(name, "wmreview") == 0) {
        g_WM_ptGlobalVar->mode = WM_LIST;
        if (GetReviewCount() == 0) {
            QMessageBox::information(0, "", QObject::tr("Review list is empty!"), QObject::tr("Ok"));
            return 0;
        }
        w = new WMReviewList;
        w->setName("recite-wmreview");
    } else if (strcmp(name, "wmhistory") == 0) {
        g_WM_ptGlobalVar->mode = WM_LIST;
        if (GetHistoryCount() == 0) {
            QMessageBox::information(0, "", QObject::tr("History list is empty!"), QObject::tr("Ok"));
            return 0;
        }
        w = new WMHistoryList;
        w->setName("recite-wmhistory");
    } else if (strcmp(name, "wmwordlib") == 0) {
        unsigned short num = 0;
        g_WM_ptGlobalVar->mode = WM_WORDLIB;
        WBGetWordNum(WB_DICT_ENGLISH, &num);
        if (num == 0) {
            QMessageBox::information(0, "", QObject::tr("New word is empty!"), QObject::tr("Ok"));
            return 0;
        }
        w = new WMWordRecite;
        w->setName("recite-wmwordlib");
    } else {
        *known = FALSE;
    }
    return w;
}
#endif

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    if (WM_Init() == 1) {
#ifdef NOAH_HOST_PORT
        bool known;
        QWidget *start = startWindow(argv[0], &known);
        if (known) {
            int r = 0;
            if (start) {
                a.setMainWidget(start);
                start->showMaximized();
                r = a.exec();
                delete start;
            }
            WM_UnInit();
            return r;
        }
#endif
        WMMainWidget w;
        a.setMainWidget(&w);
        w.showMaximized();
        int ret = a.exec();
        WM_UnInit();
        return ret;
    }
    WM_PRINT("初始化失败!");
    NMMessageDialog::information(0, QObject::tr("Init fail!"), 800, 192, 56);
#ifdef NOAH_HOST_PORT
    return 1;                       /* the vendor waits here without a window */
#endif
    return a.exec();
}
