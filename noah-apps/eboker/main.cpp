#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include <libpassword.h>
#include "NK2BoKe.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gb2312"));
    QTranslator *translator = new QTranslator(qApp);
    if (translator->load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        a.installTranslator(translator);
    else
        delete translator;
    if (!judgePassword(UserPassword, 0))
        return 0;
    NK2BoKe w;
    if (!w.dataBaseisOK()) {
        qApp->quit();
        return 0;
    }
    w.setCaption(QObject::tr("诺亚博客"));
    a.setMainWidget(&w);
    w.setFixedSize(320, 214);
    w.showMaximized();
    return a.exec();
}
