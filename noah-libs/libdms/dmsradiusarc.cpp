// An arc given by its centre and two points; the radius is the distance to one of them.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <qpainter.h>

#include "dmsradiusarc.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

void DMSRadiusArc::setArcName()
{
    bool shown = dmsNameShown();
    QString name = "弧" + m_412->dmsName() + m_416->dmsName();
    setDmsNameStr(name);
    setDmsHideName(shown);
}

void DMSRadiusArc::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
    list.append(m_412);
    list.append(m_416);
}

void DMSRadiusArc::ComputePoint()
{
    printf("---DMSRadiusArc:: 00 m_pCenter( %f,%f ) r = %f---------\n", m_408->m_368, m_408->m_376, m_400);
    if (!m_408->dmsExist() || !m_412->dmsExist() || !m_416->dmsExist()) {
        setExist(false);
        return;
    }
    setExist(true);
    DMSPoint *first = m_412;
    DMSPoint *second = m_416;
    if (!first || !second)
        return;
    double x1 = first->m_368;
    double y1 = first->m_376;
    double x2 = second->m_368;
    double y2 = second->m_376;
    int moved = 0;      // 1: the first point gives the radius, 2: the second
    if (!(first->m_45 || m_408->m_45)) {
        if (second->m_45)
            moved = 2;
    } else {
        moved = 1;
    }
    if (moved == 2) {
        x1 = second->m_368;
        y1 = second->m_376;
        x2 = first->m_368;
        y2 = first->m_376;
    }
    if (getCenter()) {
        m_384 = getCenter()->m_368;
        m_392 = getCenter()->m_376;
    }
    m_400 = sqrt(pow(m_392 - y1, 2) + pow(m_384 - x1, 2));
    if (moved == 2) {
        x1 = first->m_368;
        y1 = first->m_376;
        x2 = second->m_368;
        y2 = second->m_376;
    }
    tag_CDMSPOINT p1, center, p2;
    p1.x = ScreenXtoX(x1);
    p1.y = ScreenYtoY(y1);
    center.x = ScreenXtoX(m_384);
    center.y = ScreenYtoY(m_392);
    p2.x = ScreenXtoX(x2);
    p2.y = ScreenYtoY(y2);
    double a1, a2;
    if (RayLineArcWithXAxis(p1, center, p2, &a1, &a2) == 1) {
        m_368 = dmsInt(ArcToAngle(a1 - 2 * M_PI));
        m_372 = dmsInt(ArcToAngle(a2));
        if (a2 > a1) {
            m_372 = m_372 - m_368 + 360;
            setAngles(m_368 * 16, m_372 * 16);
        } else {
            m_372 = m_372 - m_368;
            setAngles(m_368 * 16, m_372 * 16);
        }
        m_448 = m_372;
        tag_CDMSANGLEVALUE angle = TreePointAngle(p1, center, p2);
        double step = angle.angle / (m_460 - 1);
        int i;
        m_464[0] = p1;
        for (i = 1; i < m_460; i++)
            m_464[i] = AngleSpinFormPoint(p1, center, step * i);
        for (i = 0; i < m_460; i++) {
            m_464[i].x = XtoScreenX(m_464[i].x);
            m_464[i].y = YtoScreenY(m_464[i].y);
        }
        m_468 = true;
    } else {
        m_468 = false;
    }
    int start = m_368;
    int extent = m_372;
    double a = start % 360 * M_PI / 180;
    if (moved == 1) {
        if (second->getRTTI() == 0x301) {
            a += extent % 360 * M_PI / 180;
            second->setXY(m_384 + m_400 * cos(a), m_392 - m_400 * sin(a), true);
        }
    } else if (moved == 2) {
        if (first->getRTTI() == 0x301)
            first->setXY(m_384 + m_400 * cos(a), m_392 - m_400 * sin(a), true);
    }
    DMSArc::ComputePoint();
    printf("---DMSRadiusArc:: 11 m_pCenter( %f,%f ) r = %f---------\n", m_408->m_368, m_408->m_376, m_400);
}

DMSRadiusArc::DMSRadiusArc(QCanvas *canvas)
    : DMSArc(canvas)
{
    setPen(QPen(Qt::black, 1, SolidLine));
    m_456 = true;
    m_460 = 101;
    m_457 = false;
    m_468 = false;
    m_464 = (tag_CDMSPOINT *)malloc(m_460 * sizeof(tag_CDMSPOINT));
    printf("made DMSRadiusArc\n");
}

void DMSRadiusArc::save(QDataStream &s)
{
    s << 1;             // version
    s << m_412->m_76;
    s << m_416->m_76;
    s << m_408->m_76;
    DMSArc::save(s);
}

void DMSRadiusArc::setXYRadius()
{
    double x HOST_ZERO, y HOST_ZERO;
    if (m_412) {
        x = ScreenXtoX(m_412->m_368);
        y = ScreenYtoY(m_412->m_376);
    }
    if (getCenter()) {
        m_384 = ScreenXtoX(getCenter()->m_368);
        m_392 = ScreenYtoY(getCenter()->m_376);
    }
    m_440 = sqrt(pow(m_392 - y, 2) + pow(m_384 - x, 2));
}

void DMSRadiusArc::setXYArc()
{
    tag_CDMSPOINT p1, center, p2;
    p1.x = ScreenXtoX(m_412->m_368);
    p1.y = ScreenYtoY(m_412->m_376);
    center.x = ScreenXtoX(m_408->m_368);
    center.y = ScreenYtoY(m_408->m_376);
    p2.x = ScreenXtoX(m_416->m_368);
    p2.y = ScreenYtoY(m_416->m_376);
    tag_CDMSANGLEVALUE angle;
    angle = TreePointAngle(p1, center, p2);
    m_448 = ArcToAngle(angle.angle);
}

DMSRadiusArc::~DMSRadiusArc()
{
    if (m_464) {
        free(m_464);
        m_464 = 0;
    }
    hide();
}

void DMSRadiusArc::drawShape(QPainter &p)
{
    setArcName();
    p.setPen(dmsPen());
    if (!m_468)
        return;
    int i;
    if (m_376 == 2) {    // dashed
        int last = 0;
        bool on = true;
        for (i = 1; i < m_460; i++) {
            if (on) {
                p.drawLine(dmsPix(m_464[i - 1].x), dmsPix(m_464[i - 1].y), dmsPix(m_464[i].x), dmsPix(m_464[i].y));
                if (fabs(dmsInt(m_464[i - 1].x) - dmsInt(m_464[last].x)) > 1
                    || fabs(dmsInt(m_464[i - 1].y) - dmsInt(m_464[last].y)) > 1) {
                    on = false;
                    last = i;
                }
            } else {
                if (fabs(dmsInt(m_464[i - 1].x) - dmsInt(m_464[last].x)) > 1
                    || fabs(dmsInt(m_464[i - 1].y) - dmsInt(m_464[last].y)) > 1) {
                    on = true;
                    last = i;
                }
            }
        }
        p.drawLine(dmsPix(m_464[m_460 - 2].x), dmsPix(m_464[m_460 - 2].y), dmsPix(m_464[m_460 - 1].x), dmsPix(m_464[m_460 - 1].y));
    } else if (m_376 == 1) {
        for (i = 1; i < m_460; i++)
            p.drawLine(dmsPix(m_464[i - 1].x), dmsPix(m_464[i - 1].y), dmsPix(m_464[i].x), dmsPix(m_464[i].y));
    }
}

void DMSRadiusArc::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSRadiusArc First Point!!!");
            return;
        }
        setFirstPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSRadiusArc First Point!!!");
            return;
        }
        setSecondPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSRadiusArc Middle Point!!!");
            return;
        }
        setCenter((DMSPoint *)item);
    }
    DMSArc::load(s);
    compute();
}

void DMSRadiusArc::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSArc::saveBaseAttr(s);
}

void DMSRadiusArc::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSArc::loadBaseAttr(s);
}

void DMSRadiusArc::setXYCircle()
{
    setXYRadius();
    setXYArc();
    m_432 = m_440 * (2 * M_PI) * m_448 / 360;
}
