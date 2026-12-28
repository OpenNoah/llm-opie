// NK2_PlayWindow (see nk2playwindow.h).

#include "nk2playwindow.h"
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include "ekqmsgwindow.h"

QString nk2_qembed_findData(const char *name);

// Vendor: sprintf(), a long path runs over the buffer
#ifdef __mips__
#define PLAY_COMMAND(buffer, ...) sprintf(buffer, __VA_ARGS__)
#else
#define PLAY_COMMAND(buffer, ...) snprintf(buffer, sizeof(buffer), __VA_ARGS__)
#endif

NK2_PlayWindow::NK2_PlayWindow(const QString &path, long offset, long size, QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2,
                (QApplication::desktop()->height() - height()) / 2, width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    QHBoxLayout *layout = new QHBoxLayout(this);
    m_label = new QLabel(tr("正在启动播放器"), this);
    m_label->setAlignment(AlignCenter);
    QPixmap background(nk2_qembed_findData("POPUP_BG.png"));
    if (!background.isNull()) {
        setBackgroundPixmap(background);
        m_label->setBackgroundOrigin(ParentOrigin);
        m_label->setBackgroundPixmap(background);
    }
    m_label->installEventFilter(this);
    layout->addWidget(m_label);
    m_path = path;
    m_size = size;
    m_offset = offset;
}

void NK2_PlayWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_RESIZE
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    QDialog::showEvent(e);
    startTimer(0);
}

void NK2_PlayWindow::timerEvent(QTimerEvent *)
{
    killTimers();
    play();
    accept();
}

void NK2_PlayWindow::play()
{
#ifndef NOAH_HOST_PORT           // help() and the like start it instead
    if (fork() == 0) {
        char offset[100];
        char size[100];
        memset(offset, 0, sizeof(offset));
        memset(size, 0, sizeof(size));
        sprintf(offset, "%ld", m_offset);
        sprintf(size, "%ld", m_size);
        printf("play:%s,%s,%s\n", m_path.latin1(), offset, size);
        if (execlp("neplayer", "neplayer", m_path.latin1(), offset, size, "0", (char *)0) == -1) {
            EKQMsgWindow w(tr("启动播放器失败"), 2000);
            w.exec();
        }
        exit(1);
    }
    wait(0);
#endif
}

void NK2_PlayWindow::play(const char *path, int offset, int size, QWidget *, const char *)
{
    Global::hideInputMethod();
#ifdef NOAH_HOST_PORT           // also without the desktop
    noahLaunch("neplayer", QTextCodec::codecForName("gbk")->toUnicode(path), QString("%1 %2 0").arg(offset).arg(size));
    return;
#endif
    AppLnk player(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
        if (player.isValid()) {
            Global::terminate(&player);
            QString command = QString("%1######%2######%3######%4######%5")
                                  .arg(player.exec())
                                  .arg(QTextCodec::codecForName("gbk")->toUnicode(path))
                                  .arg(offset)
                                  .arg(size)
                                  .arg(0);
            Global::xxExecute(command);
        } else {
            char command[500];
            memset(command, 0, sizeof(command));
            PLAY_COMMAND(command, "neplayer######%s######%d######%d######%d", path, offset, size, 0);
            Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(command));
        }
}
