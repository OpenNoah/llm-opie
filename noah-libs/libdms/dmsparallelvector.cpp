// The vector equal to another one, from a given point.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmsparallelvector.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmshostinit.h"

DMSParallelVector::DMSParallelVector(QCanvas *canvas)
    : DMSVector(canvas)
{
    DMSBaseAttribute::setDmsColor(s_colorParallelVector);
    DMSBaseAttribute::setDmsLineWidth(1);
    m_501 = false;
    m_500 = false;
    m_508 = 0;
    m_504 = 0;
}

void DMSParallelVector::ComputePoint()
{
#ifndef __mips__
    if (!m_504 || !m_508)       // the vendor asks only after using them
        return;
#endif
    if (m_504->dmsExist() && m_508->dmsExist()) {
        setExist(true);
        if (!m_504 || !m_508)
            return;
        tag_CDMSPOINT p1, p2, p3;
        p1.x = m_504->m_368->m_368;
        p1.y = m_504->m_368->m_376;
        p2.x = m_504->m_372->m_368;
        p2.y = m_504->m_372->m_376;
        p3.x = m_508->m_368;
        p3.y = m_508->m_376;
        tag_CDMSPOINT *end = new tag_CDMSPOINT;
        if (!end)
            return;
        end->x = 0;
        end->y = 0;
        tag_CDMSPOINT *a1 = new tag_CDMSPOINT;
        if (!a1) {
            delete end;
            return;
        }
        a1->x = 0;
        a1->y = 0;
        tag_CDMSPOINT *a2 = new tag_CDMSPOINT;
        if (!a2) {
            delete end;
            delete a1;
            return;
        }
        a2->x = 0;
        a2->y = 0;
        m_416 = m_508->m_368;
        m_424 = m_508->m_376;
        Parallelvector(p1, p2, p3, end, a1, a2);
        m_432 = end->x;
        m_440 = end->y;
        m_480 = dmsPix(a1->x);
        m_484 = dmsPix(a1->y);
        m_488 = dmsPix(a2->x);
        m_492 = dmsPix(a2->y);
        m_368->setXY(m_508->m_368, m_508->m_376, true);
        if (!m_372) {
            m_372 = new DMSPoint(canvas());
            m_372->setComputed();
            m_372->setDmsHide(true);
            m_372->setDmsNameStr(allotName(NamePoint));
        }
        m_372->setXY(m_432, m_440, true);
        delete end;
        delete a1;
        delete a2;
    } else {
        setExist(false);
        return;
    }
}

void DMSParallelVector::load(QDataStream &s)
{
    int version, id;
    s >> version;
    if (version > 0) {
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSParallelVector vector !!!");
            return;
        }
        setRelVector((DMSVector *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSParallelVector Point!!!");
            return;
        }
        setRelPoint((DMSPoint *)item);
    }
    DMSBaseAttribute::load(s);
    setLinePoints();
    if (dmsShown())
        QCanvasLine::show();
    if (version > 0) {
        if (!m_372) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        removeObjectName(m_372->dmsName());
        m_372->loadBaseAttr(s);
    }
}

void DMSParallelVector::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(dmsBrush());
    p.drawLine(m_480, m_484, dmsPix(m_432), dmsPix(m_440));
    p.drawLine(m_488, m_492, dmsPix(m_432), dmsPix(m_440));
    DMSLine::draw(p);
    if (dmsTrace() && m_pTracePixmap) {
        QPainter painter;
        painter.begin(m_pTracePixmap->getTracePainter());
        QPen pen(dmsPen());
        pen.setColor(pen.color().light(150));
        pen.setWidth(1);
        painter.setPen(pen);
        painter.drawLine(m_480, m_484, dmsPix(m_432), dmsPix(m_440));
        painter.drawLine(m_488, m_492, dmsPix(m_432), dmsPix(m_440));
        painter.end();
    }
}

void DMSParallelVector::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSVector::loadBaseAttr(s);
    if (version > 0) {
        removeObjectName(m_372->dmsName());
        m_372->loadBaseAttr(s);
    }
}

void DMSParallelVector::save(QDataStream &s)
{
    s << 1;             // version
    s << m_504->m_76;
    s << m_508->m_76;
    DMSBaseAttribute::save(s);
    m_372->saveBaseAttr(s);
}

DMSParallelVector::~DMSParallelVector()
{
    if (m_372) {
        delete m_372;
        m_372 = 0;
    }
}

void DMSParallelVector::setRelPoint(DMSPoint *point)
{
    m_508 = point;
    m_368 = point;
    if (m_504) {
        m_504->AddToRel(this);
        setModified(true);
    }
    m_508->AddToList(this);
    m_508->ModifyItems();
    m_500 = true;
}

void DMSParallelVector::setRelVector(DMSVector *vector)
{
    m_504 = vector;
    if (m_508) {
        m_504->AddToRel(this);
        setModified(true);
    }
    m_501 = true;
}

void DMSParallelVector::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSVector::saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

int DMSParallelVector::rtti() const
{
    return 0x522;
}
