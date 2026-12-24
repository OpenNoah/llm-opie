#include <qpainter.h>
#include "global.h"
#include "mybutton.h"

MyButton::MyButton(const QString &normal, const QString &pressed, const QString &disabled,
                   QWidget *parent, const char *name, WFlags f)
    : QButton(parent, name, f)
{
    if (pressed == QString::null)
        m_pressed = QImage();
    else
        m_pressed = QImage(g_Path + PicPath + pressed);
    if (normal == QString::null)
        m_normal = QImage();
    else
        m_normal = QImage(g_Path + PicPath + normal);
    if (disabled == QString::null)
        m_disabled = QImage();
    else
        m_disabled = QImage(g_Path + PicPath + disabled);
}

void MyButton::drawButton(QPainter *p)
{
    if (isEnabled()) {
        if (isDown()) {
            if (m_pressed.isNull())
                QButton::drawButton(p);
            else
                p->drawImage(0, 0, m_pressed);
        } else {
            if (m_normal.isNull())
                QButton::drawButton(p);
            else
                p->drawImage(0, 0, m_normal);
        }
    } else {
        if (m_disabled.isNull())
            QButton::drawButton(p);
        else
            p->drawImage(0, 0, m_disabled);
    }
    p->drawText(0, 0, width(), height(), AlignCenter, text());
}
