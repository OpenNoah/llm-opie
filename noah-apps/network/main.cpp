#include "networkwidget.h"

#include <qpe/qpeapplication.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    system("killall -9 noah_wifi_auto_connect > /dev/null 2>&1");
    QPEApplication app(argc, argv);
    NetworkWidget *w = new NetworkWidget("hello");
    app.setMainWidget(w);
    return app.exec();
}
