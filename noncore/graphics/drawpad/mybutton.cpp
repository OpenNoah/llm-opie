#include "mybutton.h"

#include "qembed.h"

#include <qpainter.h>

MyButton::MyButton(const QString& normal, const QString& pressed, const QString& disabled, const QString& text,
                   QWidget* parent, const char* name)
    : QPushButton(parent, name)
{
    setWFlags(WRepaintNoErase);
    if (normal == QString::null)
        m_normal = QPixmap();
    else
        m_normal.convertFromImage(qembed_findImage_utility(normal.latin1()));
    if (pressed == QString::null)
        m_pressed = QPixmap();
    else
        m_pressed.convertFromImage(qembed_findImage_utility(pressed.latin1()));
    if (disabled == QString::null)
        m_disabled = QPixmap();
    else
        m_disabled.convertFromImage(qembed_findImage_utility(disabled.latin1()));
    m_text = text;
}

void MyButton::drawButton(QPainter* p)
{
    int w = width();
    int h = height();
    if (isEnabled()) {
        if (isDown()) {
            if (!m_pressed.isNull()) {
                p->drawPixmap(0, 0, m_pressed);
                p->drawText(0, 0, w, h, AlignCenter, m_text);
                if (hasFocus())
                    p->drawWinFocusRect(2, 2, w - 4, h - 4);
                return;
            }
        } else {
            if (!m_normal.isNull()) {
                p->drawPixmap(0, 0, m_normal);
                p->drawText(0, 0, w, h, AlignCenter, m_text);
                if (hasFocus())
                    p->drawWinFocusRect(2, 2, w - 4, h - 4);
                return;
            }
        }
        QPushButton::drawButton(p);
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
