#include "sudokuwidget.h"

#include <qpe/qpeapplication.h>
#include <qtextcodec.h>

extern "C" int judgePassword(int, int);     // libpassword: 0 if the user may not play

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("gbk"));
    if (!judgePassword(1, 0))
        return 0;
    SudokuWidget w;
    app.setMainWidget(&w);
    w.show();
    return app.exec();
}
