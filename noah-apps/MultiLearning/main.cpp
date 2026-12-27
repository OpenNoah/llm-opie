#include <qtextcodec.h>
#include <qtranslator.h>
#include <qpe/qpeapplication.h>
#include "hbbookselector.h"

QString MlInfo("/opt/QtPalmtop/Settings/MultiLearning.conf");

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    QTranslator translator(0);
    translator.load(QString("./explorer_") + QTextCodec::locale() + ".qm");
    a.installTranslator(&translator);
    QTranslator *trans = new QTranslator(qApp);
    if (trans->load(QPEApplication::qpeDir() + QString("i18n/") + QTextCodec::locale() + "/libnmui.qm"))
        a.installTranslator(trans);
    else
        delete trans;
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));
    HBBookSelector *w = new HBBookSelector(0, "MLearn");
    a.showMainWidget(w);
    return a.exec();
}
