#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <libpassword.h>
#include "NK2Remark.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gb2312"));
    if (!judgePassword(UserPassword, 0))
        return 0;
    NK2Remark w;
    if (!w.dataBaseisOK()) {
        qApp->quit();
        return 0;
    }
    w.setCaption(QObject::tr("备忘记事"));
    a.setMainWidget(&w);
    w.setFixedSize(320, 214);
    w.showMaximized();
    return a.exec();
}
