#include "colorpanelbutton.h"

#include <qpainter.h>
#include <qbrush.h>
#include <qevent.h>

ColorPanelButton::ColorPanelButton(const QColor &color, int x, int y,
                                   QWidget *parent, const char *name,
                                   bool active)
    : QFrame(parent, name, WFlags(active), TRUE)
{
    m_color = color;
    setGeometry(x, y, 20, 20);
    setActive(false);
}

ColorPanelButton::~ColorPanelButton()
{
}

void ColorPanelButton::setActive(bool b)
{
    m_active = b;
    if (m_active)
        setFrameStyle(50);
    else
        setFrameStyle(0);
}

void ColorPanelButton::paintEvent(QPaintEvent* e)
{
    QFrame::paintEvent(e);    /* §9c-resolved — the base extend-call FIRST */
    QPainter p;
    p.begin(this);
    p.fillRect(2, 2, 18, 18, QBrush(m_color, Qt::SolidPattern));   /* temporary */
    p.setPen(Qt::black);      /* §9c-resolved — the border colour = Qt::black */
    p.drawRect(2, 2, 18, 18);
    p.end();
}

void ColorPanelButton::enterEvent(QEvent *)
{
    if (m_active)
        return;
    setFrameStyle(50);
}

void ColorPanelButton::leaveEvent(QEvent *)
{
    if (m_active)
        return;
    setFrameStyle(0);
}

void ColorPanelButton::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
}

void ColorPanelButton::mouseReleaseEvent(QMouseEvent *)
{
    emit selected(m_color);
}

