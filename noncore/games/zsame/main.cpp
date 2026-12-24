// np1501: the start of the program, by the vendor (Opie: a plug-in of the quick launcher)
#include "ZSameWidget.h"

#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include "libpassword.h"

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("gbk"));
    if (!judgePassword(GamePassword, 0))
        return 0;
    ZSameWidget game(0, 0, 0);
    app.setMainWidget(&game);
    game.show();
    return app.exec();
}
