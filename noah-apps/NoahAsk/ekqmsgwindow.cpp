// EKQMsgWindow (see ekqmsgwindow.h).
// RE: the vendor has one function more here, which sets m_time and is called by nobody. Its declaration in the header
// changes the order of operands in MainWindow::ChangeUI and SelectPkg::ListAllPackage, so it is left out.

#include "ekqmsgwindow.h"
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qpe/qpeapplication.h>

QString nk2_qembed_findData(const char *name);

EKQMsgWindow::EKQMsgWindow(QString text, int time, QWidget *parent)
    : QDialog(parent, 0, TRUE, WStyle_Customize)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2,
                (QApplication::desktop()->height() - height()) / 2, width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    QHBoxLayout *layout = new QHBoxLayout(this);
    QLabel *label = new QLabel(text, this);
    QPixmap background(nk2_qembed_findData("POPUP_BG.png"));
    if (!background.isNull()) {
        setBackgroundPixmap(background);
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(background);
    }
    label->installEventFilter(this);
    layout->addWidget(label);
    label->setAlignment(AlignCenter);
    m_time = time;
    m_timer = 0;
    QPalette pal(label->palette());
    pal.setColor(QColorGroup::Foreground, white);
    label->setPalette(pal);
}

void EKQMsgWindow::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timer) {
        killTimers();
        accept();
    } else
        QObject::timerEvent(e);
}

void EKQMsgWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_RESIZE
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    m_timer = startTimer(m_time);
    QDialog::showEvent(e);
}

bool EKQMsgWindow::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::MouseButtonPress) {
        killTimers();
        accept();
        return true;
    }
    return QObject::eventFilter(o, e);
}
