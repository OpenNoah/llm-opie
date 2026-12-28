// CMsgWindow: a message that goes away after some time or a click (libqview.so).
#include "cmsgwindow.h"

#include <qapplication.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpeapplication.h>

#include "qview.h"

CMsgWindow::CMsgWindow(QString text, int ms, QWidget *parent)
    : QDialog(parent, 0, true, WStyle_Customize)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2, (QApplication::desktop()->height() - height()) / 2,
                width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    QHBoxLayout *layout = new QHBoxLayout(this);
    QLabel *label = new QLabel(text, this);
    QPixmap back(nk2_qembed_findData("POPUP_BG.png"));
    if (!back.isNull()) {
        setBackgroundPixmap(back);
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(back);
    }
    QPalette p(label->palette());
    p.setColor(QColorGroup::Foreground, white);
    label->setPalette(p);
    label->installEventFilter(this);
    layout->addWidget(label);
    label->setAlignment(AlignCenter);
    interval = ms;
    timer = 0;
}

void CMsgWindow::setInterval(int ms)
{
    interval = ms;
}

void CMsgWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_RESIZE
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    timer = startTimer(interval);
    QWidget::showEvent(e);
}

void CMsgWindow::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == timer) {
        killTimers();
        accept();
    } else
        QObject::timerEvent(e);
}

bool CMsgWindow::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::MouseButtonPress) {
        killTimers();
        accept();
        return true;
    }
    return QObject::eventFilter(o, e);
}
