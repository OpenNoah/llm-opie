// grammar (语法大全): the translator of the word window, then the packages.

#include <qpe/qpeapplication.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include <stdio.h>
#include "readpublic.h"
#include "hbbookselector.h"

int main(int argc, char **argv)
{
    printf("argc == %d\n", argc);
    QPEApplication app(argc, argv);
    QTranslator translator(0, 0);
    translator.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm",
                    QString::null, QString::null, QString::null);
    app.installTranslator(&translator);
    app.setDefaultCodec(QTextCodec::codecForName("GB18030", 0));
    printf("argc == %d\n", argc);
    HBBookSelector w(0, argv[1]);
    app.setMainWidget(&w);
    return app.exec();
}
