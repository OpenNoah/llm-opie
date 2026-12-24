#include "vlcolorlabel.h"

#include "vlcolordialog.h"

#include <qpainter.h>
#include <qevent.h>
#include <qrect.h>

void vlColorLabel::setColor(QColor color)
{
    setBackgroundColor(color);
}

vlColorLabel::vlColorLabel(QColor color, QWidget *parent, char *name)
    : QLabel(parent, name, 0)
{
    m_color = color;
    setBackgroundColor(m_color);
    setAlignment(Qt::AlignCenter);
}

vlColorLabel::vlColorLabel(QWidget *parent, char *name)
    : QLabel(parent, name, 0)
{
    m_color = Qt::white;
    setBackgroundColor(m_color);
    setAlignment(Qt::AlignCenter);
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
    QFrame::paintEvent(e);
    QPainter p;
    p.begin(this);
    p.setPen(Qt::black);
    QRect r = rect();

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

