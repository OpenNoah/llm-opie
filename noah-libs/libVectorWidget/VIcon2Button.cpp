#include "VIcon2Button.h"

#include <qpixmap.h>
#include <qpainter.h>

VIcon2Button::VIcon2Button(QString normal, QString pressed, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_pressed(false), m_normalPix(0), m_pressedPix(0)
{
    m_normalPix = new QPixmap(normal);
    m_pressedPix = new QPixmap(pressed);
    setBackgroundMode(NoBackground);
    setFixedSize(m_normalPix->width(), m_normalPix->height());
}

VIcon2Button::~VIcon2Button()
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

void VIcon2Button::paintEvent(QPaintEvent *e)
{
    QRect r = e->rect();
    QPixmap buf(r.size());
    if (parentWidget())
        buf.fill(parentWidget(), mapToParent(QPoint(0, 0)));
    else
        buf.fill(Qt::white);
    QPainter p(&buf);
    p.translate(-r.x(), -r.y());
    QPixmap *pix;
    if (!m_pressed)
        pix = m_normalPix;
    else
        pix = m_pressedPix;
    if (pix)
        p.drawPixmap((width() - pix->width()) / 2, (height() - pix->height()) / 2, *pix);
    p.end();
    bitBlt(this, r.x(), r.y(), &buf);
}

void VIcon2Button::mousePressEvent(QMouseEvent *)
{
    m_pressed = true;
    update();
}

void VIcon2Button::mouseReleaseEvent(QMouseEvent *)
{
    m_pressed = false;
    update();
    emit clicked();
}
