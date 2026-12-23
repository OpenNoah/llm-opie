#include "vlcolorlabel.h"

#include "vlcolordialog.h"

#include <qpainter.h>
#include <qevent.h>
#include <qrect.h>

vlColorLabel::vlColorLabel(QColor color, QWidget *parent, char *name)
    : QLabel(parent, name, 0)
{
    m_color = color;
    setBackgroundColor(m_color);      /* §9c-resolved — the swatch's bg = the colour */
    setAlignment(Qt::AlignCenter);    /* §9c-resolved — 36 = AlignCenter (literal) */
}

vlColorLabel::~vlColorLabel()
{
}

QColor vlColorLabel::getColor()
{
    m_color = backgroundColor();
    return m_color;
}

void vlColorLabel::paintEvent(QPaintEvent* e)
{
    QFrame::paintEvent(e);    /* §9c-resolved — the base extend-call FIRST */
    QPainter p;
    p.begin(this);
    p.setPen(Qt::black);      /* §9c-resolved — the border colour = Qt::black */
    QRect r = rect();
    /* the vendor's machine: w = [this+84]-[this+76]+1, h = [this+88]-
     * [this+80]+1 = crect's corner reads — the INLINED public width()/
     * height() accessors (Qt 2.3.10: width() = x2-x1+1, height() =
     * y2-y1+1 — the corners x1/y1/x2/y2 are PRIVATE, qrect.h:130-133,
     * so the vendor's source used the public accessors — inlined to the
     * raw corner reads ✓). */
    p.drawRect(0, 0, r.width(), r.height());
    p.end();
}

void vlColorLabel::mouseReleaseEvent(QMouseEvent* e)
{
    vlColorDialog dlg(backgroundColor(), this, 0);   /* one copy, into the by-value parameter */
    connect(&dlg, SIGNAL(selected (const QColor &)), this, SLOT(drawNewColor(const QColor &)));
    dlg.exec();
    QWidget::mouseReleaseEvent(e);
}

void vlColorLabel::drawNewColor(const QColor &color)
{
    m_color = color;
    setBackgroundColor(m_color);
    emit retrnColor(m_color);
}

