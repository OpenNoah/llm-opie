// The ray from one point through a second one, up to the border of the screen.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include "dmsgeometry.h"
#include "dmspoint.h"
#include "dmsray.h"

#include "dmshostinit.h"

DMSRay::DMSRay(QCanvas *canvas)
    : DMSLine(canvas)
{
    DMSBaseAttribute::setDmsColor(s_colorRay);
    m_478 = false;
}

// Vendor bug: with an end point missing the vendor uses values never set; here they are 0.
void DMSRay::ComputePoint()
{
    if (m_478 && !dmsExist())
        return;
    if (!AdjustExist())
        return;
#ifdef __mips__
    double x1, y1;
#else
    double x1 = 0, y1 = 0;
#endif
    Tag_CDMSLine line HOST_ZERO;
    if (m_368) {
        x1 = m_368->m_368;
        y1 = m_368->m_376;
    }
    if (m_372) {
        line.x2 = m_372->m_368;
        line.y2 = m_372->m_376;
    }
    tag_CDMSPOINT *end = new tag_CDMSPOINT;
    if (!end)
        return;
    end->x = 0;
    end->y = 0;
    line.y1 = y1;
    line.x1 = x1;
    Ray(line, end);
    m_416 = x1;
    m_424 = y1;
    m_432 = end->x;
    m_440 = end->y;
    delete end;
    if (dmsNameShown()) {
        QCanvasItem *name = dmsNameItem();
        if (name) {
            name->setVisible(true);
            name->setX((m_368->m_368 + m_372->m_368) / 2);
            name->setY((m_368->m_376 + m_372->m_376) / 2);
        }
    }
}

DMSRay::~DMSRay()
{
}

void DMSRay::save(QDataStream &s)
{
    s << 1;             // version
    DMSLine::save(s);
}

void DMSRay::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSLine::load(s);
}

void DMSRay::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSLine::saveBaseAttr(s);
}

void DMSRay::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSLine::loadBaseAttr(s);
}

int DMSRay::rtti() const
{
    return 0x550;
}
