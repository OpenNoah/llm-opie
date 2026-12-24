/*
 * policy.cpp: opens the data file and the first window.
 *
 * Reconstructed from the vendor binary.
 */
#include <qmessagebox.h>
#include <qpe/qpeapplication.h>
#include "listwindow.h"
#include "readbin.h"
#include "policy.h"

QString OPIEDIR = "";
QString ICONPATH = "";
QString DATAPATH = "";

/* Sets the paths when the program starts. */
static class PathInit
{
public:
    PathInit()
    {
        OPIEDIR = QPEApplication::qpeDir();
        ICONPATH = OPIEDIR + "/pics/np1000/xzgl/";
        DATAPATH = OPIEDIR + "data/xzgl.bin";
    }
} s_pathInit;

void write_policy(QPEApplication &a)
{
    CReadBin bin(DATAPATH);
    if (bin.error() != 0) {
        QMessageBox::warning(0, QObject::tr("错误信息"), CReadBin::ErrMsg(bin.error()), QObject::tr("确定"));
        return;
    }
    CListWindow w(&bin, 0, 0, 0, TRUE);
    a.setMainWidget(&w);
    w.showMaximized();
    a.exec();
}
