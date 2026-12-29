#include "nk2pub.h"
#include "rtxsystemhint.h"

#include <qpalette.h>

#include "noahrtx.h"

int ls_msgHandle[10];        // those that are shown, one above the other

RTXSystemHint::RTXSystemHint(QString text, QWidget *parent)
    : QLabel(text, parent, 0, WStyle_Customize),
      m_text(text)
{
    m_no = -1;
    m_speed = 4;
    m_timer = 0;
    QPixmap pm = rtxLoadPixmap("systemmessage_bg");
    setBackgroundPixmap(pm);
    setFixedSize(pm.width(), pm.height());
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, Qt::white);
    setPalette(pal);
    setAlignment(AlignCenter);
    if (parentWidget()) {
        m_bottom = parentWidget()->height() - 26;
        m_x = (parentWidget()->width() - width()) / 2;
    } else {
        m_bottom = 240;
        m_x = (320u - width()) / 2;
    }
    for (int i = 0; i < 10; i++) {
        if (!ls_msgHandle[i]) {
            m_no = i;
#ifdef __mips__
            ls_msgHandle[i] = (int)this;
#else
            ls_msgHandle[i] = 1;        // a pointer does not fit; only 0 or not matters
#endif
            break;
        }
    }
    if (m_no != -1)
        m_height = (m_no + 1) * height();
    else
        m_height = height();
}

void RTXSystemHint::startShow()
{
    show();
    if (!m_timer) {
        m_timer = new QTimer(this);
        connect(m_timer, SIGNAL(timeout()), this, SLOT(procMove()));
    } else {
        m_timer->stop();
    }
    m_direction = 1;
    move(m_x, m_bottom);
    m_y = m_bottom;
    m_timer->start(200);
}

void RTXSystemHint::startHide()
{
    if (!m_timer) {
        m_timer = new QTimer(this);
        connect(m_timer, SIGNAL(timeout()), this, SLOT(procMove()));
    } else {
        m_timer->stop();
    }
    m_direction = -1;
    m_timer->start(100);
}

void RTXSystemHint::procMove()
{
    int y = this->y() - m_direction * m_speed;
    if (m_bottom - y > m_height)
        y = m_bottom - m_height;
    move(x(), y);
    if (m_direction == 1) {
        if (m_bottom - this->y() >= m_height) {
            m_direction = 0;
            m_timer->stop();
            QTimer::singleShot(6000, this, SLOT(startHide()));
        }
    } else if (m_direction == -1) {
        if (m_bottom - this->y() <= 0)
            close();
    }
}

void RTXSystemHint::mouseReleaseEvent(QMouseEvent *e)
{
    QWidget::mouseReleaseEvent(e);
    if (m_direction > 0)
        move(m_x, m_bottom - m_height);
    else if (m_direction < 0)
        move(m_x, m_bottom);
    else
        startHide();
}

void RTXSystemHint::closeEvent(QCloseEvent *e)
{
    if (m_timer)
        m_timer->stop();
    if (m_no != -1)
        ls_msgHandle[m_no] = 0;
    QWidget::closeEvent(e);
    if (!parentWidget())
        delete this;
}

void RTXSystemHint::message(QString text, QWidget *parent)
{
    RTXSystemHint *hint = new RTXSystemHint(text, parent);
    hint->startShow();
}
