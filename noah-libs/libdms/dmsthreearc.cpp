// An arc from the first to the second point through a third one.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdlib.h>
#include <qpainter.h>

#include "dmsthreearc.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

#ifndef __mips__
// Three points on one line have no center: the vendor deletes it and then saves through the null pointer. Here a hidden
// point takes its place in the file, and is skipped when the file is read again.
static void saveNoCenter(QCanvas *canvas, QDataStream &s)
{
    DMSPoint none(canvas);
    none.setDmsHide(true);
    none.saveBaseAttr(s);
}
static void skipNoCenter(QCanvas *canvas, QDataStream &s)
{
    DMSPoint none(canvas);
    none.loadBaseAttr(s);
    none.setDmsHide(true);
}
#endif

DMSThreeArc::DMSThreeArc(QCanvas *canvas)
    : DMSArc(canvas), m_460(0)
{
    m_456 = true;
    DMSBaseAttribute::setDmsLineWidth(1);
    m_464 = 101;
    m_468 = (tag_CDMSPOINT *)malloc(m_464 * sizeof(tag_CDMSPOINT));
}

DMSThreeArc::~DMSThreeArc()
{
    if (m_468) {
        free(m_468);
        m_468 = 0;
    }
    hide();
}

void DMSThreeArc::setMiddlePoint(DMSPoint *point)
{
    m_460 = point;
    point->AddToList(this);
}

DMSPoint *DMSThreeArc::getCenter()
{
    if (!m_408) {
        m_408 = new DMSPoint(0);
        m_408->AddToList(this);
        m_408->setDmsHide(false);
    }
    return m_408;
}

void DMSThreeArc::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
    list.append(m_412);
    list.append(m_416);
    list.append(m_460);
}

void DMSThreeArc::draw(QPainter &p)
{
    DMSArc::draw(p);
}

void DMSThreeArc::drawShape(QPainter &p)
{
    p.setPen(dmsPen());
    if (m_408) {
        for (int i = 1; i < m_464; i++)
            p.drawLine(dmsPix(m_468[i - 1].x), dmsPix(m_468[i - 1].y), dmsPix(m_468[i].x), dmsPix(m_468[i].y));
    } else {            // three points on one line
        p.drawLine(dmsPix(m_468[0].x), dmsPix(m_468[0].y), dmsPix(m_468[1].x), dmsPix(m_468[1].y));
        p.drawLine(dmsPix(m_468[1].x), dmsPix(m_468[1].y), dmsPix(m_468[2].x), dmsPix(m_468[2].y));
    }
}

void DMSThreeArc::ComputePoint()
{
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, p3 HOST_ZERO;
    if (m_412 && m_416 && m_460) {
        p1.x = m_412->m_368;
        p1.y = m_412->m_376;
        p3.x = m_416->m_368;
        p3.y = m_416->m_376;
        p2.x = m_460->m_368;
        p2.y = m_460->m_376;
    }
    tag_CDMSCIRCLE *circle = TreePointCircle(p1, p2, p3);
    if (circle) {
        m_400 = circle->r;
        m_384 = circle->center.x;
        m_392 = circle->center.y;
        if (!m_408) {
            m_408 = new DMSPoint(canvas());
            m_408->setDmsNameStr(allotName(NamePoint));
            m_408->m_412 = 0;
            m_408->setDmsHide(true);
        }
        m_408->setXY(m_384, m_392, true);
        free(circle);
    } else {
        m_468[0] = p1;
        m_468[1] = p2;
        m_468[2] = p3;
        if (m_408) {
            delete m_408;
            m_408 = 0;
        }
        return;
    }
    if (!m_408)
        return;
    double x = m_384;
    double y = m_392;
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
        m_368 = dmsInt(ArcToAngle(a2));
        if (a2 < a1)
            m_372 = dmsInt(ArcToAngle(a1 - a2));
        else
            m_372 = dmsInt(ArcToAngle(a1 - a2 + 2 * M_PI));
        start = q3;
        m_468[0] = q3;
        m_468[m_464 - 1] = q1;
        angle = TreePointAngle(q3, center, q1);
    } else {
        m_368 = dmsInt(ArcToAngle(a1));
        if (a2 > a1)
            m_372 = dmsInt(ArcToAngle(a2 - a1));
        else
            m_372 = dmsInt(ArcToAngle(a2 - a1 + 2 * M_PI));
        start = q1;
        m_468[0] = q1;
        m_468[m_464 - 1] = q3;
        angle = TreePointAngle(q1, center, q3);
    }
    angle.angle = angle.angle / (m_464 - 1);
    int i;
    for (i = 1; i < m_464 - 1; i++)
        m_468[i] = AngleSpinFormPoint(start, center, angle.angle * i);
    for (i = 0; i < m_464; i++) {
        m_468[i].x = XtoScreenX(m_468[i].x);
        m_468[i].y = YtoScreenY(m_468[i].y);
    }
    if (m_372 > 10 && m_372 < 355)
        setAngles(m_368 * 16, m_372 * 16);
    else
        setAngles(m_368 * 16, 10 * 16);
    DMSArc::ComputePoint();
    m_448 = m_372;
}

void DMSThreeArc::setXYRadius()
{
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, p3 HOST_ZERO;
    if (m_412 && m_416 && m_460) {
        p1.x = ScreenXtoX(m_412->m_368);
        p1.y = ScreenYtoY(m_412->m_376);
        p3.x = ScreenXtoX(m_416->m_368);
        p3.y = ScreenYtoY(m_416->m_376);
        p2.x = ScreenXtoX(m_460->m_368);
        p2.y = ScreenYtoY(m_460->m_376);
    }
    tag_CDMSCIRCLE *circle = TreePointCircle(p1, p2, p3);
    if (circle) {
        m_440 = circle->r;
        free(circle);
    } else {
        if (m_408) {
            delete m_408;
            m_408 = 0;
        }
    }
}

void DMSThreeArc::setXYCircle()
{
    setXYRadius();
    m_432 = m_440 * (2 * M_PI) * m_448 / 360;
}

void DMSThreeArc::save(QDataStream &s)
{
    s << 1;             // version
    s << m_412->m_76;
    s << m_416->m_76;
    s << m_460->m_76;
    DMSArc::save(s);
#ifndef __mips__
    if (!m_408)
        saveNoCenter(canvas(), s);
    else
#endif
    m_408->saveBaseAttr(s);
}

void DMSThreeArc::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreeArc First Point!!!");
            return;
        }
        setFirstPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreeArc First Point!!!");
            return;
        }
        setSecondPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreeArc Middle Point!!!");
            return;
        }
        setMiddlePoint((DMSPoint *)item);
    }
    DMSArc::load(s);
    compute();
    if (version > 0) {
#ifdef __mips__
        if (!m_408) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
#endif
#ifndef __mips__
        if (!m_408)
            skipNoCenter(canvas(), s);
        else
#endif
        m_408->loadBaseAttr(s);
    }
}

void DMSThreeArc::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSArc::saveBaseAttr(s);
#ifndef __mips__
    if (!m_408)
        saveNoCenter(canvas(), s);
    else
#endif
    m_408->saveBaseAttr(s);
}

void DMSThreeArc::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSArc::loadBaseAttr(s);
    compute();
    if (version > 0)
#ifndef __mips__
        if (!m_408)
            skipNoCenter(canvas(), s);
        else
#endif
        m_408->loadBaseAttr(s);
}

void DMSThreeArc::setArcName()
{
    QString name = "弧" + m_412->dmsName() + m_460->dmsName() + m_416->dmsName();
    setDmsNameStr(name);
}
