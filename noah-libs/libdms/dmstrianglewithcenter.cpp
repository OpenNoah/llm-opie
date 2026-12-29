// Triangle with one of its centres or circles.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <stdlib.h>

#include <qpainter.h>

#include "dmscircle.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstrianglewithcenter.h"
#include "dmshostinit.h"

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::darkMagenta);

DMSTriangleWithCenter::~DMSTriangleWithCenter()
{
    if (m_456) {
        delete m_456;
        m_456 = 0;
    }
    if (m_460) {
        delete m_460;
        m_460 = 0;
    }
    if (m_464) {
        delete m_464;
        m_464 = 0;
    }
    if (m_468) {
        delete m_468;
        m_468 = 0;
    }
    if (m_472) {
        delete m_472;
        m_472 = 0;
    }
    if (m_476) {
        delete m_476;
        m_476 = 0;
    }
    if (m_480) {
        delete m_480;
        m_480 = 0;
    }
    if (m_484) {
        delete m_484;
        m_484 = 0;
    }
    if (m_488) {
        delete m_488;
        m_488 = 0;
    }
    if (m_496) {
        delete m_496;
        m_496 = 0;
    }
    if (m_500) {
        delete m_500;
        m_500 = 0;
    }
    m_360.clear();
}

void DMSTriangleWithCenter::ComputePoint()
{
    bool exist = m_444->m_165 && m_448->m_165;
    if (exist) {
        for (int i = 0; i < (int)m_360.count(); i++)
            m_360.at(i)->setExist(true);
    } else {
        for (int i = 0; i < (int)m_360.count(); i++)
            m_360.at(i)->setExist(false);
    }
    switch (m_492) {
    case 1799:
        setCenter();
        break;
    case 1800:
        setOrthocenter();
        break;
    case 1804:
        setOuterCircle();
        break;
    case 1802:
        setInnerCenter();
        break;
    case 1803:
        setInnerCircle();
        break;
    case 1801:
        setCircumcenter();
        break;
    }
    QPointArray points(3);
    points.setPoint(0, dmsPix(m_444->m_368), dmsPix(m_444->m_376));
    points.setPoint(1, dmsPix(m_448->m_368), dmsPix(m_448->m_376));
    points.setPoint(2, dmsPix(m_452->m_368), dmsPix(m_452->m_376));
    m_428 = points;
}

void DMSTriangleWithCenter::setOuterCircle()
{
    if (!m_476) {
        m_476 = new DMSCircle(canvas());
        m_476->setDmsNameStr(allotName((NameType)2));
        m_476->setDmsHideName(false);
        m_476->m_80 = 0;
        m_476->AddToRel(this);
        m_476->setDmsHide(true);
        m_476->getCenter()->setDmsHideName(true);
        m_476->getCenter()->setDmsNameStr(allotName(NamePoint));
        m_476->getCenter()->m_412 = 0;
        m_476->getCenter()->setComputed();
    }
    if (m_444->m_165 && m_448->m_165 && m_452->m_165) {
        m_476->setExist(true);
        tag_CDMSPOINT p1, p2, p3;
        p1.x = m_444->m_368;
        p1.y = m_444->m_376;
        p2.x = m_448->m_368;
        p2.y = m_448->m_376;
        p3.x = m_452->m_368;
        p3.y = m_452->m_376;
        tag_CDMSCIRCLE *circle = TreePointCircle(p1, p2, p3);
        if (circle) {
            m_476->setExist(true);
            m_476->getCenter()->setExist(true);
            m_476->setCenter(circle->center.x, circle->center.y);
            m_476->setRadius(circle->r);
            free(circle);
        } else {
            m_476->setExist(false);
            m_476->getCenter()->setExist(false);
            m_476->setCenter(0, 0);
            m_476->setRadius(0);
        }
    } else {
        m_476->setExist(false);
    }
}

void DMSTriangleWithCenter::setCircumcenter()
{
    tag_CDMSPOINT p1, p2, p3;
    p1.x = m_444->m_368;
    p1.y = m_444->m_376;
    p2.x = m_448->m_368;
    p2.y = m_448->m_376;
    p3.x = m_452->m_368;
    p3.y = m_452->m_376;
    if (!m_464) {
        m_464 = new DMSPoint(canvas());
        m_464->m_412 = 0;
        m_464->setDmsHide(true);
        m_464->setDmsHideName(true);
        m_464->setDmsNameStr("外心");
        m_464->setComputed();
    }
    if (m_444->m_165 && m_448->m_165 && m_452->m_165) {
        m_464->setExist(true);
        tag_CDMSPOINT *center = OutCircumcenterOfTreePoint(p1, p2, p3);
        if (center) {
            m_464->setXY(center->x, center->y, true);
            free(center);
        }
    } else {
        m_464->setExist(false);
    }
}

void DMSTriangleWithCenter::setCenter()
{
    tag_CDMSPOINT p1, p2, p3;
    p1.x = m_444->m_368;
    p1.y = m_444->m_376;
    p2.x = m_448->m_368;
    p2.y = m_448->m_376;
    p3.x = m_452->m_368;
    p3.y = m_452->m_376;
    tag_CDMSPOINT center = FocusOfTreePoint(p1, p2, p3);
    if (!m_456) {
        m_456 = new DMSPoint(canvas());
        m_456->m_412 = 0;
        m_456->setDmsHide(true);
        m_456->setDmsHideName(true);
        m_456->setDmsNameStr("重心");
        m_456->setComputed();
    }
    if (m_444->m_165 && m_448->m_165 && m_452->m_165) {
        m_456->setExist(true);
        m_456->setXY(center.x, center.y, true);
    } else {
        m_456->setExist(false);
    }
}

void DMSTriangleWithCenter::setInnerCircle()
{
    if (!m_472) {
        m_472 = new DMSCircle(canvas());
        m_472->setDmsNameStr(allotName((NameType)2));
        m_472->setDmsHideName(true);
        m_472->m_80 = 0;
        m_472->setDmsHide(true);
        m_472->getCenter()->setDmsNameStr(allotName(NamePoint));
        m_472->getCenter()->m_412 = 0;
        m_472->getCenter()->setDmsHide(true);
        m_472->getCenter()->setComputed();
    }
    if (m_444->m_165 && m_448->m_165 && m_452->m_165) {
        m_472->setExist(true);
        tag_CDMSPOINT p1, p2, p3;
        p1.x = m_444->m_368;
        p1.y = m_444->m_376;
        p2.x = m_448->m_368;
        p2.y = m_448->m_376;
        p3.x = m_452->m_368;
        p3.y = m_452->m_376;
        tag_CDMSCIRCLE *circle = InnerCircleOfTreePoint(p1, p2, p3);
        if (circle) {
            m_472->setExist(true);
            m_472->getCenter()->setExist(true);
            m_472->setCenter(circle->center.x, circle->center.y);
            m_472->setRadius(circle->r);
            free(circle);
        } else {
            m_472->setExist(false);
            m_472->getCenter()->setExist(false);
        }
    } else {
        m_472->setExist(false);
    }
}

// The three sides are created with the last corner.
void DMSTriangleWithCenter::drawpolygon()
{
    QList<DMSLine> &lines = m_360;
    if (m_452) {
        if (lines.count() == 0) {
            DMSLine *line;
            line = new DMSLine(canvas());
            line->setDmsPen(QPen(Qt::darkMagenta, 2, Qt::SolidLine));
            line->setDmsHide(true);
            line->m_477 = true;
            line->setStartPoint(m_444);
            line->setEndPoint(m_448);
            line->setDmsNameStr(QString(line->m_368->m_124) + QString(line->m_372->m_124));
            line->setDmsHideName(false);
            lines.append(line);
            line = new DMSLine(canvas());
            line->setDmsPen(QPen(Qt::darkCyan, 2, Qt::SolidLine));
            line->m_477 = true;
            line->setDmsHide(true);
            line->setStartPoint(m_448);
            line->setEndPoint(m_452);
            line->setDmsNameStr(QString(line->m_368->m_124) + QString(line->m_372->m_124));
            line->setDmsHideName(false);
            lines.append(line);
            line = new DMSLine(canvas());
            line->setDmsPen(QPen(Qt::darkCyan, 2, Qt::SolidLine));
            line->m_477 = true;
            line->setDmsHide(true);
            line->setStartPoint(m_452);
            line->setEndPoint(m_444);
            line->setDmsNameStr(QString(line->m_368->m_124) + QString(line->m_372->m_124));
            line->setDmsHideName(false);
            lines.append(line);
            m_452->setModified(true);
            m_448->setModified(true);
            setPolyName();
            setDmsHideName(false);
        }
    }
}

void DMSTriangleWithCenter::setInnerCenter()
{
    tag_CDMSPOINT p1, p2, p3;
    p1.x = m_444->m_368;
    p1.y = m_444->m_376;
    p2.x = m_448->m_368;
    p2.y = m_448->m_376;
    p3.x = m_452->m_368;
    p3.y = m_452->m_376;
    if (!m_468) {
        m_468 = new DMSPoint(canvas());
        m_468->m_412 = 0;
        m_468->setDmsHide(true);
        m_468->setDmsHideName(true);
        m_468->setDmsNameStr("内心");
        m_468->setComputed();
    }
    if (m_444->m_165 && m_448->m_165 && m_452->m_165) {
        m_468->setExist(true);
        tag_CDMSPOINT *center = InOrthocenterOfTreePoint(p1, p2, p3);
        if (center) {
            m_468->setExist(true);
            m_468->setXY(center->x, center->y, true);
            free(center);
        } else {
            m_468->setExist(false);
        }
    } else {
        m_468->setExist(false);
    }
}

void DMSTriangleWithCenter::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(dmsBrush());
    setPoints(m_428);
}

void DMSTriangleWithCenter::compute()
{
    ComputePoint();
    drawpolygon();
    setPoints(m_428);
    setModified(false);
}

void DMSTriangleWithCenter::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_492;
        settype(m_492);
        int id;
        s >> id;
        DMSBaseAttribute *p = m_pDMSObjectList->find(id);
        if (!p) {
            bLoadSuccess = false;
            qWarning("load DMSTriangle start Point!!!");
            return;
        }
        setStartPoint((DMSPoint *)p);
        s >> id;
        p = m_pDMSObjectList->find(id);
        if (!p) {
            bLoadSuccess = false;
            qWarning("load DMSTriangle second Point!!!");
            return;
        }
        setSecondPoint((DMSPoint *)p);
        s >> id;
        p = m_pDMSObjectList->find(id);
        if (!p) {
            bLoadSuccess = false;
            qWarning("load DMSTriangle third Point!!!");
            return;
        }
        setCalPoint((DMSPoint *)p);
    }
    DMSBaseAttribute::load(s);
    drawpolygon();
    ComputePoint();
    if (m_117)
        show();
    setDmsHideName(false);
    if (version > 0) {
#ifndef __mips__
        // vendor: a file with another type than its object crashes
        const void *part[] = { m_456, m_460, m_464, m_468, m_472, m_476 };
        if (m_492 >= 1799 && m_492 <= 1804 && !part[m_492 - 1799]) {
            bLoadSuccess = false;
            return;
        }
#endif
        switch (m_492) {
        case 1799:
            m_456->loadBaseAttr(s);
            break;
        case 1800:
            m_460->loadBaseAttr(s);
            break;
        case 1801:
            m_464->loadBaseAttr(s);
            break;
        case 1802:
            m_468->loadBaseAttr(s);
            break;
        case 1803:
            m_472->loadBaseAttr(s);
            break;
        case 1804:
            m_476->loadBaseAttr(s);
            break;
        }
        int n;
        s >> n;
        for (int i = 0; i < n; i++) {
            if (!m_360.at(i)) {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
            m_360.at(i)->loadBaseAttr(s);
        }
    }
}

void DMSTriangleWithCenter::save(QDataStream &s)
{
    s << 1;
    s << m_492;
    s << m_444->m_76;
    s << m_448->m_76;
    s << m_452->m_76;
    DMSBaseAttribute::save(s);
    switch (m_492) {
    case 1799:
        m_456->saveBaseAttr(s);
        break;
    case 1800:
        m_460->saveBaseAttr(s);
        break;
    case 1801:
        m_464->saveBaseAttr(s);
        break;
    case 1802:
        m_468->saveBaseAttr(s);
        break;
    case 1803:
        m_472->saveBaseAttr(s);
        break;
    case 1804:
        m_476->saveBaseAttr(s);
        break;
    }
    int n = m_360.count();
    s << n;
    for (int i = 0; i < n; i++)
        m_360.at(i)->saveBaseAttr(s);
}

void DMSTriangleWithCenter::saveBaseAttr(QDataStream &s)
{
    s << 1;
    s << m_492;
    DMSBaseAttribute::saveBaseAttr(s);
    switch (m_492) {
    case 1799:
        m_456->saveBaseAttr(s);
        break;
    case 1800:
        m_460->saveBaseAttr(s);
        break;
    case 1801:
        m_464->saveBaseAttr(s);
        break;
    case 1802:
        m_468->saveBaseAttr(s);
        break;
    case 1803:
        m_472->saveBaseAttr(s);
        break;
    case 1804:
        m_476->saveBaseAttr(s);
        break;
    }
    int n = m_360.count();
    s << n;
    for (int i = 0; i < n; i++)
        m_360.at(i)->saveBaseAttr(s);
}

void DMSTriangleWithCenter::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_492;
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
#ifndef __mips__
        // vendor: a file with another type than its object crashes
        const void *part[] = { m_456, m_460, m_464, m_468, m_472, m_476 };
        if (m_492 >= 1799 && m_492 <= 1804 && !part[m_492 - 1799]) {
            bLoadSuccess = false;
            return;
        }
#endif
        switch (m_492) {
        case 1799:
            m_456->loadBaseAttr(s);
            break;
        case 1800:
            m_460->loadBaseAttr(s);
            break;
        case 1801:
            m_464->loadBaseAttr(s);
            break;
        case 1802:
            m_468->loadBaseAttr(s);
            break;
        case 1803:
            m_472->loadBaseAttr(s);
            break;
        case 1804:
            m_476->loadBaseAttr(s);
            break;
        }
        int n;
        s >> n;
        for (int i = 0; i < n; i++) {
#ifndef __mips__
            // vendor: no test here; a damaged file with more lines than the object crashes
            if (!m_360.at(i)) {
                bLoadSuccess = false;
                return;
            }
#endif
            m_360.at(i)->loadBaseAttr(s);
        }
    }
}

void DMSTriangleWithCenter::setDmsRelHide(bool on)
{
    if (m_480)
        m_480->setDmsHide(on);
    if (m_484)
        m_484->setDmsHide(on);
    if (m_488)
        m_488->setDmsHide(on);
    if (m_496)
        m_496->hide();
    if (m_500)
        m_500->hide();
    int n = m_360.count();
    for (int i = 0; i < n; i++)
        m_360.at(i)->setDmsHideAndEnable(on);
}

void DMSTriangleWithCenter::setCalPoint(DMSPoint *p)
{
    m_452 = p;
    m_452->AddToList(this);
    m_448->AddToList(this);
    m_444->AddToList(this);
    m_452->setModified(true);
    m_448->setModified(true);
    m_444->setModified(true);
    m_392.append(p);
}

void DMSTriangleWithCenter::setStartPoint(DMSPoint *p)
{
    m_444 = p;
    m_392.append(p);
}

void DMSTriangleWithCenter::setOrthocenter()
{
    tag_CDMSPOINT p1, p2, p3;
    p1.x = m_444->m_368;
    p1.y = m_444->m_376;
    p2.x = m_448->m_368;
    p2.y = m_448->m_376;
    p3.x = m_452->m_368;
    p3.y = m_452->m_376;
    if (!m_460) {
        m_460 = new DMSPoint(canvas());
        m_460->m_412 = 0;
        m_460->setDmsHide(true);
        m_460->setDmsHideName(true);
        m_460->setDmsNameStr("垂心");
        m_460->m_128->show();
        m_460->setComputed();
    }
    if (m_444->m_165 && m_448->m_165 && m_452->m_165) {
        m_460->setExist(true);
        tag_CDMSPOINT *center = OrthocenterOfTreePoint(p1, p2, p3);
        if (center) {
            m_460->setXY(center->x, center->y, true);
            free(center);
        }
    } else {
        m_460->setExist(false);
    }
}

void DMSTriangleWithCenter::setSecondPoint(int x, int y)
{
    if (!m_448) {
        m_448 = new DMSPoint(canvas());
        m_448->setDmsHide(false);
    }
    m_448->setXY(x, y, true);
}

void DMSTriangleWithCenter::setArea()
{
    tag_CDMSPOINT p;
    tag_CDMSPOLYGON *polygon = new tag_CDMSPOLYGON;
    polygon->count = 3;
    tag_CDMSPOINT *points = (tag_CDMSPOINT *)malloc(3 * sizeof(tag_CDMSPOINT));
    p.x = ScreenXtoX(m_444->m_368);
    p.y = ScreenYtoY(m_444->m_376);
    points[0] = p;
    p.x = ScreenXtoX(m_448->m_368);
    p.y = ScreenYtoY(m_448->m_376);
    points[1] = p;
    p.x = ScreenXtoX(m_452->m_368);
    p.y = ScreenYtoY(m_452->m_376);
    points[2] = p;
    polygon->point = points;
    m_512 = CalcPolygonArea(polygon);
    free(points);
    delete polygon;
}

// circumference
void DMSTriangleWithCenter::setCircle()
{
    tag_CDMSPOINT p1, p2;
    p1.x = ScreenXtoX(m_444->m_368);
    p1.y = ScreenYtoY(m_444->m_376);
    p2.x = ScreenXtoX(m_448->m_368);
    p2.y = ScreenYtoY(m_448->m_376);
    m_504 = PointPointdistance(p1, p2);
    p1.x = ScreenXtoX(m_444->m_368);
    p1.y = ScreenYtoY(m_444->m_376);
    p2.x = ScreenXtoX(m_452->m_368);
    p2.y = ScreenYtoY(m_452->m_376);
    m_504 += PointPointdistance(p1, p2);
    p1.x = ScreenXtoX(m_448->m_368);
    p1.y = ScreenYtoY(m_448->m_376);
    p2.x = ScreenXtoX(m_452->m_368);
    p2.y = ScreenYtoY(m_452->m_376);
    m_504 += PointPointdistance(p1, p2);
}

DMSTriangleWithCenter::DMSTriangleWithCenter(QCanvas *canvas)
    : DMSPolygon(canvas)
{
    m_464 = 0;
    m_468 = 0;
    m_460 = 0;
    m_456 = 0;
    m_476 = 0;
    m_472 = 0;
    setDmsPen(QPen(Qt::NoPen));
    setDmsBrush(QBrush(Qt::darkCyan, Qt::NoBrush));
    m_480 = 0;
    m_484 = 0;
    m_488 = 0;
    m_444 = 0;
    m_448 = 0;
    m_452 = 0;
    m_496 = 0;
    m_500 = 0;
}

void DMSTriangleWithCenter::setPolyName()
{
    DMSPolygon::setPolyName();
}

void DMSTriangleWithCenter::setSecondPoint(DMSPoint *p)
{
    m_448 = p;
    m_392.append(p);
}

void DMSTriangleWithCenter::settype(int type)
{
    m_492 = type;
}

int DMSTriangleWithCenter::rtti() const
{
    return 0x722;
}

void DMSTriangleWithCenter::SetFocus(bool)
{
}
