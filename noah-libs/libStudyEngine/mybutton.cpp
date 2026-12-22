/*
 * mybutton.cpp: see mybutton.h. Reconstructed from the vendor library
 * (NP1501, g++ 4.1.2).
 */
#include <qpainter.h>
#include "mybutton.h"

/* Vendor quirk: normal and down may be null strings, disabled may not. */
MyButton::MyButton(const QString &normal, const QString &down, const QString &disabled,
                   QWidget *parent, const char *name)
    : QButton(parent, name)
{
    setFocusPolicy(NoFocus);
    setBackgroundOrigin(ParentOrigin);
    setFixedSize(19, 19);
    if (down == QString::null)
        m_down = QImage();
    else
        m_down = QImage(down);
    if (normal == QString::null)
        m_normal = QImage();
    else
        m_normal = QImage(normal);
    m_disabled = QImage(disabled);
}

void MyButton::drawButton(QPainter *p)
{
    if (isEnabled()) {
        if (isDown()) {
            if (!m_down.isNull())
                p->drawImage(0, 0, m_down);
            else
                QButton::drawButton(p);
        } else {
            if (!m_normal.isNull())
                p->drawImage(0, 0, m_normal);
            else
                QButton::drawButton(p);
        }
    } else {
        p->drawImage(0, 0, m_disabled);
    }
}
