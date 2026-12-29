// A circle given by the two ends of a diameter.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmsdiametercircle.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

void DMSDiameterCircle::ComputePoint()
{
    if (m_448->dmsExist() && m_452->dmsExist())
        setExist(true);
    else
        setExist(false);
    if (dmsExist()) {
        if (m_408)
            m_408->setExist(true);
    } else {
        if (m_408) {
            m_408->setExist(false);
            return;
        }
    }
    double y2, x2, y1 HOST_ZERO, x1 HOST_ZERO;
    if (m_448) {
        x1 = m_448->m_368;
        y1 = m_448->m_376;
    }
    if (m_452) {
        x2 = m_452->m_368;
        y2 = m_452->m_376;
    } else {
        y2 = y1;
        x2 = x1;
    }
    tag_CDMSPOINT p1, p2;
    p1.x = x1;
    p1.y = y1;
    p2.x = x2;
    p2.y = y2;
    tag_CDMSCIRCLE circle;
    circle = TowPathPointCircle(p1, p2);
    m_384 = circle.r;
    m_368 = circle.center.x;
    m_376 = circle.center.y;
    if (!m_408) {
        m_408 = new DMSPoint(canvas());
        m_408->m_444 = 0;
        m_408->setComputed();
        m_408->setDmsNameStr(m_432);
        m_408->setDmsNameStr(allotName(NamePoint));
        m_432 = m_408->dmsName();
        m_408->setDmsHide(true);
    }
    m_408->setXY(m_368, m_376, true);
    DMSCircle::ComputePoint();
}

void DMSDiameterCircle::setCircleName()
{
    bool shown = dmsNameShown();
    QString name = "⊙" + m_448->dmsName() + m_452->dmsName();
    setDmsNameStr(name);
    setDmsHideName(shown);
}

void DMSDiameterCircle::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
    list.append(m_448);
    list.append(m_452);
}

void DMSDiameterCircle::save(QDataStream &s)
{
    s << 1;             // version
    s << m_448->m_76;
    s << m_452->m_76;
    DMSCircle::save(s);
}

void DMSDiameterCircle::setXYRadius()
{
    double x1 HOST_ZERO, y1 HOST_ZERO, x2, y2;
    if (m_448) {
        x1 = ScreenXtoX(m_448->m_368);
        y1 = ScreenYtoY(m_448->m_376);
    }
    if (m_452) {
        x2 = ScreenXtoX(m_452->m_368);
        y2 = ScreenYtoY(m_452->m_376);
    } else {
        x2 = ScreenXtoX(x1);
        y2 = ScreenYtoY(y1);
    }
    tag_CDMSPOINT p1, p2;
    p1.x = x1;
    p1.y = y1;
    p2.x = x2;
    p2.y = y2;
    tag_CDMSCIRCLE circle;
    circle = TowPathPointCircle(p1, p2);
    m_392 = circle.r;
}

DMSDiameterCircle::DMSDiameterCircle(QCanvas *canvas)
    : DMSCircle(canvas), m_448(0), m_452(0)
{
    setPen(QPen(Qt::black, 1, SolidLine));
}

DMSDiameterCircle::~DMSDiameterCircle()
{
    hide();
}

void DMSDiameterCircle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSDiameterCircle first Point!!!");
            return;
        }
        setFirstPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSDiameterCircle second Point!!!");
            return;
        }
        setSecondPoint((DMSPoint *)item);
    }
    DMSCircle::load(s);
}

void DMSDiameterCircle::setSecondPoint(DMSPoint *point)
{
    m_452 = point;
    m_448->AddToList(this);
    m_452->AddToList(this);
    setModified(true);
}

void DMSDiameterCircle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSCircle::saveBaseAttr(s);
}

void DMSDiameterCircle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSCircle::loadBaseAttr(s);
}

void DMSDiameterCircle::setFirstPoint(DMSPoint *point)
{
    m_448 = point;
}
