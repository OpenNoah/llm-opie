// The parallel to a line through a point.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include <iostream>     // vendor: not used
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsparallelline.h"
#include "dmspoint.h"

#include "dmshostinit.h"

DMSParallelLine::DMSParallelLine(QCanvas *canvas)
    : DMSTwoLine(canvas)
{
    m_479 = false;
    m_478 = false;
    DMSBaseAttribute::setDmsColor(s_colorParallelLine);
    DMSBaseAttribute::setDmsLineWidth(1);
    m_372 = new DMSPoint(canvas);
    m_372->setDmsHide(false);
}

void DMSParallelLine::ComputePoint()
{
    if (!m_480 || !m_484)
        return;
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = m_480->m_416;
    line.y1 = m_480->m_424;
    line.x2 = m_480->m_432;
    line.y2 = m_480->m_440;
    tag_CDMSPOINT p;
    p.x = m_484->m_368;
    p.y = m_484->m_376;
    Tag_CDMSLine parallel;
    parallel = Line(p, line);
    m_416 = parallel.x2;
    m_424 = parallel.y2;
    m_432 = parallel.x1;
    m_440 = parallel.y1;
    double dx = m_480->m_372->m_368 - m_480->m_368->m_368;
    double dy = m_480->m_372->m_376 - m_480->m_368->m_376;
    m_372->setXY(p.x + dx, p.y + dy, true);
}

DMSParallelLine::~DMSParallelLine()
{
}

void DMSParallelLine::save(QDataStream &s)
{
    s << 1;             // version
    DMSTwoLine::save(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSParallelLine::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSTwoLine::load(s);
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

void DMSParallelLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSTwoLine::saveBaseAttr(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSParallelLine::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSTwoLine::loadBaseAttr(s);
    if (version > 0) {
        m_368->loadBaseAttr(s);
        m_372->loadBaseAttr(s);
    }
}

int DMSParallelLine::rtti() const
{
    return 0x513;
}
