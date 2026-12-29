// A sector given by its centre and two points; the radius is the distance to one of them.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <math.h>
#include <stdlib.h>

#include "dmsradiusfan.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

void DMSRadiusFan::setCircleName()
{
    bool shown = dmsNameShown();
    QString name = "扇形" + m_472->dmsName() + m_476->dmsName();
    setDmsNameStr(name);
    setDmsHideName(shown);
}

void DMSRadiusFan::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
    list.append(m_472);
    list.append(m_476);
}

void DMSRadiusFan::ComputePoint()
{
    if (!(m_408->dmsExist() && m_472->dmsExist() && m_476->dmsExist())) {
        setExist(false);
        return;
    } else {
        setExist(true);
    }
    DMSPoint *first = m_472;
    DMSPoint *second = m_476;
    if (!first || !second)
        return;
    double x1, y1, x2, y2;
    int moved;          // 1: the first point gives the radius, 2: the second
    if (!first->m_45 && second->m_45) {
        moved = 2;
        x1 = second->m_368;
        y1 = second->m_376;
        x2 = first->m_368;
        y2 = first->m_376;
    } else {
        moved = 1;
        x1 = first->m_368;
        y1 = first->m_376;
        x2 = second->m_368;
        y2 = second->m_376;
    }
    if (getCenter()) {
        m_368 = getCenter()->m_368;
        m_376 = getCenter()->m_376;
    }
    m_384 = sqrt(pow(m_376 - y1, 2) + pow(m_368 - x1, 2));
    if (moved == 2) {
        x1 = first->m_368;
        y1 = first->m_376;
        x2 = second->m_368;
        y2 = second->m_376;
    }
    tag_CDMSPOINT p1, center, p2;
    p1.x = ScreenXtoX(x1);
    p1.y = ScreenYtoY(y1);
    center.x = ScreenXtoX(m_368);
    center.y = ScreenYtoY(m_376);
    p2.x = ScreenXtoX(x2);
    p2.y = ScreenYtoY(y2);
    double a1, a2;
    if (RayLineArcWithXAxis(p1, center, p2, &a1, &a2) == 1) {
        m_448 = dmsInt(ArcToAngle(a1 - 2 * M_PI));
        m_452 = dmsInt(ArcToAngle(a2));
        if (a2 > a1) {
            m_452 = m_452 - m_448 + 360;
            setAngles(m_448 * 16, m_452 * 16);
        } else {
            m_452 = m_452 - m_448;
            setAngles(m_448 * 16, m_452 * 16);
        }
        if (m_452 > 360)
            m_452 -= 360;
        tag_CDMSPOINT q1, q, q2;
        q1.x = ScreenXtoX(m_472->m_368);
        q1.y = ScreenYtoY(m_472->m_376);
        q.x = ScreenXtoX(m_408->m_368);
        q.y = ScreenYtoY(m_408->m_376);
        q2.x = ScreenXtoX(m_476->m_368);
        q2.y = ScreenYtoY(m_476->m_376);
        tag_CDMSANGLEVALUE angle;
        angle = TreePointAngle(q1, q, q2);
        m_456 = ArcToAngle(angle.angle);
    }
    int start = m_448;
    int extent = m_452;
    double a = start % 360 * M_PI / 180;
    if (moved != 1) {
        if (moved == 2) {
            if (first->getRTTI() == 0x301)
                first->setXY(m_368 + m_384 * cos(a), m_376 - m_384 * sin(a), true);
        }
    } else {
        if (second->getRTTI() == 0x301) {
            a += extent % 360 * M_PI / 180;
            second->setXY(m_368 + m_384 * cos(a), m_376 - m_384 * sin(a), true);
        }
    }
    DMSCircle::ComputePoint();
}

void DMSRadiusFan::save(QDataStream &s)
{
    s << 1;             // version
    s << m_472->m_76;
    s << m_476->m_76;
    s << m_408->m_76;
    DMSFan::save(s);
}

// Start angle and extent of the mirror image, degrees. Vendor bug: adds 2 * pi where 360 is meant.
void DMSRadiusFan::getMirrorLineArc(double &start, double &extent)
{
    double x1 HOST_ZERO, y1 HOST_ZERO, x2 HOST_ZERO, y2 HOST_ZERO;
    if (m_472) {
        x1 = m_472->m_368;
        y1 = m_472->m_376;
    }
    if (getCenter()) {
        m_368 = getCenter()->m_368;
        m_376 = getCenter()->m_376;
    }
    if (m_476) {
        x2 = m_476->m_368;
        y2 = m_476->m_376;
    }
    m_384 = sqrt(pow(m_376 - y1, 2) + pow(m_368 - x1, 2));
    tag_CDMSPOINT p1, center, p2;
    p1.x = ScreenXtoX(x1);
    p1.y = ScreenYtoY(y1);
    center.x = ScreenXtoX(m_368);
    center.y = ScreenYtoY(m_376);
    p2.x = ScreenXtoX(x2);
    p2.y = ScreenYtoY(y2);
    double a1, a2;
    if (RayLineArcWithXAxis(p2, center, p1, &a1, &a2) == 1) {
        start = dmsInt(ArcToAngle(a1 - 2 * M_PI));
        extent = dmsInt(ArcToAngle(a2));
        if (a2 > a1)
            extent = extent - start + 2 * M_PI;
        else
            extent = extent - start;
        if (extent > 360)
            extent -= 360;
    }
}

void DMSRadiusFan::setXYRadius()
{
    double x HOST_ZERO, y HOST_ZERO, x2, y2;
    if (m_472) {
        x = ScreenXtoX(m_472->m_368);
        y = ScreenYtoY(m_472->m_376);
    }
    if (getCenter()) {
        m_368 = ScreenXtoX(getCenter()->m_368);
        m_376 = ScreenYtoY(getCenter()->m_376);
    }
    if (m_476) {        // not used
        x2 = ScreenXtoX(m_476->m_368);
        y2 = ScreenYtoY(m_476->m_376);
    }
    m_392 = sqrt(pow(m_376 - y, 2) + pow(m_368 - x, 2));
}

DMSRadiusFan::DMSRadiusFan(QCanvas *canvas)
    : DMSFan(canvas), m_472(0), m_476(0)
{
    setPen(QPen(s_colorFan, 1, SolidLine));
    setDmsBrush(QBrush(BDiagPattern));
    m_464 = 101;
    m_444 = false;
    m_448 = 0;
    m_452 = 0;
    m_364 = false;
    m_468 = (tag_CDMSPOINT *)malloc(m_464 * sizeof(tag_CDMSPOINT));
}

DMSFan *DMSRadiusFan::getCopy()
{
    DMSRadiusFan *copy = new DMSRadiusFan(canvas());
    copy->setCenter(getCenter()->getCopy());
    copy->setStartArc(m_472->getCopy());
    copy->setEndArc(m_476->getCopy());
    copy->setAngles(m_448 * 16, m_452 * 16);
    copy->setRadius(m_384);
    return copy;
}

DMSRadiusFan::~DMSRadiusFan()
{
    if (m_468) {
        free(m_468);
        m_468 = 0;
    }
    hide();
}

void DMSRadiusFan::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSRadiusFan first Point!!!");
            return;
        }
        setStartArc((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSRadiusFan second Point!!!");
            return;
        }
        setEndArc((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSRadiusFan Middle Point!!!");
            return;
        }
        setCenter((DMSPoint *)item);
    }
    DMSFan::load(s);
    compute();
}

void DMSRadiusFan::setStartArc(DMSPoint *point)
{
    m_472 = point;
    point->AddToList(this);
}

void DMSRadiusFan::setEndArc(DMSPoint *point)
{
    m_476 = point;
    point->AddToList(this);
    setModified(true);
}

void DMSRadiusFan::drawShape(QPainter &p)
{
    DMSCircle::drawShape(p);
}

void DMSRadiusFan::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSFan::saveBaseAttr(s);
}

void DMSRadiusFan::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSFan::loadBaseAttr(s);
}

void DMSRadiusFan::setStartArc(double x, double y)
{
    if (m_472)
        m_472->setXY(x, y, true);
}

void DMSRadiusFan::setEndArc(double x, double y)
{
    if (m_476)
        m_476->setXY(x, y, true);
}

void DMSRadiusFan::SwapStartAndEndPoints()
{
    DMSPoint *point = m_472;
    m_472 = m_476;
    m_476 = point;
}

void DMSRadiusFan::setXYCircle()
{
    setXYRadius();
    m_424 = m_392 * (2 * M_PI) * m_456 / 360;
}

void DMSRadiusFan::setXYArea()
{
    setXYRadius();
    m_416 = M_PI * m_392 * m_392 * m_456 / 360;
}
