// gameplatform, sfc_gameplatform: the lists of games for the 8 bit and for the 16 bit players
#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include "libpassword.h"
#include "nmgames.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif

#ifndef __mips__
#define sprintf(buf, ...) snprintf(buf, sizeof(buf), __VA_ARGS__)       // vendor bug: long names
#endif

const char *u_home;
const char *sd_home;

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          // libqpe: Return is the device's OK key
#endif

int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    QPEApplication app(argc, argv);
    QTextCodec *codec = app.defaultCodec();
    app.setDefaultCodec(QTextCodec::codecForName("gb2312"));
    if (!judgePassword(GamePassword, 0))
        return 0;
    app.setDefaultCodec(codec);
#ifdef SFC_GAMES
    u_home = getenv("SFC_U_HOME");
    if (!u_home)
        u_home = "/mnt/UsrDisk/";
    sd_home = getenv("SFC_SD_HOME");
    if (!sd_home)
        sd_home = "/mnt/mmc/";
#ifndef NOAH_HOST_PORT
    char command[1024];
    sprintf(command, "mkdir %s/%s  %s/%s -p ", u_home, GAMES_DIR, sd_home, GAMES_DIR);
    system(command);
#endif
#else
    u_home = getenv("ZSNES_U_HOME");
    if (!u_home)
        u_home = "/mnt/UsrDisk/";
    sd_home = getenv("ZSNES_SD_HOME");
    if (!sd_home)
        sd_home = "/mnt/mmc/";
#ifndef NOAH_HOST_PORT
    system(" mkdir -p /mnt/UsrDisk/" GAMES_DIR " ");
#endif
#endif
#ifdef NOAH_HOST_PORT
    noahMakeDirs(QTextCodec::codecForName("gbk")->toUnicode("/mnt/UsrDisk/" GAMES_DIR));
#endif
    QTranslator nmui(0);
    nmui.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm");
    app.installTranslator(&nmui);
    NMGames w(0, 0, 0, Qt::WType_TopLevel);
    app.setMainWidget(&w);
    w.show();
    return app.exec();
}
