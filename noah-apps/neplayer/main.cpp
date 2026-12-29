/*
 * main.cpp: neplayer, the vendor's animation player for .nwf movies.
 *
 *   neplayer FILE [OFFSET LENGTH TYPE]
 *
 * The movie is LENGTH bytes at OFFSET of FILE, or all of FILE.
 */
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <qtranslator.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "nflashplay.h"

unsigned char aucFileName[256];
unsigned long dwFileOffset;
unsigned long dwFileLen;
unsigned long dwVntPlayType = 2;

int main(int argc, char **argv)
{
    /* vendor: a name of 256 bytes or more is written past the end */
    memset(aucFileName, 0, 256);
#ifndef __mips__
    if (argc > 1 && strlen(argv[1]) >= 256)
        return 0;
#endif
    if (argc < 5) {
        if (argv[1])
            memcpy(aucFileName, argv[1], strlen(argv[1]));
    } else {
        if (argv[1])
            memcpy(aucFileName, argv[1], strlen(argv[1]));
        if (argv[2])
            dwFileOffset = atoi(argv[2]);
        if (argv[3])
            dwFileLen = atoi(argv[3]);
        if (argv[4])
            dwVntPlayType = atoi(argv[4]);
    }
    if (!fopen((char *)aucFileName, "rb"))      /* vendor: never closed */
        return 0;

    QPEApplication a(argc, argv);
    QTranslator t(0, 0);
    QTranslator capture(0, 0);
    t.load(QString("Neplayer_zh_CH.qm"), (QPEApplication::qpeDir() += QString("i18n/")) + QTextCodec::locale());
    if (capture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm"))
        a.installTranslator(&capture);
    a.installTranslator(&t);

    NFlashPlay w;
    w.showMaximized();
    w.playLesson(aucFileName, dwFileOffset, dwFileLen, dwVntPlayType);
    a.grabKeyboard();
    return a.exec();
}
