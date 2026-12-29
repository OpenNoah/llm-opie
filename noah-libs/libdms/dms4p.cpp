// A quadrilateral: base of the parallelogram, trapezoids, rhombus, rectangle and square. The first two or three corners are
// points of the user, the others (from GetOutsidePoints() on) and the edges belong to it.

#include "dmsnames.h"
#include "dmscolortable.h"
#include "dmscolors.h"

#include <math.h>
#include <stdlib.h>
#include <qmessagebox.h>

#include "dms4p.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsobjectlist.h"
#include "dmsunmovepoint.h"
#include "dmshostinit.h"

DMS4P::DMS4P(QCanvas *canvas)
    : QCanvasPolygon(canvas), DMSBaseAttribute(canvas)
{
    setDmsPen(QPen(Qt::NoPen));
    setDmsBrush(QBrush(Qt::darkCyan, Qt::NoBrush));
    m_360 = QPointArray(4);
    m_440 = 0;
    m_432 = Qt::red;
    for (int i = 0; i < 4; i++) {
        m_368.append(0);
        m_400.append(0);
    }
    m_464 = 0x730;
    m_456 = 0;
    m_448 = 0;
}

DMS4P::~DMS4P()
{
    m_400.setAutoDelete(true);
    m_400.clear();
    for (int i = GetOutsidePoints(); i < 4; i++)
        delete m_368.at(i);
}

void DMS4P::draw(QPainter &)
{
}

// The number of corners that are not its own: three for the kinds 0x733 to 0x737, two for rectangle and square.
int DMS4P::GetOutsidePoints()
{
    switch (m_464) {
    case 0x733:
    case 0x734:
    case 0x735:
    case 0x736:
    case 0x737:
        return 3;
    default:
        return 2;
    }
}

// The number of corners that are set.
int DMS4P::BindNum()
{
    return m_440;
}

// Sets a corner; index -1 is the next one.
void DMS4P::BindPoint(DMSPoint *point, int index)
{
    if (index == -1)
        index = m_440;
    for (int i = 0; i < (int)m_368.count(); i++) {
        if (point == m_368.at(i))
            return;
    }
    m_368.insert(index, point);
    m_368.remove(index + 1);
    point->AddToList(this);
    m_440++;
}

void DMS4P::setPolygonLineStyle(Qt::PenStyle style)
{
    for (int i = 0; i < (int)m_400.count(); i++)
        m_400.at(i)->setDmsLineStyle(style);
    setDmsLineStyle(style);
}

void DMS4P::setPolygonLineWidth(int width)
{
    for (int i = 0; i < (int)m_400.count(); i++)
        m_400.at(i)->setDmsLineWidth(width);
    setDmsLineWidth(width);
}

void DMS4P::setPolygonColor(QColor color)
{
    for (int i = 0; i < (int)m_400.count(); i++)
        m_400.at(i)->setDmsColor(color);
    setDmsColor(color);
}

void DMS4P::setDmsHide(bool on)
{
    for (int i = 0; i < (int)m_400.count(); i++)
        m_400.at(i)->setDmsHideAndEnable(on);
    DMSBaseAttribute::setDmsHide(on);
}

void DMS4P::setDmsRelHide(bool on)
{
    int count = m_400.count();
    int i;
    for (i = 0; i < count; i++)
        m_400.at(i)->setDmsHide(on);
    for (i = GetOutsidePoints(); i < count; i++)
        m_368.at(i)->setDmsHide(on);
}

// The perimeter. Vendor bug: the edge from the last corner to the first is left out.
void DMS4P::setXYCircle()
{
    m_456 = 0;
    for (int i = 0; i < 3; i++) {
        DMSPoint *point = m_368.at(i);
        double x1 = ScreenXtoX(point->m_368);
        double y1 = ScreenYtoY(point->m_376);
        point = m_368.at(i + 1);
        double x2 = ScreenXtoX(point->m_368);
        double y2 = ScreenYtoY(point->m_376);
        m_456 += sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
    }
}

// The area. The vendor never frees the tag_CDMSPOLYGON.
void DMS4P::setXYArea()
{
    tag_CDMSPOLYGON *polygon = new tag_CDMSPOLYGON;
    polygon->count = 4;
    tag_CDMSPOINT *points = (tag_CDMSPOINT *)malloc(4 * sizeof(tag_CDMSPOINT));
    for (int i = 0; i < 4; i++) {
        DMSPoint *point = m_368.at(i);
        tag_CDMSPOINT p;
        p.x = ScreenXtoX(point->m_368);
        p.y = ScreenYtoY(point->m_376);
        points[i] = p;
    }
    polygon->point = points;
    m_448 = CalcPolygonArea(polygon);
    free(points);
}

void DMS4P::compute()
{
    int i;
    int count = 0;
    for (i = 0; i < GetOutsidePoints(); i++) {
        if (m_368.at(i)->dmsExist())
            count++;
    }
    if (count == GetOutsidePoints()) {
        setExist(true);
        for (i = GetOutsidePoints(); i < 4; i++)
            m_368.at(i)->setExist(true);
        for (i = 0; i < 4; i++)
            m_400.at(i)->setExist(true);
    } else {
        setExist(false);
        for (i = GetOutsidePoints(); i < 4; i++)
            m_368.at(i)->setExist(false);
        return;
    }
    ComputePoint();
    setModified(false);
}

void DMS4P::ComputePoint()
{
    DMSPointConvertToQPA(m_368);
    setPoints(m_360);
}

void DMS4P::DMSPointConvertToQPA(QList<DMSPoint> list)
{
    QPointArray points(list.count());
    DMSPoint *point = list.first();
    for (int i = 0; i < 4; point = list.next()) {
        if (!point)
            points.setPoint(i, 0, 0);
        else
            points.setPoint(i, dmsPix(point->x()), dmsPix(point->y()));
        i++;
    }
    m_360 = points;
}

// Makes the edges that do not exist yet.
void DMS4P::DrawEdges()
{
    for (int i = 0; i < 4; i++) {
        if (!m_400.at(i)) {
            DMSLine *line = new DMSLine(canvas());
            line->setDmsHide(true);
            line->setStartPoint(m_368.at(i));
            line->setEndPoint(m_368.at(i == 3 ? 0 : i + 1));
            line->m_477 = true;
            line->setDmsHideName(false);
            m_400.insert(i, line);
            m_400.remove(i + 1);
            line->setDms80(i == 0);
        }
    }
    setPolygonColor(s_colorDMS4P);
}

void DMS4P::ShowMe()
{
    ComputePoint();
    DrawEdges();
    QString name = "";
    for (int i = 0; i < (int)m_368.count(); i++)
        name += m_368.at(i)->dmsName();
    setDmsNameStr(name);
    setDmsHideName(false);
    if (dmsShown())
        show();
    m_464 = rtti();
}

void DMS4P::setPolyName()
{
    QString name;
    DMSPoint *point = m_368.first();
    for (int i = 0; i < 4; i++) {
        name += point->dmsName();
        point = m_368.next();
    }
    setDmsNameStr(name);
}

void DMS4P::ThrowError(QString text)
{
    QMessageBox::warning(0, tr("警告"), text);
}

void DMS4P::save(QDataStream &s)
{
    s << 1;             // version
    int i;
    for (i = 0; i < GetOutsidePoints(); i++)
        s << m_368.at(i)->m_76;
    DMSBaseAttribute::save(s);
    int count = m_400.count();
    s << count;
    for (i = GetOutsidePoints(); i < count; i++)
        m_368.at(i)->saveBaseAttr(s);
    for (i = 0; i < count; i++)
        m_400.at(i)->saveBaseAttr(s);
}

void DMS4P::load(QDataStream &s)
{
    int version;
    int i;
    s >> version;
    if (version > 0) {
        m_464 = rtti();
        for (i = 0; i < GetOutsidePoints(); i++) {
            int id;
            s >> id;
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSLine start Point!!!");
                return;
            }
            m_368.insert(m_440, (DMSPoint *)item);
            m_368.remove(m_440 + 1);
            ((DMSPoint *)item)->AddToList(this);
            m_440++;
        }
    }
    for (i = GetOutsidePoints(); i < 4; i++) {
        DMSUnMovePoint *point = new DMSUnMovePoint(canvas());
        point->m_412 = 0;
        point->setXY(0, 0, true);
        point->show();
        m_368.insert(m_440, point);
        m_368.remove(m_440 + 1);
        point->AddToList(this);
        m_440++;
    }
    DMSBaseAttribute::load(s);
    if (version > 0) {
        int count;
        s >> count;
        for (i = GetOutsidePoints(); i < count; i++) {
            if (m_368.at(i)) {
                m_368.at(i)->loadBaseAttr(s);
            } else {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
        }
        ShowMe();
        for (i = 0; i < count; i++) {
            if (m_400.at(i)) {
                m_400.at(i)->loadBaseAttr(s);
            } else {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
        }
    }
    setModified(true);
}

void DMS4P::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
    int count = m_400.count();
    s << count;
    int i;
    for (i = GetOutsidePoints(); i < count; i++)
        m_368.at(i)->saveBaseAttr(s);
    for (i = 0; i < count; i++)
        m_400.at(i)->saveBaseAttr(s);
}

void DMS4P::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
        int count;
        s >> count;
        int i;
        for (i = GetOutsidePoints(); i < count; i++)
            m_368.at(i)->loadBaseAttr(s);
        for (i = 0; i < count; i++)
            m_400.at(i)->loadBaseAttr(s);
    }
}
