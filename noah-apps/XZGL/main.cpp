/*
 * main.cpp: XZGL (写作攻略).
 *
 * Reconstructed from the vendor binary.
 */
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "policy.h"

QString PICSPATH = QPEApplication::qpeDir();

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("GBK"));
    write_policy(a);
    return 0;
}
