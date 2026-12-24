// The way of a point while another one runs along its line.

#include <iostream>     // vendor: not used
#include "dmsnames.h"
#include "dmscolortable.h"

#include <qpainter.h>

#include "dmscanvas.h"
#include "dmsglobals.h"
#include "dmsonpoint.h"
#include "dmspoint.h"
#include "dmstrace.h"
#include "dmshostinit.h"

DMSTrace::DMSTrace(QCanvas *canvas)
    : QCanvasPolygon(canvas), DMSBaseAttribute(canvas)
{
    m_360 = 0;
    m_364 = 0;
    m_368 = QPointArray(36);
}

DMSTrace::~DMSTrace()
{
}

void DMSTrace::ComputePoint()
{
    int interval = m_360->m_48;
    m_360->m_48 = 10;
    for (int i = 0; i < 36; i++) {
        m_360->drawMoveCartoon();
        if (m_pCanvas)
            m_pCanvas->update();
        m_368.setPoint(i, dmsPix(m_364->m_368), dmsPix(m_364->m_376));
    }
    setPoints(m_368);
    m_360->m_48 = interval;
    qDebug("--------------0000000-------");
}

// Vendor: asks for y of the first point, but for x of the second.
void DMSTrace::draw(QPainter &p)
{
    for (int i = 1; i < 36; i++) {
        if (m_368.point(i - 1).y() >= -10 && m_368.point(i - 1).y() <= gDrawHeight + 10 && m_368.point(i).x() >= -10
            && m_368.point(i).x() <= gDrawWidth + 10)
            p.drawLine(m_368.point(i - 1), m_368.point(i));
    }
    qDebug("--------------DMSTrace::draw() 0000111-------");
}

void DMSTrace::save(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::save(s);
}

void DMSTrace::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::load(s);
    if (dmsShown())
        show();
}

void DMSTrace::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSTrace::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
}

void DMSTrace::setRelatePoint(DMSONPoint *moving, DMSPoint *point)
{
    m_360 = moving;
    m_364 = point;
    ComputePoint();
}
