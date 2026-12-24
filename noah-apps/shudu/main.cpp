#include "sudokuwidget.h"

#include <qpe/qpeapplication.h>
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
    w.show();
    return app.exec();
}
