// The perpendicular to a line through a point.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdlib.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsperpendicularline.h"
#include "dmspoint.h"

#include "dmshostinit.h"

// The second point of the line is the foot, or, for a point on the line itself, the corner of a
// triangle over a part of the line.
void DMSPerpendicularLine::ComputePoint()
{
    if (!m_480 || !m_484)
        return;
    double x1 = m_480->m_368->m_368;
    double y1 = m_480->m_368->m_376;
    double x2 = m_480->m_372->m_368;
    double y2 = m_480->m_372->m_376;
    if (sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)) <= 1e-5) {
        m_372->setXY(x1, y1, true);
        m_416 = x1;
        m_424 = y1;
        m_432 = x2;
        m_440 = y2;
        return;
    }
    Tag_CDMSLine line HOST_ZERO;
    line.x1 = x1;
    line.y1 = y1;
    line.x2 = x2;
    line.y2 = y2;
    tag_CDMSPOINT p;
    p.x = m_484->m_368;
    p.y = m_484->m_376;
    Tag_CDMSLine perpendicular;
    perpendicular = Perpendicular(p, line);
    tag_CDMSPOINT p1, p2;
    Line_two(perpendicular, &p1, &p2);
    m_416 = p1.x;
    m_424 = p1.y;
    m_432 = p2.x;
    m_440 = p2.y;
    int count = 0;
    tag_CDMSPOINT *foot = IntersectLines(line, perpendicular, &count);
    if (count == 2) {
        if (!foot)
            return;
        if (sqrt((foot->x - p.x) * (foot->x - p.x) + (foot->y - p.y) * (foot->y - p.y)) > 2) {
            m_372->setXY(foot->x, foot->y, true);
        } else {
            tag_CDMSPOINT *corner;
            tag_CDMSPOINT a, b, c;
            a.x = x1;
            a.y = y1;
            c.x = foot->x;
            c.y = foot->y;
            if (sqrt((c.x - x1) * (c.x - x1) + (c.y - y1) * (c.y - y1)) > 3) {
                corner = TwoPointTwoAngleFormTrianglePoint(a, c, M_PI / 4, M_PI / 2);
                if (corner) {
                    m_372->setXY(corner->x, corner->y, true);
                    free(corner);
                } else {
                    m_372->setXY(m_432, m_440, true);
                }
            } else {
                b.y = y2;
                b.x = x2;
                corner = TwoPointTwoAngleFormTrianglePoint(a, b, M_PI / 2, M_PI / 4);
                if (corner) {
                    m_372->setXY(corner->x, corner->y, true);
                    free(corner);
                } else {
                    m_372->setXY(m_432, m_440, true);
                }
            }
        }
        free(foot);
    } else if (foot) {
        free(foot);
    }
}

DMSPerpendicularLine::DMSPerpendicularLine(QCanvas *canvas)
    : DMSTwoLine(canvas)
{
    m_479 = false;
    m_478 = false;
    if (!m_372) {
        m_372 = new DMSPoint(canvas);
        m_372->setDmsHide(false);
        m_372->setXY(0, 0, true);
    }
}

DMSPerpendicularLine::~DMSPerpendicularLine()
{
}

void DMSPerpendicularLine::save(QDataStream &s)
{
    s << 1;             // version
    DMSTwoLine::save(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSPerpendicularLine::load(QDataStream &s)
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

void DMSPerpendicularLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSTwoLine::saveBaseAttr(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSPerpendicularLine::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSTwoLine::loadBaseAttr(s);
    if (version > 0) {
        m_368->loadBaseAttr(s);
        m_372->loadBaseAttr(s);
    }
}

int DMSPerpendicularLine::rtti() const
{
    return 0x514;
}
