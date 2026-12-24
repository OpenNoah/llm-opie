// A point bound to a line, circle, arc, conic or function graph.

#include <iostream>     // vendor: not used
#include "dmsnames.h"
#include "dmscolortable.h"

#include <math.h>
#include <stdlib.h>

#include "dmsarc.h"
#include "dmscircle.h"
#include "dmsellipse.h"
#include "dmsfan.h"
#include "dmsfiveconic.h"
#include "dmsfunction.h"
#include "dmsfunctionconic.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmshyperbola.h"
#include "dmsline.h"
#include "dmsobjectlist.h"
#include "dmsonpoint.h"
#include "dmsparabola.h"

#include "dmshostinit.h"

static int s_lastCycle = -1;    // m_536 at the last call of isMoveCycleChange()
static int s_turns;             // counts the changes of direction of all points

// brings an angle into 0 ... 2 pi
double adjustAngleToPi(double angle)
{
    if (angle > 2 * M_PI) {
        while (angle > 2 * M_PI)
            angle -= 2 * M_PI;
    } else if (angle < 0) {
        while (angle < 0)
            angle += 2 * M_PI;
    }
    return angle;
}

// The point (x, y) on the line through (x1, y1) and the centre (x2, y2) with the distance r from
// (x1, y1), the one that is nearer to (x2, y2).
void CalPointOnCircle(double x1, double y1, double x2, double y2, double r, double &x, double &y)
{
    if (y1 != y2) {
        double a = -2 * x1 * x2 + x1 * x1 + x2 * x2 - 2 * y1 * y2 + y1 * y1 + y2 * y2;
        double b = -2 * y1 * y1 * y1 + 4 * x1 * x2 * y1 - 2 * x1 * x1 * y1 - 2 * x2 * x2 * y1
                   - 2 * y1 * y2 * y2 + 4 * y1 * y1 * y2;
        double c = -2 * x1 * x2 * y1 * y1 - r * r * y1 * y1 + x2 * x2 * y1 * y1 + y1 * y1 * y1 * y1
                   - r * r * y2 * y2 - 2 * y1 * y1 * y1 * y2 + x1 * x1 * y1 * y1
                   + y1 * y1 * y2 * y2 + 2 * r * r * y1 * y2;
        double ya = (-b + sqrt(b * b - 4 * a * c)) / (2 * a);
        double yb = (-b - sqrt(b * b - 4 * a * c)) / (2 * a);
        double xa = (x1 * ya - x1 * y2 - x2 * ya + x2 * y1) / (y1 - y2);
        double xb = (x1 * yb - x1 * y2 - x2 * yb + x2 * y1) / (y1 - y2);
        if ((x2 - xa) * (x2 - xa) + (y2 - ya) * (y2 - ya) < (x2 - xb) * (x2 - xb) + (y2 - yb) * (y2 - yb)) {
            x = xa;
            y = ya;
        } else {
            x = xb;
            y = yb;
        }
    } else {
        if (x1 == x2)
            return;
        double a = -2 * x1 * x2 + x1 * x1 + x2 * x2 - 2 * y1 * y2 + y1 * y1 + y2 * y2;
        double b = -2 * y1 * y1 * x1 + 4 * x1 * x1 * x2 - 2 * x1 * x2 * x2 + 4 * x1 * y2 * y1
                   - 2 * x1 * x1 * x1 - 2 * x1 * y2 * y2;
        double c = -2 * x1 * x1 * y1 * y2 + x1 * x1 * y1 * y1 - 2 * x1 * x1 * x1 * x2
                   + x1 * x1 * y2 * y2 + x1 * x1 * x2 * x2 - r * r * x1 * x1 - r * r * x2 * x2
                   + x1 * x1 * x1 * x1 + 2 * r * r * x1 * x2;
        double xa = (-b + sqrt(b * b - 4 * a * c)) / (2 * a);
        double xb = (-b - sqrt(b * b - 4 * a * c)) / (2 * a);
        double ya = (x1 * y2 - y1 * x2 + y1 * xa - y2 * xa) / (x1 - x2);
        double yb = (x1 * y2 - y1 * x2 + y1 * xb - y2 * xb) / (x1 - x2);
        if ((x2 - xa) * (x2 - xa) + (y2 - ya) * (y2 - ya) < (x2 - xb) * (x2 - xb) + (y2 - yb) * (y2 - yb)) {
            x = xa;
            y = ya;
        } else {
            x = xb;
            y = yb;
        }
    }
}

// The points where a line leaves the drawing, in screen coordinates; p1 is the one on the side of
// the start point.
void intersectPointLineScreen(DMSLine *line, tag_CDMSPOINT &p1, tag_CDMSPOINT &p2)
{
    double left = ScreenXtoX(0);
    double right = ScreenXtoX(DmsWidth);
    double top = ScreenYtoY(0);
    double bottom = ScreenYtoY(DmsHeigth);
    double xa, ya, xb, yb;
    Tag_CDMSLine l;
    l.x1 = ScreenXtoX(line->m_368->m_368);
    l.y1 = ScreenYtoY(line->m_368->m_376);
    l.x2 = ScreenXtoX(line->m_372->m_368);
    l.y2 = ScreenYtoY(line->m_372->m_376);
    Tag_CDMSLine c = Coefficient(l);
    if (fabs(c.b) < 1e-9) {
        if ((l.y1 - l.y2) * (l.y1 - bottom) > 0) {
            xa = 0 - c.c / c.a;
            ya = top;
            xb = 0 - c.c / c.a;
            yb = bottom;
        } else {
            xa = 0 - c.c / c.a;
            ya = bottom;
            xb = 0 - c.c / c.a;
            yb = top;
        }
    } else if (fabs(c.a) < 1e-9) {
        if ((l.x1 - l.x2) * (l.x1 - left) > 0) {
            xa = right;
            ya = 0 - c.c / c.b;
            xb = left;
            yb = 0 - c.c / c.b;
        } else {
            xa = left;
            ya = 0 - c.c / c.b;
            xb = right;
            yb = 0 - c.c / c.b;
        }
    } else {
        double x1, y1;
        double t1 = -(c.c + c.a * left) / c.b;
        if (t1 < bottom) {
            y1 = bottom;
            x1 = -(c.b * bottom + c.c) / c.a;
        } else if (t1 > top) {
            y1 = top;
            x1 = -(c.b * top + c.c) / c.a;
        } else {
            x1 = left;
            y1 = t1;
        }
        double x2, y2;
        double t2 = -(c.c + c.a * right) / c.b;
        if (t2 < bottom) {
            y2 = bottom;
            x2 = -(c.b * bottom + c.c) / c.a;
        } else if (t2 > top) {
            y2 = top;
            x2 = -(c.b * top + c.c) / c.a;
        } else {
            x2 = right;
            y2 = t2;
        }
        if ((l.y1 - l.y2) * (l.y1 - y1) > 0) {
            xa = x2;
            ya = y2;
            xb = x1;
            yb = y1;
        } else {
            xa = x1;
            ya = y1;
            xb = x2;
            yb = y2;
        }
    }
    p1.x = XtoScreenX(xa);
    p1.y = YtoScreenY(ya);
    p2.x = XtoScreenX(xb);
    p2.y = YtoScreenY(yb);
}

DMSONPoint::DMSONPoint(QCanvas *canvas)
    : DMSPoint(canvas)
{
    m_500 = 0;
    m_524 = 0;
    m_528 = 0;
    QCanvasPolygonalItem::setPen(QPen(Qt::blue, 0, Qt::SolidLine));
    QCanvasPolygonalItem::setBrush(QBrush(Qt::green, Qt::SolidPattern));
    SetFocus(false);
    DMSPoint::setXY(0, 0, true);
    m_504 = false;
    m_512 = 0;
    m_496 = true;
    m_497 = false;
    m_520 = 0;
    m_444 = 0;
    m_536 = 0;
    m_292 = 1;
}

DMSONPoint::~DMSONPoint()
{
}

int DMSONPoint::rtti() const
{
    return 773;
}

void DMSONPoint::SetFocus(bool on)
{
    if (on) {
        m_400 = 8;
        m_404 = Qt::blue;
    } else {
        m_400 = 5;
        m_404 = Qt::green;
    }
    setSize(m_400, m_400);
    setPen(QPen(m_404, 0, Qt::SolidLine));
    setBrush(QBrush(m_404, Qt::SolidPattern));
    updateItem();
}

// the place of the point on a line: m_488 in parts of the distance from the start to the end point
void DMSONPoint::calLineXY(double &x, double &y, DMSLine *line)
{
    double dy = line->m_368->m_376 - line->m_372->m_376;
    double dx = line->m_368->m_368 - line->m_372->m_368;
    double length = sqrt(dx * dx + dy * dy);
    if (fabs(line->m_368->m_368 - line->m_372->m_368) > 2) {
        double angle = atan2(ScreenYtoY(line->m_372->m_376) - ScreenYtoY(line->m_368->m_376),
                             ScreenXtoX(line->m_372->m_368) - ScreenXtoX(line->m_368->m_368));
        if (angle < 0)
            angle += 2 * M_PI;
        x = line->m_368->m_368 + length * m_488 * cos(angle);
        y = line->m_368->m_376 - length * m_488 * sin(angle);
    } else {
        x = line->m_368->m_368;
        if (line->m_368->m_376 < line->m_372->m_376)
            y = line->m_368->m_376 + length * m_488;
        else
            y = line->m_368->m_376 - length * m_488;
    }
}

// The place of the point on its object. Vendor bug: for a place that is out of range y becomes an
// x coordinate, that of the line's end point or that of the centre. Vendor bug: with m_496 false (line too short, or a point
// read from a file on a segment of fixed length) the vendor uses two values it never set; off the
// device the point stays where it is.
void DMSONPoint::ComputePoint()
{
    switch (m_500->rtti() & 0xff00) {
    case 0x500: {
        DMSLine *line = (DMSLine *)m_500;
        if (!line->m_165) {
            setExist(false);
            return;
        }
        if (!m_165)
            setExist(true);
#ifdef __mips__
        double oldX, oldY;
#else
        double oldX = m_368, oldY = m_376;
#endif
        if (m_488 > 1e100 || m_488 < -1e100) {
            m_488 = 0;
#ifdef NOAH_HOST_PORT
            setXY(line->m_368->m_368, line->m_368->m_376, true);
#else
            setXY(line->m_368->m_368, line->m_372->m_368, true);
#endif
        } else if (m_496) {
            double x = 0;
            double y = 0;
            calLineXY(x, y, line);
            setXY(x, y, true);
        } else {
            setXY(oldX, oldY, true);
        }
        break;
    }
    case 0x400:
        switch (m_500->rtti() & 0xfff0) {
        case 0x420:
            if (m_497) {
                DMSArc *arc = (DMSArc *)m_500;
                if (!arc->m_165) {
                    setExist(false);
                    return;
                }
                setExist(true);
                if (m_512 > 1e100 || m_512 < -1e100) {
                    m_512 = 0;
#ifdef NOAH_HOST_PORT
                    setXY(arc->getCenter()->m_368, arc->getCenter()->m_376, true);
#else
                    setXY(arc->getCenter()->m_368, arc->getCenter()->m_368, true);
#endif
                } else {
                    double x = arc->getCenter()->m_368 + arc->m_400 * cos(m_512);
                    double y = arc->getCenter()->m_376 - arc->m_400 * sin(m_512);
                    setXY(x, y, true);
                }
            }
            break;
        case 0x430:
            if (m_497) {
                DMSFan *fan = (DMSFan *)m_500;
                if (!fan->m_165) {
                    setExist(false);
                    return;
                }
                setExist(true);
                if (m_512 > 1e100 || m_512 < -1e100) {
                    m_512 = 0;
#ifdef NOAH_HOST_PORT
                    setXY(fan->getCenter()->m_368, fan->getCenter()->m_376, true);
#else
                    setXY(fan->getCenter()->m_368, fan->getCenter()->m_368, true);
#endif
                } else {
                    double x = fan->getCenter()->m_368 + fan->m_384 * cos(m_512);
                    double y = fan->getCenter()->m_376 - fan->m_384 * sin(m_512);
                    setXY(x, y, true);
                }
            }
            break;
        case 0x410:
        case 0x440:
            if (m_497) {
                DMSCircle *circle = (DMSCircle *)m_500;
                if (!circle->m_165) {
                    setExist(false);
                    return;
                }
                setExist(true);
                if (m_512 > 1e100 || m_512 < -1e100) {
                    m_512 = 0;
#ifdef NOAH_HOST_PORT
                    setXY(circle->getCenter()->m_368, circle->getCenter()->m_376, true);
#else
                    setXY(circle->getCenter()->m_368, circle->getCenter()->m_368, true);
#endif
                } else {
                    double x = circle->getCenter()->m_368 + circle->m_384 * cos(m_512);
                    double y = circle->getCenter()->m_376 - circle->m_384 * sin(m_512);
                    setXY(x, y, true);
                }
            }
            break;
        }
        break;
    case 0x600:
        switch (m_500->rtti() & 0xfff0) {
#define ON_CONIC(CLASS, POINTS) { \
            CLASS *conic = (CLASS *)m_500; \
            if (!conic->m_165) { \
                setExist(false); \
                return; \
            } \
            setExist(true); \
            int count = conic->POINTS.size(); \
            if (m_520 >= count) \
                m_520 = LAST_INDEX(count); \
            tag_CDMSPOINT p = conic->getPoint(m_520); \
            setXY(p.x, p.y, true); \
            break; \
        }
        case 0x620:
            ON_CONIC(DMSEllipse, m_360)
        case 0x630:
            ON_CONIC(DMSHyperbola, m_360)
        case 0x640:
            ON_CONIC(DMSParabola, m_360)
        case 0x610:
            ON_CONIC(DMSFiveConic, m_392)
        case 0x650:
            ON_CONIC(DMSFunctionConic, m_364)
        }
        break;
    case 0xc00:
        if (m_500->rtti() == 0xc50) {
            DMSFunction *function = (DMSFunction *)m_500;
            if (!function->m_165) {
                setExist(false);
                return;
            }
            setExist(true);
            int count = function->m_360.size();
#ifndef __mips__
            if (!count)     // no points: nothing to read, the point stays
                break;
#endif
            if (m_520 >= count)
                m_520 = LAST_INDEX(count);
            tag_CDMSPOINT p = function->m_400[m_520];
            qDebug("max=%d,indexConnic=%d,p.x=%d,p.y=%d", count, m_520, (int)p.x, (int)p.y);
            setXY(p.x, p.y, true);
        } else if (m_500->rtti() == 0xc80) {
            qDebug("333333333");
            DMSFunction *function = (DMSFunction *)m_500;
            if (!function->m_165) {
                qDebug("44444");
                setExist(false);
                return;
            }
            setExist(true);
            int count = function->m_360.size();
#ifndef __mips__
            if (!count)     // no points: nothing to read, the point stays
                break;
#endif
            if (m_520 >= count)
                m_520 = LAST_INDEX(count);
            tag_CDMSPOINT p = function->m_400[m_520];
            qDebug("max=%d,indexConnic=%d,p.x=%d,p.y=%d", count, m_520, (int)p.x, (int)p.y);
            setXY(p.x, p.y, true);
        }
        break;
    }
    DMSPoint::ComputePoint();
}

// One step of the automatic movement. m_160 is the direction; m_536 counts the full cycles.
static inline tag_CDMSPOINT pointOf(DMSFunction *function, int i)
{
    return function->m_400[i];
}

void DMSONPoint::drawMoveCartoon()
{
    int turns = s_turns;
    switch (m_500->rtti() & 0xff00) {
    case 0x500: {
        DMSLine *line = (DMSLine *)m_500;
        tag_CDMSPOINT p2, p1;
        switch (line->rtti() & 0xfff0) {
        case 0x520:
        case 0x530:
        case 0x540:
        case 0x560: {
            double dy = line->m_368->m_376 - line->m_372->m_376;
            double dx = line->m_368->m_368 - line->m_372->m_368;
            double length = sqrt(dx * dx + dy * dy);
            double step = m_48 / length;
            if (m_160 == 1) {
                m_488 -= step;
                if (m_488 < 0) {
                    m_488 = 0;
                    m_160 = 0;
                    s_turns++;
                }
            } else {
                m_488 += step;
                if (m_488 > 1) {
                    m_488 = 1;
                    m_160 = 1;
                    s_turns++;
                }
            }
            break;
        }
        case 0x550: {
            intersectPointLineScreen(line, p1, p2);
            double dy = line->m_368->m_376 - p2.y;
            double dx = line->m_368->m_368 - p2.x;
            double length = sqrt(dx * dx + dy * dy);
            double step = m_48 / length;
            if (m_160 == 1) {
                m_488 -= step;
                if (m_488 < 0) {
                    m_488 = 0;
                    m_160 = 0;
                    s_turns++;
                }
            } else {
                m_488 += step;
                double x = 0;
                double y = 0;
                calLineXY(x, y, (DMSLine *)m_500);
                if (x < 0 || x >= DmsWidth || y < 0 || y >= DmsHeigth) {
                    m_160 = 1;
                    m_488 -= step;
                    s_turns++;
                }
            }
            break;
        }
        default: {
            intersectPointLineScreen(line, p2, p1);
            double dy = p2.y - p1.y;
            double dx = p2.x - p1.x;
            double length = sqrt(dx * dx + dy * dy);
            double step = m_48 / length;
            if (m_160 == 1) {
                m_488 -= step;
                double x = 0;
                double y = 0;
                calLineXY(x, y, (DMSLine *)m_500);
                if (x < 0 || x >= DmsWidth || y < 0 || y >= DmsHeigth) {
                    m_160 = 0;
                    m_488 += step;
                    s_turns++;
                }
            } else {
                m_488 += step;
                double x = 0;
                double y = 0;
                calLineXY(x, y, (DMSLine *)m_500);
                if (x < 0 || x >= DmsWidth || y < 0 || y >= DmsHeigth) {
                    m_160 = 1;
                    m_488 -= step;
                    s_turns++;
                }
            }
            break;
        }
        }
        if (s_turns != 0 && turns != s_turns && s_turns % 2 == 0)
            m_536++;
        break;
    }
    case 0x400:
        switch (m_500->rtti() & 0xfff0) {
        case 0x410:
        case 0x440: {
            DMSCircle *circle = (DMSCircle *)m_500;
            double step = m_48 / circle->m_384;
            if (m_160 == 1) {
                m_512 -= step;
                if (m_512 < 0) {
                    m_512 += 2 * M_PI;
                    m_536++;
                }
            } else {
                m_512 += step;
                if (m_512 > 2 * M_PI) {
                    m_512 -= 2 * M_PI;
                    m_536++;
                }
            }
            break;
        }
        case 0x420: {
            DMSArc *arc = (DMSArc *)m_500;
            double from = adjustAngleToPi(arc->m_368 * M_PI / 180);
            double extent = adjustAngleToPi(arc->m_372 * M_PI / 180);
            m_512 = adjustAngleToPi(m_512);
            double step = m_48 / arc->m_400;
            while (m_512 < from)
                m_512 += 2 * M_PI;
            if (m_160 == 1) {
                m_512 -= step;
                if (m_512 < from) {
                    m_512 = from;
                    m_160 = 0;
                    s_turns++;
                }
            } else {
                m_512 += step;
                if (m_512 > from + extent) {
                    m_512 = from + extent;
                    m_160 = !m_160;
                    s_turns++;
                }
            }
            if (s_turns != 0 && turns != s_turns && s_turns % 2 == 0)
                m_536++;
            break;
        }
        case 0x430: {
            DMSFan *fan = (DMSFan *)m_500;
            double from = adjustAngleToPi(fan->m_448 * M_PI / 180);
            double extent = adjustAngleToPi(fan->m_452 * M_PI / 180);
            m_512 = adjustAngleToPi(m_512);
            double step = m_48 / fan->m_384;
            while (m_512 < from)
                m_512 += 2 * M_PI;
            if (m_160 == 1) {
                m_512 -= step;
                if (m_512 < from) {
                    m_512 = from;
                    m_160 = 0;
                    s_turns++;
                }
            } else {
                m_512 += step;
                if (m_512 > from + extent) {
                    m_512 = from + extent;
                    m_160 = !m_160;
                    s_turns++;
                }
            }
            if (s_turns != 0 && turns != s_turns && s_turns % 2 == 0)
                m_536++;
            break;
        }
        }
        break;
    case 0x600:
        switch (m_500->rtti() & 0xfff0) {
#define MOVE_ON_CONIC(CLASS, POINTS) { \
            CLASS *conic = (CLASS *)m_500; \
            int count = conic->POINTS.size(); \
            if (m_160 == 0) { \
                m_520 += m_48; \
                if (m_520 >= count) { \
                    m_520 = 0; \
                    m_536++; \
                } \
            } else { \
                m_520 -= m_48; \
                if (m_520 < 0) { \
                    m_520 = LAST_INDEX(count); \
                    m_536++; \
                } \
            } \
            updateItem(); \
            break; \
        }
        case 0x620:
            MOVE_ON_CONIC(DMSEllipse, m_360)
        case 0x630:
            MOVE_ON_CONIC(DMSHyperbola, m_360)
        case 0x640:
            MOVE_ON_CONIC(DMSParabola, m_360)
        case 0x610:
            MOVE_ON_CONIC(DMSFiveConic, m_392)
        case 0x650:
            MOVE_ON_CONIC(DMSFunctionConic, m_364)
        }
        break;
    case 0xc00:
        // 400: no point here
#define MOVE_ON_FUNCTION { \
            DMSFunction *function = (DMSFunction *)m_500; \
            int count = function->m_360.size(); \
            int old = m_520; \
            tag_CDMSPOINT p; \
            if (m_160 == 0) { \
                m_520 += m_48; \
                if (m_520 >= count) { \
                    m_520 = old; \
                    m_160 = 1; \
                    s_turns++; \
                    break; \
                } \
                p = function->m_400[m_520]; \
                while (p.x >= gOutside) { \
                    m_520 += m_48; \
                    if (m_520 >= count) { \
                        m_520 = old; \
                        m_160 = 1; \
                        break; \
                    } \
                    p = pointOf(function, m_520); \
                } \
            } else { \
                m_520 -= m_48; \
                if (m_520 < 0) { \
                    m_520 = old; \
                    m_160 = 0; \
                    s_turns++; \
                    break; \
                } \
                p = function->m_400[m_520]; \
                while (p.x >= gOutside) { \
                    m_520 -= m_48; \
                    if (m_520 < 0) { \
                        m_520 = old; \
                        m_160 = 0; \
                        break; \
                    } \
                    p = pointOf(function, m_520); \
                } \
            } \
            if (s_turns != 0 && turns != s_turns && s_turns % 2 == 0) \
                m_536++; \
        }
        if (m_500->rtti() == 0xc50)
            MOVE_ON_FUNCTION
        else if (m_500->rtti() == 0xc80)
            MOVE_ON_FUNCTION
        break;
    }
    setModified(true);
}

// The length of the object, or its number of points. Vendor bug: twice the length for arcs and
// fans (pi / 180 on top of 2 * pi).
double DMSONPoint::getObjectMaxLenght()
{
    double length = 0;
    switch (m_500->rtti() & 0xff00) {
    case 0x500: {
        DMSLine *line = (DMSLine *)m_500;
        double x1, y1, x2, y2;
        tag_CDMSPOINT p1, p2;
        switch (line->rtti() & 0xfff0) {
        case 0x520:
        case 0x530:
        case 0x540:
        case 0x560:
            x1 = line->m_368->m_368;
            y1 = line->m_368->m_376;
            x2 = line->m_372->m_368;
            y2 = line->m_372->m_376;
            break;
        case 0x550:
            intersectPointLineScreen(line, p2, p1);
            x1 = line->m_368->m_368;
            y1 = line->m_368->m_376;
            x2 = p1.x;
            y2 = p1.y;
            break;
        default:
            intersectPointLineScreen(line, p1, p2);
            x1 = p1.x;
            y1 = p1.y;
            x2 = p2.x;
            y2 = p2.y;
            break;
        }
        length = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
        break;
    }
    case 0x400:
        switch (m_500->rtti() & 0xfff0) {
        case 0x410:
        case 0x440:
            length = 2 * M_PI * ((DMSCircle *)m_500)->m_384;
            break;
        case 0x420: {
            DMSArc *arc = (DMSArc *)m_500;
            length = 2 * M_PI * arc->m_400;
            arc->setXYArc();
            length = length * arc->m_448 / 180;
            break;
        }
        case 0x430: {
            DMSFan *fan = (DMSFan *)m_500;
            length = 2 * M_PI * fan->m_384 * fan->m_452 / 180;
            break;
        }
        }
        // no break in the vendor's code either; nothing below fits a circle
    case 0x600:
        switch (m_500->rtti() & 0xfff0) {
        case 0x620:
            length = ((DMSEllipse *)m_500)->m_360.size();
            break;
        case 0x630:
            length = ((DMSHyperbola *)m_500)->m_360.size();
            break;
        case 0x640:
            length = ((DMSParabola *)m_500)->m_360.size();
            break;
        case 0x610:
            length = ((DMSFiveConic *)m_500)->m_392.size();
            break;
        case 0x650:
            length = ((DMSFunctionConic *)m_500)->m_364.size();
            break;
        }
        break;
    case 0xc00:
        if (m_500->rtti() == 0xc50) {
            DMSFunction *function = (DMSFunction *)m_500;
            int count = function->m_360.size();
            length = count;
        } else if (m_500->rtti() == 0xc80) {
            DMSFunction *function = (DMSFunction *)m_500;
            int count = function->m_360.size();
            length = count;
        }
        break;
    }
    return length;
}

// one step towards another point
void DMSONPoint::drawMovePoint(DMSPoint *target, int distance)
{
    tag_CDMSPOINT p;
    switch (m_500->rtti() & 0xff00) {
    case 0x500: {
        DMSLine *line = (DMSLine *)m_500;
        Tag_CDMSLine l;
        tag_CDMSPOINT p1, p2;
        switch (line->rtti() & 0xfff0) {
        case 0x520:
        case 0x530:
        case 0x540:
        case 0x560:
            l.x1 = line->m_368->m_368;
            l.y1 = line->m_368->m_376;
            l.x2 = line->m_372->m_368;
            l.y2 = line->m_372->m_376;
            break;
        case 0x550:
            intersectPointLineScreen(line, p2, p1);
            l.x1 = line->m_368->m_368;
            l.y1 = line->m_368->m_376;
            l.x2 = p1.x;
            l.y2 = p1.y;
            break;
        default:
            intersectPointLineScreen(line, p1, p2);
            l.x1 = p1.x;
            l.y1 = p1.y;
            l.x2 = p2.x;
            l.y2 = p2.y;
            break;
        }
        double step = distance / sqrt((l.x1 - l.x2) * (l.x1 - l.x2) + (l.y1 - l.y2) * (l.y1 - l.y2));
        if (target->getRTTI() == 773 && m_500 == ((DMSONPoint *)target)->m_500) {
            DMSONPoint *point = (DMSONPoint *)target;
            if (fabs(point->m_488 - m_488) < 0.05) {
                m_488 = point->m_488;
                m_504 = false;
            } else if (point->m_488 > m_488) {
                m_488 += step;
            } else {
                m_488 -= step;
            }
        } else {
            p.x = target->m_368;
            p.y = target->m_376;
            double place = 0;
            Tag_CDMSLine foot;
            foot = PerpendicularSegment(p, l);
            if ((foot.x2 - l.x1) * (foot.x2 - l.x2) < 0 || (foot.y2 - l.y1) * (foot.y2 - l.y2) < 0) {
                line->getcoef();
                if (fabs(line->m_376) < fabs(line->m_384))
                    place = (foot.x2 - line->m_368->m_368) / (line->m_372->m_368 - line->m_368->m_368);
                else
                    place = (foot.y2 - line->m_368->m_376) / (line->m_372->m_376 - line->m_368->m_376);
            } else {
                double d1 = sqrt((p.x - l.x1) * (p.x - l.x1) + (p.y - l.y1) * (p.y - l.y1));
                double d2 = sqrt((p.x - l.x2) * (p.x - l.x2) + (p.y - l.y2) * (p.y - l.y2));
                if (d1 > d2)
                    place = 1;
            }
            if (fabs(place - m_488) < 0.05) {
                m_488 = place;
                m_504 = false;
            } else if (place > m_488) {
                m_488 += step;
            } else {
                m_488 -= step;
            }
        }
        break;
    }
    case 0x400:
        switch (m_500->rtti() & 0xfff0) {
        case 0x410:
        case 0x440: {
            DMSCircle *circle = (DMSCircle *)m_500;
            double r = circle->m_384;
            DMSPoint *center = circle->getCenter();
            double angle;
            if (center->x() == target->x()) {
                if (center->y() == target->y()) {
                    m_504 = false;
                    break;
                } else if (center->y() < target->y()) {
                    angle = 1.5 * M_PI;
                } else {
                    angle = M_PI / 2;
                }
            } else {
                angle = atan2(ScreenYtoY(target->y()) - ScreenYtoY(center->y()),
                              ScreenXtoX(target->x()) - ScreenXtoX(center->x()));
                if (angle < 0)
                    angle += 2 * M_PI;
            }
            m_512 = adjustAngleToPi(m_512);
            if (m_512 < 0)
                m_512 += 2 * M_PI;
            if (fabs(m_512 - angle) <= 0.05) {
                m_512 = angle;
                m_504 = false;
            } else if (m_512 > angle) {
                if (m_512 - angle > M_PI)
                    m_512 += distance / r;
                else
                    m_512 -= distance / r;
            } else {
                if (angle - m_512 > M_PI)
                    m_512 -= distance / r;
                else
                    m_512 += distance / r;
            }
            break;
        }
#define MOVE_ON_ARC(CLASS, RADIUS, FROM, PREPARE, EXTENT) { \
            CLASS *arc = (CLASS *)m_500; \
            double r = arc->RADIUS; \
            DMSPoint *center = arc->getCenter(); \
            double angle; \
            if (center->x() == target->x()) { \
                if (center->y() == target->y()) \
                    break; \
                else if (center->y() < target->y()) \
                    angle = 1.5 * M_PI; \
                else \
                    angle = M_PI / 2; \
            } else { \
                angle = atan2(ScreenYtoY(target->y()) - ScreenYtoY(center->y()), \
                              ScreenXtoX(target->x()) - ScreenXtoX(center->x())); \
            } \
            angle = adjustAngleToPi(angle); \
            double from = adjustAngleToPi(arc->FROM * M_PI / 180); \
            PREPARE \
            double extent = adjustAngleToPi(arc->EXTENT * M_PI / 180); \
            if (fabs(m_512 - angle) <= 0.05) { \
                m_512 = angle; \
                m_504 = false; \
                break; \
            } \
            double to = from + extent; \
            double step = distance / r; \
            m_512 = adjustAngleToPi(m_512); \
            double a = angle; \
            if (angle < from) \
                a = angle + 2 * M_PI; \
            if (a < to) { \
                if (m_512 > angle) { \
                    if (m_512 - angle > M_PI) \
                        m_512 += step; \
                    else \
                        m_512 -= step; \
                } else { \
                    if (angle - m_512 > M_PI) \
                        m_512 -= step; \
                    else \
                        m_512 += step; \
                } \
            } else { \
                double d1 = fabs(from - angle); \
                double d2 = fabs(2 * M_PI - (to - angle)); \
                if (d1 > 2 * M_PI) \
                    d1 -= 2 * M_PI; \
                if (d2 > 2 * M_PI) \
                    d2 -= 2 * M_PI; \
                if (d1 < d2) { \
                    m_512 -= step; \
                    m_512 = adjustAngleToPi(m_512); \
                    if (m_512 < from && m_512 + 2 * M_PI > to) \
                        m_512 = from; \
                } else { \
                    m_512 += step; \
                    m_512 = adjustAngleToPi(m_512); \
                    if (m_512 < from) \
                        m_512 += 2 * M_PI; \
                    if (to - m_512 < 0.05) \
                        m_512 = to; \
                } \
            } \
            break; \
        }
        case 0x420:
            MOVE_ON_ARC(DMSArc, m_400, m_368, arc->setXYArc();, m_448)
        case 0x430:
            MOVE_ON_ARC(DMSFan, m_384, m_448, , m_452)
        }
        break;
    }
    setModified(true);
}

// the point nearest to (x, y)
unsigned int DMSONPoint::getArrayIndex(QPointArray &points, double x, double y)
{
#ifndef __mips__
    if (!points.size())     // no points: nothing to read
        return 0;
#endif
    int count = points.size();
    unsigned int index = 0;
    double min = fabs(points.at(0).x() - x) + fabs(points.at(0).y() - y);
    for (int i = 1; i < count; i++) {
        double d = fabs(points.at(i).x() - x) + fabs(points.at(i).y() - y);
        if (d < min) {
            min = d;
            index = i;
        }
    }
    return index;
}

int DMSONPoint::getArrayIndex(tag_CDMSPOINT *points, int count, double x, double y)
{
#ifndef __mips__
    if (count <= 0)     // no points: nothing to read
        return 0;
#endif
    int index = 0;
    double min = fabs(points[0].x - x) + fabs(points[0].y - y);
    for (int i = 1; i < count; i++) {
        double d = fabs(points[i].x - x) + fabs(points[i].y - y);
        if (d < min) {
            min = d;
            index = i;
        }
    }
    return index;
}

// the point is dragged by the pen
void DMSONPoint::drawMoveing(QPoint &pos)
{
    switch (m_500->rtti() & 0xff00) {
    case 0x500: {
        DMSLine *line = (DMSLine *)m_500;
        if (fabs(line->m_372->m_368 - line->m_368->m_368) > 2) {
            double x1, y1, x2, y2;
            tag_CDMSPOINT p1, p2;
            switch (line->rtti() & 0xfff0) {
            case 0x520:
            case 0x530:
            case 0x540:
            case 0x560:
                x1 = line->m_368->m_368;
                y1 = line->m_368->m_376;
                x2 = line->m_372->m_368;
                y2 = line->m_372->m_376;
                break;
            case 0x550:
                intersectPointLineScreen(line, p2, p1);
                x1 = line->m_368->m_368;
                y1 = line->m_368->m_376;
                x2 = p1.x;
                y2 = p1.y;
                break;
            default:
                intersectPointLineScreen(line, p1, p2);
                y1 = p1.y;
                x1 = p1.x;
                x2 = p2.x;
                y2 = p2.y;
                break;
            }
            line->getcoef();
            if (fabs(line->m_376) < fabs(line->m_384)) {
                double max, min;
                if (x1 > x2) {
                    max = x1;
                    min = x2;
                } else {
                    max = x2;
                    min = x1;
                }
                double x = pos.x();
                if (x >= max)
                    x = max - 1;
                else if (x <= min)
                    x = min + 1;
                m_488 = fabs((x - line->m_368->m_368) / (line->m_372->m_368 - line->m_368->m_368));
                if ((line->m_368->m_368 - line->m_372->m_368) * (line->m_368->m_368 - x) < 0)
                    m_488 = 0 - m_488;
            } else {
                double max, min;
                if (y1 > y2) {
                    max = y1;
                    min = y2;
                } else {
                    max = y2;
                    min = y1;
                }
                double y = pos.y();
                if (y >= max)
                    y = max - 1;
                else if (y <= min)
                    y = min + 1;
                m_488 = fabs((y - line->m_368->m_376) / (line->m_372->m_376 - line->m_368->m_376));
                if ((line->m_368->m_376 - line->m_372->m_376) * (line->m_368->m_376 - y) < 0)
                    m_488 = 0 - m_488;
            }
        } else {
            double y = pos.y();
            double max, min;
            switch (line->rtti() & 0xfff0) {
            case 0x520:
            case 0x530:
            case 0x540:
            case 0x560:
                if (line->m_368->m_376 < line->m_372->m_376) {
                    max = line->m_372->m_376;
                    min = line->m_368->m_376;
                } else {
                    max = line->m_368->m_376;
                    min = line->m_372->m_376;
                }
                break;
            case 0x550:
                if (line->m_368->m_376 < line->m_372->m_376) {
                    min = line->m_368->m_376;
                    max = DmsHeigth;
                } else {
                    min = 0;
                    max = line->m_368->m_376;
                }
                break;
            default:
                min = 0;
                max = DmsHeigth;
                break;
            }
            if (y > max)
                y = max;
            else if (y < min)
                y = min;
            m_488 = fabs((y - line->m_368->m_376) / (line->m_372->m_376 - line->m_368->m_376));
            if ((m_500->rtti() & 0xfff0) == 0x510
                && (line->m_368->m_376 - line->m_372->m_376) * (line->m_368->m_376 - y) < 0)
                m_488 = 0 - m_488;
        }
        break;
    }
    case 0x400:
        switch (m_500->rtti() & 0xfff0) {
        case 0x410:
        case 0x440: {
            DMSPoint *center = ((DMSCircle *)m_500)->getCenter();
            if (center->x() == pos.x()) {
                if (center->y() == pos.y())
                    break;
                else if (center->y() < pos.y())
                    m_512 = 1.5 * M_PI;
                else
                    m_512 = M_PI / 2;
            } else {
                m_512 = atan2(ScreenYtoY(pos.y()) - ScreenYtoY(center->y()),
                              ScreenXtoX(pos.x()) - ScreenXtoX(center->x()));
            }
            break;
        }
        // outside the arc the point goes to the nearer end
#define DRAG_ON_ARC(CLASS, FROM, PREPARE, EXTENT) { \
            CLASS *arc = (CLASS *)m_500; \
            DMSPoint *center = arc->getCenter(); \
            if (center->x() == pos.x()) { \
                if (center->y() == pos.y()) \
                    break; \
                else if (center->y() < pos.y()) \
                    m_512 = 1.5 * M_PI; \
                else \
                    m_512 = M_PI / 2; \
            } else { \
                m_512 = atan2(ScreenYtoY(pos.y()) - ScreenYtoY(center->y()), \
                              ScreenXtoX(pos.x()) - ScreenXtoX(center->x())); \
                m_512 = adjustAngleToPi(m_512); \
                double from = adjustAngleToPi(arc->FROM * M_PI / 180); \
                PREPARE \
                double extent = adjustAngleToPi(arc->EXTENT * M_PI / 180); \
                double to = from + extent; \
                if (m_512 < from) { \
                    if (to < 2 * M_PI) { \
                        if (m_512 > from - M_PI + extent / 2) \
                            m_512 = from; \
                        else \
                            m_512 = to; \
                    } else { \
                        if (m_512 > (from + 2 * M_PI - to) / 2) \
                            m_512 = from; \
                        else \
                            m_512 = to; \
                    } \
                } else if (m_512 > to) { \
                    if (m_512 < to + M_PI - extent / 2) \
                        m_512 = to; \
                    else \
                        m_512 = from; \
                } \
            } \
            break; \
        }
        case 0x420:
            DRAG_ON_ARC(DMSArc, m_368, arc->setXYArc();, m_448)
        case 0x430:
            DRAG_ON_ARC(DMSFan, m_448, , m_452)
        }
        // no break in the vendor's code either; nothing below fits a circle
    case 0x600:
        switch (m_500->rtti() & 0xfff0) {
        case 0x620:
            m_520 = getArrayIndex(((DMSEllipse *)m_500)->m_360, pos.x(), pos.y());
            updateItem();
            break;
        case 0x630:
            m_520 = getArrayIndex(((DMSHyperbola *)m_500)->m_360, pos.x(), pos.y());
            updateItem();
            break;
        case 0x640:
            m_520 = getArrayIndex(((DMSParabola *)m_500)->m_360, pos.x(), pos.y());
            break;
        case 0x610:
            m_520 = getArrayIndex(((DMSFiveConic *)m_500)->m_392, pos.x(), pos.y());
            updateItem();
            break;
        case 0x650:
            m_520 = getArrayIndex(((DMSFunctionConic *)m_500)->m_364, pos.x(), pos.y());
            updateItem();
            break;
        }
        break;
    case 0xc00:
        if (m_500->rtti() == 0xc50) {
            m_520 = ((DMSFunction *)m_500)->getMinDistancePoint(pos);
        } else if (m_500->rtti() == 0xc80) {
            qDebug("2222222222222222");
            m_520 = ((DMSFunction *)m_500)->getMinDistancePoint(pos);
        }
        break;
    }
    setModified(true);
}

// binds the point to an object, at the place nearest to (x, y)
void DMSONPoint::drawonpoint(double x, double y, QCanvasItem *item)
{
    m_500 = item;
    setXY(x, y, true);
    switch (m_500->rtti() & 0xff00) {
    case 0x500: {
        DMSLine *line = (DMSLine *)m_500;
        line->AddToRel(this);
        tag_CDMSPOINT p;
        p.x = x;
        p.y = y;
        Tag_CDMSLine l;
        l.x1 = line->m_416;
        l.y1 = line->m_424;
        l.x2 = line->m_432;
        l.y2 = line->m_440;
        Tag_CDMSLine perpendicular;
        perpendicular = Perpendicular(p, l);
        int error = 0;
        tag_CDMSPOINT *foot = IntersectLines(perpendicular, l, &error);
        if (foot) {
            x = foot->x;
            y = foot->y;
            free(foot);
        }
        double dx = line->m_368->m_368 - line->m_372->m_368;
        double dy = line->m_368->m_376 - line->m_372->m_376;
        double length = sqrt(dx * dx + dy * dy);
        double distance = sqrt((line->m_368->m_368 - x) * (line->m_368->m_368 - x)
                               + (line->m_368->m_376 - y) * (line->m_368->m_376 - y));
        if (length > 3) {
            m_496 = true;
            m_488 = distance / length;
            if (fabs(dx) > 2) {
                if (dx * (line->m_368->m_368 - x) < 0)
                    m_488 = 0 - distance / length;
            } else {
                if (dy * (line->m_368->m_376 - y) < 0)
                    m_488 = 0 - distance / length;
            }
        } else {
            m_496 = false;
        }
        break;
    }
    case 0x400:
        switch (m_500->rtti() & 0xfff0) {
        case 0x420: {
            DMSArc *arc = (DMSArc *)m_500;
            arc->AddToRel(this);
            tag_CDMSPOINT p1, p2, p3;
            p1.x = ScreenXtoX(arc->getCenter()->m_368) + 4;
            p1.y = ScreenYtoY(arc->getCenter()->m_376);
            p2.x = ScreenXtoX(arc->getCenter()->m_368);
            p2.y = p1.y;
            p3.x = ScreenXtoX(x);
            p3.y = ScreenYtoY(y);
            tag_CDMSANGLEVALUE value = TreePointAngle(p1, p2, p3);
            m_497 = true;
            m_512 = value.angle;
            break;
        }
        case 0x410:
        case 0x430:
        case 0x440: {
            DMSCircle *circle = (DMSCircle *)m_500;
            circle->AddToRel(this);
            tag_CDMSPOINT p1, p2, p3;
            p1.x = ScreenXtoX(circle->getCenter()->m_368) + 4;
            p1.y = ScreenYtoY(circle->getCenter()->m_376);
            p2.x = ScreenXtoX(circle->getCenter()->m_368);
            p2.y = p1.y;
            p3.x = ScreenXtoX(x);
            p3.y = ScreenYtoY(y);
            tag_CDMSANGLEVALUE value = TreePointAngle(p1, p2, p3);
            m_497 = true;
            m_512 = value.angle;
            break;
        }
        }
        // no break in the vendor's code either; nothing below fits a circle
    case 0x600:
        switch (m_500->rtti() & 0xfff0) {
#define DRAW_ON_CONIC(CLASS, POINTS) { \
            CLASS *conic = (CLASS *)m_500; \
            conic->AddToRel(this); \
            m_520 = getArrayIndex(conic->POINTS, x, y); \
            tag_CDMSPOINT p = conic->getPoint(m_520); \
            setXY(p.x, p.y, true); \
            break; \
        }
        case 0x620:
            DRAW_ON_CONIC(DMSEllipse, m_360)
        case 0x630:
            DRAW_ON_CONIC(DMSHyperbola, m_360)
        case 0x640:
            DRAW_ON_CONIC(DMSParabola, m_360)
        case 0x610:
            DRAW_ON_CONIC(DMSFiveConic, m_392)
        case 0x650:
            DRAW_ON_CONIC(DMSFunctionConic, m_364)
        }
        break;
    case 0xc00:
        if (m_500->rtti() == 0xc50 || m_500->rtti() == 0xc80) {
            DMSFunction *function = (DMSFunction *)m_500;
            function->AddToRel(this);
            m_520 = getArrayIndex(function->m_400, function->m_360.size(), x, y);
#ifndef __mips__
            if (!function->m_360.size())
                break;
#endif
            setXY(function->m_400[m_520].x, function->m_400[m_520].y, true);
        }
        break;
    }
}

void DMSONPoint::save(QDataStream &s)
{
    DMSBaseAttribute *object HOST_ZERO;
    s << 1;             // version
    switch (m_500->rtti() & 0xff00) {
    case 0x500:
        object = (DMSLine *)m_500;
        break;
    case 0x400:
        switch (m_500->rtti() & 0xfff0) {
        case 0x420:
            object = (DMSArc *)m_500;
            break;
        case 0x410:
        case 0x430:
        case 0x440:
            object = (DMSCircle *)m_500;
            break;
        }
        break;
    case 0x600:
        switch (m_500->rtti() & 0xfff0) {
        case 0x610:
        case 0x620:
        case 0x630:
        case 0x640:
        case 0x650:
            object = (DMSConicBase *)m_500;
            break;
        }
        break;
    case 0xc00:
        if (m_500->rtti() == 0xc50 || m_500->rtti() == 0xc80)
            object = (DMSFunction *)m_500;
        break;
    default:
        return;
    }
#ifdef __mips__
    s << object->m_76;
#else
    // not set by the vendor for other objects; no point can be put on them
    s << (object ? object->m_76 : 0);
#endif
    s << m_488;
    s << m_512;
    s << m_520;
    s << (int)m_497;
    s << (int)m_496;
    s << (double)0;     // not used
    s << (double)0;     // not used
    DMSPoint::save(s);
}

void DMSONPoint::load(QDataStream &s)
{
    int version, i;
    s >> version;
    if (version > 0) {
        s >> i;
        DMSBaseAttribute *object = m_pDMSObjectList->find(i);
        if (!object) {
            bLoadSuccess = false;
            qWarning("load DMSONPoint m_pQitem Point!!!");
            return;
        }
        object->AddToRel(this);
        QCanvasItem *item HOST_ZERO;
        bool place = false;
        switch (object->getThisPointer()->rtti() & 0xff00) {
        case 0x500:
            if (object->getThisPointer()->rtti() == 0x540)
                m_496 = false;
            item = (DMSLine *)object;
            break;
        case 0x400:
            switch (object->getThisPointer()->rtti() & 0xfff0) {
            case 0x420:
                item = (DMSArc *)object;
                break;
            case 0x410:
            case 0x430:
            case 0x440:
                item = (DMSCircle *)object;
                break;
            }
            break;
        case 0x600:
            place = true;
            switch (object->getThisPointer()->rtti() & 0xfff0) {
            case 0x610:
            case 0x620:
            case 0x630:
            case 0x640:
            case 0x650:
                item = (DMSConicBase *)object;
                break;
            }
            break;
        case 0xc00:
            if (object->getThisPointer()->rtti() == 0xc50 || object->getThisPointer()->rtti() == 0xc80) {
                place = true;
                item = (DMSFunction *)object;
            }
            break;
        default:
            bLoadSuccess = false;
            return;
        }
#ifndef __mips__
        if (!item) {    // not set by the vendor for objects no point can be put on
            bLoadSuccess = false;
            return;
        }
#endif
        m_500 = item;
        s >> m_488;
        s >> m_512;
        s >> m_520;
        s >> i;
        m_497 = i == 1;
        s >> i;
        m_496 = i == 1;
        double unused = 0;
        s >> unused;
        s >> unused;
        DMSPoint::load(s);
        if (place)
            drawonpoint(m_368, m_376, m_500);
    } else {
        DMSPoint::load(s);
    }
}

void DMSONPoint::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSPoint::saveBaseAttr(s);
}

void DMSONPoint::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSPoint::loadBaseAttr(s);
}

bool DMSONPoint::isMoveCycleChange()
{
    if (s_lastCycle == -1) {
        s_lastCycle = m_536;
        return false;
    }
    if (s_lastCycle != m_536) {
        s_lastCycle = m_536;
        return true;
    }
    return false;
}
