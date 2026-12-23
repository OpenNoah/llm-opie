/*
 * main.cpp: 用户词典 (userdic) start-up: opens the user's dictionary, then the
 * main window; without any words it first asks whether to add one.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include "udmainwindow.h"
#include "usrengine.h"

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
    a.setDefaultCodec(QTextCodec::codecForName("gbk"));

    QString path;
    path = QString("%1%2").arg(QString(getenv("OPIEDIR"))).arg(QString("/Settings/userdict.bin"));
    char file[1024];
    memset(file, 0, sizeof(file));
    strcpy(file, QTextCodec::codecForName("gbk")->fromUnicode(path).data());
    if (Usr_EngineInit(file) != 0)
        return 0;
    if (Usr_GetWordCount() == 0) {
        UDMainWindow *w = new UDMainWindow(0, "WordList", 0, TRUE);
        w->hide();
        a.setMainWidget(w);
        QMessageBox *box = new QMessageBox(QObject::tr("information"), QObject::tr(" add word?"),
                                           QMessageBox::Warning,
                                           QMessageBox::Yes | QMessageBox::Default,
                                           QMessageBox::No | QMessageBox::Escape, 0, 0, 0, TRUE);
        if (box->exec() == QMessageBox::Yes) {
            w->show();
            w->createAddWnd();
            delete box;
            return a.exec();
        }
        Usr_EngineUninit();
        delete w;
        delete box;
        return 0;
    }
    UDMainWindow w(0, "WordList", 0, TRUE);
    a.setMainWidget(&w);
    w.show();
    return a.exec();
}
