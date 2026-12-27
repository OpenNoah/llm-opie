// NK2PlayWnd (see nk2playwnd.h). Vendor object 9 (0x437600..0x438e20).

#include "nk2playwnd.h"
#include "nk2common.h"

#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qtextcodec.h>
#include <qpeapplication.h>
#include <applnk.h>
#include <global.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void NK2PlayWnd::play()
{
#ifdef _WIN32   // no fork()
    const QCString start = QString::number(m_start).latin1();
    const QCString end = QString::number(m_end).latin1();
    const char *args[] = { "neplayer", m_file.latin1(), start, end, "0", 0 };
    const int pid = noah_spawn("neplayer", (char *const *)args);
    if (pid > 0)
        waitpid(pid, 0, 0);
    else
        printf("Error: Open player failed\n");
    return;
#else
    if (fork() != 0) {
        wait(0);
        return;
    }
    if (execlp("neplayer", "neplayer", m_file.latin1(), QString::number(m_start).latin1(),
               QString::number(m_end).latin1(), QString::number(0).latin1(), (char *)0) == -1)
        printf("Error: Open player failed\n");
    exit(1);
#endif
}

void NK2PlayWnd::timerEvent(QTimerEvent *)
{
    killTimers();
    play();
    accept();
}

NK2PlayWnd::NK2PlayWnd(const QString &file, unsigned long start, unsigned long end,
                       QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize), m_file(file)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    setFixedSize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2,
                (QApplication::desktop()->height() - height()) / 2,
                width(), height());
    QHBoxLayout *layout = new QHBoxLayout(this, 0);
    QLabel *label = new QLabel(tr("Opening player..."), this);
    QPixmap bg = nk2Pixmap("bg_popup_small");
    if (!bg.isNull()) {
        setBackgroundPixmap(bg);
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(bg);
    }
    label->setAlignment(AlignCenter);
    label->installEventFilter(this);
    layout->addWidget(label);
    m_start = start;
    m_end = end;
    startTimer(0);
}

// The player through the launcher, with the arguments in its "######" format.
void NK2PlayWnd::play(const char *file, unsigned long start, unsigned long end,
                      QWidget *, const char *)
{
    Global::hideInputMethod();
    AppLnk lnk(QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop");
    if (lnk.isValid()) {
        Global::terminate(&lnk);
        QString args = QString("%1######%2######%3######%4######%5")
            .arg(lnk.exec())
            .arg(QTextCodec::codecForName("gbk")->toUnicode(file))
            .arg(start).arg(end).arg(0);
        Global::xxExecute(args);
    } else {
        char buf[500];
        memset(buf, 0, 500);
        sprintf(buf, "neplayer######%s######%ld######%ld######%d", file, start, end, 0);
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(buf));
    }
}
