#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <string.h>
#include "vlesson.h"

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("gb2312"));
    QTranslator captureWord(0);
    captureWord.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    app.installTranslator(&captureWord);
    QTranslator lesson(0);
    lesson.load("VLesson.qm", QPEApplication::qpeDir() += "i18n/zh_CN/");
    app.installTranslator(&lesson);
    static char *file = "/mnt/UsrDisk/参考人教七上_1.1正数和负数.avx";
    char *fileName = 0;
    if (argc == 1)
        fileName = file;
    else if (argc >= 2) {
        fileName = argv[1];
        if (strstr(fileName, "-qws"))
            fileName = file;
    }
    VLesson w(fileName);
    app.setMainWidget(&w);
    w.showMaximized();
    return app.exec();
}
