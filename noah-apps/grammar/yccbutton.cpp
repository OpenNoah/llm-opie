// yccButton (see yccbutton.h).

#include "yccbutton.h"
#include <iostream>
#include <qpainter.h>
#include <qtextcodec.h>

yccButton::yccButton(QPixmap &normal, QPixmap &pressed, QString text, QWidget *parent, const char *name)
    : QPushButton(parent, name), m_normal(normal), m_pressed(pressed), m_disabled(normal)
{
    m_codec = QTextCodec::codecForName("GBK");
    m_text = m_codec->toUnicode(text);
    setPixmap(m_normal);
    setFocusPolicy(NoFocus);
}

yccButton::yccButton(QPixmap &normal, QPixmap &pressed, QPixmap &disabled, QString text, QWidget *parent, const char *name)
    : QPushButton(parent, name), m_normal(normal), m_pressed(pressed), m_disabled(disabled)
{
    m_codec = QTextCodec::codecForName("GBK");
    m_text = m_codec->toUnicode(text);
    setPixmap(m_normal);
    setFocusPolicy(NoFocus);
}

yccButton::~yccButton()
{
}

void yccButton::drawButton(QPainter *p)
{
    QPixmap back(size());
    back.fill(parentWidget(), x(), y());
    p->drawPixmap(QPoint(0, 0), back);
    QPixmap *pix;
    if (isEnabled()) {
        if (isDown())
            pix = &m_pressed;
        else
            pix = &m_normal;
    } else {
        pix = &m_disabled;
    }
    int px = (width() - pix->width()) / 2;
    int py = (height() - pix->height()) / 2;
    if (pix)
        p->drawPixmap(px, py, *pix);
    if (m_text != QString::null) {
        if (isEnabled())
            p->setPen(colorGroup().foreground());
        else
            p->setPen(gray);
        p->drawText(0, 0, width(), height(), AlignCenter, m_text);
    }
    QButton::drawButton(p);
}

void yccButton::setAnotherPixmap(QPixmap &normal, QPixmap &pressed)
{
    m_normal = normal;
    m_pressed = pressed;
}
