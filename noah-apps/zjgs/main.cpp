/*
 * main.cpp: zjgs (造句高手).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "zjgsglobal.h"
#include "zjgsselectstorage.h"

QString g_ZJGS_Opie(getenv("OPIEDIR"));
QString g_ZJGS_Opie_Pic_Path = g_ZJGS_Opie + QString("/pics/np1000/zjgs/");
QString g_ZJGS_Opie_Data_Path = g_ZJGS_Opie + QString("/data/zjgs/");
bool g_ZJGS_bQueryFlag;
bool g_bCanTTSSpeak;

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    NOAH_STAGE(320, 240)
    a.setDefaultCodec(QTextCodec::codecForName("gb2312"));
    QTranslator translator(0);
    translator.load(g_ZJGS_Opie + QString("/i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm");
    a.installTranslator(&translator);
    if (argc == 2 && strcmp(argv[1], "-DQ") == 0) {
        qDebug("zfalcon*************Query!\n");
        g_ZJGS_bQueryFlag = TRUE;
        return a.exec();
    }
    g_ZJGS_bQueryFlag = FALSE;
    ZJGSSelectStorage *w = new ZJGSSelectStorage(0, "select1");
    if (!w) {
        printf("Construction Failed!~~~\n");
    } else {
        a.setMainWidget(w);
        w->showMaximized();
    }
    return a.exec();
}
