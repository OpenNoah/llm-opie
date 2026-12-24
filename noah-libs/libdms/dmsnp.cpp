// A regular polygon with m_508 corners, given by the centre (m_528) and the first corner. The other corners and the edges
// belong to it.

#include "dmspublic.h"
#include "dmscolors.h"
#include <stdlib.h>
#include <qmessagebox.h>

#include "dmsnp.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsobjectlist.h"
#include "dmsunmovepoint.h"
#include "dmshostinit.h"
#include <qapplication.h>  // not needed; with it the compiler makes the same code as the vendor's

DMSNP::DMSNP(QCanvas *canvas)
    : QCanvasPolygon(canvas), DMSBaseAttribute(canvas)
{
    m_504 = 0;
    m_496 = Qt::red;
    m_464.setAutoDelete(true);
    m_528 = 0;
    m_432.setAutoDelete(true);
    m_368.setAutoDelete(false);
    m_524 = false;
    m_400.setAutoDelete(true);
#ifndef __mips__
    m_508 = 0;          // not set by the vendor
#endif
}

DMSNP::~DMSNP()
{
    m_432.clear();
    for (int i = 1; i < m_508; i++)
        delete m_368.at(i);
    m_368.clear();
}

int DMSNP::rtti() const
{
    return 0x712;
}

void DMSNP::draw(QPainter &)
{
}

// The number of corners that exist.
int DMSNP::BindNum()
{
    return m_504;
}

void DMSNP::setNum(QString text)
{
    m_508 = text.toInt();
}

void DMSNP::setCenterPoint(DMSPoint *point)
{
    m_528 = point;
    m_528->AddToList(this);
}

void DMSNP::BindPoint(DMSPoint *point)
{
    m_368.append(point);
    point->AddToList(this);
    m_504++;
}

void DMSNP::setPolygonLineStyle(Qt::PenStyle style)
{
    for (int i = 0; i < (int)m_432.count(); i++)
        m_432.at(i)->setDmsLineStyle(style);
    setDmsLineStyle(style);
}

void DMSNP::setPolygonLineWidth(int width)
{
    for (int i = 0; i < (int)m_432.count(); i++)
        m_432.at(i)->setDmsLineWidth(width);
    setDmsLineWidth(width);
}

void DMSNP::setPolygonColor(QColor color)
{
    for (int i = 0; i < (int)m_432.count(); i++)
        m_432.at(i)->setDmsColor(color);
    setDmsColor(color);
}

void DMSNP::setDmsRelHide(bool on)
{
    int count = m_432.count();
    int i;
    for (i = 0; i < count; i++)
        m_432.at(i)->setDmsHide(on);
    for (i = 1; i < count; i++)
        m_368.at(i)->setDmsHide(on);
}

void DMSNP::setDmsHide(bool on)
{
    int i;
    for (i = 0; i < (int)m_432.count(); i++)
        m_432.at(i)->setDmsHideAndEnable(on);
    for (i = 1; i < (int)m_368.count(); i++)
        m_368.at(i)->setDmsHideAndEnable(on);
    DMSBaseAttribute::setDmsHide(on);
}

void DMSNP::compute()
{
    int i;
    if (dmsEnabled()) {
        if (m_528->dmsExist() && m_368.at(0)->dmsExist()) {
            setExist(true);
            for (i = 1; i < m_508; i++) {
                m_368.at(i)->setExist(true);
                m_368.at(i)->setDmsHide(m_508 <= 12);
            }
            for (i = 0; i < m_508; i++)
                m_432.at(i)->setExist(true);
        } else {
            setExist(false);
            for (i = 1; i < m_508; i++)
                m_368.at(i)->setExist(false);
            for (i = 0; i < m_508; i++)
                m_432.at(i)->setExist(false);
            return;
        }
    } else {
        for (i = 1; i < m_508; i++)
            m_368.at(i)->setDmsHideAndEnable(false);
    }
    ComputePoint();
    setModified(false);
}

void DMSNP::DrawEdges()
{
    for (int i = 0; i < m_508; i++) {
        DMSLine *line = new DMSLine(canvas());
        line->setDmsHide(true);
        line->setStartPoint(m_368.at(i));
        line->setEndPoint(m_368.at(i == m_508 - 1 ? 0 : i + 1));
        line->m_477 = true;
        line->setDmsHideName(false);
        m_432.append(line);
        line->setDms80(i == 0);
    }
}

void DMSNP::ShowMe()
{
    ComputePoint();
    DrawEdges();
    if (dmsShown())
        show();
}

// Makes the missing corners, whose names show up to 12 corners, and places all but the first.
void DMSNP::ComputePoint()
{
    while (m_504 < m_508) {
        DMSUnMovePoint *point = new DMSUnMovePoint(canvas());
        point->m_412 = 0;
        point->setDmsHide(m_508 <= 12);
        point->setDmsNameStr(allotName(NamePoint));
        point->setDmsHideName(m_508 <= 12);
        m_368.append(point);
        m_504++;
    }
    tag_CDMSPOINT center, top;
    center.x = ScreenXtoX(m_528->m_368);
    center.y = ScreenYtoY(m_528->m_376);
    DMSPoint *first = m_368.at(0);
    top.x = ScreenXtoX(first->m_368);
    top.y = ScreenYtoY(first->m_376);
    tag_CDMSPOLYGON *polygon = CenterAndTopPointFormPolygon(center, top, m_508);
    tag_CDMSPOINT *points = polygon->point;
    for (int i = 1; i < m_508; i++)
        m_368.at(i)->setXY(XtoScreenX(points[i].x), YtoScreenY(points[i].y), true);
    free(points);
    free(polygon);
    setNpName();
}

// The names of the corners in a row; the names of the edges too, none shown.
void DMSNP::setNpName()
{
    QString name;
    for (DMSPoint *point = m_368.first(); point; point = m_368.next())
        name += point->dmsName();
    setDmsNameStr(name);
    setDmsHideName(false);
    for (DMSLine *line = m_432.first(); line; line = m_432.next()) {
        line->setDmsNameStr(line->m_368->dmsName() + line->m_372->dmsName());
        line->setDmsHideName(false);
    }
}

void DMSNP::ConvertToQPA(QList<DMSPoint> list)
{
    QPointArray points(list.count());
    int i = 0;
    for (DMSPoint *point = list.first(); point; point = list.next()) {
        points.setPoint(i, dmsPix(point->x()), dmsPix(point->y()));
        i++;
    }
    m_360 = points;
    m_360 = points;     // twice in the vendor's source too
}

void DMSNP::ThrowError(QString text)
{
    QMessageBox::warning(0, "Warning", text);
}

void DMSNP::save(QDataStream &s)
{
    s << 1;             // version
    s << m_508;
    s << m_528->m_76;
    s << m_368.at(0)->m_76;
    DMSBaseAttribute::save(s);
    int count = m_368.count();
    s << count;
    int i;
    for (i = 1; i < count; i++)
        m_368.at(i)->saveBaseAttr(s);
    for (i = 0; i < count; i++)
        m_432.at(i)->saveBaseAttr(s);
}

void DMSNP::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_508;
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSNP Point error!!!");
            return;
        }
        setCenterPoint((DMSPoint *)item);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSNP Point error!!!");
            return;
        }
        m_368.insert(m_504, (DMSPoint *)item);
        ((DMSPoint *)item)->AddToList(this);
        m_504++;
    }
    DMSBaseAttribute::load(s);
    ShowMe();
    if (version > 0) {
        int count;
        s >> count;
        int i;
        for (i = 1; i < count; i++) {
            if (!m_368.at(i)) {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
            m_368.at(i)->loadBaseAttr(s);
        }
        for (i = 0; i < count; i++) {
            if (!m_432.at(i)) {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
            m_432.at(i)->loadBaseAttr(s);
        }
    }
}

void DMSNP::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
    int count = m_368.count();
    s << count;
    int i;
    for (i = 1; i < count; i++)
        m_368.at(i)->saveBaseAttr(s);
    for (i = 0; i < count; i++)
        m_432.at(i)->saveBaseAttr(s);
}

void DMSNP::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
        int count;
        s >> count;
        int i;
        for (i = 1; i < count; i++)
            m_368.at(i)->loadBaseAttr(s);
        for (i = 0; i < count; i++)
            m_432.at(i)->loadBaseAttr(s);
    }
}
