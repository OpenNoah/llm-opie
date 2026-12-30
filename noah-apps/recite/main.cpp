/*
 * main.cpp: 智能背单词 (recite), the word trainer.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "wmmainwidget.h"
#include "wmglobal.h"
#include "nmcommonwidget.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    if (WM_Init() == 1) {
        WMMainWidget w;
        a.setMainWidget(&w);
        w.showMaximized();
        int ret = a.exec();
        WM_UnInit();
        return ret;
    }
    WM_PRINT("初始化失败!");
    NMMessageDialog::information(0, QObject::tr("Init fail!"), 800, 192, 56);
    return a.exec();
}
