// A circle through three points.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdlib.h>
#include <qpainter.h>

#include "dmsthreecircle.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmshostinit.h"

void DMSThreeCircle::setCircleName()
{
    bool shown = dmsNameShown();
    QString name = "⊙" + m_448->dmsName() + m_452->dmsName() + m_456->dmsName();
    setDmsNameStr(name);
    setDmsHideName(shown);
}

void DMSThreeCircle::ComputePoint()
{
#ifndef __mips__
    if (!m_448 || !m_452 || !m_456)     // GDK's circles without points yet
        return;
#endif
    if (m_448->dmsExist() && m_452->dmsExist() && m_456->dmsExist()) {
        setExist(true);
    } else {
        setExist(false);
        return;
    }
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, p3 HOST_ZERO;
    if (m_448) {
        p1.x = m_448->m_368;
        p1.y = m_448->m_376;
    }
    if (m_452) {
        p2.x = m_452->m_368;
        p2.y = m_452->m_376;
    }
    if (m_456) {
        p3.x = m_456->m_368;
        p3.y = m_456->m_376;
    }
    tag_CDMSCIRCLE *circle = TreePointCircle(p1, p2, p3);
    if (!m_408) {
        m_408 = new DMSPoint(canvas());
        m_408->m_444 = 0;
        m_408->setDmsNameStr(allotName(NamePoint));
        m_432 = m_408->dmsName();
        m_408->m_412 = 0;
        m_408->setDmsHide(true);
        m_408->setComputed();
    }
    if (circle) {
        m_384 = circle->r;
        if (m_384 < 500) {
            m_368 = circle->center.x;
            m_376 = circle->center.y;
            m_496 = true;
            m_408->setXY(m_368, m_376, true);
            setExist(true);
            if (m_408)
                m_408->setExist(true);
            free(circle);
            DMSCircle::ComputePoint();
        } else {
            setExist(false);
            if (m_408)
                m_408->setExist(false);
            m_496 = false;
        }
    } else {
        setExist(false);
        if (m_408)
            m_408->setExist(false);
        m_496 = false;
    }
}

void DMSThreeCircle::compute()
{
    DMSCircle::compute();
    if (dmsExist() && !m_496)
        setExpression("");
}

DMSThreeCircle::DMSThreeCircle(QCanvas *canvas)
    : DMSCircle(canvas), m_448(0), m_452(0), m_456(0), m_464(0), m_468(0), m_472(0), m_476(0), m_480(0), m_484(0), m_488(0), m_492(0)
{
    DMSBaseAttribute::setDmsColor(Qt::darkCyan);
    m_496 = true;
}

// Points on one line, or almost: a line right across the window
void DMSThreeCircle::drawShape(QPainter &p)
{
    setCircleName();
    if (m_496 && m_384 < 500) {
        move(m_368, m_376);
        setSize(dmsPix(m_384) * 2, dmsPix(m_384) * 2);
        int a1 = angleStart();
        int a2 = angleLength();
        int w = width();
        int h = height();
        if (!m_408)
            return;
        if (dmsTrace() && m_pTracePixmap) {
            QPainter painter(m_pTracePixmap->getPixmap());
            QPen pen(dmsPen());
            pen.setColor(pen.color().light(150));
            pen.setWidth(1);
            painter.setPen(pen);
            QBrush brush(dmsBrush());
            if (dmsFillMode() == 2) {
                brush.setStyle(SolidPattern);
                painter.setRasterOp(XorROP);
                brush.setColor(brush.color().dark(200));
                painter.setPen(NoPen);
            }
            painter.setBrush(brush);
            if (m_384 > 4000)
                return;
            if (a1 == 0 && a2 == 16 * 360)
                painter.drawEllipse(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h);
            else
                painter.drawPie(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, a1, a2);
        }
        p.setPen(dmsPen());
        p.setBrush(dmsBrush());
        if (a1 == 0 && a2 == 16 * 360)
            p.drawEllipse(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h);
        else
            p.drawPie(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, a1, a2);
        return;
    }
    Tag_CDMSLine points HOST_ZERO;
    points.x1 = m_448->m_368;
    points.y1 = m_448->m_376;
    points.x2 = m_456->m_368;
    points.y2 = m_456->m_376;
    double y3 = m_452->m_376;
    double x3 = m_452->m_368;
    if (fabs(points.x1 - points.x2) < 10 && fabs(points.y1 - points.y2) < 10) {
        points.x2 = x3;
        points.y2 = y3;
    } else if (fabs(points.x1 - points.x2) < 20 && fabs(points.y1 - points.y2) < 4) {
        points.x2 = x3;
        points.y2 = y3;
    }
    Tag_CDMSLine line = Coefficient(points);
    int left = 0, top = 0, right = 0, bottom = 0;
    if (fabs(points.x2 - points.x1) < 3) {
        left = dmsPix(points.x2);
        right = dmsPix(points.x2);
        bottom = (int)DmsHeigth;
    } else if (fabs(points.y2 - points.y1) < 3) {
        top = dmsPix(points.y2);
        right = (int)DmsWidth;
        bottom = dmsPix(points.y2);
    } else if (fabs(points.x2 - points.x1) <= fabs(points.y2 - points.y1)) {
        top = (int)DmsHeigth;
        left = -dmsPix((line.b * top + line.c) / line.a);
        right = -dmsPix(line.c / line.a);
    } else if (fabs(points.x2 - points.x1) > fabs(points.y2 - points.y1)) {
        left = (int)DmsWidth;
        top = -dmsPix((line.a * left + line.c) / line.b);
        bottom = -dmsPix((line.a * right + line.c) / line.b);
    }
    p.setPen(dmsPen());
    p.drawLine(left, top, right, bottom);
}

void DMSThreeCircle::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
    list.append(m_448);
    list.append(m_452);
    list.append(m_456);
}

void DMSThreeCircle::save(QDataStream &s)
{
    s << 1;             // version
    s << m_448->m_76;
    s << m_452->m_76;
    s << m_456->m_76;
    DMSCircle::save(s);
}

void DMSThreeCircle::setXYRadius()
{
    tag_CDMSPOINT p1 HOST_ZERO, p2 HOST_ZERO, p3 HOST_ZERO;
    if (m_448) {
        p1.x = ScreenXtoX(m_448->m_368);
        p1.y = ScreenYtoY(m_448->m_376);
    }
    if (m_452) {
        p2.x = ScreenXtoX(m_452->m_368);
        p2.y = ScreenYtoY(m_452->m_376);
    }
    if (m_456) {
        p3.x = ScreenXtoX(m_456->m_368);
        p3.y = ScreenYtoY(m_456->m_376);
    }
    tag_CDMSCIRCLE *circle = TreePointCircle(p1, p2, p3);
    if (circle) {
        m_392 = circle->r;
        free(circle);
    } else {
        m_392 = -1;
    }
}

DMSThreeCircle::~DMSThreeCircle()
{
    hide();
}

void DMSThreeCircle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreeCircle First Point!!!");
            return;
        }
        setFirstPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreeCircle second Point!!!");
            return;
        }
        setSecondPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreeCircle Third Point!!!");
            return;
        }
        setThirdPoint((DMSPoint *)item);
    }
    DMSCircle::load(s);
}

void DMSThreeCircle::setThirdPoint(DMSPoint *point)
{
    m_456 = point;
    m_448->AddToList(this);
    m_452->AddToList(this);
    m_456->AddToList(this);
    setModified(true);
}

void DMSThreeCircle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSCircle::saveBaseAttr(s);
}

void DMSThreeCircle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSCircle::loadBaseAttr(s);
}

void DMSThreeCircle::setFirstPoint(DMSPoint *point)
{
    m_448 = point;
}

void DMSThreeCircle::setSecondPoint(DMSPoint *point)
{
    m_452 = point;
}

void DMSThreeCircle::draw(QPainter &p)
{
    drawShape(p);
}
