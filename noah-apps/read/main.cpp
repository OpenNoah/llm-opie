// read (英语阅读): the translator of the word window, then the packages.

#include <qpe/qpeapplication.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include "readpublic.h"
#include "hbbookselector.h"

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          // libqpe: Return is the device's OK key
#endif

int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    QPEApplication app(argc, argv);
    QTranslator translator(0, 0);
    translator.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm",
                    QString::null, QString::null, QString::null);
    app.installTranslator(&translator);
    app.setDefaultCodec(QTextCodec::codecForName("GB18030", 0));
    HBBookSelector w(0, 0);
    app.setMainWidget(&w);
    w.showMaximized();
    return app.exec();
}
