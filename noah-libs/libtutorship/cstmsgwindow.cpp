// CSTMsgWindow: a message that goes away after some time or a click (libtutorship.so).
#include "cstmsgwindow.h"

#include <qapplication.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpeapplication.h>

#include "cmoviescreen.h"
#include "tutorship.h"

CSTIconMsgWindow::CSTIconMsgWindow(QWidget *parent, const char *name)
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
    icon = new QLabel(this);
    label = new QLabel(this);
    QPixmap back(nk2_qembed_findData("POPUP_BG.png"));
    if (!back.isNull()) {
        setBackgroundPixmap(back);
        icon->setBackgroundOrigin(ParentOrigin);
        icon->setBackgroundPixmap(back);
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(back);
    }
    icon->installEventFilter(this);
    label->installEventFilter(this);
    layout->addWidget(icon);
    layout->addWidget(label);
    icon->setAlignment(AlignCenter);
    label->setAlignment(AlignCenter);
    QPalette p(label->palette());
    p.setColor(QColorGroup::Foreground, white);
    label->setPalette(p);
}

CSTGifMsgWindow::CSTGifMsgWindow(QString file, QString text, QWidget *parent, const char *name)
    : QDialog(parent, name, true, WStyle_Customize)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2, (QApplication::desktop()->height() - height()) / 2,
                width(), height());
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    QVBoxLayout *layout = new QVBoxLayout(this);
    QHBox *box = new QHBox(this);
    layout->addWidget(box);
    CMovieScreen *movie = new CMovieScreen(file, box);
    QLabel *label = new QLabel(box);
    QPixmap back(nk2_qembed_findData("POPUP_BG.png"));
    if (!back.isNull()) {
        setBackgroundPixmap(back);
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(back);
        movie->setBackgroundOrigin(ParentOrigin);
        movie->setBackgroundPixmap(back);
    }
    movie->setFixedWidth(75);
    label->setText(text);
    label->setAlignment(AlignLeft | AlignVCenter);
    movie->installEventFilter(this);
    label->installEventFilter(this);
    QPalette p(label->palette());
    p.setColor(QColorGroup::Foreground, white);
    label->setPalette(p);
}

void CSTMsgWindow::setInterval(int ms)
{
    interval = ms;
}

CSTMsgWindow::CSTMsgWindow(QString text, int ms, QWidget *parent)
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
    QPalette p(label->palette());
    p.setColor(QColorGroup::Foreground, white);
    label->setPalette(p);
    if (!back.isNull()) {
        setBackgroundPixmap(back);
        label->setBackgroundOrigin(ParentOrigin);
        label->setBackgroundPixmap(back);
    }
    label->installEventFilter(this);
    layout->addWidget(label);
    label->setAlignment(AlignCenter);
    interval = ms;
    timer = 0;
}

void CSTIconMsgWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_RESIZE
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    startTimer(2000);
    QWidget::showEvent(e);
}

void CSTIconMsgWindow::setIcon(QString file)
{
    QPixmap pm(file);
    if (!pm.isNull()) {
        icon->setFixedWidth(60);
        icon->setPixmap(pm);
    } else
        icon->setFixedWidth(0);
}

bool CSTIconMsgWindow::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::MouseButtonPress) {
        killTimers();
        accept();
        return true;
    }
    return QObject::eventFilter(o, e);
}

bool CSTGifMsgWindow::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::MouseButtonPress) {
        killTimers();
        accept();
        return true;
    }
    return QObject::eventFilter(o, e);
}

bool CSTMsgWindow::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::MouseButtonPress) {
        killTimers();
        accept();
        return true;
    }
    return QObject::eventFilter(o, e);
}

void CSTMsgWindow::showEvent(QShowEvent *e)
{
#ifndef NOAH_HOST_RESIZE
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#endif
    timer = startTimer(interval);
    QWidget::showEvent(e);
}

void CSTIconMsgWindow::setMsg(QString text)
{
    label->setText(text);
    icon->setFixedWidth(0);
}

void CSTMsgWindow::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == timer) {
        killTimers();
        accept();
    } else
        QObject::timerEvent(e);
}

void CSTGifMsgWindow::showEvent(QShowEvent *e)
{
    startTimer(2000);
    QWidget::showEvent(e);
}

void CSTIconMsgWindow::timerEvent(QTimerEvent *)
{
    killTimers();
    accept();
}

void CSTGifMsgWindow::timerEvent(QTimerEvent *)
{
    killTimers();
    accept();
}
