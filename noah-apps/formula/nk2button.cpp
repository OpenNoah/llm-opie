// A button with two pictures and a text. Reconstructed from the vendor's binary.
#include <iostream>
#include <qpainter.h>
#include <qtextcodec.h>
#include "nk2button.h"

NK2Button::NK2Button(QPixmap &normal, QPixmap &pressed, QString text, QWidget *parent, const char *name)
    : QPushButton(parent, name), m_normal(normal), m_pressed(pressed)
{
    m_normal = normal;
    m_pressed = pressed;
    m_codec = QTextCodec::codecForName("GBK");
    m_text = m_codec->toUnicode(text.latin1());
    setPixmap(m_normal);
    setFocusPolicy(NoFocus);
}

NK2Button::~NK2Button()
{
}

void NK2Button::drawButton(QPainter *p)
{
    if (pixmap()->isNull()) {
        QPushButton::drawButton(p);
        if (m_text != QString::null)
            p->drawText(0, 0, width(), height(), AlignCenter, m_text);
    } else {
        QPixmap bg(size());
        bg.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), bg);
        p->drawPixmap((width() - pixmap()->width()) / 2, (height() - pixmap()->height()) / 2, *pixmap());
        if (m_text != QString::null)
            p->drawText(0, 0, width(), height(), AlignCenter, m_text);
        QButton::drawButton(p);
    }
}

void NK2Button::mousePressEvent(QMouseEvent *)
{
    setPixmap(m_pressed);
}

void NK2Button::mouseReleaseEvent(QMouseEvent *)
{
    setPixmap(m_normal);
    emit clicked();
}
