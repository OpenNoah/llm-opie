// STCPlayerWindow: starts the player for a course in a pack (libtutorship.so).
#include "stcplayerwindow.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qtextcodec.h>

#include <applnk.h>
#include <global.h>
#include <qpeapplication.h>

#include "cstmsgwindow.h"
#include "tutorship.h"

STCPlayerWindow::STCPlayerWindow(QString f, int o, int s, QWidget *parent, const char *name)
    : QDialog(parent, name, true, WStyle_Customize)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2, (QApplication::desktop()->height() - height()) / 2,
                width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    QHBoxLayout *layout = new QHBoxLayout(this);
    QLabel *label = new QLabel(tr("正在打开播放器..."), this);
    label->setAlignment(AlignCenter);
    QPixmap back(nk2_qembed_findData("POPUP_BG.png"));
    if (!back.isNull()) {
        setBackgroundPixmap(back);
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(back);
    }
    label->installEventFilter(this);
    layout->addWidget(label);
    file = f;
    offset = o;
    size = s;
}

void STCPlayerWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_RESIZE
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    QWidget::showEvent(e);
    startTimer(0);
}

void STCPlayerWindow::timerEvent(QTimerEvent *)
{
    killTimers();
    play();
    accept();
}

void STCPlayerWindow::play()
{
#ifndef NOAH_HOST_PORT           // help() and the like start it instead
    if (fork() == 0) {
        if (execlp("neplayer", "neplayer", file.latin1(), QString::number(offset).latin1(), QString::number(size).latin1(),
                   QString::number(0).latin1(), NULL) == -1) {
            CSTMsgWindow w(tr("调用播放器播放课件失败"), 2000);
            w.exec();
        }
        exit(1);
    } else
        wait(NULL);
#endif
}

void STCPlayerWindow::play(const char *file, int offset, int size, QWidget *, const char *)
{
    Global::hideInputMethod();
#ifdef NOAH_HOST_PORT           // also without the desktop
    noahLaunch("neplayer", QTextCodec::codecForName("gbk")->toUnicode(file), QString("%1 %2 0").arg(offset).arg(size));
    return;
#endif
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString s = QString("%1######%2######%3######%4######%5").arg(lnk.exec())
            .arg(QTextCodec::codecForName("gbk")->toUnicode(file)).arg(offset).arg(size).arg(0);
        Global::xxExecute(s);
    } else {
        char buf[500];
        memset(buf, 0, 500);
        sprintf(buf, "neplayer######%s######%d######%d######%d", file, offset, size, 0);
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(buf));
    }
}
