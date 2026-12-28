#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "imageviewer.h"
#include "photowidget.h"

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          // libqpe: Return is the device's OK key
#endif

/* photo [FILE] */
int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    QPEApplication app(argc, argv);
    QTranslator nmui(qApp);
    if (nmui.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        app.installTranslator(&nmui);
    QTranslator translator(0);
    translator.load("photo_zh_CN.qm", QPEApplication::qpeDir() += QString("i18n/zh_CN"));
    app.installTranslator(&translator);
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    app.setDefaultCodec(codec);
    QPEApplication::grabKeyboard();
    if (argc == 2) {
        ImageViewer w;
        QString path = QTextCodec::codecForName("gbk")->toUnicode(argv[1]);
        QString key = QString::null;
        w.showMaximized();
        w.setOpenFilePath(path, key);
        return app.exec();
    } else {
        QString dir = QString::null;
        dir = QTextCodec::codecForName("gbk")->toUnicode("/mnt/UsrDisk/娱乐/我的相册");
        dir = dir.stripWhiteSpace();
        PhotoWidget w(dir);
        app.setMainWidget(&w);
        w.show();
        return app.exec();
    }
}
