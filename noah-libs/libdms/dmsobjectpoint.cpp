// A point that runs along the border of a polygon, a circle or a fan.
//
// m_572 is the kind of the border: 1 a polygon, m_540 are its corners with the first one again at the
// end; 2 a circle; 3 the area of a bow (nothing is done for it); 4 a fan. m_576 is the side (of a fan:
// 0 the arc, 1 from its end to the centre, 2 from the centre to its start), m_592 the place on the side
// in parts of its length, m_584 the angle on a circle or arc.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdlib.h>

#include <qpainter.h>

#include "dmscircle.h"
#include "dmsfan.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmsobjectpoint.h"

#include "dmshostinit.h"

DMSObjectPoint::DMSObjectPoint(QCanvas *canvas)
    : DMSONPoint(canvas)
{
    QCanvasPolygonalItem::setPen(QPen(Qt::blue, 0, Qt::SolidLine));
    QCanvasPolygonalItem::setBrush(QBrush(Qt::green, Qt::SolidPattern));
    DMSPoint::setXY(0, 0, true);
    m_540.clear();
    m_572 = 0;
    m_576 = 0;
    m_608 = 0;
    m_612 = new DMSPoint(canvas);
    m_612->setDmsHide(false);
}

DMSObjectPoint::~DMSObjectPoint()
{
#ifdef __mips__
    if (m_572 == 2) {
#else
    if (m_572 == 2 && m_540.count()) {      // empty after a failed load()
#endif
        DMSCircle *circle = (DMSCircle *)m_540.at(0);
        int style = m_608;
        circle->m_140 = style;
        circle->m_112.setStyle((Qt::BrushStyle)style);
    }
    if (m_612) {
        delete m_612;
        m_612 = 0;
    }
}

void DMSObjectPoint::save(QDataStream &s)
{
    s << 1;             // version
    s << m_572;
    s << m_576;
    s << m_584;
    s << m_592;
    s << m_608;
    int count = m_540.count();
    s << count;
    for (int i = 0; i < count; i++)
        s << m_540.at(i)->m_76;
    DMSPoint::save(s);
}

void DMSObjectPoint::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_572;
        s >> m_576;
        s >> m_584;
        s >> m_592;
        int value = 0;
        s >> value;
        m_608 = value;
        s >> value;
        for (int i = 0; i < value; i++) {
            int id;
            s >> id;
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSObjectPoint m_pQitem Point!!!");
                return;
            }
            m_540.append(item);
            item->AddToRel(this);
        }
#ifndef __mips__
        // the vendor uses address 0 later on
        if (m_572 == 1 ? m_576 < 0 || m_576 + 1 >= (int)m_540.count() : (m_572 == 2 || m_572 == 4) && m_540.count() == 0) {
            bLoadSuccess = false;
            qWarning("load DMSObjectPoint m_pQitem Point!!!");
            return;
        }
#endif
    }
    DMSPoint::load(s);
    ComputePoint();
}

void DMSObjectPoint::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSPoint::saveBaseAttr(s);
}

void DMSObjectPoint::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSPoint::loadBaseAttr(s);
}

void DMSObjectPoint::draw(QPainter &p)
{
    if (m_572 == 1) {
        Qt::RasterOp op = p.rasterOp();
        p.setRasterOp(Qt::CopyROP);
        p.setBrush(Qt::yellow);
        p.drawPolygon(m_600);
        p.setRasterOp(op);
    }
    DMSPoint::draw(p);
}

// the place m_592 on the line from p1 to p2
void DMSObjectPoint::calLineXY(double &x, double &y, DMSPoint *p1, DMSPoint *p2)
{
    double dy = p1->m_376 - p2->m_376;
    double dx = p1->m_368 - p2->m_368;
    double length = sqrt(dx * dx + dy * dy);
    if (fabs(p1->m_368 - p2->m_368) > 2) {
        double angle = atan2(ScreenYtoY(p2->m_376) - ScreenYtoY(p1->m_376), ScreenXtoX(p2->m_368) - ScreenXtoX(p1->m_368));
        if (angle < 0)
            angle += 2 * M_PI;
        x = p1->m_368 + length * m_592 * cos(angle);
        y = p1->m_376 - length * m_592 * sin(angle);
    } else {
        x = p1->m_368;
        if (p1->m_376 < p2->m_376)
            y = p1->m_376 + length * m_592;
        else
            y = p1->m_376 - length * m_592;
    }
}

// The distance of pos from the line p1 p2, with the nearest point of the line in point and its place on
// the line in place. Vendor bug: the place is taken from the x coordinates only, so that it is no number
// (0 / 0) for a vertical line.
double DMSObjectPoint::calDistancePtoL(double &place, tag_CDMSPOINT &point, QPoint &pos, DMSPoint *p1, DMSPoint *p2)
{
    double x = pos.x();
    double y = pos.y();
    double x1 = p1->m_368;
    double y1 = p1->m_376;
    double x2 = p2->m_368;
    double y2 = p2->m_376;
    double distance;
    Tag_CDMSLine l;
    l.x1 = x1;
    l.y1 = y1;
    l.x2 = x2;
    l.y2 = y2;
    tag_CDMSPOINT p;
    p.x = x;
    p.y = y;
    Tag_CDMSLine foot;
    foot = PerpendicularSegment(p, l);
    if ((foot.x2 - x1) * (foot.x2 - x2) < 0 || (foot.y2 - y1) * (foot.y2 - y2) < 0) {
        distance = sqrt((foot.x1 - foot.x2) * (foot.x1 - foot.x2) + (foot.y1 - foot.y2) * (foot.y1 - foot.y2));
        point.x = foot.x2;
        point.y = foot.y2;
        place = (foot.x2 - p1->m_368) / (p2->m_368 - p1->m_368);
    } else {
        distance = sqrt((x - x1) * (x - x1) + (y - y1) * (y - y1));
        double d2 = sqrt((x - x2) * (x - x2) + (y - y2) * (y - y2));
        if (d2 < distance) {
            distance = d2;
            point.x = x2;
            point.y = y2;
            place = (x2 - p1->m_368) / (p2->m_368 - p1->m_368);
        } else {
            point.x = x1;
            point.y = y1;
            place = (x1 - p1->m_368) / (p2->m_368 - p1->m_368);
        }
    }
    return distance;
}

// the point is dragged by the pen
void DMSObjectPoint::drawMoveing(QPoint &pos)
{
    switch (m_572) {
    case 1: {
        double place = 0;
        tag_CDMSPOINT foot, p;
        double min = calDistancePtoL(m_592, foot, pos, (DMSPoint *)m_540.at(0), (DMSPoint *)m_540.at(1));
        m_576 = 0;
        for (int i = 1; i < (int)m_540.count() - 1; i++) {
            double distance = calDistancePtoL(place, p, pos, (DMSPoint *)m_540.at(i), (DMSPoint *)m_540.at(i + 1));
            if (distance < min) {
                min = distance;
                foot.x = p.x;
                foot.y = p.y;
                m_592 = place;
                m_576 = i;
            }
        }
        break;
    }
    case 2: {
        DMSCircle *circle = (DMSCircle *)m_540.at(0);
        DMSPoint *center = circle->getCenter();
        if (center->x() == pos.x()) {
            if (center->y() == pos.y())
                break;
            else if (center->y() < pos.y())
                m_584 = 1.5 * M_PI;
            else
                m_584 = M_PI / 2;
        } else {
            m_584 = atan2(ScreenYtoY(pos.y()) - ScreenYtoY(center->y()), ScreenXtoX(pos.x()) - ScreenXtoX(center->x()));
        }
        break;
    }
    case 4: {
        DMSFan *fan = (DMSFan *)m_540.at(0);
        DMSPoint *center = fan->getCenter();
        if (center->x() == pos.x()) {
            if (center->y() < pos.y())
                m_584 = 1.5 * M_PI;
            else
                m_584 = M_PI / 2;
        } else {
            m_584 = atan2(ScreenYtoY(pos.y()) - ScreenYtoY(center->y()), ScreenXtoX(pos.x()) - ScreenXtoX(center->x()));
            m_584 = adjustAngleToPi(m_584);
        }
        double from = adjustAngleToPi(fan->m_448 * M_PI / 180);
        double extent = adjustAngleToPi(fan->m_452 * M_PI / 180);
        double place1 = 0;
        double place2 = 0;
        tag_CDMSPOINT p1, p2;
        double angle = (fan->m_452 + fan->m_448) * M_PI / 180;
        double x = fan->getCenter()->m_368 + fan->m_384 * cos(angle);
        double y = fan->getCenter()->m_376 - fan->m_384 * sin(angle);
        m_612->setXY(x, y, true);
        double d1 = calDistancePtoL(place1, p1, pos, m_612, center);
        angle = fan->m_448 * M_PI / 180;
        x = fan->getCenter()->m_368 + fan->m_384 * cos(angle);
        y = fan->getCenter()->m_376 - fan->m_384 * sin(angle);
        m_612->setXY(x, y, true);
        double d2 = calDistancePtoL(place2, p2, pos, center, m_612);
        if (m_584 >= from && m_584 <= from + extent) {
            double d = sqrt((center->m_368 - pos.x()) * (center->m_368 - pos.x()) + (center->m_376 - pos.y()) * (center->m_376 - pos.y()));
            if (d > fan->m_384 || (fan->m_384 - d < d1 && fan->m_384 - d < d2)) {
                m_576 = 0;
                break;
            }
        }
        if (d1 < d2) {
            m_576 = 1;
            m_592 = place1;
        } else {
            m_576 = 2;
            m_592 = place2;
        }
        break;
    }
    }
    setModified(true);
}

// One step of the automatic movement. m_160 is the direction.
void DMSObjectPoint::drawMoveCartoon()
{
    switch (m_572) {
    case 1: {
        DMSPoint *p1 = (DMSPoint *)m_540.at(m_576);
        DMSPoint *p2 = (DMSPoint *)m_540.at(m_576 + 1);
        double dy = p1->m_376 - p2->m_376;
        double dx = p1->m_368 - p2->m_368;
        double length = sqrt(dx * dx + dy * dy);
        double step = m_48 / length;
        if (m_160 == 1) {
            m_592 -= step;
            if (m_592 < 0) {
                m_576--;
                m_592 = 1;
                if (m_576 < 0)
                    m_576 = m_540.count() - 2;
            }
        } else {
            m_592 += step;
            if (m_592 > 1) {
                m_576++;
                m_592 = 0;
                if ((uint)m_576 >= m_540.count() - 1)
                    m_576 = 0;
            }
        }
        break;
    }
    case 2: {
        DMSCircle *circle = (DMSCircle *)m_540.at(0);
        double step = m_48 / circle->m_384;
        if (m_160 == 1) {
            m_584 -= step;
            if (m_584 < 0)
                m_584 += 2 * M_PI;
        } else {
            m_584 += step;
            if (m_584 > 2 * M_PI)
                m_584 -= 2 * M_PI;
        }
        break;
    }
    case 3:
    case 4: {
        DMSFan *fan = (DMSFan *)m_540.at(0);
        double from = adjustAngleToPi(fan->m_448 * M_PI / 180);
        double extent = adjustAngleToPi(fan->m_452 * M_PI / 180);
        if (m_576 == 0) {
            m_584 = adjustAngleToPi(m_584);
            double step = m_48 / fan->m_384;
            while (m_584 < from)
                m_584 += 2 * M_PI;
            if (m_160 == 1) {
                m_584 -= step;
                if (m_584 < from) {
                    m_576 = 2;
                    m_592 = 1;
                    m_584 = from + extent;
                }
            } else {
                m_584 += step;
                if (m_584 > from + extent) {
                    m_576 = 1;
                    m_584 = from;
                    m_592 = 0;
                }
            }
        } else if (m_576 == 1 || m_576 == 2) {
            DMSPoint *center = fan->getCenter();
            double dy = m_612->m_376 - center->m_376;
            double dx = m_612->m_368 - center->m_368;
            double length = sqrt(dx * dx + dy * dy);
            double step = m_48 / length;
            if (m_576 == 1) {
                if (m_160 == 1) {
                    m_592 -= step;
                    if (m_592 < 0) {
                        m_576 = 0;
                        m_592 = 1;
                        m_584 = from + extent;
                    }
                } else {
                    m_592 += step;
                    if (m_592 > 1) {
                        m_576 = 2;
                        m_584 = from;
                        m_592 = 0;
                    }
                }
            } else {
                if (m_160 == 1) {
                    m_592 -= step;
                    if (m_592 < 0) {
                        m_576 = 1;
                        m_592 = 1;
                        m_584 = from + extent;
                    }
                } else {
                    m_592 += step;
                    if (m_592 > 1) {
                        m_592 = 0;
                        m_584 = from;
                        m_576 = 0;
                    }
                }
            }
        }
        break;
    }
    }
    setModified(true);
}

// One step towards another point, the shorter way round.
void DMSObjectPoint::drawMovePoint(DMSPoint *target, int distance)
{
    switch (m_572) {
    case 1: {
        QPoint pos(dmsPix(target->m_368), dmsPix(target->m_376));
        double t = 0;
        double place = 0;
        tag_CDMSPOINT foot, p;
        double min = calDistancePtoL(place, foot, pos, (DMSPoint *)m_540.at(0), (DMSPoint *)m_540.at(1));
        int side = 0;
        for (int i = 1; i < (int)m_540.count() - 1; i++) {
            double d = calDistancePtoL(t, p, pos, (DMSPoint *)m_540.at(i), (DMSPoint *)m_540.at(i + 1));
            if (d < min) {
                min = d;
                foot.x = p.x;
                foot.y = p.y;
                place = t;
                side = i;
            }
        }
#define SIDE_LENGTH(I) \
            DMSPoint *p1 = (DMSPoint *)m_540.at(I); \
            DMSPoint *p2 = (DMSPoint *)m_540.at(I + 1); \
            double length = sqrt((p1->m_368 - p2->m_368) * (p1->m_368 - p2->m_368) + (p1->m_376 - p2->m_376) * (p1->m_376 - p2->m_376));
        double total = 0;
        for (int i = 0; (uint)i <= m_540.count() - 2; i++) {
            SIDE_LENGTH(i)
            total += length;
        }
        double to = 0;
        for (int i = 0; i <= side; i++) {
            SIDE_LENGTH(i)
            if (i == side)
                to += length * place;
            else
                to += length;
        }
        double from = 0;
        for (int i = 0; i <= m_576; i++) {
            SIDE_LENGTH(i)
            if (i == m_576)
                from += length * m_592;
            else
                from += length;
        }
        bool forward = true;
        double way = to - from;
        if (way > 0) {
            if (way > total / 2)
                forward = false;
        } else {
            if (-way < total / 2)
                forward = false;
        }
        if (side == m_576 && fabs(place - m_592) < 0.05) {
            m_592 = place;
            m_504 = false;
        } else {
            SIDE_LENGTH(m_576)
            double step = distance / length;
            if (side == m_576) {
                if (m_592 < place)
                    m_592 += step;
                else
                    m_592 -= step;
            } else if (forward) {
                m_592 += step;
                if (m_592 > 1) {
                    m_576++;
                    m_592 = 0;
                    if ((uint)m_576 > m_540.count() - 2)
                        m_576 = 0;
                }
            } else {
                m_592 -= step;
                if (m_592 < 0) {
                    m_576--;
                    m_592 = 1;
                    if (m_576 < 0)
                        m_576 = m_540.count() - 2;
                }
            }
        }
        break;
    }
    case 2: {
        DMSCircle *circle = (DMSCircle *)m_540.at(0);
        double r = circle->m_384;
        DMSPoint *center = circle->getCenter();
        double angle;
        if (center->x() == target->x()) {
            if (center->y() == target->y())
                break;
            else if (center->y() < target->y())
                angle = 1.5 * M_PI;
            else
                angle = M_PI / 2;
        } else {
            angle = atan2(ScreenYtoY(target->y()) - ScreenYtoY(center->y()), ScreenXtoX(target->x()) - ScreenXtoX(center->x()));
            if (angle < 0)
                angle += 2 * M_PI;
        }
        m_584 = adjustAngleToPi(m_584);
        if (m_584 < 0)
            m_584 += 2 * M_PI;
        if (fabs(m_584 - angle) <= 0.05) {
            m_584 = angle;
            m_504 = false;
        } else {
            double step = distance / r;
            if (m_584 > angle) {
                if (m_584 - angle > M_PI)
                    m_584 += step;
                else
                    m_584 -= step;
            } else {
                if (angle - m_584 > M_PI)
                    m_584 -= step;
                else
                    m_584 += step;
            }
        }
        break;
    }
    case 4: {
        DMSFan *fan = (DMSFan *)m_540.at(0);
        DMSPoint *center = fan->getCenter();
        QPoint pos(dmsPix(target->m_368), dmsPix(target->m_376));
        double angle;
        if (center->x() == target->m_368) {
            if (center->y() < target->m_376)
                angle = 1.5 * M_PI;
            else
                angle = M_PI / 2;
        } else {
            angle = atan2(ScreenYtoY(target->m_376) - ScreenYtoY(center->y()), ScreenXtoX(target->m_368) - ScreenXtoX(center->x()));
            angle = adjustAngleToPi(angle);
        }
        double from = adjustAngleToPi(fan->m_448 * M_PI / 180);
        double extent = adjustAngleToPi(fan->m_452 * M_PI / 180);
        double to = from + extent;
        double place1 = 0;
        double place2 = 0;
        tag_CDMSPOINT p1, p2;
        double a = (fan->m_452 + fan->m_448) * M_PI / 180;
        double x = fan->getCenter()->m_368 + fan->m_384 * cos(a);
        double y = fan->getCenter()->m_376 - fan->m_384 * sin(a);
        m_612->setXY(x, y, true);
        double d1 = calDistancePtoL(place1, p1, pos, m_612, center);
        a = fan->m_448 * M_PI / 180;
        x = fan->getCenter()->m_368 + fan->m_384 * cos(a);
        y = fan->getCenter()->m_376 - fan->m_384 * sin(a);
        m_612->setXY(x, y, true);
        double d2 = calDistancePtoL(place2, p2, pos, center, m_612);
        int side;
        double place;
        double d;
        if (angle >= from && angle <= to
            && (d = sqrt((center->m_368 - pos.x()) * (center->m_368 - pos.x()) + (center->m_376 - pos.y()) * (center->m_376 - pos.y())),
                d > fan->m_384 || (fan->m_384 - d < d1 && fan->m_384 - d < d2))) {
            side = 0;
            place = 0;
        } else if (d1 < d2) {
            side = 1;
            place = place1;
        } else {
            side = 2;
            place = place2;
        }
        double r = fan->m_384;
        double total = 0;
        for (int i = 0; i < 3; i++) {
            if (i == 0)
                total += extent * r;
            else
                total += r;
        }
        double end = 0;
        for (int i = 0; i <= side; i++) {
            if (i == 0) {
                if (side == 0) {
                    end += (angle - from) * r;
                    break;
                }
                end += extent * r;
            } else if (i == side) {
                end += place * r;
            } else {
                end += r;
            }
        }
        double start = 0;
        for (int i = 0; i < m_576 + 1; i++) {
            if (i == 0) {
                if (m_576 == 0) {
                    start += (m_584 - from) * r;
                    break;
                }
                start += extent * r;
            } else if (i == side) {     // vendor bug: side and place of the target, not m_576 and m_592
                start += place * r;
            } else {
                start += r;
            }
        }
        bool forward = true;
        double way = end - start;
        if (way > 0) {
            if (way > total / 2)
                forward = false;
        } else {
            if (-way < total / 2)
                forward = false;
        }
        if (side == m_576) {
            if (fabs(place - m_592) < 0.05 && m_576 > 0) {
                m_592 = place;
                m_504 = false;
            } else if (fabs(angle - m_584) < 0.05 && side == 0) {
                m_584 = angle;
                m_504 = false;
            } else {
                double step = distance / r;
                if (side == 0) {
                    if (m_584 < angle)
                        m_584 += step;
                    else
                        m_584 -= step;
                } else {
                    if (m_592 < place)
                        m_592 += step;
                    else
                        m_592 -= step;
                }
            }
        } else {
            double step = distance / r;
            if (forward) {
                if (m_576 == 0) {
                    m_584 += step;
                    if (m_584 > to) {
                        m_576 = 1;
                        m_592 = 0;
                    }
                } else {
                    m_592 += step;
                    if (m_592 > 1) {
                        m_592 = 0;
                        m_576++;
                        if (m_576 > 2) {
                            m_584 = from;
                            m_576 = 0;
                        }
                    }
                }
            } else {
                if (m_576 == 0) {
                    m_584 -= step;
                    if (m_584 < from) {
                        m_576 = 2;
                        m_592 = 1;
                    }
                } else {
                    m_592 -= step;
                    if (m_592 < 0) {
                        m_576--;
                        m_592 = 1;
                        if (m_576 == 0)
                            m_584 = to;
                    }
                }
            }
        }
        break;
    }
    }
    setModified(true);
}

// puts the point to a random place of its object
void DMSObjectPoint::drawPoint()
{
    m_572 = 0;
    int count = m_540.count();
    int random = abs(rand());
    if (count > 2) {
        m_540.append(m_540.at(0));
        m_572 = 1;
        m_576 = random % count;
        m_592 = (random % 100 + 1) / 100.0;
    } else if (count == 1) {
        DMSBaseAttribute *item = m_540.at(0);
        if ((item->getRTTI() & 0xfff0) == 0x410 || (item->getRTTI() & 0xfff0) == 0x440) {
            m_608 = item->m_140;
            item->m_140 = Qt::CrossPattern;
            m_572 = 2;
            m_584 = random % 360 / 180 * M_PI;      // vendor bug: 0 or pi only
            item->m_112.setStyle(Qt::CrossPattern);
        } else if ((item->getRTTI() & 0xfff0) == 0x430) {
            m_572 = 4;
            m_576 = random % 3;
            m_592 = (random % 100 + 1) / 100.0;
            DMSFan *fan = (DMSFan *)m_540.at(0);
#ifdef __mips__
            random = random % (abs(fan->m_452) % 360);
#else
            // a division by zero in the vendor's code when the extent is a multiple of 360 degrees
            random = abs(fan->m_452) % 360 ? random % (abs(fan->m_452) % 360) : 0;
#endif
            m_584 = adjustAngleToPi(random * M_PI / 180) + adjustAngleToPi(fan->m_448 * M_PI / 180);
        } else if (item->getRTTI() == 0xc95) {
            m_572 = 3;
            m_576 = random % 2;
            m_592 = (random % 100 + 1) / 100.0;
        }
    }
    ComputePoint();
}

// The place of the point on its object. Vendor bug: for a place that is out of range y becomes an
// x coordinate on a circle, that of the centre.
void DMSObjectPoint::ComputePoint()
{
    switch (m_572) {
    case 1: {
        DMSPoint *p1 = (DMSPoint *)m_540.at(m_576);
        DMSPoint *p2 = (DMSPoint *)m_540.at(m_576 + 1);
        if (m_592 > 1e100 || m_592 < -1e100) {
            m_592 = 0;
            setXY(p1->m_368, p1->m_376, true);
        } else {
            double x = 0;
            double y = 0;
            calLineXY(x, y, p1, p2);
            setXY(x, y, true);
            QPointArray points(m_540.count());
            for (int i = 0; (uint)i < m_540.count(); i++) {
                DMSPoint *p = (DMSPoint *)m_540.at(i);
                points.setPoint(i, dmsPix(p->m_368), dmsPix(p->m_376));
            }
            m_600 = points;
        }
        break;
    }
    case 2: {
        DMSCircle *circle = (DMSCircle *)m_540.at(0);
        if (!circle->m_165) {
            setExist(false);
            return;
        }
        setExist(true);
        double angle = m_584;
        if (angle > 1e100 || angle < -1e100) {
            m_584 = 0;
            setXY(circle->getCenter()->m_368, circle->getCenter()->m_368, true);
        } else {
            setXY(circle->m_368 + circle->m_384 * cos(angle), circle->m_376 - circle->m_384 * sin(angle), true);
        }
        break;
    }
    case 4: {
        DMSFan *fan = (DMSFan *)m_540.at(0);
        if (!fan->m_165) {
            setExist(false);
            return;
        }
        setExist(true);
        double x = 0;
        double y = 0;
        if (m_576 == 0) {
            x = fan->getCenter()->m_368 + fan->m_384 * cos(m_584);
            y = fan->getCenter()->m_376 - fan->m_384 * sin(m_584);
        } else {
            DMSPoint *center = fan->getCenter();
            if (m_576 == 1) {
                double angle = (fan->m_452 + fan->m_448) * M_PI / 180;
                x = fan->getCenter()->m_368 + fan->m_384 * cos(angle);
                y = fan->getCenter()->m_376 - fan->m_384 * sin(angle);
                m_612->setXY(x, y, true);
                calLineXY(x, y, m_612, center);
            } else {
                double angle = fan->m_448 * M_PI / 180;
                x = fan->getCenter()->m_368 + fan->m_384 * cos(angle);
                y = fan->getCenter()->m_376 - fan->m_384 * sin(angle);
                m_612->setXY(x, y, true);
                calLineXY(x, y, center, m_612);
            }
        }
        setXY(x, y, true);
        break;
    }
    }
    DMSPoint::ComputePoint();
}
