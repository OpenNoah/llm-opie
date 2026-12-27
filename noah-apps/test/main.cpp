// The factory test of the device. np1501/notes/60-system-programs.md
#include <stdlib.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "mainwidget.h"

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv, QApplication::GuiClient);
    app.setDefaultCodec(QTextCodec::codecForName("Gbk"));
    MainWidget widget(0, 0, 0, true);
    app.setMainWidget(&widget);
    widget.show();
    QPEApplication::grabKeyboard();
    app.exec();
    QPEApplication::ungrabKeyboard();
    system("reboot");           // RE: always, when the test is left
    return 0;
}
