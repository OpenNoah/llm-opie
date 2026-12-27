// MyButton (see mybutton.h).

#include <qpainter.h>
#include <qobjectlist.h>        // not needed; with it the compiler makes the same code as the vendor's
#include "mybutton.h"

#define ML_PIC_PATH  "/opt/QtPalmtop/pics/np1000/MultiLearning/"

MyButton::MyButton(const QString &normal, const QString &pressed, const QString &disabled,
                   QWidget *parent, const char *name)
    : QButton(parent, name)
{
    setFocusPolicy(NoFocus);
    setBackgroundOrigin(ParentOrigin);
    if (pressed == QString::null)
        m_pressed = QImage();
    else
        m_pressed = QImage(ML_PIC_PATH + pressed);
    if (normal == QString::null)
        m_normal = QImage();
    else
        m_normal = QImage(ML_PIC_PATH + normal);
    m_disabled = QImage(ML_PIC_PATH + disabled);
}

void MyButton::drawButton(QPainter *p)
{
    if (!isEnabled()) {
        p->drawImage(0, 2, m_disabled);
    } else if (isDown()) {
        if (!m_pressed.isNull())
            p->drawImage(0, 2, m_pressed);
        else
            QButton::drawButton(p);
    } else {
        if (!m_normal.isNull())
            p->drawImage(0, 2, m_normal);
        else
            QButton::drawButton(p);
    }
}
