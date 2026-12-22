/*
 * main.cpp: idiomdic (成语大辞典), the idiom dictionary: the translators,
 * the idiom engine over data/idiom.bin, the 诺亚词霸（汉） extension
 * dictionary and the start window. Started with -EXT (by the dictionary
 * query service) it shows no window; IDIOMEXTMSG opens the entry window for
 * the queried entry.
 *
 * Reconstructed from the vendor binary.
 */
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "idiomglobal.h"
#include "idiomengine.h"
#include "mainwindow.h"
#include "extmsg.h"

bool g_CHS_bQueryFlag;

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv, QPEApplication::GuiClient);
    a.setDefaultCodec(QTextCodec::codecForName("gb2312"));

    QTranslator tApp(0, 0);
    tApp.load(QString("idiomdic.qm"), QString("."));
    a.installTranslator(&tApp);
    QTranslator tCapture(0, 0);
    tCapture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    a.installTranslator(&tCapture);
    QTranslator tStudy(0, 0);
    tStudy.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libStudyEngine.so.qm");
    a.installTranslator(&tStudy);

    IDIOMEXTMSG ext(0, 0);
    QString opieDir = getenv("OPIEDIR");
    QString file = opieDir + "/data/" + "idiom.bin";
    IdiomInit(file.ascii());
    CBInit("/mnt/UsrDisk/辞典/诺亚词霸/诺亚词霸（汉）.bin");
    int ret;
    if (argc == 2 && strcmp(argv[1], "-EXT") == 0) {
        puts("X iaohf*************Query!");     /* (vendor) */
        g_CHS_bQueryFlag = TRUE;
        ret = a.exec();
    } else {
        g_CHS_bQueryFlag = FALSE;
        IdiomMainWindow w(0, "Initial", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
        a.setMainWidget(&w);
        w.show();
        ret = a.exec();
    }
    IdiomUnInit();
    CBUnInit();
    return ret;
}
