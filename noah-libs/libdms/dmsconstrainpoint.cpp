// A point that stays on another object, and its automatic movement along the object.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <math.h>

#include "dmscirclegugan.h"
#include "dmsconstrainpoint.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsthreepointangle.h"
#include "dmstriangle.h"
#include "dmsunmovepoint.h"
#include "dmshostinit.h"

static int s_lastCycle = -1;    // m_528 at the last call of isMoveCycleChange()
static int s_turns;             // counts the changes of direction of all points

DMSConstrainPoint::DMSConstrainPoint(QCanvas *canvas)
    : DMSPoint(canvas)
{
    DMSBaseAttribute::setDmsColor(s_colorConstrainPoint);
    m_520 = 0;
    m_512 = gDrawWidth;
    DMSPoint::setDmsLineWidth(3);
    m_292 = 1;
    m_444 = 0;
    m_496 = 0;
    m_504 = 0;
    m_528 = 0;
    m_412 = 0;
}

void DMSConstrainPoint::ComputePoint()
{
    switch (m_488) {
    case 770:
    case 771:
    case 1026:
    case 1027:
    case 1282:
    case 1795:
    case 1798:
        m_496 = m_368;
        m_504 = m_376;
        break;
    case 1796:
    case 1797:
        if (m_45) {
            DMSTriangle *triangle = (DMSTriangle *)m_492;
            triangle->getcoff();
            if (fabs(triangle->m_488) < 1e-6)
                m_496 = -triangle->m_496 / triangle->m_480;
            else if (fabs(triangle->m_480) < fabs(triangle->m_488))
                m_504 = (-triangle->m_480 * m_496 - triangle->m_496) / triangle->m_488;
            else
                m_496 = (-triangle->m_488 * m_504 - triangle->m_496) / triangle->m_480;
            tag_CDMSPOINT p3, p1, p2;
            double x1 = triangle->m_444->m_368;
            double y1 = triangle->m_444->m_376;
            double x2 = triangle->m_448->m_368;
            double y2 = triangle->m_448->m_376;
            p1.x = ScreenXtoX(x1);
            p1.y = ScreenYtoY(y1);
            p2.x = ScreenXtoX(x2);
            p2.y = ScreenYtoY(y2);
            p3.x = ScreenXtoX(triangle->m_452->m_368);
            p3.y = ScreenYtoY(triangle->m_452->m_376);
            tag_CDMSANGLEVALUE value;
            value = TreePointAngle(p3, p2, p1);
            if (m_488 == 1796) {
                triangle->m_512 = triangle->m_504 = value.angle;
            } else {
                triangle->m_512 = value.angle;
                triangle->m_504 = M_PI / 2;
            }
        }
        break;
    case 2058: {
        DMSIntervalStepGugan *line = (DMSIntervalStepGugan *)m_492;
        if (m_496 < line->m_416) {
            m_496 = line->m_416;
            m_504 = line->m_424;
        } else if (m_496 > line->m_432) {
            m_496 = line->m_432;
            m_504 = line->m_440;
        }
        break;
    }
    }
    DMSPoint::ComputePoint();
}

// One step of the movement. m_160 is the direction; m_528 counts the full cycles.
void DMSConstrainPoint::drawMoveCartoon()
{
    int turns = s_turns;
    switch (m_488) {
    case 2055:
    case 2056: {
        int x = dmsInt(m_368);
        if (m_160 == 0) {
            x -= m_48;
            if (x < m_520) {
                x = dmsInt(m_520);
                m_160 = 1;
                s_turns++;
            }
        } else {
            x += m_48;
            if (x > m_512) {
                x = dmsInt(m_512);
                m_160 = 0;
                s_turns++;
            }
        }
        m_368 = x;
        setXY(m_368, m_376);
        if (s_turns != 0 && turns != s_turns && s_turns % 2 == 0)
            m_528++;
        break;
    }
    case 2057: {
        DMSCircleGugan *item = (DMSCircleGugan *)m_492;
        DMSPoint *start = item->m_400;
        DMSPoint *center = item->m_404;
        int swing = item->m_480;
        double from = ArcToAngle(item->m_488) * M_PI / 180;
        double to = ArcToAngle(item->m_496) * M_PI / 180;
        double step = ArcToAngle(item->m_504) * M_PI / 180;
        if (to < from)
            to += 2 * M_PI;
        tag_CDMSPOINT p1, p2, p3;
        p1.x = ScreenXtoX(start->m_368);
        p1.y = ScreenYtoY(start->m_376);
        p2.x = ScreenXtoX(center->m_368);
        p2.y = ScreenYtoY(center->m_376);
        p3.x = ScreenXtoX(m_368);
        p3.y = ScreenYtoY(m_376);
        tag_CDMSANGLEVALUE value;
        value = TreePointAngle(p1, p2, p3);
        double angle = value.angle;
        if (angle > 2 * M_PI) {
            double rest = angle - 2 * M_PI;
            while (rest > 0) {
                angle = rest;
                rest = angle - 2 * M_PI;
            }
        } else if (angle < 0) {
            while (angle < 0)
                angle += 2 * M_PI;
        }
        while (angle < from)
            angle += 2 * M_PI;
        double turn = step;
        if (swing == 1) {
            if (m_160 == 1) {
                if (angle - step < from) {
                    m_160 = 0;
                    s_turns++;
                } else {
                    turn = 0 - step;
                }
            } else {
                if (step + angle > to) {
                    turn = 0 - step;
                    m_160 = !m_160;
                    s_turns++;
                }
            }
            if (s_turns != 0 && turns != s_turns && s_turns % 2 == 0)
                m_528++;
        } else {
            if (m_160 == 1) {
                if (angle - step < from) {
                    turn = to - from - step;
                    m_528++;
                } else {
                    turn = 0 - step;
                }
            } else {
                if (step + angle > to) {
                    turn = step + (from - to);
                    m_528++;
                }
            }
        }
        p1 = AngleSpinFormPoint(p3, p2, turn);
        m_368 = XtoScreenX(p1.x);
        m_376 = YtoScreenY(p1.y);
        setXY(m_368, m_376);
        break;
    }
    case 2058: {
        DMSIntervalStepGugan *item = (DMSIntervalStepGugan *)m_492;
        double step = item->m_528;
        double old = item->m_496;
        double length;
        m_512 = item->m_520;
        m_520 = item->m_512;
        if (item->m_536 == 1) {
            if (m_160 == 1) {
                length = old - step;
                if (length <= m_520) {
                    length = m_520;
                    m_160 = 0;
                    s_turns++;
                }
            } else {
                length = step + old;
                if (length >= m_512) {
                    length = m_512;
                    m_160 = !m_160;
                    s_turns++;
                }
            }
            if (s_turns != 0 && turns != s_turns && s_turns % 2 == 0)
                m_528++;
        } else {
            if (m_160 == 1) {
                length = old - step;
                if (length <= m_520) {
                    length = m_512;
                    m_528++;
                }
            } else {
                length = step + old;
                if (length >= m_512) {
                    length = m_520;
                    m_528++;
                }
            }
        }
        item->setLength(length);
        break;
    }
    default:
        qWarning("-----DMSConstrainPoint error cartoon------");
        break;
    }
}

DMSConstrainPoint::~DMSConstrainPoint()
{
}

// Vendor bug: the y coordinate is computed with ScreenXtoX(), not ScreenYtoY().
void DMSConstrainPoint::setY(double y)
{
    m_376 = y;
#ifdef NOAH_HOST_PORT
    m_384 = ScreenYtoY(y);
#else
    m_384 = ScreenXtoX(y);
#endif
    QCanvasItem::move(m_368, m_376);
}

void DMSConstrainPoint::setX(double x)
{
    m_368 = x;
    m_392 = ScreenXtoX(x);
}

void DMSConstrainPoint::save(QDataStream &s)
{
    s << 1;             // version
    s << m_488;
    DMSPoint::save(s);
}

void DMSConstrainPoint::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_488;
    DMSPoint::load(s);
}

void DMSConstrainPoint::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_488;
    DMSPoint::saveBaseAttr(s);
}

void DMSConstrainPoint::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_488;
    DMSPoint::loadBaseAttr(s);
}

// the wanted place; ComputePoint() moves it onto the object
void DMSConstrainPoint::setXY(double x, double y)
{
    m_496 = x;
    m_504 = y;
    if (m_45)
        ComputePoint();
    DMSPoint::setXY(m_496, m_504, true);
}

int DMSConstrainPoint::rtti() const
{
    return 770;
}

void DMSConstrainPoint::settype(int type)
{
    m_488 = type;
}

void DMSConstrainPoint::setItem(QCanvasItem *item)
{
    m_492 = item;
}

bool DMSConstrainPoint::isMoveCycleChange()
{
    if (s_lastCycle == -1) {
        s_lastCycle = m_528;
        return false;
    }
    if (s_lastCycle != m_528) {
        s_lastCycle = m_528;
        return true;
    }
    return false;
}
