/*
 * mybutton.cpp: MyButton, a picture button (see mybutton.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpainter.h>
#include "mybutton.h"

/* A missing normal or pressed picture falls back to QButton's drawing. */
void MyButton::drawButton(QPainter *p)
{
    if (isEnabled()) {
        if (isDown()) {
            if (m_down.isNull())
                QButton::drawButton(p);
            else
                p->drawImage(0, 1, m_down);
        } else {
            if (m_normal.isNull())
                QButton::drawButton(p);
            else
                p->drawImage(0, 1, m_normal);
        }
    } else {
        p->drawImage(0, 1, m_disabled);
    }
}

/* A null name gives a null picture (the disabled one is always loaded);
   the button is as wide as the disabled picture. */
MyButton::MyButton(const QString &normal, const QString &down, const QString &disabled,
                   QWidget *parent, const char *name)
    : QButton(parent, name, 0)
{
    setFocusPolicy(NoFocus);
    setBackgroundOrigin(ParentOrigin);
    if (down == QString::null)
        m_down = QImage();
    else
        m_down = QImage("/opt/QtPalmtop/pics/np1000/dict/" + down);
    if (normal == QString::null)
        m_normal = QImage();
    else
        m_normal = QImage("/opt/QtPalmtop/pics/np1000/dict/" + normal);
    m_disabled = QImage("/opt/QtPalmtop/pics/np1000/dict/" + disabled);
    setFixedWidth(m_disabled.width());
}
