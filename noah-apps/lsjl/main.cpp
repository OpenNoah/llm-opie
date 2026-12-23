/*
 * main.cpp: 回顾 (lsjl), the words looked up last in the dictionaries.
 *
 * Reconstructed from the vendor binary.
 */
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "hrmainwindow.h"
#include "hrglobal.h"
#include "nmcommonwidget.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    int ret = 0;
    if (HRInit() == TRUE) {
        unsigned short num = 0;
        a.setDefaultCodec(QTextCodec::codecForName("gbk"));
        HRGetWordNum(&num);
        if (num != 0) {
            HRMainWindow w(0, "History", Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
            w.showMaximized();
            ret = a.exec();
        } else {
            NMMessageDialog::information(0, QObject::tr("No history word!"), 800, 192, 56);
            ret = a.exec();
        }
    }
    HRUnInit();
    return ret;
}
