// The vector between two points, with an arrow head at its end.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmsvector.h"

#include "dmshostinit.h"

DMSVector::DMSVector(QCanvas *canvas)
    : DMSLine(canvas)
{
    m_496 = 0;
    DMSBaseAttribute::setDmsColor(s_colorVector);
}

DMSVector::~DMSVector()
{
}

void DMSVector::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(QBrush(dmsColor(), SolidPattern));
    QPointArray points(3);
    points.setPoint(0, dmsPix(m_432), dmsPix(m_440));
    points.setPoint(1, m_480, m_484);
    points.setPoint(2, m_488, m_492);
    // no arrow head on a very short vector
    if ((m_372->m_368 - m_368->m_368) * (m_372->m_368 - m_368->m_368)
            + (m_372->m_376 - m_368->m_376) * (m_372->m_376 - m_368->m_376) > 100)
        p.drawPolygon(points);
    DMSLine::draw(p);
    if (dmsTrace() && m_pTracePixmap) {
        QPainter painter;
        painter.begin(m_pTracePixmap->getTracePainter());
        QPen pen(dmsPen());
        pen.setColor(pen.color().light(150));
        pen.setWidth(1);
        painter.setPen(pen);
        painter.drawLine(m_480, m_484, dmsPix(m_432), dmsPix(m_440));
        painter.drawLine(m_488, m_492, dmsPix(m_432), dmsPix(m_440));
        painter.end();
    }
}

void DMSVector::ComputePoint()
{
    if (!AdjustExist())
        return;
    if (m_368) {
        m_416 = m_368->m_368;
        m_424 = m_368->m_376;
    }
    if (m_372) {
        m_432 = m_372->m_368;
        m_440 = m_372->m_376;
    }
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = m_416;
    line.y1 = m_424;
    line.x2 = m_432;
    line.y2 = m_440;
    tag_CDMSPOINT *p1 = new tag_CDMSPOINT;
    if (!p1)
        return;
    p1->x = 0;
    p1->y = 0;
    tag_CDMSPOINT *p2 = new tag_CDMSPOINT;
    if (!p2) {
        delete p1;
        return;
    }
    p2->x = 0;
    p2->y = 0;
    Linevector(line, p1, p2);
    m_480 = dmsPix(p1->x);
    m_484 = dmsPix(p1->y);
    m_488 = dmsPix(p2->x);
    m_492 = dmsPix(p2->y);
    delete p1;
    delete p2;
    if (dmsNameShown()) {
        QCanvasItem *name = dmsNameItem();
        if (name) {
            name->setX((m_368->m_368 + m_372->m_368) / 2);
            name->setY((m_368->m_376 + m_372->m_376) / 2);
        }
    }
}

// the coordinates, or length and angle
QString DMSVector::FormExpession0()
{
    double x1 = ScreenXtoX(m_416);
    double y1 = ScreenYtoY(m_424);
    double x2 = ScreenXtoX(m_432);
    double y2 = ScreenYtoY(m_440);
    QString exp("(");
    if (m_phandle->m_510) {
        tag_CDMSPOINT p1, p2;
        p1.x = x1;
        p1.y = y1;
        p2.x = x2;
        p2.y = y2;
        exp = exp + PointSavePos(VectorLength(p1, p2));
        exp = exp + "," + PointSavePos(VectorArg(p1, p2)) + ")";
    } else {
        exp = exp + PointSavePos(x2 - x1);
        exp = exp + "," + PointSavePos(y2 - y1) + ")";
    }
    return exp;
}

DMSLine *DMSVector::getCopy()
{
    DMSVector *copy = new DMSVector(canvas());
    copy->setStartPoint(m_368->getCopy());
    copy->setEndPoint(m_372->getCopy());
    copy->setDmsNameStr(dmsName() + "'");
    return copy;
}

void DMSVector::save(QDataStream &s)
{
    s << 1;             // version
    s << m_368->m_76;
    s << m_372->m_76;
    DMSBaseAttribute::save(s);
}

void DMSVector::load(QDataStream &s)
{
    int version, id;
    s >> version;
    if (version > 0) {
        s >> id;
        DMSBaseAttribute *point = m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSVector start Point!!!");
            return;
        }
        setStartPoint((DMSPoint *)point);
        s >> id;
        point = m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSVector end Point!!!");
            return;
        }
        setEndPoint((DMSPoint *)point);
    }
    DMSBaseAttribute::load(s);
    setLinePoints();
    if (dmsShown())
        QCanvasLine::show();
}

void DMSVector::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSLine::saveBaseAttr(s);
}

void DMSVector::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSLine::loadBaseAttr(s);
}

int DMSVector::rtti() const
{
    return 0x521;
}
