// The half circle over the line between two points.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>

#include "dmsdiameterarc.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

void DMSDiameterArc::setArcName()
{
    QString name = "弧" + m_412->dmsName() + m_416->dmsName();
    setDmsNameStr(name);
}

void DMSDiameterArc::ComputePoint()
{
    double x1 HOST_ZERO, y1 HOST_ZERO, x2 HOST_ZERO, y2 HOST_ZERO;
    if (m_412) {
        x1 = m_412->m_368;
        y1 = m_412->m_376;
    }
    if (m_416) {
        x2 = m_416->m_368;
        y2 = m_416->m_376;
    }
    tag_CDMSPOINT p1, p2;
    p1.x = x1;
    p1.y = y1;
    p2.x = x2;
    p2.y = y2;
    tag_CDMSCIRCLE circle;
    circle = TowPathPointCircle(p1, p2);
    m_400 = circle.r;
    m_384 = circle.center.x;
    m_392 = circle.center.y;
    if (!m_408) {
        m_408 = new DMSPoint(canvas());
        m_408->m_412 = 0;
        m_408->setDmsNameStr(allotName(NamePoint));
        m_408->setDmsHide(true);
    }
    m_408->setXY(m_384, m_392, true);
    double x3 = m_384;
    double y3 = m_392;
    tag_CDMSPOINT q1, center, q2;
    q1.x = ScreenXtoX(x1);
    q1.y = ScreenYtoY(y1);
    center.x = ScreenXtoX(x3);
    center.y = ScreenYtoY(y3);
    q2.x = ScreenXtoX(x2);
    q2.y = ScreenYtoY(y2);
    double a1, a2;
    if (RayLineArcWithXAxis(q1, center, q2, &a1, &a2) == 1) {
        m_368 = dmsInt(ArcToAngle(a1)) + 180;
        m_372 = 180;
        setAngles(m_368 * 16, m_372 * 16);
    }
    DMSArc::ComputePoint();
}

void DMSDiameterArc::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
    list.append(m_412);
    list.append(m_416);
}

void DMSDiameterArc::save(QDataStream &s)
{
    s << 1;             // version
    s << m_412->m_76;
    s << m_416->m_76;
    DMSArc::save(s);
    m_408->saveBaseAttr(s);
}

DMSDiameterArc::DMSDiameterArc(QCanvas *canvas)
    : DMSArc(canvas)
{
    setPen(QPen(Qt::black, 1, SolidLine));
    m_456 = true;
    m_448 = 180;
}

void DMSDiameterArc::setXYRadius()
{
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO;
    if (m_412) {
        p1.x = ScreenXtoX(m_412->m_368);
        p1.y = ScreenYtoY(m_412->m_376);
    }
    if (m_416) {
        p2.x = ScreenXtoX(m_416->m_368);
        p2.y = ScreenYtoY(m_416->m_376);
    }
    tag_CDMSCIRCLE circle;
    circle = TowPathPointCircle(p1, p2);
    m_440 = circle.r;
}

DMSDiameterArc::~DMSDiameterArc()
{
    hide();
}

void DMSDiameterArc::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSBisectorAngle First Point!!!");
            return;
        }
        setFirstPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSBisectorAngle First Point!!!");
            return;
        }
        setSecondPoint((DMSPoint *)item);
    }
    DMSArc::load(s);
    ComputePoint();
    if (version > 0) {
        if (!m_408) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        m_408->loadBaseAttr(s);
    }
}

void DMSDiameterArc::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSArc::saveBaseAttr(s);
    m_408->saveBaseAttr(s);
}

void DMSDiameterArc::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSArc::loadBaseAttr(s);
    if (version > 0)
        m_408->loadBaseAttr(s);
}

void DMSDiameterArc::setXYCircle()
{
    setXYRadius();
    m_432 = m_440 * M_PI;
}
