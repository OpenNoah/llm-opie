// NK2PushButton: a button made of three pictures.
//
// Reconstructed from bin/dms.

#include "nk2pushbutton.h"
#include <qpainter.h>
#include <qimage.h>
#include <iostream>     // vendor: not used

int m_iMargin = 0;

NK2PushButton::NK2PushButton(QPixmap &normal, QPixmap &pressed, QPixmap &on,
                             QWidget *parent, const char *name)
    : QLabel(parent, name), m_normal(normal), m_pressed(pressed), m_on(on)
{
    setLineWidth(0);
    setMidLineWidth(0);
    setIndent(0);
    setMargin(0);
    setAlignment(AlignLeft | AlignBottom);
    m_down = false;
    setPixmap(m_normal);
}

NK2PushButton::~NK2PushButton()
{
}

void NK2PushButton::drawContents(QPainter *p)
{
    if (!p)
        return;
    QPixmap *pm = pixmap();
    QSize sz = size();
    if (parentWidget()) {
        QPixmap back(sz);
        back.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), back);
    }
    if (pm && !pm->isNull()) {
        QImage img;
        img = *pm;
        img = img.smoothScale(sz.width() - m_iMargin * 2, sz.height() - m_iMargin * 2);
        p->setRasterOp(OrROP);
        p->drawImage(m_iMargin, m_iMargin, img);
    }
}

void NK2PushButton::mousePressEvent(QMouseEvent *)
{
    if (!m_down)
        setPixmap(m_pressed);
    update();
}

void NK2PushButton::mouseReleaseEvent(QMouseEvent *)
{
    if (!m_down) {
        setPixmap(m_normal);
        m_down = false;
    } else {
        setPixmap(m_on);
        m_down = true;
    }
    update();
    emit clicked();
}

void NK2PushButton::setDown(bool down)
{
    if (down) {
        setPixmap(m_on);
        m_down = true;
    } else {
        setPixmap(m_normal);
        m_down = false;
    }
    update();
}
