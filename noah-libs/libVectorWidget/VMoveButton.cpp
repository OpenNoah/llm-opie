#include "VMoveButton.h"

#include <qpixmap.h>
#include <qpainter.h>

VMoveButton::VMoveButton(QString normal, QString pressed, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_pressed(false), m_normalPix(0), m_pressedPix(0)
{
    m_normalPix = new QPixmap(normal);
    m_pressedPix = new QPixmap(pressed);
    setBackgroundMode(NoBackground);
    setFixedSize(m_normalPix->width(), m_normalPix->height());
}

VMoveButton::~VMoveButton()
{
    if (m_normalPix) {
        delete m_normalPix;
        m_normalPix = 0;
    }
    if (m_pressedPix) {
        delete m_pressedPix;
        m_pressedPix = 0;
    }
}

void VMoveButton::paintEvent(QPaintEvent *e)
{
    QRect r = e->rect();
    QPixmap buf(r.size());
    if (parentWidget())
        buf.fill(parentWidget(), mapToParent(QPoint(0, 0)));
    else
        buf.fill(Qt::white);
    QPainter p(&buf, this);
    p.translate(-r.x(), -r.y());
    if (!m_pressed)
        p.drawPixmap((width() - m_normalPix->width()) / 2, (height() - m_normalPix->height()) / 2, *m_normalPix);
    else
        p.drawPixmap((width() - m_pressedPix->width()) / 2, (height() - m_pressedPix->height()) / 2 + 3, *m_pressedPix);
    p.end();
    bitBlt(this, r.x(), r.y(), &buf);
}

void VMoveButton::mousePressEvent(QMouseEvent *)
{
    m_pressed = true;
    update();
}

void VMoveButton::mouseReleaseEvent(QMouseEvent *)
{
    emit clicked();
    m_pressed = false;
    update();
}
