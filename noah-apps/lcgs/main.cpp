#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <libpassword.h>
#include "NK2Fina.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gb2312"));
    if (!judgePassword(UserPassword, 0))
        return 0;
    NK2Fina w;
    if (!w.dataBaseisOK()) {
        qApp->quit();
        return 0;
    }
    w.setCaption(QObject::tr("理财高手"));
    a.setMainWidget(&w);
    w.setFixedSize(320, 214);
    w.showMaximized();
    return a.exec();
}
