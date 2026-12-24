// bin/dms, 数学画板 (DMS V1.00): main(). Without arguments the start window; with a file
// the drawing window of libdms (*.dms) or the publisher list (*.mtb).
//
//   dms                  start window
//   dms FILE             open FILE
//   dms X FILE           open FILE, first MainWindow argument true
//   dms FILE N X         open FILE.dms at record N
//
// Reconstructed from bin/dms.

#include <qpe/qpeapplication.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include <stdio.h>
#include "mainwindow.h"
#ifdef NOAH_HOST_PORT
#include <qmessagebox.h>
#include "dmsgiacfunction.h"
#endif
#include "DMVMainWindow.h"
#include "DMVShowPublisher.h"
#include <iostream>     // vendor: not used

extern int globalScreenWidth;
extern int globalScreenHeight;
extern int globalScreenFlag;

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("GBK"));

    QTranslator *translator = new QTranslator(qApp);
    QString path = QPEApplication::qpeDir() + "i18n/" + QTextCodec::locale() + "/libnmui.qm";
    printf("i18n path = %s\n", path.latin1());
    if (translator->load(path))
        app.installTranslator(translator);
    else
        delete translator;

    QString fileName = "";
    QWidget *desktop = QApplication::desktop();
    if (desktop) {
        globalScreenWidth = desktop->width();
        globalScreenHeight = desktop->height();
        if (globalScreenWidth == 480)
            globalScreenFlag = 1;
        else
            globalScreenFlag = 0;
    }

    bool flag = false;
    int record = 0;
    if (argc == 2) {
        fileName = argv[1];
    } else if (argc == 3) {
        fileName = argv[2];
        flag = true;
    } else if (argc == 4) {
        fileName = argv[1];
        record = QString(argv[2]).toInt();
    }
    printf("argc = %d, filename = %s\n", argc, fileName.latin1());

#ifdef NOAH_HOST_PORT
    // Without it lines and curves would silently be wrong.
    if (!DMSGiacFunction::loadso())
        QMessageBox::warning(0, QObject::tr("提示"), QObject::tr("没有安装计算库(Giac),\n公式、函数和曲线不能使用。"));
#endif

    if (fileName == "") {
        DMVMainWindow *w = new DMVMainWindow(0, "mainWindow");
        if (w) {
            app.setMainWidget(w);
            w->showMaximized();
            int ret = app.exec();
            delete w;
            return ret;
        }
        return -1;
    } else if (argc == 2 && fileName.right(4) == ".mtb") {
        DMVShowPublisher *w = new DMVShowPublisher(fileName, 0, "publisher");
        if (w) {
            app.setMainWidget(w);
            w->showMaximized();
            int ret = app.exec();
            delete w;
            return ret;
        }
        return -1;
    } else if (argc == 4 && fileName.right(4) == ".dms") {
        MainWindow *w = new MainWindow(record, fileName);
        if (w) {
            app.setMainWidget(w);
            w->showMaximized();
            w->createFunBtn();
            if (fileName != "")
                w->startTimer(20);
            int ret = app.exec();
            delete w;
            return ret;
        }
        return -1;
    } else {
        MainWindow *w = new MainWindow(flag, fileName);
        if (w) {
            app.setMainWidget(w);
            w->showMaximized();
            w->createFunBtn();
            if (fileName != "")
                w->startTimer(20);
            int ret = app.exec();
            delete w;
            return ret;
        }
        return -1;
    }
}
