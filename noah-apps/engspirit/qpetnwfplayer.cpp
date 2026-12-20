/*
 * qpetnwfplayer.cpp: QPetNwfPlayer (vendor TU 0x633fb0..0x634724).
 * Function order follows the vendor's addresses.
 */
#include <stdio.h>
#include <string.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <qpe/applnk.h>
#include <qpe/global.h>

#include "qpetnwfplayer.h"

void QPetNwfPlayer::PlayNwf(const char *file)
{
    QString name = QTextCodec::codecForName("GBK")->toUnicode(file);
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString cmd = QString("%1######%2######%3######%4######%5")
                          .arg(lnk.exec()).arg(name).arg(0).arg(0).arg(2);
        Global::xxExecute(cmd);
    }
}

void QPetNwfPlayer::Play(const char *file)
{
    if (file == NULL || *file == 0) {
        puts("Error QPetNwfPlayer::Play(NULL)");
    } else {
        printf("Play Nwf: %s\n", file);
        if (*file == '/') {
            PlayNwf(file);
        } else {
            char path[256];
            strcpy(path, "/mnt/UsrDisk/学习/宠物创世纪/nwf/");
            strcat(path, file);
            PlayNwf(path);
        }
    }
}
