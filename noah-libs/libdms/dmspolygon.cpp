// A polygon: the filled area, and one DMSLine for each edge.

#include "dmspolygon.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"
#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include <iostream>     // vendor: not used

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::black);

DMSPolygon::DMSPolygon(QCanvas *canvas)
    : QCanvasPolygon(canvas), DMSBaseAttribute(canvas)
{
    m_360.setAutoDelete(true);
    m_392.setAutoDelete(false);
    setDmsPen(QPen(s_colorPolygon, 0, Qt::SolidLine));
    setDmsBrush(QBrush(Qt::darkCyan, Qt::NoBrush));
    m_424 = 0;
    m_436 = 0;
    m_440 = 0;
}

DMSPolygon::~DMSPolygon()
{
    m_360.clear();
    if (m_436) {
        delete m_436;
        m_436 = 0;
    }
}

int DMSPolygon::rtti() const
{
    return 0x711;
}

void DMSPolygon::drawShape(QPainter &)
{
}

void DMSPolygon::setDmsHide(bool on)
{
    DMSBaseAttribute::setDmsHide(on);
    setDmsRelHide(on);
}

void DMSPolygon::setDmsRelHide(bool on)
{
    for (DMSLine *line = m_360.first(); line; line = m_360.next())
        line->setDmsHideAndEnable(on);
}

void DMSPolygon::updateItem()
{
    if (visible())
        show();
    else
        hide();
}

void DMSPolygon::addPoint(DMSPoint *point)
{
    m_392.append(point);
    point->AddToList(this);
    m_424++;
}

// Puts the polygon and its edges behind the last point in the list of objects.
void DMSPolygon::adjustEdgeLineID()
{
    int count = m_392.count();
    if (count > 0)
        m_392.at(count - 1)->resetID();
    resetID();
    for (DMSLine *line = m_360.first(); line; line = m_360.next())
        line->resetID();
}

void DMSPolygon::SetFocus(bool on)
{
    for (DMSLine *line = m_360.first(); line; line = m_360.next()) {
        if (on)
            line->SetFocus(true);
        else
            line->SetFocus(false);
    }
    updateItem();
}

void DMSPolygon::setPolygonLineStyle(Qt::PenStyle style)
{
    for (int i = 0; i < (int)m_360.count(); i++)
        m_360.at(i)->setDmsLineStyle(style);
    setDmsLineStyle(style);
}

void DMSPolygon::setPolygonLineWidth(int width)
{
    for (int i = 0; i < (int)m_360.count(); i++)
        m_360.at(i)->setDmsLineWidth(width);
    setDmsLineWidth(width);
}

void DMSPolygon::setPolygonColor(QColor color)
{
    for (int i = 0; i < (int)m_360.count(); i++)
        m_360.at(i)->setDmsColor(color);
    setDmsColor(color);
}

void DMSPolygon::setDmsColor(QColor color)
{
    DMSBaseAttribute::setDmsColor(color);
    int count = m_360.count();
    for (int i = 0; i < count; i++)
        m_360.at(i)->setDmsColor(color);
}

void DMSPolygon::draw(QPainter &p)
{
    setPolyName();
    p.setPen(dmsPen());
    p.setBrush(dmsBrush());
    QCanvasPolygonalItem::draw(p);
}

// Keeps the coordinates within +-9999.
void DMSPolygon::RoundPointList(QPointArray &points)
{
    for (int i = 0; i < (int)points.size(); i++) {
        if (points[i].x() < -9999)
            points[i].setX(-9999);
        if (points[i].x() > 9999)
            points[i].setX(9999);
        if (points[i].y() < -9999)
            points[i].setY(-9999);
        if (points[i].y() > 9999)
            points[i].setY(9999);
    }
}

void DMSPolygon::compute()
{
    if (m_424 > 2) {
        ComputePoint();
        m_436->setPoints(dmsPix(m_392.at(0)->m_368), dmsPix(m_392.at(0)->m_376), dmsPix(m_392.at(m_424 - 1)->m_368),
                         dmsPix(m_392.at(m_424 - 1)->m_376));
    }
}

void DMSPolygon::DMSPointConvertToQPA(QList<DMSPoint> list)
{
    m_424 = list.count();
    QPointArray points(m_424);
    int i = 0;
    for (DMSPoint *point = list.first(); point; point = list.next()) {
        points.setPoint(i, dmsPix(point->x()), dmsPix(point->y()));
        i++;
    }
    m_428 = points;
}

void DMSPolygon::ComputePoint()
{
    if (m_424 < 3)
        return;
    setExist(true);
    for (int i = 0; i < (int)m_392.count(); i++) {
        if (!m_392.at(i)->dmsExist()) {
            setExist(false);
            break;
        }
    }
    if (dmsExist()) {
        for (int i = 0; i < (int)m_360.count(); i++)
            m_360.at(i)->setExist(true);
    } else {
        for (int i = 0; i < (int)m_360.count(); i++)
            m_360.at(i)->setExist(false);
    }
    DMSPointConvertToQPA(m_392);
    RoundPointList(m_428);
    setPoints(m_428);
}

// The names of the points in a row; not shown.
void DMSPolygon::setPolyName()
{
    QString name;
    for (DMSPoint *point = m_392.first(); point; point = m_392.next())
        name += point->dmsName();
    setDmsNameStr(name);
    setDmsHideName(false);
    for (DMSLine *line = m_360.first(); line; line = m_360.next()) {
    }
}

// Adds the edge to the last point; after the third point also the dashed line that closes the polygon while it is drawn.
void DMSPolygon::drawpolygon()
{
    DMSLine *line = new DMSLine(canvas());
    line->setDmsPen(dmsPen());
    line->m_477 = true;
    line->setDmsHideName(false);
    line->setDmsHide(true);
    line->setStartPoint(m_392.at(m_424 - 2));
    line->setEndPoint(m_392.at(m_424 - 1));
    m_360.append(line);
    if (m_424 == 3) {
        m_436 = new QCanvasLine(canvas());
        m_436->setPen(QPen(Qt::darkMagenta, 1, Qt::DashDotDotLine));
        m_436->setVisible(true);
    }
}

// Replaces the dashed line by the last edge.
void DMSPolygon::drawendedge()
{
    m_436->setVisible(false);
    DMSLine *line = new DMSLine(canvas());
    line->setDmsPen(dmsPen());
    line->m_477 = true;
    line->setDmsHideName(false);
    line->setDmsHide(true);
    line->setStartPoint(m_392.at(m_424 - 1));
    line->setEndPoint(m_392.at(0));
    m_360.append(line);
}

// Makes the edges after load().
void DMSPolygon::restore()
{
    if (m_424 >= 3) {
        m_436 = new QCanvasLine(canvas());
        m_436->setPen(QPen(Qt::darkMagenta, 1, Qt::DashDotDotLine));
        m_436->setPoints(dmsPix(m_392.at(0)->m_368), dmsPix(m_392.at(0)->m_376), dmsPix(m_392.at(m_424 - 1)->m_368),
                         dmsPix(m_392.at(m_424 - 1)->m_376));
        for (int i = 0; i < m_424 - 1; i++) {
            DMSLine *line = new DMSLine(canvas());
            line->setDmsHide(true);
            line->setStartPoint(m_392.at(i));
            line->setEndPoint(m_392.at(i + 1));
            line->m_477 = true;
            m_360.append(line);
            line->setDmsHideName(false);
        }
        if (m_440 == 0) {
            DMSLine *line = new DMSLine(canvas());
            line->setDmsHide(true);
            line->m_477 = true;
            line->setDmsHideName(false);
            line->setStartPoint(m_392.at(0));
            line->setEndPoint(m_392.at(m_424 - 1));
            m_360.append(line);
        } else {
            m_436->setVisible(true);
        }
    }
    setPolyName();
}

void DMSPolygon::save(QDataStream &s)
{
    s << 1;             // version
#ifndef __mips__
    // a polygon that is not finished has no closing line yet: the vendor's program crashes when it is saved
    if (!m_436)
        m_440 = false;
    else
#endif
    m_440 = m_436->visible();
    s << m_440;
    s << m_424;
    for (int i = 0; i < m_424; i++)
        s << m_392.at(i)->m_76;
    DMSBaseAttribute::save(s);
    int count = m_360.count();
    s << count;
    for (int i = 0; i < count; i++)
        m_360.at(i)->saveBaseAttr(s);
}

void DMSPolygon::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_440;
        int count;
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
    restore();
    if (dmsShown())
        show();
    setDmsHideName(false);
    if (version > 0) {
        int count;
        s >> count;
        for (int i = 0; i < count; i++) {
            if (m_360.at(i)) {
                m_360.at(i)->loadBaseAttr(s);
            } else {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
        }
    }
}

void DMSPolygon::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_440;
    s << m_424;
    DMSBaseAttribute::saveBaseAttr(s);
    int count = m_360.count();
    s << count;
    for (int i = 0; i < count; i++)
        m_360.at(i)->saveBaseAttr(s);
}

void DMSPolygon::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    s >> m_440;
    s >> m_424;
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
        int count;
        s >> count;
        for (int i = 0; i < count; i++)
            m_360.at(i)->loadBaseAttr(s);
    }
}
