// A circle given by its centre and a point on it.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmsradiuscircle.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

void DMSRadiusCircle::setCircleName()
{
    bool shown = dmsNameShown();
    QString name = "⊙" + m_408->dmsName() + m_448->dmsName();
    setDmsNameStr(name);
    setDmsHideName(shown);
}

void DMSRadiusCircle::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
    list.append(m_448);
}

void DMSRadiusCircle::ComputePoint()
{
    if (m_408->dmsExist() && m_448->dmsExist()) {
        setExist(true);
    } else {
        setExist(false);
        return;
    }
    if (m_408) {
        m_368 = m_408->m_368;
        m_376 = m_408->m_376;
    }
    if (m_445 && m_448) {
        m_448->setXY(m_408->m_368 + m_384, m_408->m_376, true);
        DMSCircle::ComputePoint();
        return;
    }
    tag_CDMSPOINT center HOST_ZERO, point HOST_ZERO;
    if (m_408) {
        center.x = m_408->m_368;
        center.y = m_408->m_376;
    }
    if (m_448) {
        point.x = m_448->m_368;
        point.y = m_448->m_376;
    }
    tag_CDMSCIRCLE circle;
    circle = CenterPointPointCircle(center, point);
    m_384 = circle.r;
    DMSCircle::ComputePoint();
}

void DMSRadiusCircle::save(QDataStream &s)
{
    s << 1;             // version
    s << m_448->m_76;
    s << m_408->m_76;
    DMSCircle::save(s);
}

void DMSRadiusCircle::setXYRadius()
{
    tag_CDMSPOINT center HOST_ZERO, point HOST_ZERO;
    if (m_408) {
        center.x = ScreenXtoX(m_408->m_368);
        center.y = ScreenYtoY(m_408->m_376);
    }
    if (m_448) {
        point.x = ScreenXtoX(m_448->m_368);
        point.y = ScreenYtoY(m_448->m_376);
    }
    tag_CDMSCIRCLE circle;
    circle = CenterPointPointCircle(center, point);
    m_392 = circle.r;
}

DMSRadiusCircle::DMSRadiusCircle(QCanvas *canvas)
    : DMSCircle(canvas), m_448(0)
{
    m_445 = false;
    m_364 = false;
}

DMSRadiusCircle::~DMSRadiusCircle()
{
    if (m_448)
        m_448->RemovefromList(this);
}

void DMSRadiusCircle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSRadiusCircle Center Point!!!");
            return;
        }
        setCirclePoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSCircle Center Point!!!");
            return;
        }
        setCenter((DMSPoint *)item);
    }
    DMSCircle::load(s);
}

void DMSRadiusCircle::setCirclePoint(DMSPoint *point)
{
    m_448 = point;
    point->AddToList(this);
    setModified(true);
}

void DMSRadiusCircle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSCircle::saveBaseAttr(s);
}

void DMSRadiusCircle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSCircle::loadBaseAttr(s);
}
