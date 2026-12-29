// A circular segment: the arc from the first to the second point through the third one, and its chord.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdlib.h>
#include <qpainter.h>

#include "dmsthreepointsbow.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

DMSThreePointsBow::~DMSThreePointsBow()
{
    free(m_372);
}

void DMSThreePointsBow::ComputePoint()
{
    if (m_380->dmsExist() && m_384->dmsExist() && m_388->dmsExist()) {
        if (!dmsExist())
            setExist(true);
        tag_CDMSPOINT p1, p2, p3;
        p1.x = m_380->m_368;
        p1.y = m_380->m_376;
        p3.x = m_384->m_368;
        p3.y = m_384->m_376;
        p2.x = m_388->m_368;
        p2.y = m_388->m_376;
        tag_CDMSCIRCLE *circle = TreePointCircle(p1, p2, p3);
        if (!circle) {
            setExist(false);
            m_392 = -1;
            return;
        }
        double x = circle->center.x;
        double y = circle->center.y;
        tag_CDMSPOINT q1, q2, center, q3, start;
        q1.x = ScreenXtoX(p1.x);
        q1.y = ScreenYtoY(p1.y);
        q2.x = ScreenXtoX(p2.x);
        q2.y = ScreenYtoY(p2.y);
        center.x = ScreenXtoX(x);
        center.y = ScreenYtoY(y);
        q3.x = ScreenXtoX(p3.x);
        q3.y = ScreenYtoY(p3.y);
        double a1, a2;
        RayLineArcWithXAxis(q1, center, q3, &a1, &a2);
        tag_CDMSANGLEVALUE angle = TreePointAngle(q1, q2, q3);
        if (angle.angle <= M_PI) {
            start = q3;
            m_372[0] = q3;
            m_372[m_360 - 1] = q1;
            angle = TreePointAngle(q3, center, q1);
        } else {
            start = q1;
            m_372[0] = q1;
            m_372[m_360 - 1] = q3;
            angle = TreePointAngle(q1, center, q3);
        }
        double r = circle->r / DmsZoom;
        m_392 = r * r * (angle.angle * 0.5 - sin(angle.angle) * 0.5);
        if (circle->r > 5000) {
            setExist(false);
            m_392 = -1;
            free(circle);
            return;
        }
        angle.angle = angle.angle / (m_360 - 1);
        int i;
        for (i = 1; i < m_360 - 1; i++)
            m_372[i] = AngleSpinFormPoint(start, center, angle.angle * i);
        for (i = 0; i < m_360; i++) {
            m_372[i].x = XtoScreenX(m_372[i].x);
            m_372[i].y = YtoScreenY(m_372[i].y);
            m_364.setPoint(i, dmsPix(m_372[i].x), dmsPix(m_372[i].y));
        }
        setPoints(m_364);
        free(circle);
    } else {
        setExist(false);
        m_392 = -1;
        return;
    }
}

DMSThreePointsBow::DMSThreePointsBow(QCanvas *canvas)
    : QCanvasPolygon(canvas), DMSBaseAttribute(canvas)
{
    m_360 = 101;
    m_372 = (tag_CDMSPOINT *)malloc(m_360 * sizeof(tag_CDMSPOINT));
    QPointArray points(m_360);
    setPen(QPen(Qt::red, 1, SolidLine));
    setDmsBrush(QBrush(BDiagPattern));
    m_364 = points;
    m_376 = canvas;
}

void DMSThreePointsBow::setBowName()
{
    QString name = m_380->dmsName() + m_384->dmsName() + m_388->dmsName();
    qDebug("s=%s", name.latin1());
    setDmsNameStr(name);
}

void DMSThreePointsBow::save(QDataStream &s)
{
    s << 1;             // version
    s << m_380->m_76;
    s << m_384->m_76;
    s << m_388->m_76;
    DMSBaseAttribute::save(s);
}

void DMSThreePointsBow::load(QDataStream &s)
{
    int version = 1;
    s >> version;
    int id;
    s >> id;
    DMSBaseAttribute *item = m_pDMSObjectList->find(id);
    if (!item) {
        bLoadSuccess = false;
        qWarning("load DMSONPoint dd m_pQitem Point!!!");
        return;
    }
    setFirstPoint((DMSPoint *)item);
    s >> id;
    item = m_pDMSObjectList->find(id);
    if (!item) {
        bLoadSuccess = false;
        qWarning("load DMSONPoint dd m_pQitem Point!!!");
        return;
    }
    setSecondPoint((DMSPoint *)item);
    s >> id;
    item = m_pDMSObjectList->find(id);
    if (!item) {
        bLoadSuccess = false;
        qWarning("load DMSONPoint dd m_pQitem Point!!!");
        return;
    }
    setThirdPoint((DMSPoint *)item);
    DMSBaseAttribute::load(s);
    drawBow();
    if (dmsShown())
        QCanvasPolygon::show();
}

void DMSThreePointsBow::setFirstPoint(DMSPoint *point)
{
    m_380 = point;
    point->AddToList(this);
}

void DMSThreePointsBow::setSecondPoint(DMSPoint *point)
{
    m_384 = point;
    point->AddToList(this);
}

void DMSThreePointsBow::setThirdPoint(DMSPoint *point)
{
    m_388 = point;
    point->AddToList(this);
}

void DMSThreePointsBow::saveBaseAttr(QDataStream &s)
{
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSThreePointsBow::loadBaseAttr(QDataStream &s)
{
    DMSBaseAttribute::loadBaseAttr(s);
}

void DMSThreePointsBow::drawBow()
{
    ComputePoint();
    qDebug("222222");
}

void DMSThreePointsBow::draw(QPainter &p)
{
    qDebug("draw");
    drawShape(p);
}

void DMSThreePointsBow::drawShape(QPainter &p)
{
    p.setBrush(dmsBrush());
    p.setPen(dmsPen());
    p.drawPolygon(m_364);
}
