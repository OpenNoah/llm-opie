#include "servicesetting.h"

#include <qpe/qpeapplication.h>

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setFont(QFont(app.font().family(), 12, QFont::Normal));
    ServiceSetting w(0, "ServiceSetting");
    app.setMainWidget(&w);
    w.showMaximized();
    return app.exec();
}
