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
#include <qpe/noahrootfs.h>  /* NOAH_PATH_C: host builds */
#include <qpe/noahstage.h>   /* NOAH_STAGE: host builds */
#ifdef NOAH_HOST_RESIZE
#include "../../noah-libs/libnflash_nor_ctrl/flash.h"
#endif

unsigned char aucFileName[256];
unsigned long dwFileOffset;
unsigned long dwFileLen;
unsigned long dwVntPlayType = 2;

int main(int argc, char **argv)
{
    /* vendor: a name of 256 bytes or more is written past the end */
#ifdef NOAH_HOST_PORT
    if (argc > 1 && strlen(argv[1]) > 255)
        return 0;
#endif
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
    if (!fopen(NOAH_PATH_C((char *)aucFileName), "rb"))      /* vendor: never closed */
        return 0;

    QPEApplication a(argc, argv);
    QTranslator t(0, 0);
    QTranslator capture(0, 0);
    t.load(QString("Neplayer_zh_CH.qm"), (QPEApplication::qpeDir() += QString("i18n/")) + QTextCodec::locale());
    if (capture.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libCaptureWord.so.qm"))
        a.installTranslator(&capture);
    a.installTranslator(&t);

#ifdef NOAH_HOST_RESIZE
    NOAH_STAGE(NOAH_FLASH_W, NOAH_FLASH_H)
#endif
    NFlashPlay w;
    NOAH_VIEW_SCALED(&w)
    w.showMaximized();
    w.playLesson(aucFileName, dwFileOffset, dwFileLen, dwVntPlayType);
    a.grabKeyboard();
    return a.exec();
}
