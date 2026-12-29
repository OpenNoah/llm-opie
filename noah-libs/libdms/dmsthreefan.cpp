// The sector over the arc from the first to the third point through the second one.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdlib.h>
#include <qpainter.h>

#include "dmsthreefan.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

void DMSThreeFan::setCircleName()
{
    QString name = "扇形" + m_464->dmsName() + m_468->dmsName() + m_472->dmsName();
    setDmsNameStr(name);
}

void DMSThreeFan::ComputePoint()
{
    double x1 HOST_ZERO, y1 HOST_ZERO, x3 HOST_ZERO, y3 HOST_ZERO;
    tag_CDMSPOINT p2 HOST_ZERO;
    if (m_464) {
        x1 = m_464->m_368;
        y1 = m_464->m_376;
    }
    if (m_468) {
        p2.x = m_468->m_368;
        p2.y = m_468->m_376;
    }
    if (m_472) {
        x3 = m_472->m_368;
        y3 = m_472->m_376;
    }
    tag_CDMSPOINT p1, p3;
    p1.x = x1;
    p1.y = y1;
    p3.x = x3;
    p3.y = y3;
    tag_CDMSPOINT q1, q2, center, q3, start;
    tag_CDMSCIRCLE *circle = TreePointCircle(p1, p2, p3);
    if (circle) {
        m_384 = circle->r;
        m_368 = circle->center.x;
        m_376 = circle->center.y;
        if (!m_408) {
            m_408 = new DMSPoint(canvas());
            m_408->m_412 = 0;
            m_408->setDmsHide(false);
            m_408->setDmsNameStr(allotName(NamePoint));
            m_432 = m_408->dmsName();
        }
        m_408->setXY(m_368, m_376, true);
        free(circle);
    } else {            // three points on one line: a strip at right angles to it
        m_480[0].x = x1;
        m_480[0].y = y1;
        m_480[1].x = p2.x;
        m_480[1].y = p2.y;
        m_480[2].x = x3;
        m_480[2].y = y3;
        if (CompareTwoPoint(p1, p2) == 1 || CompareTwoPoint(p3, p2) == 1 || CompareTwoPoint(p1, p3) == 1) {
            m_480[3].x = x1;
            m_480[3].y = y1;
            m_480[4].x = x3;
            m_480[4].y = y3;
        } else {
            Tag_CDMSLine line HOST_ZERO;
            line.type = 0;
            line.x1 = x1;
            line.y1 = y1;
            line.x2 = x3;
            line.y2 = y3;
            Tag_CDMSLine normal;
            normal = Perpendicular(p1, line);
            Line_two(normal, &q2, &q1);
            m_480[3].x = q2.x;
            m_480[3].y = q2.y;
            m_480[4].x = x3 + q2.x - x1;
            m_480[4].y = y3 + q2.y - y1;
        }
        if (m_408) {
            delete m_408;
            m_408 = 0;
        }
    }
    if (m_408) {
        double x = m_368;
        double y = m_376;
        q1.x = ScreenXtoX(x1);
        q1.y = ScreenYtoY(y1);
        q2.x = ScreenXtoX(p2.x);
        q2.y = ScreenYtoY(p2.y);
        center.x = ScreenXtoX(x);
        center.y = ScreenYtoY(y);
        q3.x = ScreenXtoX(x3);
        q3.y = ScreenYtoY(y3);
        double a1, a2;
        RayLineArcWithXAxis(q1, center, q3, &a1, &a2);
        tag_CDMSANGLEVALUE angle = TreePointAngle(q1, q2, q3);
        if (angle.angle <= M_PI) {
            m_448 = dmsInt(ArcToAngle(a2));
            if (a1 > a2)
                m_452 = dmsInt(ArcToAngle(a1 - a2));
            else
                m_452 = dmsInt(ArcToAngle(a1 - a2 + 2 * M_PI));
            start = q3;
            m_480[0] = q3;
            m_480[m_476 - 1] = q1;
            angle = TreePointAngle(q3, center, q1);
        } else {
            m_448 = dmsInt(ArcToAngle(a1));
            if (a2 > a1)
                m_452 = dmsInt(ArcToAngle(a2 - a1));
            else
                m_452 = dmsInt(ArcToAngle(a2 - a1 + 2 * M_PI));
            start = q1;
            m_480[0] = q1;
            m_480[m_476 - 1] = q3;
            angle = TreePointAngle(q1, center, q3);
        }
        angle.angle = angle.angle / (m_476 - 1);
        int i;
        for (i = 1; i < m_476 - 1; i++)
            m_480[i] = AngleSpinFormPoint(start, center, angle.angle * i);
        for (i = 0; i < m_476; i++) {
            m_480[i].x = XtoScreenX(m_480[i].x);
            m_480[i].y = YtoScreenY(m_480[i].y);
        }
        if (m_452 > 10 && m_452 < 355)
            setAngles(m_448 * 16, m_452 * 16);
        else
            setAngles(m_448 * 16, 20 * 16);
    } else {
        setAngles(m_448 * 16, 20 * 16);
    }
    DMSFan::ComputePoint();
}

void DMSThreeFan::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
    list.append(m_464);
    list.append(m_468);
    list.append(m_472);
}

DMSFan *DMSThreeFan::getCopy()
{
    DMSThreeFan *copy = new DMSThreeFan(canvas());
    copy->setCenter(getCenter()->getCopy());
    copy->setFirstPoint(m_464->getCopy());
    copy->setSecondPoint(m_468->getCopy());
    copy->setThirdPoint(m_472->getCopy());
    copy->m_448 = m_448;
    copy->m_452 = m_452;
    copy->setAngles(m_448 * 16, m_452 * 16);
    copy->setRadius(m_384);
    return copy;
}

void DMSThreeFan::save(QDataStream &s)
{
    s << 1;             // version
    s << m_464->m_76;
    s << m_468->m_76;
    s << m_472->m_76;
    DMSFan::save(s);
}

void DMSThreeFan::setXYRadius()
{
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, p3 HOST_ZERO;
    if (m_464) {
        p1.x = ScreenXtoX(m_464->m_368);
        p1.y = ScreenYtoY(m_464->m_376);
    }
    if (m_468) {
        p2.x = ScreenXtoX(m_468->m_368);
        p2.y = ScreenYtoY(m_468->m_376);
    }
    if (m_472) {
        p3.x = ScreenXtoX(m_472->m_368);
        p3.y = ScreenYtoY(m_472->m_376);
    }
    tag_CDMSCIRCLE *circle = TreePointCircle(p1, p2, p3);
    if (circle) {
        m_392 = circle->r;
        free(circle);
    } else {
        m_392 = -1;
    }
}

void DMSThreeFan::drawShape(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(dmsBrush());
    if (m_408) {
        for (int i = 1; i < m_476; i++)
            p.drawLine(dmsPix(m_480[i - 1].x), dmsPix(m_480[i - 1].y), dmsPix(m_480[i].x), dmsPix(m_480[i].y));
        p.drawLine(dmsPix(m_480[0].x), dmsPix(m_480[0].y), dmsPix(m_408->m_368), dmsPix(m_408->m_376));
        p.drawLine(dmsPix(m_480[m_476 - 1].x), dmsPix(m_480[m_476 - 1].y), dmsPix(m_408->m_368), dmsPix(m_408->m_376));
    } else {
        p.drawLine(dmsPix(m_480[0].x), dmsPix(m_480[0].y), dmsPix(m_480[1].x), dmsPix(m_480[1].y));
        p.drawLine(dmsPix(m_480[1].x), dmsPix(m_480[1].y), dmsPix(m_480[2].x), dmsPix(m_480[2].y));
        p.drawLine(dmsPix(m_480[0].x), dmsPix(m_480[0].y), dmsPix(m_480[3].x), dmsPix(m_480[3].y));
        p.drawLine(dmsPix(m_480[2].x), dmsPix(m_480[2].y), dmsPix(m_480[4].x), dmsPix(m_480[4].y));
    }
}

DMSThreeFan::DMSThreeFan(QCanvas *canvas)
    : DMSFan(canvas), m_464(0), m_468(0), m_472(0)
{
    m_476 = 101;
    m_444 = false;
    m_480 = (tag_CDMSPOINT *)malloc(m_476 * sizeof(tag_CDMSPOINT));
}

DMSThreeFan::~DMSThreeFan()
{
    if (m_480) {
        free(m_480);
        m_480 = 0;
    }
    hide();
}

void DMSThreeFan::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreeFan first Point!!!");
            return;
        }
        setFirstPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreeFan second Point!!!");
            return;
        }
        setSecondPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreeFan third Point!!!");
            return;
        }
        setThirdPoint((DMSPoint *)item);
    }
    DMSFan::load(s);
    compute();
}

void DMSThreeFan::setFirstPoint(DMSPoint *point)
{
    m_464 = point;
    point->AddToList(this);
}

void DMSThreeFan::setSecondPoint(DMSPoint *point)
{
    m_468 = point;
    point->AddToList(this);
}

void DMSThreeFan::setThirdPoint(DMSPoint *point)
{
    m_472 = point;
    point->AddToList(this);
    setModified(true);
}

void DMSThreeFan::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSFan::saveBaseAttr(s);
}

void DMSThreeFan::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSFan::loadBaseAttr(s);
}

void DMSThreeFan::setThirdPoint(double x, double y)
{
    if (m_472)
        m_472->setXY(x, y, true);
}

void DMSThreeFan::setSecondPoint(double x, double y)
{
    if (m_468)
        m_468->setXY(x, y, true);
}

void DMSThreeFan::setXYCircle()
{
    setXYRadius();
    m_424 = m_392 * (2 * M_PI) * m_452 / 360;
}

void DMSThreeFan::setXYArea()
{
    setXYRadius();
    m_416 = M_PI * m_392 * m_392 * m_452 / 360;
}
