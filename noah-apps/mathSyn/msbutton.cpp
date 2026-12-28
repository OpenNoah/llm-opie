#include "msbutton.h"
#include <qpainter.h>
#include <qpen.h>
#include <qpixmap.h>
#include <iostream>

MSButton::MSButton(QWidget *parent, const char *name)
    : NMPushButton(parent, name, 0)
{
    m_bShowFocus = false;
    if (parent) {
        setBackgroundColor(parent->backgroundColor());
        setBackgroundOrigin(ParentOrigin);
    }
}

MSButton::MSButton(const QString &text, QWidget *parent, const char *name)
    : NMPushButton(text, parent, name, 0)
{
    m_bShowFocus = false;
    if (parent) {
        setBackgroundColor(parent->backgroundColor());
        setBackgroundOrigin(ParentOrigin);
    }
}

MSButton::~MSButton()
{
}

void MSButton::drawButton(QPainter *p)
{
    if (!p)
        return;
    QSize sz = size();
    if (parentWidget()) {
        QPixmap pm(sz);
        pm.fill(parentWidget(), x(), y());
        p->drawPixmap(QPoint(0, 0), pm);
    }
    NMPushButton::drawButton(p);
}

void MSButton::mousePressEvent(QMouseEvent *e)
{
    if (m_bShowFocus)
        setFocus();
    NMPushButton::mousePressEvent(e);
}

void MSButton::focusInEvent(QFocusEvent *e)
{
    if (m_bShowFocus) {
        if (hasFocus())
            paintFocus();
    } else {
        NMPushButton::focusInEvent(e);
    }
}

void MSButton::paintEvent(QPaintEvent *e)
{
    NMPushButton::paintEvent(e);
    if (m_bShowFocus && hasFocus())
        paintFocus();
}

void MSButton::paintFocus()
{
    QPainter p(this);
    p.setPen(QPen(Qt::yellow, 2));
    p.drawRect(0, 0, width(), height());
}
