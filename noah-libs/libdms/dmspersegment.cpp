// The perpendicular from a point to a line, ending at its foot.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspersegment.h"
#include "dmspoint.h"

#include "dmshostinit.h"

DMSPerSegment::DMSPerSegment(QCanvas *canvas)
    : DMSTwoLine(canvas)
{
    m_479 = false;
    m_478 = false;
    m_488 = allotName(NamePoint);
    DMSBaseAttribute::setDmsColor(s_colorPerSegment);
    m_372 = new DMSPoint(canvas);
    m_372->setDmsHide(true);
    m_372->setDmsNameStr(m_488);
    m_372->AddToList(this);
    m_372->setComputed();
}

DMSPerSegment::~DMSPerSegment()
{
}

void DMSPerSegment::ComputePoint()
{
    if (!m_480 || !m_484)
        return;
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = m_480->m_368->m_368;
    line.y1 = m_480->m_368->m_376;
    line.x2 = m_480->m_372->m_368;
    line.y2 = m_480->m_372->m_376;
    tag_CDMSPOINT p;
    p.x = m_484->m_368;
    p.y = m_484->m_376;
    Tag_CDMSLine segment;
    segment = PerpendicularSegment(p, line);
    m_416 = segment.x1;
    m_424 = segment.y1;
    m_432 = segment.x2;
    m_440 = segment.y2;
    m_372->setXY(segment.x2, segment.y2, true);
    m_372->m_412 = 0;
}

void DMSPerSegment::compute()
{
    DMSTwoLine::compute();
    m_372->setExist(dmsExist());
}

void DMSPerSegment::setDmsRelHide(bool hide)
{
    m_372->setDmsHide(hide);
}

void DMSPerSegment::save(QDataStream &s)
{
    s << 1;             // version
    s << m_480->m_76;
    s << m_484->m_76;
    s << m_488;
    DMSBaseAttribute::save(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSPerSegment::load(QDataStream &s)
{
    int version, id;
    s >> version;
    if (version > 0) {
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTwoLine line Point!!!");
            return;
        }
        setRelLine((DMSLine *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTwoLine point Point!!!");
            return;
        }
        setRelPoint((DMSPoint *)item);
        removeObjectName(m_488);
        s >> m_488;
    }
    DMSBaseAttribute::load(s);
    ComputePoint();
    if (dmsShown())
        QCanvasLine::show();
    if (version > 0) {
        if (!m_368 || !m_372) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        m_368->loadBaseAttr(s);
        m_372->loadBaseAttr(s);
    }
}

void DMSPerSegment::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSTwoLine::saveBaseAttr(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSPerSegment::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSTwoLine::loadBaseAttr(s);
    if (version > 0) {
        m_368->loadBaseAttr(s);
        m_372->loadBaseAttr(s);
    }
}

int DMSPerSegment::rtti() const
{
    return 0x533;
}
