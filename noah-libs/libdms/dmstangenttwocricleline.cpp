// The two inner or the two outer common tangents of two circles.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include "dmstangenttwocricleline.h"
#include "dmscircle.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstangent2cline.h"
#include "dmshostinit.h"

void DMSTangentTwoCricleLine::setDmsNameString()
{
    m_368->setDmsNameStr(allotName((NameType)1));
    m_372->setDmsNameStr(allotName((NameType)1));
}

void DMSTangentTwoCricleLine::ComputePoint()
{
    if (!m_352->dmsExist() || !m_356->dmsExist()) {
        m_368->setExist(false);
        m_372->setExist(false);
        return;
    }
    tag_CDMSCIRCLE c1, c2;
    c1.center.x = m_352->m_368;
    c1.center.y = m_352->m_376;
    c1.r = m_352->m_384;
    c2.center.x = m_356->m_368;
    c2.center.y = m_356->m_376;
    c2.r = m_356->m_384;
    Tag_CDMSLine lines[2];
    int count;
    if (m_360)
        count = TwoCircleMakeInnerTangent(c1, c2, lines);
    else
        count = TwoCircleMakeOutTangent(c1, c2, lines);
    if (count == 0) {
        m_368->setExist(false);
        m_372->setExist(false);
    } else if (count == 1) {
        m_368->setExist(true);
        m_372->setExist(false);
        m_368->setStartPoint(lines[0].x2, lines[0].y2);
        m_368->setEndPoint(lines[0].x1, lines[0].y1);
        m_368->compute();
    } else if (count == 2) {
        m_368->setExist(true);
        m_372->setExist(true);
        m_368->setStartPoint(lines[0].x2, lines[0].y2);
        m_368->setEndPoint(lines[0].x1, lines[0].y1);
        m_368->compute();
        m_372->setStartPoint(lines[1].x1, lines[1].y1);
        m_372->setEndPoint(lines[1].x2, lines[1].y2);
        m_372->compute();
    }
}

void DMSTangentTwoCricleLine::save(QDataStream &s)
{
    s << 1;             // version
    s << (int)m_360;
    s << m_352->m_76;
    s << m_356->m_76;
    DMSBaseAttribute::save(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

DMSTangentTwoCricleLine::DMSTangentTwoCricleLine(QCanvas *canvas)
    : QCanvasPolygonalItem(canvas), DMSBaseAttribute(canvas)
{
    m_352 = 0;
    m_356 = 0;
    m_364 = 0;
    m_360 = false;
    m_368 = new DMSTangent2CLine(canvas);
    m_368->m_492 = this;
    m_368->setExist(false);
    m_368->setDmsColor(s_colorTangentTwoCircle);
    m_372 = new DMSTangent2CLine(canvas);
    m_372->m_492 = this;
    m_372->setDmsColor(s_colorTangentTwoCircle2);
    m_372->setExist(false);
}

DMSTangentTwoCricleLine::~DMSTangentTwoCricleLine()
{
    if (m_368) {
        delete m_368;
        m_368 = 0;
    }
    if (m_372) {
        delete m_372;
        m_372 = 0;
    }
    if (m_352)
        m_352->RemoveFromRel(this);
    if (m_356)
        m_356->RemoveFromRel(this);
}

void DMSTangentTwoCricleLine::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int isInline = 0;
        s >> isInline;
        m_360 = (isInline == 1);
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTangentTwoCricleLine first circle!!!");
            return;
        }
        setFirstRelCircle((DMSCircle *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTangentTwoCricleLine second circle!!!");
            return;
        }
        setSecondRelCircle((DMSCircle *)item);
    }
    DMSBaseAttribute::load(s);
    setModified(true);
    if (dmsShown())
        show();
    if (version > 0) {
        if (!m_368 || !m_372) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");    // the vendor's text
            return;
        }
        m_368->loadBaseAttr(s);
        m_372->loadBaseAttr(s);
    }
}

void DMSTangentTwoCricleLine::setFirstRelCircle(DMSCircle *circle)
{
    m_352 = circle;
    circle->AddToRel(this);
    setModified(true);
}

void DMSTangentTwoCricleLine::setSecondRelCircle(DMSCircle *circle)
{
    m_356 = circle;
    circle->AddToRel(this);
    setModified(true);
}

void DMSTangentTwoCricleLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSTangentTwoCricleLine::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
        m_368->loadBaseAttr(s);
        m_372->loadBaseAttr(s);
    }
}

void DMSTangentTwoCricleLine::setDmsHide(bool hidden)
{
    m_368->setDmsHide(hidden);
    m_372->setDmsHide(hidden);
    DMSBaseAttribute::setDmsHide(hidden);
}

// type: the tool, 523 is the one for the inner tangents
void DMSTangentTwoCricleLine::setisInline(int type)
{
    if (type == 523)
        m_360 = true;
    else
        m_360 = false;
}

void DMSTangentTwoCricleLine::drawShape(QPainter &)
{
}
