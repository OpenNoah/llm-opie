// A triangle on two points; the third follows from the kind of triangle (m_472: 0x703 equilateral, 0x704 isosceles,
// 0x705 right-angled, 0x706 right-angled and isosceles).

#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used

#include <math.h>
#include <stdlib.h>

#include "dmstriangle.h"
#include "dmsconstrainpoint.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::darkMagenta);

DMSTriangle::~DMSTriangle()
{
    if (m_452) {
        delete m_452;
        m_452 = 0;
    }
    if (m_460) {
        delete m_460;
        m_460 = 0;
    }
    if (m_464) {
        delete m_464;
        m_464 = 0;
    }
    if (m_468) {
        delete m_468;
        m_468 = 0;
    }
}

void DMSTriangle::ComputePoint()
{
    if (m_444->dmsExist() && m_448->dmsExist()) {
        for (int i = 0; i < (int)m_360.count(); i++)
            m_360.at(i)->setExist(true);
    } else {
        for (int i = 0; i < (int)m_360.count(); i++)
            m_360.at(i)->setExist(false);
    }
    tag_CDMSPOINT p1, p2;
    p1.x = m_444->m_368;
    p1.y = m_444->m_376;
    p2.x = m_448->m_368;
    p2.y = m_448->m_376;
    if (!m_452) {
        m_452 = new DMSConstrainPoint(canvas());
        m_452->AddToList(this);
        m_452->setItem(this);
        m_452->setDmsHide(false);
        m_452->settype(m_472);
        switch (m_472) {
        case 0x703:
            m_452->setComputed();
            break;
        case 0x704:
            m_452->m_412 = 1;
            m_452->m_416 = false;
            break;
        case 0x705:
            m_452->m_412 = 1;
            m_452->m_416 = false;
            break;
        case 0x706:
            m_452->setComputed();
            break;
        }
        m_392.append(m_452);
        tag_CDMSPOINT *point = TwoPointTwoAngleFormTrianglePoint(p1, p2, m_504, m_512);
        if (point) {
            m_452->setX(point->x);
            m_452->setY(point->y);
            m_452->setDmsNameStr(m_456);
            m_452->setDmsHide(true);
            m_520 = 0;
            free(point);
        } else {
            m_452->setX((m_444->m_368 + m_448->m_368) / 2);
            m_452->setY((m_444->m_376 + m_448->m_376) / 2);
            m_520 = 1;
        }
    } else if (!m_452->m_45) {
        tag_CDMSPOINT *point = TwoPointTwoAngleFormTrianglePoint(p1, p2, m_504, m_512);
        if (point) {
            m_452->setXY(point->x, point->y);
            m_520 = 0;
            free(point);
        } else {
            m_452->setX((m_444->m_368 + m_448->m_368) / 2);
            m_452->setY((m_444->m_376 + m_448->m_376) / 2);
            m_520 = 1;
        }
    }
    QPointArray points(3);
    points.setPoint(0, dmsPix(m_444->m_368), dmsPix(m_444->m_376));
    points.setPoint(1, dmsPix(m_448->m_368), dmsPix(m_448->m_376));
    points.setPoint(2, dmsPix(m_452->m_368), dmsPix(m_452->m_376));
    m_428 = points;
    drawpolygon();
    if (m_448->dmsExist() && m_444->dmsExist() && m_452)
        m_452->setExist(true);
    else
        m_452->setExist(false);
}

void DMSTriangle::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(dmsBrush());
    setPolyName();
    setDmsHideName(false);
    int near = fabs(m_444->m_368 - m_452->m_368) < 3 && fabs(m_444->m_376 - m_452->m_376) < 3;
    if (!near)
        setPoints(m_428);
}

void DMSTriangle::compute()
{
    ComputePoint();
    RoundPointList(m_428);
    setPoints(m_428);
    setModified(false);
}

void DMSTriangle::save(QDataStream &s)
{
    s << 1;             // version
    s << m_472;
    s << m_444->m_76;
    s << m_448->m_76;
    s << m_456;
    s << m_504;
    s << m_512;
    DMSBaseAttribute::save(s);
    m_452->saveBaseAttr(s);
    int count = m_360.count();
    s << count;
    for (int i = 0; i < count; i++)
        m_360.at(i)->saveBaseAttr(s);
}

void DMSTriangle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_472;
        settype(m_472);
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTriangle start Point!!!");
            return;
        }
        setStartPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTriangle second Point!!!");
            return;
        }
        setSecondPoint((DMSPoint *)item);
        s >> m_456;
        s >> m_504;
        s >> m_512;
    }
    DMSBaseAttribute::load(s);
    compute();
    if (dmsShown())
        show();
    if (version > 0) {
        if (!m_452) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        m_452->loadBaseAttr(s);
        int count;
        s >> count;
        for (int i = 0; i < count; i++) {
            if (m_360.at(i)) {
                m_360.at(i)->loadBaseAttr(s);
            } else {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
        }
    }
}

void DMSTriangle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_472;
    s << m_504;
    s << m_512;
    DMSBaseAttribute::saveBaseAttr(s);
    m_452->saveBaseAttr(s);
    int count = m_360.count();
    s << count;
    for (int i = 0; i < count; i++)
        m_360.at(i)->saveBaseAttr(s);
}

void DMSTriangle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_472;
        s >> m_504;
        s >> m_512;
    }
    DMSBaseAttribute::loadBaseAttr(s);
    compute();
    if (version > 0) {
        m_452->loadBaseAttr(s);
        int count;
        s >> count;
        for (int i = 0; i < count; i++)
            m_360.at(i)->loadBaseAttr(s);
    }
}

void DMSTriangle::setSecondPoint(DMSPoint *point)
{
    m_448 = point;
    m_448->AddToList(this);
    m_444->AddToList(this);
    m_448->setModified(true);
    m_392.append(point);
}

void DMSTriangle::setCalPoint(DMSConstrainPoint *point)
{
    m_452 = point;
    m_392.append(point);
    m_452->AddToList(this);
}

void DMSTriangle::drawpolygon()
{
    if (!m_452)
        return;
    if (m_360.count() == 0) {
        DMSLine *line = new DMSLine(canvas());
        line->setPen(QPen(Qt::darkMagenta, 2, Qt::SolidLine));
        line->m_477 = true;
        line->setDmsHide(true);
        line->setDmsLineWidth(1);
        line->setStartPoint(m_444);
        line->setEndPoint(m_448);
        m_360.append(line);

        DMSLine *line2 = new DMSLine(canvas());
        line2->m_477 = true;
        line2->setPen(QPen(Qt::darkCyan, 2, Qt::SolidLine));
        line2->setDmsLineWidth(1);
        line2->setDms80(0);
        line2->setDmsHide(true);
        line2->setStartPoint(m_448);
        line2->setEndPoint(m_452);
        m_360.append(line2);

        DMSLine *line3 = new DMSLine(canvas());
        line3->m_477 = true;
        line3->setPen(QPen(Qt::darkCyan, 2, Qt::SolidLine));
        line3->setDmsLineWidth(1);
        line3->setDms80(0);
        line3->setDmsHide(true);
        line3->setStartPoint(m_452);
        line3->setEndPoint(m_444);
        m_360.append(line3);
    }
}

void DMSTriangle::setArea()
{
    tag_CDMSPOLYGON *polygon = new tag_CDMSPOLYGON;
    polygon->count = 3;
    tag_CDMSPOINT *points = (tag_CDMSPOINT *)malloc(3 * sizeof(tag_CDMSPOINT));
    tag_CDMSPOINT p;
    p.x = ScreenXtoX(m_444->m_368);
    p.y = ScreenYtoY(m_444->m_376);
    points[0] = p;
    p.x = ScreenXtoX(m_448->m_368);
    p.y = ScreenYtoY(m_448->m_376);
    points[1] = p;
    p.x = ScreenXtoX(m_452->m_368);
    p.y = ScreenYtoY(m_452->m_376);
    points[2] = p;
    polygon->point = points;
    m_552 = CalcPolygonArea(polygon);
    free(points);
    delete polygon;
}

// The perimeter.
void DMSTriangle::setCircle()
{
    tag_CDMSPOINT p1, p2;
    p1.x = ScreenXtoX(m_444->m_368);
    p1.y = ScreenYtoY(m_444->m_376);
    p2.x = ScreenXtoX(m_448->m_368);
    p2.y = ScreenYtoY(m_448->m_376);
    m_544 = PointPointdistance(p1, p2);
    p1.x = ScreenXtoX(m_444->m_368);
    p1.y = ScreenYtoY(m_444->m_376);
    p2.x = ScreenXtoX(m_452->m_368);
    p2.y = ScreenYtoY(m_452->m_376);
    m_544 += PointPointdistance(p1, p2);
    p1.x = ScreenXtoX(m_448->m_368);
    p1.y = ScreenYtoY(m_448->m_376);
    p2.x = ScreenXtoX(m_452->m_368);
    p2.y = ScreenYtoY(m_452->m_376);
    m_544 += PointPointdistance(p1, p2);
}

// The line on which the third point may be dragged.
void DMSTriangle::getcoff()
{
    if (m_472 == 0x704) {
        Tag_CDMSLine line;
        line.x1 = m_444->m_368;
        line.y1 = m_444->m_376;
        line.x2 = m_448->m_368;
        line.y2 = m_448->m_376;
        tag_CDMSPOINT middle;
        middle.x = (line.x1 + line.x2) / 2;
        middle.y = (line.y1 + line.y2) / 2;
        Tag_CDMSLine result = Coefficient(Perpendicular(middle, line));
        m_480 = result.a;
        m_488 = result.b;
        m_496 = result.c;
    }
    if (m_472 == 0x705) {
        Tag_CDMSLine line;
        line.x1 = m_444->m_368;
        line.y1 = m_444->m_376;
        line.x2 = m_452->m_368;
        line.y2 = m_452->m_376;
        if (fabs(line.x1 - line.x2) < 3 && fabs(line.y1 - line.y2) < 3)
            return;
        Tag_CDMSLine result = Coefficient(line);
        m_480 = result.a;
        m_488 = result.b;
        m_496 = result.c;
    }
}

DMSTriangle::DMSTriangle(QCanvas *canvas)
    : DMSPolygon(canvas)
{
    setDmsPen(QPen(Qt::NoPen));
    setDmsBrush(QBrush(Qt::darkCyan, Qt::NoBrush));
    m_460 = 0;
    m_464 = 0;
    m_468 = 0;
    m_444 = 0;
    m_448 = 0;
    m_452 = 0;
    m_552 = 0;
    m_544 = 0;
    m_520 = 0;
}

void DMSTriangle::setPolyName()
{
    DMSPolygon::setPolyName();
}

void DMSTriangle::setStartPoint(DMSPoint *point)
{
    m_444 = point;
    m_392.append(point);
}

// The kind, and the angles at the first two points.
void DMSTriangle::settype(int type)
{
    m_472 = type;
    switch (type) {
    case 0x703:
        m_504 = M_PI / 3;
        m_512 = M_PI / 3;
        break;
    case 0x704:
        m_504 = M_PI / 6;
        m_512 = M_PI / 6;
        break;
    case 0x705:
        m_504 = M_PI / 2;
        m_512 = M_PI / 3;
        break;
    case 0x706:
        m_504 = M_PI / 2;
        m_512 = M_PI / 4;
        break;
    }
}

int DMSTriangle::rtti() const
{
    return 0x721;
}

void DMSTriangle::updateItem()
{
}

void DMSTriangle::SetFocus(bool)
{
    updateItem();
}
