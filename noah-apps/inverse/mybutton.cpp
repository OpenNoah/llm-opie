#include <qpainter.h>
#include "global.h"
#include "mybutton.h"

MyButton::MyButton(const QString &normal, const QString &pressed, const QString &disabled, const QString &text,
                   QWidget *parent, const char *name)
    : QPushButton(parent, name)
{
    if (normal == QString::null)
        m_normal = QPixmap();
    else
        m_normal = QPixmap(g_pPath + PicPath + normal);
    if (pressed == QString::null)
        m_pressed = QPixmap();
    else
        m_pressed = QPixmap(g_pPath + PicPath + pressed);
    if (disabled == QString::null)
        m_disabled = QPixmap();
    else
        m_disabled = QPixmap(g_pPath + PicPath + disabled);
    m_text = text;
}

void MyButton::drawButton(QPainter *p)
{
    int w = width();
    int h = height();
    if (isEnabled()) {
        if (isDown()) {
            if (m_pressed.isNull()) {
                QPushButton::drawButton(p);
                return;
            }
            p->drawPixmap(0, 0, m_pressed);
        } else {
            if (m_normal.isNull()) {
                QPushButton::drawButton(p);
                return;
            }
            p->drawPixmap(0, 0, m_normal);
        }
        p->drawText(0, 0, w, h, AlignCenter, m_text);
        if (hasFocus())
            p->drawWinFocusRect(2, 2, w - 4, h - 4);
    } else {
        if (!m_disabled.isNull()) {
            p->drawPixmap(0, 0, m_disabled);
        } else {
            p->drawPixmap(0, 0, m_normal);
            p->setPen(Qt::gray);
            p->drawText(0, 0, w, h, AlignCenter, m_text);
        }
    }
}
