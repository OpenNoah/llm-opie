#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include "mainlistwindow.h"
#ifdef NOAH_HOST_PORT
#include "flashwindow.h"
#else
#include "player.h"
#endif

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          // libqpe: Return is the device's OK key
#endif

/* flash [FILE [OFFSET LENGTH [KEYFILE]]] */
int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    QPEApplication app(argc, argv);
    QTranslator nmui(qApp);
    if (nmui.load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        app.installTranslator(&nmui);
    QTranslator translator(0);
    translator.load("Flash_zh_CH.qm", QPEApplication::qpeDir() += QString("i18n/zh_CN"));
    app.installTranslator(&translator);
    QPEApplication::grabKeyboard();
    if (argc == 1) {
        MainListWindow w;
        app.setMainWidget(&w);
        w.show();
        return app.exec();
    }
    for (int i = 0; i < argc; i++)
        printf("argv[%d] =  %s\n", i, argv[i]);
    if (argc < 4) {
        Player *player = new Player(argv[1], 0, 0, 0);
        app.setMainWidget(player);
        player->show();
    } else {
        unsigned int offset = atoi(argv[2]);
        unsigned int length = atoi(argv[3]);
        if (argc == 4) {
            Player *player = new Player(argv[1], offset, length, 0);
            app.setMainWidget(player);
            player->show();
        } else {
            printf("-------- %s, %d-------- \n", __PRETTY_FUNCTION__, 65);
            Player *player = new Player(argv[1], offset, length, argv[4]);
            app.setMainWidget(player);
            player->show();
        }
    }
    return app.exec();
}
