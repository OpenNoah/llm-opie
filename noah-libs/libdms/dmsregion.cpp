// A filled area with any number of corners, all points of others.

#include "dmscolors.h"
#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used

#include <math.h>
#include <stdlib.h>

#include "dmsregion.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmspolygon.h"
#include "dmshostinit.h"

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::red);

DMSRegion::~DMSRegion()
{
    hide();
}

void DMSRegion::ComputePoint()
{
    setExist(true);
    for (int i = 0; i < (int)m_360.count(); i++) {
        if (!m_360.at(i)->dmsExist()) {
            setExist(false);
            break;
        }
    }
    DMSPointConvertToQPA(m_360);
    DMSPolygon::RoundPointList(m_396);
    setPoints(m_396);
}

// A copy with copies of the corners; its name is (NAME)', with more ' until it is free.
DMSRegion *DMSRegion::getCopy()
{
    DMSRegion *copy = new DMSRegion(canvas());
    for (int i = 0; i < (int)m_360.count(); i++) {
        DMSPoint *point = m_360.at(i)->getCopy();
        copy->addPoint(point);
        copy->m_360.at(i)->setDmsHide(false);
        copy->m_360.at(i)->setDmsHideName(false);
    }
    QString name = dmsName();
    QString text = name;
    if (name.find("(") + name.find(")") >= 0) {
        while (nameCollionCheck(text))
            text += QString("'");
    } else {
        text = "(" + name + ")'";
        while (nameCollionCheck(text))
            text += QString("'");
    }
    copy->setDmsNameStr(text);
    copy->setDmsHideName(false);
    copy->setDmsPen(dmsPen());
    copy->setDmsBrush(dmsBrush());
    copy->setDms80(0);
    return copy;
}

// Replaces each corner that other objects use too by a copy, with ' after the name.
void DMSRegion::Peel()
{
    for (int i = 0; i < (int)m_360.count(); i++) {
        if (m_360.at(i)->dependents()->count() > 1) {
            DMSPoint *point = new DMSPoint(canvas());
            point->setXY(m_360.at(i)->m_368, m_360.at(i)->m_376, true);
            point->setDmsNameStr(m_360.at(i)->dmsName() + "'");
            point->setDmsHideName(false);
            point->setDmsHide(false);
            m_360.insert(i, point);
            m_360.remove(i + 1);
            m_pDMSObjectList->insertFrontObject(point, this);
            point->AddToList(this);
        }
    }
}

void DMSRegion::draw(QPainter &p)
{
    setRegionName();
    setDmsHideName(false);
    QBrush brush = dmsBrush();
    Qt::RasterOp op = p.rasterOp();
    if (brush.style() != Qt::NoBrush)
        p.setRasterOp((Qt::RasterOp)dmsRasterOp());
    else
        p.setRasterOp(Qt::CopyROP);
    p.setBrush(dmsBrush());
    drawShape(p);
    p.setRasterOp(op);
}

// The names of the corners in a row.
void DMSRegion::setRegionName()
{
    QString name;
    for (DMSPoint *point = m_360.first(); point; point = m_360.next())
        name += point->dmsName();
    setDmsNameStr(name);
}

// The perimeter, rounded as it is shown.
void DMSRegion::setRegionCircle()
{
    m_404 = 0;
    for (int i = 0; i < m_416 - 1; i++) {
        DMSPoint *point = m_360.at(i);
        double x1 = ScreenXtoX(point->m_368);
        double y1 = ScreenYtoY(point->m_376);
        point = m_360.at(i + 1);
        double x2 = ScreenXtoX(point->m_368);
        double y2 = ScreenYtoY(point->m_376);
        double length = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
        m_404 += length;
    }
    DMSPoint *point = m_360.at(m_416 - 1);
    double x1 = ScreenXtoX(point->m_368);
    double y1 = ScreenYtoY(point->m_376);
    point = m_360.at(0);
    double x2 = ScreenXtoX(point->m_368);
    double y2 = ScreenYtoY(point->m_376);
    double length = sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
    m_404 += length;
    m_404 = PointSavePos(m_404).toFloat();
}

// Screen coordinates, kept within +-100000.
void DMSRegion::DMSPointConvertToQPA(QList<DMSPoint> list)
{
    m_416 = list.count();
    QPointArray points(m_416);
    int i = 0;
    for (DMSPoint *point = list.first(); point; point = list.next()) {
        int x = dmsPix(point->m_368);
        int y = dmsPix(point->m_376);
        if (x > 100000)
            x = 100000;
        if (y > 100000)
            y = 100000;
        if (x < -100000)
            x = -100000;
        if (y < -100000)
            y = -100000;
        points.setPoint(i, x, y);
        i++;
    }
    m_396 = points;
    m_392 = i - 1;
}

void DMSRegion::GDKclear()
{
    m_360.clear();
    setPoints(QPointArray(0));
}

void DMSRegion::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int count = 0;
        s >> count;
        for (int i = 0; i < count; i++) {
            int id;
            s >> id;
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSPolygon %d Point!!!", i);
                return;
            }
            addPoint((DMSPoint *)item);
        }
    }
    DMSBaseAttribute::load(s);
    drawregion();
    setDmsHideName(false);
    if (dmsShown())
        show();
}

// Blinks by inverting the colour of the brush.
void DMSRegion::timerEvent(QTimerEvent *)
{
    int count = dmsBlinks();
    setDmsFillColor(QColor(255 - dmsFillColor().red(), 255 - dmsFillColor().green(), 255 - dmsFillColor().blue()));
    count--;
    setDmsBlinks(count);
    if (count <= 0) {
        killTimers();
        setDmsBrush(m_36);
        setDmsPen(m_40);
        setDmsBlinks(0);
    }
    if (canvas())
        canvas()->update();
}

void DMSRegion::save(QDataStream &s)
{
    s << 1;             // version
    int count = m_360.count();
    s << count;
    for (int i = 0; i < count; i++)
        s << m_360.at(i)->m_76;
    DMSBaseAttribute::save(s);
}

// The area. The vendor never frees the tag_CDMSPOLYGON.
void DMSRegion::setRegionArea()
{
    tag_CDMSPOLYGON *polygon = new tag_CDMSPOLYGON;
    polygon->count = m_416;
    tag_CDMSPOINT *points = (tag_CDMSPOINT *)malloc(m_416 * sizeof(tag_CDMSPOINT));
    for (int i = 0; i < m_416; i++) {
        DMSPoint *point = m_360.at(i);
        tag_CDMSPOINT p;
        p.x = ScreenXtoX(point->m_368);
        p.y = ScreenYtoY(point->m_376);
        points[i] = p;
    }
    polygon->point = points;
    m_408 = CalcPolygonArea(polygon);
    free(points);
}

DMSRegion::DMSRegion(QCanvas *canvas)
    : QCanvasPolygon(canvas), DMSBaseAttribute(canvas)
{
    m_360.setAutoDelete(false);
    setDmsPen(QPen(Qt::NoPen));
    setDmsBrush(QBrush(s_colorRegion, Qt::Dense4Pattern));
#ifndef __mips__
    m_416 = 0;          // not set by the vendor
    m_392 = -1;
    m_404 = 0;
    m_408 = 0;
#endif
}

void DMSRegion::AnimateFocus(int count, int interval)
{
    if (dmsBlinks() <= 0) {
        m_36 = dmsBrush();
        m_40 = dmsPen();
    }
    setDmsBlinks(count);
    startTimer(interval);
}

void DMSRegion::drawregion()
{
    ComputePoint();
    updateItem();
}

void DMSRegion::SetFocus(bool)
{
    updateItem();
}

void DMSRegion::updateItem()
{
    if (visible())
        show();
    else
        hide();
}

void DMSRegion::drawShape(QPainter &p)
{
    p.drawPolygon(m_396);
}

void DMSRegion::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSRegion::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
}

int DMSRegion::rtti() const
{
    return 0x740;
}

void DMSRegion::setDmsRelHide(bool)
{
}
