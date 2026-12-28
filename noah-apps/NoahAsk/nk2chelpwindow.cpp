// NK2CHelpWindow (see nk2chelpwindow.h).

#include "nk2chelpwindow.h"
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
#include "readzip.h"

QString nk2_qembed_findData(const char *name);

#define HELP_FILM "/help.nwo"

// Vendor: sprintf(), a long path runs over the buffer
#ifdef __mips__
#define HELP_COMMAND(buffer, ...) sprintf(buffer, __VA_ARGS__)
#else
#define HELP_COMMAND(buffer, ...) snprintf(buffer, sizeof(buffer), __VA_ARGS__)
#endif

NK2CHelpWindow::NK2CHelpWindow(const QString &path, QWidget *parent, const char *name)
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
    m_label = new QLabel(tr("正在打开演示文件..."), this);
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
    m_size = 0;
    m_offset = 0;
}

void NK2CHelpWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_RESIZE
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    QDialog::showEvent(e);
    startTimer(0);
}

void NK2CHelpWindow::timerEvent(QTimerEvent *)
{
    killTimers();
    play();
    accept();
}

void NK2CHelpWindow::play()
{
    CReadZip zip(m_path.latin1());
    if (zip.init()) {
        
        if (zip.search_file(HELP_FILM, &m_offset, &m_size) != 0) {
            m_label->setText(tr("未发现演示文件"));
            m_label->updateGeometry();
            m_label->repaint(0, 0, m_label->width(), m_label->height());
            for (int i = 0; i < 40; i++)
                usleep(100);
            return;
        }
    } else {
        m_label->setText(tr("试题包存在问题"));
        m_label->updateGeometry();
        for (int i = 0; i < 20; i++) {
            m_label->repaint(0, 0, m_label->width(), m_label->height());
            usleep(100);
        }
        return;
    }
#ifndef NOAH_HOST_PORT           // help() and the like start it instead
    if (fork() == 0) {
        int r = execlp("neplayer", "neplayer", m_path.latin1(), QString::number(m_offset).latin1(),
                       QString::number(m_size).latin1(), QString::number(0).latin1(), (char *)0);
        if (r == -1) {
            EKQMsgWindow w(tr("打开播放器失败"), 2000);
            w.exec();
        }
        exit(1);
    }
    wait(0);
#endif
}

void NK2CHelpWindow::help(const char *path, QWidget *parent, const char *)
{
    Global::hideInputMethod();
    int offset, size;
    CReadZip zip(path);
    if (zip.init()) {
        
        if (zip.search_file(HELP_FILM, &offset, &size) != 0) {
            puts("file not found");
            return;
        }
    } else {
        puts("invalid package");
        return;
    }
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
            HELP_COMMAND(command, "neplayer######%s######%d######%d######%d", path, offset, size, 0);
            Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(command));
        }
}
