#include "reghelpwindow.h"
#include "noone.h"
#include "readzip.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qfile.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qtextcodec.h>

static const char HELP_FILE[] = "/help.nwo";

RegCHelpWindow::RegCHelpWindow(CReadZip *zip, QWidget *parent, const char *name)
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
    if (QFile::exists(REG_ICONPATH + "POPUP_BG.png")) {
        setBackgroundPixmap(QPixmap(REG_ICONPATH + "POPUP_BG.png"));
        m_label->setBackgroundOrigin(ParentOrigin);
        m_label->setBackgroundPixmap(*backgroundPixmap());
    }
    m_label->installEventFilter(this);
    layout->addWidget(m_label);
    m_zip = zip;
    m_offset = 0;
    m_size = 0;
}

/* name is not used, nor is parent. */
void RegCHelpWindow::help(CReadZip *zip, QWidget *parent, const char *name)
{
    Global::hideInputMethod();
    int offset, size;
    if (zip->search_file(HELP_FILE, &offset, &size)) {
        printf("file not found\n");
        return;
    }
#ifdef NOAH_HOST_PORT           // also without the desktop
    noahLaunch("neplayer", QTextCodec::codecForName("gbk")->toUnicode(zip->zipFileName()), QString("%1 %2 0").arg(offset).arg(size));
    return;
#endif
    AppLnk player(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (player.isValid()) {
        Global::terminate(&player);
        QString cmd = QString("%1######%2######%3######%4######%5").arg(player.exec())
            .arg(QTextCodec::codecForName("gbk")->toUnicode(zip->zipFileName())).arg(offset).arg(size).arg(0);
        Global::xxExecute(cmd);
    } else {
        char cmd[500];
        memset(cmd, 0, sizeof(cmd));
        sprintf(cmd, "neplayer######%s######%d######%d######%d", zip->zipFileName(), offset, size, 0);
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(cmd));
    }
}

void RegCHelpWindow::timerEvent(QTimerEvent *)
{
    killTimers();
    play();
    accept();
}

void RegCHelpWindow::play()
{
    if (m_zip->search_file(HELP_FILE, &m_offset, &m_size)) {
        m_label->setText(tr("未发现演示文件"));
        m_label->updateGeometry();
        m_label->repaint();
        for (int i = 0; i < 40; i++)
            usleep(100);
        return;
    }
#ifndef NOAH_HOST_PORT           // help() is what the window calls
    if (fork() == 0) {
        int ret = execlp("neplayer", "neplayer", m_zip->zipFileName(), QString::number(m_offset).latin1(),
            QString::number(m_size).latin1(), QString::number(0).latin1(), (char *)0);
        if (ret == -1)
            QMessageBox::information(0, tr("错误"), tr("打开播放器失败"), tr("确定"));
        exit(1);
    }
    wait(0);
#endif
}

void RegCHelpWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_RESIZE
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    QDialog::showEvent(e);
    startTimer(0);
}
