#include "sudokuwidget.h"

#include <qpe/qpeapplication.h>
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qtextcodec.h>
#include "libpassword.h"

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("gbk"));
    if (!judgePassword(GamePassword, 0))
        return 0;
    SudokuWidget w;
    app.setMainWidget(&w);
    NOAH_STAGE(320, 240)
    NOAH_VIEW_SCALED(&w)
    w.show();
    return app.exec();
}
