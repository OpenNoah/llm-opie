/*
 * main.cpp: program entry (vendor 0x61e010; the TU after BalanceWnd's, with no
 * static initialiser of its own).
 *
 * The petData file decides the first window: if it is missing (first run) and
 * the intro movie exists, the movie plays full screen and its destructor opens
 * T_start_win (auto_start = true); otherwise T_start_win opens directly.
 * T_empty_win is a black full-screen backdrop behind every window.
 */
#include <iostream>     /* the vendor TU has the ios_base::Init static-init pair */
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <qpe/noahstage.h>   /* NOAH_VIEW_*: host builds */
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <qcstring.h>
#include <stdio.h>
#include <stdlib.h>

#include "sysset.h"
#include "startwin.h"
#include "pecommon.h"
#include <qpe/noahfileops.h>   /* empty on the device */

CaptureSysKey *Sg_co_key;

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));

    QCString dir("/mnt/UsrDisk/学习/宠物创世纪");
#ifdef NOAH_HOST_ROOTFS
    noahMakeDirs(QTextCodec::codecForName("gbk")->toUnicode(dir));
#else
    char cmd[500];
    sprintf(cmd, "test -d %s || mkdir -p %s", (const char *)dir, (const char *)dir);
    system(NOAH_SHELL_C( cmd ));
#endif

    FILE *fp;

    QPEApplication::grabKeyboard();
    Sg_co_key = new CaptureSysKey(&a, 0);

    NOAH_STAGE(640, 480)    /* the largest map */
    T_empty_win *empty_win = new T_empty_win();
    empty_win->show();

    if (!InitMp3())
        puts("\n**PET**  InitMp3() error !");

    QObject::connect(qApp, SIGNAL(lastWindowClosed()), qApp, SLOT(quit()));

    fp = fopen(NOAH_PATH_C( "/Settings/pe/petData" ), "r");
    if (fp == NULL) {
        fp = fopen(NOAH_PATH_C( "/mnt/UsrDisk/学习/宠物创世纪/head_movie.avi" ), "r");
#ifdef NOAH_HOST_PORT
        if (fp != NULL && !noah_mp4_available()) {     /* no libmplayer: as without the video */
            fclose(fp);
            fp = NULL;
        }
#endif
        if (fp == NULL)
            goto start;
        fclose(fp);
        T_head_movie *movie = new T_head_movie("/mnt/UsrDisk/学习/宠物创世纪/head_movie.avi", true);
        movie->showFullScreen();
    } else {
        fclose(fp);
start:
        T_start_win *start_win = new T_start_win();
        start_win->show();
    }
    return a.exec();
    /* Unreachable, and removed by the compiler, but it is why the vendor's
     * epilogue has the two-destination cleanup (return / fall through to the
     * implicit "return 0"). Which statement the vendor had here left no trace;
     * any non-empty statement gives the same code. */
    delete Sg_co_key;
}
