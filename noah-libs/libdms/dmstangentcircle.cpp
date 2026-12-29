// The circles around a point that touch another circle: this one (inside) and a second one (outside).

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include "dmstangentcircle.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

DMSTangentCircle::DMSTangentCircle(QCanvas *canvas)
    : DMSCircle(canvas)
{
    m_448 = 0;
    m_464 = 0;
    m_445 = false;
    m_446 = false;
    m_460 = 0;
    m_456 = 0;
    setExist(false);
    m_452 = new DMSCircle(canvas);
    m_452->m_364 = false;
    m_452->setExist(false);
    m_452->setRadius(0);
    m_364 = false;
    DMSBaseAttribute::setDmsColor(s_colorTangentCircle);
    m_452->setDmsColor(s_colorTangentCircle2);
}

void DMSTangentCircle::setDmsNameStrs()
{
    setDmsNameStr(allotName((NameType)2));
    m_452->setDmsNameStr(allotName((NameType)2));
}

void DMSTangentCircle::setDmsNameString()
{
    setDmsNameStr(allotName((NameType)1));
    m_452->setDmsNameStr(allotName((NameType)1));
}

void DMSTangentCircle::ComputePoint()
{
    tag_CDMSCIRCLE circles[2];
    if ((m_448 && !m_448->dmsExist()) || (m_456 && !m_456->dmsExist())) {
        m_460 = 0;
    } else if (m_448 && m_456) {
        tag_CDMSCIRCLE circle;
        circle.center.x = m_448->m_368;
        circle.center.y = m_448->m_376;
        circle.r = m_448->m_384;
        tag_CDMSPOINT point;
        point.x = m_456->m_368;
        point.y = m_456->m_376;
        if (m_464 == 0)
            m_460 = PointCircleMakeCircle(point, circle, circles);
        else if (m_464 == 1)
            m_460 = PointCircleMakeInnerCircle(point, circle, circles);
        else if (m_464 == 2)
            m_460 = PointCircleMakeOutCircle(point, circle, circles);
    }
    if (m_460 == 0) {
        setExist(false);
        m_452->setExist(false);
    } else if (m_460 == 1) {
        if (m_464 == 0) {
            setExist(true);
            m_452->setExist(false);
            setRadius(circles[0].r);
        } else if (m_464 == 1) {
            setExist(true);
            setRadius(circles[0].r);
            m_452->setExist(false);
        } else if (m_464 == 2) {
            setExist(false);
            m_452->setExist(true);
            m_452->setRadius(circles[0].r);
        }
    } else if (m_460 == 2) {
        setExist(true);
        m_452->setExist(true);
        m_452->show();
        setRadius(circles[0].r);
        m_452->setRadius(circles[1].r);
    }
    DMSCircle::ComputePoint();
}

void DMSTangentCircle::save(QDataStream &s)
{
    s << 2;             // version
    s << m_448->m_76;
    s << m_456->m_76;
    s << (int)m_464;
    DMSCircle::save(s);
    m_452->saveBaseAttr(s);
}

DMSTangentCircle::~DMSTangentCircle()
{
    if (m_452) {
        delete m_452;
        m_452 = 0;
    }
    if (m_448)
        m_448->RemoveFromRel(this);
}

void DMSTangentCircle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTangentCircle Circle!!!");
            return;
        }
        setRelCircle((DMSCircle *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTangentCircle point!!!");
            return;
        }
        setRelPoint((DMSPoint *)item);
    }
    if (version > 1) {
        int type = 0;
        s >> type;
        setCircleType(type);
    }
    DMSCircle::load(s);
    if (version > 0) {
        if (!m_452) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");    // the vendor's text
            return;
        }
        m_452->loadBaseAttr(s);
    }
}

void DMSTangentCircle::setRelPoint(DMSPoint *point)
{
    m_456 = point;
    setCenter(point);
    m_452->setCenter(point);
    m_452->m_364 = false;
    m_446 = true;
}

void DMSTangentCircle::setRelCircle(DMSCircle *circle)
{
    m_448 = circle;
    m_445 = true;
    circle->AddToRel(this);
}

void DMSTangentCircle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSCircle::saveBaseAttr(s);
    m_452->saveBaseAttr(s);
}

void DMSTangentCircle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSCircle::loadBaseAttr(s);
    if (version > 0)
        m_452->loadBaseAttr(s);
}

// 0: both circles, 1: only the inner one, 2: only the outer one
void DMSTangentCircle::setCircleType(char type)
{
    m_464 = type;
    if (type != 1) {
        if (type == 2) {
            hide();
            m_452->show();
        } else if (type == 0) {
            m_452->show();
            show();
        }
    } else {
        show();
        m_452->hide();
    }
}

void DMSTangentCircle::drawtangentcircle()
{
    ComputePoint();
}

int DMSTangentCircle::rtti() const
{
    return 1046;
}

void DMSTangentCircle::setDmsRelHide(bool hidden)
{
    if (m_452)
        m_452->setDmsHide(hidden);
}

int DMSTangentCircle::getCircleType()
{
    return m_464;
}
