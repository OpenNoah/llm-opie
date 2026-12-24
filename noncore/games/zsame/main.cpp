// np1501: the start of the program, by the vendor (Opie: a plug-in of the quick launcher)
#include "ZSameWidget.h"

#include <qpe/qpeapplication.h>
#include <qtextcodec.h>

extern "C" int judgePassword(int, int);     // libpassword: 0 if the user may not play

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("gbk"));
    if (!judgePassword(1, 0))
        return 0;
    ZSameWidget game(0, 0, 0);
    app.setMainWidget(&game);
    game.show();
    return app.exec();
}
