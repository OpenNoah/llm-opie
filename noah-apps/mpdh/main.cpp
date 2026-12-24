#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include <libpassword.h>
#include "NK2Card.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gb2312"));
    QTranslator *trans = new QTranslator(qApp);
    if (trans->load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        a.installTranslator(trans);
    else
        delete trans;
    if (!judgePassword(UserPassword, 0))
        return 0;
    NK2Card w;
    if (!w.dataBaseisOK()) {
        qApp->quit();
        return 0;
    }
    w.setCaption(QObject::tr("名片电话"));
    a.setMainWidget(&w);
    w.setFixedSize(320, 214);
    w.showMaximized();
    return a.exec();
}
