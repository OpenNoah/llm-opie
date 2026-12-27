/*
 * main.cpp: XZGL (写作攻略).
 *
 * Reconstructed from the vendor binary.
 */
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "policy.h"

QString PICSPATH = QPEApplication::qpeDir();

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          /* libqpe: Return is the device's OK key */
#endif
int main(int argc, char **argv)
{
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("GBK"));
    write_policy(a);
    return 0;
}
