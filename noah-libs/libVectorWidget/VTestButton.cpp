#include "VTestButton.h"

#include <qpainter.h>
#include <qpen.h>
#include <qpalette.h>

VTestButton::VTestButton(QRect *r, QColor color, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f), m_color(0, 0, 0), m_text(0)
{
    m_flags = 0;
    m_color = color;
    setBackgroundColor(m_color);
    setFixedSize(r->width(), r->height());
}

VTestButton::~VTestButton()
{
}

void VTestButton::paintEvent(QPaintEvent *)
{
    QRect r(4, 4, width() - 6, height());
    QPainter p(this);
    p.begin(this);      // vendor: the painter is active already
    QPalette pal = palette();
    QColorGroup cg = pal.active();
    QColor color = cg.text();
    QPen pen(color);
    p.setPen(pen);
    p.drawText(r, m_flags, m_text);
    p.end();
}

void VTestButton::setText(QString text)
{
    m_text = text;
    update();
}

void VTestButton::setAlignmentFlags(int flags)
{
    m_flags = flags;
}
