// TVMsgWnd (see tvmsgwnd.h): vendor object 12.

#include "tvmsgwnd.h"
#include "tvpublic.h"
#include <qpe/qpeapplication.h>
#include <qlayout.h>
#include <qlabel.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

void TVMsgWnd::setInterval(int msec)
{
    m_interval = msec;
}

void TVMsgWnd::timerEvent(QTimerEvent *e)
{
    if (e->timerId() == m_timerId) {
        killTimers();
        accept();
    } else
        QObject::timerEvent(e);
}

TVMsgWnd::~TVMsgWnd()
{
    delete m_layout;
    m_layout = 0;
    delete m_label;
    m_label = 0;
}

TVMsgWnd::TVMsgWnd(QString text, int msec, QWidget *parent)
    : NMQDialog(parent, 0, TRUE, WStyle_Customize, FALSE)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    resize(192, 56);
    setGeometry((QApplication::desktop()->width() - width()) / 2,
                (QApplication::desktop()->height() - height()) / 2, width(), height());
    m_layout = new QHBoxLayout(this, 0, -1, 0);
    m_label = new QLabel(text, this, 0, 0);
    QPixmap bg = tvLoadPixmap(QString("POPUP_BG"));
    if (!bg.isNull()) {
        setBackgroundPixmap(bg);
        m_label->setBackgroundOrigin(QWidget::ParentOrigin);
        m_label->setBackgroundPixmap(bg);
    }
    m_label->installEventFilter(this);
    m_layout->addWidget(m_label, 0, 0);
    m_label->setAlignment(AlignCenter);
    m_interval = msec;
    m_timerId = 0;
    QPalette pal = m_label->palette();
    pal.setColor(QColorGroup::Foreground, Qt::white);
    m_label->setPalette(pal);
}

void TVMsgWnd::showEvent(QShowEvent *e)
{
    int x = (QApplication::desktop()->width() - width()) / 2;
    setGeometry(x, y(), width(), height());
#ifdef NOAH_HOST_RESIZE
    move(noahPopupPos(parentWidget(), 64, 92));
#endif
    m_timerId = startTimer(m_interval);
    QWidget::showEvent(e);
}

// A key press or a mouse press on the text closes the popup.
bool TVMsgWnd::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress || e->type() == QEvent::MouseButtonPress) {
        killTimers();
        accept();
        return TRUE;
    }
    return QObject::eventFilter(o, e);
}

void TVMsgWnd::showWindow(QString text, int msec, QWidget *parent)
{
    TVMsgWnd w(text, msec, parent);
    w.exec(FALSE);
}
