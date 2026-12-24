// Binds a free point to a line, circle, arc, conic or function graph, so that it moves on it. Much of
// this is a copy of dmsonpoint.cpp in the vendor's code.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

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
#include "dmsparabola.h"
#include "dmspoint.h"
#include "dmspointlink.h"

#include "dmshostinit.h"

// brings an angle into 0 ... 2 pi
double adjustAngleToPiA(double angle)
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
// (x1, y1), the one that is nearer to (x2, y2). Not called.
void CalPointOnCircleA(double x1, double y1, double x2, double y2, double r, double &x, double &y)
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
void intersectPointLineScreenA(DMSLine *line, tag_CDMSPOINT &p1, tag_CDMSPOINT &p2)
{
    double left = ScreenXtoX(0);
    double right = ScreenXtoX(DmsWidth);
    double top = ScreenYtoY(0);
    double bottom = ScreenYtoY(DmsHeigth);
    double ya, xa, yb, xb;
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

// one of the two has to be a free point, the other a line, circle, conic or function
bool testPointLink(DMSBaseAttribute *a, DMSBaseAttribute *b)
{
    DMSBaseAttribute *item;
    if (a->getRTTI() == 0x301) {
        item = b;
        int kind = item->getRTTI() & 0xff00;
        if (kind == 0x500 || kind == 0x400 || kind == 0x600)
            return true;
        // Vendor bug: asks the first one, not the one that is no point
        return a->getRTTI() == 0xc50;
    } else if (b->getRTTI() == 0x301) {
        item = a;
        int kind = item->getRTTI() & 0xff00;
        if (kind == 0x500 || kind == 0x400 || kind == 0x600)
            return true;
        // Vendor bug: asks the first one, not the one that is no point
        return a->getRTTI() == 0xc50;
    } else {
        return false;
    }
}

DMSPointLink::DMSPointLink(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasLine(canvas)
{
    m_404 = 0;
    m_408 = 0;
    m_364 = 0;
    m_368 = 0;
    m_292 = 1;
}

DMSPointLink::~DMSPointLink()
{
    if (m_364)
        m_364->m_412 = m_416;
}

void DMSPointLink::setRelatePoint(DMSBaseAttribute *a, DMSBaseAttribute *b)
{
    if (a->getRTTI() == 0x301) {
        m_364 = (DMSPoint *)a;
        m_368 = b;
    } else if (b->getRTTI() == 0x301) {
        m_364 = (DMSPoint *)b;
        m_368 = a;
    }
    if (m_364) {
        setDmsNameStr(m_364->dmsName() + " 关联");
        m_416 = m_364->m_412;
        m_364->m_412 = 0;
    }
    computeInitPos();
}

// the place in the middle of the object
void DMSPointLink::computeInitPos()
{
    switch (m_368->getRTTI() & 0xff00) {
    case 0x500: {
        m_376 = 0.5;
        m_384 = true;
        DMSLine *line = (DMSLine *)m_368;
        line->AddToRel(this);
        break;
    }
    case 0x400:
        switch (m_368->getRTTI() & 0xfff0) {
        case 0x420: {
            DMSArc *arc = (DMSArc *)m_368;
            arc->AddToRel(this);
            double from = adjustAngleToPiA(arc->m_368 * M_PI / 180);
            double extent = adjustAngleToPiA(arc->m_372 * M_PI / 180);
            m_385 = true;
            m_392 = from + extent / 2;
            break;
        }
        case 0x430: {
            DMSFan *fan = (DMSFan *)m_368;
            fan->AddToRel(this);
            double from = adjustAngleToPiA(fan->m_448 * M_PI / 180);
            double extent = adjustAngleToPiA(fan->m_452 * M_PI / 180);
            m_385 = true;
            m_392 = from + extent / 2;
            break;
        }
        case 0x410:
        case 0x440: {
            DMSCircle *circle = (DMSCircle *)m_368;
            circle->AddToRel(this);
            m_385 = true;
            m_392 = M_PI / 2;
            break;
        }
        }
        // no break in the vendor's code; nothing below fits a circle
    case 0x600:
        switch (m_368->getRTTI() & 0xfff0) {
#define MIDDLE_OF_CONIC(CLASS, POINTS) { \
            CLASS *conic = (CLASS *)m_368; \
            conic->AddToRel(this); \
            m_400 = conic->POINTS.size() / 2; \
            tag_CDMSPOINT p = conic->getPoint(m_400); \
            m_364->setXY(p.x, p.y, true); \
            break; \
        }
        case 0x620:
            MIDDLE_OF_CONIC(DMSEllipse, m_360)
        case 0x630:
            MIDDLE_OF_CONIC(DMSHyperbola, m_360)
        case 0x640:
            MIDDLE_OF_CONIC(DMSParabola, m_360)
        case 0x610:
            MIDDLE_OF_CONIC(DMSFiveConic, m_392)
        case 0x650:
            MIDDLE_OF_CONIC(DMSFunctionConic, m_364)
        }
        break;
    case 0xc00:
        if (m_368->getRTTI() == 0xc50) {
            DMSFunction *function = (DMSFunction *)m_368;
            function->AddToRel(this);
            m_400 = function->m_360.size() / 2;
#ifndef __mips__
            if (!function->m_360.size())     // no points: nothing to read, the point stays
                break;
#endif
            m_364->setXY(function->m_400[m_400].x, function->m_400[m_400].y, true);
        }
        break;
    }
    setModified(true);
}

void DMSPointLink::save(QDataStream &s)
{
    s << 1;             // version
    s << m_364->m_76;
    s << m_368->m_76;
    s << m_376;
    s << m_392;
    s << m_400;
    s << (int)m_385;
    s << (int)m_384;
    DMSBaseAttribute::save(s);
}

void DMSPointLink::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *a = m_pDMSObjectList->find(id);
        if (!a) {
            bLoadSuccess = false;
            qWarning("load DMSPointLink m_pRelate Point!!!");
            return;
        }
        s >> id;
        DMSBaseAttribute *b = m_pDMSObjectList->find(id);
        if (!b) {
            bLoadSuccess = false;
            qWarning("load DMSPointLink m_pRelate Point!!!");
            return;
        }
#ifndef __mips__
        if (a->getRTTI() != 0x301 && b->getRTTI() != 0x301) {   // address 0 in the vendor's code
            bLoadSuccess = false;
            qWarning("load DMSPointLink m_pRelate Point!!!");
            return;
        }
#endif
        setRelatePoint(a, b);
        s >> m_376;
        s >> m_392;
        s >> m_400;
#ifndef __mips__
        if (m_400 < 0)      // read in front of the array in the vendor's code
            m_400 = 0;
#endif
        s >> id;
        m_385 = id == 1;
        s >> id;
        m_384 = id == 1;
    }
    DMSBaseAttribute::load(s);
}

void DMSPointLink::compute()
{
    ComputePoint();
}

void DMSPointLink::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSPointLink::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
}

// the place of the point on a line: m_376 in parts of the distance from the start to the end point
void DMSPointLink::calLineXY(double &x, double &y, DMSLine *line)
{
    double dy = line->m_368->m_376 - line->m_372->m_376;
    double dx = line->m_368->m_368 - line->m_372->m_368;
    double length = sqrt(dx * dx + dy * dy);
    if (fabs(line->m_368->m_368 - line->m_372->m_368) > 2) {
        double angle = atan2(ScreenYtoY(line->m_372->m_376) - ScreenYtoY(line->m_368->m_376),
                             ScreenXtoX(line->m_372->m_368) - ScreenXtoX(line->m_368->m_368));
        if (angle < 0)
            angle += 2 * M_PI;
        x = line->m_368->m_368 + length * m_376 * cos(angle);
        y = line->m_368->m_376 - length * m_376 * sin(angle);
    } else {
        x = line->m_368->m_368;
        if (line->m_368->m_376 < line->m_372->m_376)
            y = line->m_368->m_376 + length * m_376;
        else
            y = line->m_368->m_376 - length * m_376;
    }
}

// Moves the point to its place on the object. Vendor bug: for a place that is out of range y becomes
// an x coordinate, that of the line's end point or that of the centre. Vendor bug: with m_384 false
// (from a file) the vendor uses two values it never set; off the device the point stays where it is.
void DMSPointLink::ComputePoint()
{
    switch (m_368->getRTTI() & 0xff00) {
    case 0x500: {
        DMSLine *line = (DMSLine *)m_368;
        if (!line->m_165) {
            setExist(false);
            return;
        }
        if (!m_165)
            setExist(true);
#ifdef __mips__
        double oldX, oldY;
#else
        double oldX = m_364->m_368, oldY = m_364->m_376;
#endif
        if (m_376 > 1e100 || m_376 < -1e100) {
            m_376 = 0;
#ifdef NOAH_HOST_PORT
            m_364->setXY(line->m_368->m_368, line->m_368->m_376, true);
#else
            m_364->setXY(line->m_368->m_368, line->m_372->m_368, true);
#endif
        } else if (m_384) {
            double x = 0;
            double y = 0;
            calLineXY(x, y, line);
            m_364->setXY(x, y, true);
        } else {
            m_364->setXY(oldX, oldY, true);
        }
        break;
    }
    case 0x400:
        switch (m_368->getRTTI() & 0xfff0) {
        case 0x410:
        case 0x440:
            if (m_385) {
                DMSCircle *circle = (DMSCircle *)m_368;
                if (!circle->m_165) {
                    setExist(false);
                    return;
                }
                setExist(true);
                if (m_392 > 1e100 || m_392 < -1e100) {
                    m_392 = 0;
#ifdef NOAH_HOST_PORT
                    m_364->setXY(circle->getCenter()->m_368, circle->getCenter()->m_376, true);
#else
                    m_364->setXY(circle->getCenter()->m_368, circle->getCenter()->m_368, true);
#endif
                } else {
                    double x = circle->getCenter()->m_368 + circle->m_384 * cos(m_392);
                    double y = circle->getCenter()->m_376 - circle->m_384 * sin(m_392);
                    m_364->setXY(x, y, true);
                }
            }
            break;
        case 0x430:
            if (m_385) {
                DMSFan *fan = (DMSFan *)m_368;
                if (!fan->m_165) {
                    setExist(false);
                    return;
                }
                setExist(true);
                if (m_392 > 1e100 || m_392 < -1e100) {
                    m_392 = 0;
#ifdef NOAH_HOST_PORT
                    m_364->setXY(fan->getCenter()->m_368, fan->getCenter()->m_376, true);
#else
                    m_364->setXY(fan->getCenter()->m_368, fan->getCenter()->m_368, true);
#endif
                } else {
                    double x = fan->getCenter()->m_368 + fan->m_384 * cos(m_392);
                    double y = fan->getCenter()->m_376 - fan->m_384 * sin(m_392);
                    m_364->setXY(x, y, true);
                }
            }
            break;
        case 0x420:
            if (m_385) {
                DMSArc *arc = (DMSArc *)m_368;
                if (!arc->m_165) {
                    setExist(false);
                    return;
                }
                setExist(true);
                if (m_392 > 1e100 || m_392 < -1e100) {
                    m_392 = 0;
#ifdef NOAH_HOST_PORT
                    m_364->setXY(arc->getCenter()->m_368, arc->getCenter()->m_376, true);
#else
                    m_364->setXY(arc->getCenter()->m_368, arc->getCenter()->m_368, true);
#endif
                } else {
                    double x = arc->getCenter()->m_368 + arc->m_400 * cos(m_392);
                    double y = arc->getCenter()->m_376 - arc->m_400 * sin(m_392);
                    m_364->setXY(x, y, true);
                }
            }
            break;
        }
        // no break in the vendor's code; nothing below fits a circle
    case 0x600:
        switch (m_368->getRTTI() & 0xfff0) {
#define ON_CONIC(CLASS, POINTS) { \
            CLASS *conic = (CLASS *)m_368; \
            if (!conic->m_165) { \
                setExist(false); \
                return; \
            } \
            setExist(true); \
            int count = conic->POINTS.size(); \
            if (m_400 >= count) \
                m_400 = LAST_INDEX(count); \
            tag_CDMSPOINT p = conic->getPoint(m_400); \
            m_364->setXY(p.x, p.y, true); \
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
        if (m_368->getRTTI() == 0xc50) {
            DMSFunction *function = (DMSFunction *)m_368;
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
            if (m_400 >= count)
                m_400 = LAST_INDEX(count);
            m_364->setXY(function->m_400[m_400].x, function->m_400[m_400].y, true);
        }
        break;
    }
    m_364->setModified(true);
}

// One step of the automatic movement. m_160 is the direction.
static inline tag_CDMSPOINT pointOf(DMSFunction *function, int i)
{
    return function->m_400[i];
}

void DMSPointLink::drawMoveCartoon()
{
    switch (m_368->getRTTI() & 0xff00) {
    case 0x500: {
        DMSLine *line = (DMSLine *)m_368;
        tag_CDMSPOINT p2, p1;
        switch (m_368->getRTTI() & 0xfff0) {
        case 0x520:
        case 0x530:
        case 0x540:
        case 0x560: {
            double dy = line->m_368->m_376 - line->m_372->m_376;
            double dx = line->m_368->m_368 - line->m_372->m_368;
            double length = sqrt(dx * dx + dy * dy);
            double step = m_48 / length;
            if (m_160 == 1) {
                m_376 -= step;
                if (m_376 < 0) {
                    m_376 = 0;
                    m_160 = 0;
                }
            } else {
                m_376 += step;
                if (m_376 > 1) {
                    m_376 = 1;
                    m_160 = 1;
                }
            }
            break;
        }
        case 0x550: {
            intersectPointLineScreenA(line, p1, p2);
            double dy = line->m_368->m_376 - p2.y;
            double dx = line->m_368->m_368 - p2.x;
            double length = sqrt(dx * dx + dy * dy);
            double step = m_48 / length;
            if (m_160 == 1) {
                m_376 -= step;
                if (m_376 < 0) {
                    m_376 = 0;
                    m_160 = 0;
                }
            } else {
                m_376 += step;
                double x = 0;
                double y = 0;
                calLineXY(x, y, (DMSLine *)m_368);
                if (x < 0 || x >= DmsWidth || y < 0 || y >= DmsHeigth) {
                    m_160 = 1;
                    m_376 -= step;
                }
            }
            break;
        }
        default: {
            intersectPointLineScreenA(line, p2, p1);
            double dy = p2.y - p1.y;
            double dx = p2.x - p1.x;
            double length = sqrt(dx * dx + dy * dy);
            double step = m_48 / length;
            if (m_160 == 1) {
                m_376 -= step;
                double x = 0;
                double y = 0;
                calLineXY(x, y, (DMSLine *)m_368);
                if (x < 0 || x >= DmsWidth || y < 0 || y >= DmsHeigth) {
                    m_160 = 0;
                    m_376 += step;
                }
            } else {
                m_376 += step;
                double x = 0;
                double y = 0;
                calLineXY(x, y, (DMSLine *)m_368);
                if (x < 0 || x >= DmsWidth || y < 0 || y >= DmsHeigth) {
                    m_160 = 1;
                    m_376 -= step;
                }
            }
            break;
        }
        }
        break;
    }
    case 0x400:
        switch (m_368->getRTTI() & 0xfff0) {
        case 0x410:
        case 0x440: {
            DMSCircle *circle = (DMSCircle *)m_368;
            double step = m_48 / circle->m_384;
            if (m_160 == 1) {
                m_392 -= step;
                if (m_392 < 0) {
                    m_392 += 2 * M_PI;
                }
            } else {
                m_392 += step;
                if (m_392 > 2 * M_PI) {
                    m_392 -= 2 * M_PI;
                }
            }
            break;
        }
        case 0x420: {
            DMSArc *arc = (DMSArc *)m_368;
            double from = adjustAngleToPiA(arc->m_368 * M_PI / 180);
            double extent = adjustAngleToPiA(arc->m_372 * M_PI / 180);
            m_392 = adjustAngleToPiA(m_392);
            double step = m_48 / arc->m_400;
            while (m_392 < from)
                m_392 += 2 * M_PI;
            if (m_160 == 1) {
                m_392 -= step;
                if (m_392 < from) {
                    m_392 = from;
                    m_160 = 0;
                }
            } else {
                m_392 += step;
                if (m_392 > from + extent) {
                    m_392 = from + extent;
                    m_160 = !m_160;
                }
            }
            break;
        }
        case 0x430: {
            DMSFan *fan = (DMSFan *)m_368;
            double from = adjustAngleToPiA(fan->m_448 * M_PI / 180);
            double extent = adjustAngleToPiA(fan->m_452 * M_PI / 180);
            m_392 = adjustAngleToPiA(m_392);
            double step = m_48 / fan->m_384;
            while (m_392 < from)
                m_392 += 2 * M_PI;
            if (m_160 == 1) {
                m_392 -= step;
                if (m_392 < from) {
                    m_392 = from;
                    m_160 = 0;
                }
            } else {
                m_392 += step;
                if (m_392 > from + extent) {
                    m_392 = from + extent;
                    m_160 = !m_160;
                }
            }
            break;
        }
        }
        // no break in the vendor's code; nothing below fits a circle
    case 0x600:
        switch (m_368->getRTTI() & 0xfff0) {
#define MOVE_ON_CONIC(CLASS, POINTS) { \
            CLASS *conic = (CLASS *)m_368; \
            int count = conic->POINTS.size(); \
            if (m_160 == 0) { \
                m_400 += m_48; \
                if (m_400 >= count) { \
                    m_400 = 0; \
                } \
            } else { \
                m_400 -= m_48; \
                if (m_400 < 0) { \
                    m_400 = LAST_INDEX(count); \
                } \
            } \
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
            DMSFunction *function = (DMSFunction *)m_368; \
            int count = function->m_360.size(); \
            int old = m_400; \
            tag_CDMSPOINT p; \
            if (m_160 == 0) { \
                m_400 += m_48; \
                if (m_400 >= count) { \
                    m_400 = old; \
                    m_160 = 1; \
                    break; \
                } \
                p = function->m_400[m_400]; \
                while (p.x >= gOutside) { \
                    m_400 += m_48; \
                    if (m_400 >= count) { \
                        m_400 = old; \
                        m_160 = 1; \
                        break; \
                    } \
                    p = pointOf(function, m_400); \
                } \
            } else { \
                m_400 -= m_48; \
                if (m_400 < 0) { \
                    m_400 = old; \
                    m_160 = 0; \
                    break; \
                } \
                p = function->m_400[m_400]; \
                while (p.x >= gOutside) { \
                    m_400 -= m_48; \
                    if (m_400 < 0) { \
                        m_400 = old; \
                        m_160 = 0; \
                        break; \
                    } \
                    p = pointOf(function, m_400); \
                } \
            } \
        }
        if (m_368->getRTTI() == 0xc50)
            MOVE_ON_FUNCTION
        break;
    }
    setModified(true);
}

// The length of the object, or its number of points. Vendor bug: twice the length for arcs and
// fans (pi / 180 on top of 2 * pi).
double DMSPointLink::getObjectMaxLenght()
{
    double length = 0;
    switch (m_368->getRTTI() & 0xff00) {
    case 0x500: {
        DMSLine *line = (DMSLine *)m_368;
        double x1, y1, x2, y2;
        tag_CDMSPOINT p1, p2;
        switch (m_368->getRTTI() & 0xfff0) {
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
            intersectPointLineScreenA(line, p2, p1);
            x1 = line->m_368->m_368;
            y1 = line->m_368->m_376;
            x2 = p1.x;
            y2 = p1.y;
            break;
        default:
            intersectPointLineScreenA(line, p1, p2);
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
        switch (m_368->getRTTI() & 0xfff0) {
        case 0x410:
        case 0x440:
            length = 2 * M_PI * ((DMSCircle *)m_368)->m_384;
            break;
        case 0x420: {
            DMSArc *arc = (DMSArc *)m_368;
            length = 2 * M_PI * arc->m_400;
            arc->setXYArc();
            length = length * arc->m_448 / 180;
            break;
        }
        case 0x430: {
            DMSFan *fan = (DMSFan *)m_368;
            length = 2 * M_PI * fan->m_384 * fan->m_452 / 180;
            break;
        }
        }
        // no break in the vendor's code either; nothing below fits a circle
    case 0x600:
        switch (m_368->getRTTI() & 0xfff0) {
        case 0x620:
            length = ((DMSEllipse *)m_368)->m_360.size();
            break;
        case 0x630:
            length = ((DMSHyperbola *)m_368)->m_360.size();
            break;
        case 0x640:
            length = ((DMSParabola *)m_368)->m_360.size();
            break;
        case 0x610:
            length = ((DMSFiveConic *)m_368)->m_392.size();
            break;
        case 0x650:
            length = ((DMSFunctionConic *)m_368)->m_364.size();
            break;
        }
        break;
    case 0xc00:
        if (m_368->getRTTI() == 0xc50) {
            DMSFunction *function = (DMSFunction *)m_368;
            int count = function->m_360.size();
            length = count;
        }
        break;
    }
    return length;
}

// the point nearest to (x, y)
unsigned int DMSPointLink::getArrayIndex(QPointArray &points, double x, double y)
{
#ifndef __mips__
    if (!points.size())     // no points: nothing to read
        return 0;
#endif
    int count = points.size();
    unsigned int index = 0;
    double min = fabs(points.at(0).x() - x) + fabs(points.at(0).y() - y);
    for (int i = 1; i < count; i++) {
        double distance = fabs(points.at(i).x() - x) + fabs(points.at(i).y() - y);
        double d = distance;
        if (d < min) {
            min = d;
            index = i;
        }
    }
    return index;
}

int DMSPointLink::getArrayIndex(tag_CDMSPOINT *points, int count, double x, double y)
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
