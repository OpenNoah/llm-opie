// The tangents from a point to a circle, a conic or the graph of a function.

#include "dmsnames.h"
#include "dmscolortable.h"
#include "dmscolors.h"
#include "dmstangentline.h"
#include "dmscircle.h"
#include "dmsellipse.h"
#include "dmsfiveconic.h"
#include "dmsfunction.h"
#include "dmsfunctionconic.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmshyperbola.h"
#include "dmsobjectlist.h"
#include "dmsonpoint.h"
#include "dmsparabola.h"
#include "dmstangent1cline.h"
#include "dmshostinit.h"

void DMSTangentLine::compute()
{
    Tag_CDMSLine lines[2] HOST_ZERO;
    if (!m_388->dmsExist() || !m_392->dmsExist()) {
        m_396 = 0;
    } else {
        tag_CDMSPOINT point;
        point.x = m_392->m_368;
        point.y = m_392->m_376;
        if (m_356 == 1) {
            tag_CDMSCIRCLE circle HOST_ZERO;
            if (m_360) {
                circle.center.x = m_360->m_368;
                circle.center.y = m_360->m_376;
                circle.r = m_360->m_384;
            }
            m_396 = PointCircleMakeTangent(point, circle, lines);
        } else if (m_356 == 2 || m_356 == 3 || m_356 == 4 || m_356 == 5 || m_356 == 7) {
            point.x = ScreenXtoX(point.x);
            point.y = ScreenYtoY(point.y);
            tag_CDMSCONIC conic;
            if (m_356 == 2)
                conic = m_364->conic();
            else if (m_356 == 3)
                conic = m_368->conic();
            else if (m_356 == 4)
                conic = m_372->conic();
            else if (m_356 == 5)
                conic = m_376->conic();
            else if (m_356 == 7)
                conic = m_384->conic();
            bool on = false;    // the point is on the conic
            switch (m_356) {
            case 2:
                if (m_392->rtti() == 773 && ((DMSONPoint *)m_392)->m_500 == m_364)
                    on = true;
                break;
            case 3:
                if (m_392->rtti() == 773 && ((DMSONPoint *)m_392)->m_500 == m_368)
                    on = true;
                break;
            case 4:
                if (m_392->rtti() == 773 && ((DMSONPoint *)m_392)->m_500 == m_372)
                    on = true;
                break;
            case 5:
                if (m_392->rtti() == 773 && ((DMSONPoint *)m_392)->m_500 == m_376)
                    on = true;
                break;
            case 7:
                if (m_392->rtti() == 773 && ((DMSONPoint *)m_392)->m_500 == m_384)
                    on = true;
                break;
            }
            if (on)
                m_396 = TangentConicPointToConic(conic, point, lines);
            else
                m_396 = TangentPointToConic(conic, point, lines);
            if (m_396 > 1) {
                lines[1].x2 = XtoScreenX(lines[1].x2);
                lines[1].y2 = YtoScreenY(lines[1].y2);
                lines[1].x1 = XtoScreenX(lines[1].x1);
                lines[1].y1 = YtoScreenY(lines[1].y1);
            }
            if (m_396 > 0) {
                lines[0].x2 = XtoScreenX(lines[0].x2);
                lines[0].y2 = YtoScreenY(lines[0].y2);
                lines[0].x1 = XtoScreenX(lines[0].x1);
                lines[0].y1 = YtoScreenY(lines[0].y1);
            }
        } else if (m_356 == 6) {
            if (ReplaceVariables(m_416, m_380->m_464, m_420) != 0) {
                ReplaceVariables(m_424, m_380->m_416.latin1(), m_420);
                Tag_CDMSLine line = TangentFunPoint((char *)m_424.latin1(), (char *)m_416.latin1(), point, &m_396);
                if (m_396 > 0)
                    lines[0] = line;
            } else {
                Tag_CDMSLine line = TangentFunPoint((char *)m_380->m_416.latin1(), (char *)QString(m_380->m_464).latin1(), point,
                                                    &m_396);
                if (m_396 > 0)
                    lines[0] = line;
            }
        }
    }
    switch (m_396) {
    case 1:
        m_400->setExist(true);
        m_404->setExist(false);
        m_400->setStartPoint(lines[0].x1, lines[0].y1);
        m_400->setEndPoint(lines[0].x2, lines[0].y2);
        m_400->compute();
        break;
    case 2:
        m_400->setExist(true);
        m_404->setExist(true);
        m_400->setStartPoint(lines[0].x1, lines[0].y1);
        m_400->setEndPoint(lines[0].x2, lines[0].y2);
        m_400->compute();
        m_404->setStartPoint(lines[1].x1, lines[1].y1);
        m_404->setEndPoint(lines[1].x2, lines[1].y2);
        m_404->compute();
        break;
    case 0:
        m_400->setExist(false);
        m_404->setExist(false);
        break;
    }
    setModified(false);
}

void DMSTangentLine::setDmsNameStr(QString name)
{
    m_400->setDmsNameStr(name);
    m_404->setDmsNameStr(allotName((NameType)1));
}

DMSTangentLine::~DMSTangentLine()
{
    if (m_360)
        m_360->RemoveFromRel(this);
    if (m_364)
        m_364->RemoveFromRel(this);
    if (m_368)
        m_368->RemoveFromRel(this);
    if (m_372)
        m_372->RemoveFromRel(this);
    if (m_376)
        m_376->RemoveFromRel(this);
    if (m_380)
        m_380->RemoveFromRel(this);
    // Vendor bug: the function again instead of the function conic, which keeps a pointer to the deleted tangents.
#ifdef __mips__
    if (m_380)
        m_380->RemoveFromRel(this);
#else
    if (m_384)
        m_384->RemoveFromRel(this);
#endif
    if (m_400) {
        delete m_400;
        m_400 = 0;
    }
    if (m_404) {
        delete m_404;
        m_404 = 0;
    }
}

DMSTangentLine::DMSTangentLine(QCanvas *canvas)
    : QCanvasPolygonalItem(canvas), DMSBaseAttribute(canvas)
{
    m_392 = 0;
    m_360 = 0;
    m_364 = 0;
    m_368 = 0;
    m_372 = 0;
    m_376 = 0;
    m_380 = 0;
    m_384 = 0;
    DMSBaseAttribute::setDmsColor(s_colorTangentLine);
    DMSBaseAttribute::setDmsLineWidth(1);
    m_356 = 0;
    m_353 = false;
    m_352 = false;
    m_396 = 0;
    m_412 = 0;
    m_408 = 0;
    m_400 = new DMSTangent1CLine(canvas);
    m_400->setDmsColor(s_colorTangentLine2);
    m_400->m_492 = this;
    m_400->m_80 = 0;
    m_400->setExist(false);
    m_404 = new DMSTangent1CLine(canvas);
    m_404->m_492 = this;
    m_404->setDmsColor(s_colorTangentLine3);
    m_404->m_80 = 0;
    m_404->setExist(false);
}

void DMSTangentLine::save(QDataStream &s)
{
    s << 1;             // version
    s << m_356;
    switch (m_356) {
    case 1:
    default:
        s << m_360->m_76;
        break;
    case 2:
        s << m_364->m_76;
        break;
    case 3:
        s << m_368->m_76;
        break;
    case 4:
        s << m_372->m_76;
        break;
    case 5:
        s << m_376->m_76;
        break;
    case 6:
        s << m_380->m_76;
        break;
    case 7:
        s << m_384->m_76;
        break;
    }
    s << m_392->m_76;
    DMSBaseAttribute::save(s);
    m_400->saveBaseAttr(s);
    m_404->saveBaseAttr(s);
}

// Vendor bug: writes the number of the curve, which loadBaseAttr() does not read.
void DMSTangentLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_356;
    switch (m_356) {
    case 1:
    default:
        s << m_360->m_76;
        break;
    case 2:
        s << m_364->m_76;
        break;
    case 3:
        s << m_368->m_76;
        break;
    case 4:
        s << m_372->m_76;
        break;
    case 5:
        s << m_376->m_76;
        break;
    case 6:
        s << m_380->m_76;
        break;
    case 7:
        s << m_384->m_76;
        break;
    }
    DMSBaseAttribute::saveBaseAttr(s);
    m_400->saveBaseAttr(s);
    m_404->saveBaseAttr(s);
}

void DMSTangentLine::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_356;
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTangentLine circle!!!");
            return;
        }
        switch (m_356) {
        case 1:
        default:
            setRelCircle((DMSCircle *)item);
            break;
        case 2:
            setRelEllipse((DMSEllipse *)item);
            break;
        case 3:
            setRelParabola((DMSParabola *)item);
            break;
        case 4:
            setRelHyperbola((DMSHyperbola *)item);
            break;
        case 5:
            setRelFiveConic((DMSFiveConic *)item);
            break;
        case 6:
            setRelFunction((DMSFunction *)item);
            break;
#ifndef __mips__
        // Vendor bug: this case is missing. The vendor takes the conic for a circle, and its centre and radius from whatever
        // the conic has at that place; here the tangents are those of the conic.
        case 7:
            setRelFunctionConic((DMSFunctionConic *)item);
            break;
#endif
        }
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSTangentLine Point!!!");
            return;
        }
        setRelPoint((DMSPoint *)item);
    }
    DMSBaseAttribute::load(s);
    if (dmsShown())
        show();
    if (version > 0) {
        if (!m_400 || !m_404) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");    // the vendor's text
            return;
        }
        m_400->loadBaseAttr(s);
        m_404->loadBaseAttr(s);
    }
    setModified(true);
}

void DMSTangentLine::setRelPoint(DMSPoint *point)
{
    m_392 = point;
    point->AddToList(this);
}

void DMSTangentLine::setRelCircle(DMSCircle *item)
{
    m_360 = item;
    m_353 = true;
    m_356 = 1;
    m_388 = m_360;
    m_360->AddToRel(this);
}

void DMSTangentLine::setRelEllipse(DMSEllipse *item)
{
    m_364 = item;
    m_353 = true;
    m_356 = 2;
    m_388 = m_364;
    m_364->AddToRel(this);
}

void DMSTangentLine::setRelParabola(DMSParabola *item)
{
    m_368 = item;
    m_353 = true;
    m_356 = 3;
    m_388 = m_368;
    m_368->AddToRel(this);
}

void DMSTangentLine::setRelHyperbola(DMSHyperbola *item)
{
    m_372 = item;
    m_353 = true;
    m_356 = 4;
    m_388 = m_372;
    m_372->AddToRel(this);
}

void DMSTangentLine::setRelFiveConic(DMSFiveConic *item)
{
    m_376 = item;
    m_353 = true;
    m_356 = 5;
    m_388 = m_376;
    m_376->AddToRel(this);
}

void DMSTangentLine::setRelFunction(DMSFunction *item)
{
    m_380 = item;
    m_353 = true;
    m_356 = 6;
    m_388 = m_380;
    m_380->AddToRel(this);
}

void DMSTangentLine::setRelFunctionConic(DMSFunctionConic *item)
{
    m_384 = item;
    m_353 = true;
    m_356 = 7;
    m_388 = m_384;
    m_384->AddToRel(this);
}

void DMSTangentLine::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_356;
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
        m_400->loadBaseAttr(s);
        m_404->loadBaseAttr(s);
    }
}

void DMSTangentLine::setDmsHide(bool hidden)
{
    m_400->setDmsHide(hidden);
    m_404->setDmsHide(hidden);
    DMSBaseAttribute::setDmsHide(hidden);
}

void DMSTangentLine::ShowTangentPoint(DMSLine *)
{
}

void DMSTangentLine::drawShape(QPainter &)
{
}

int DMSTangentLine::rtti() const
{
    return 18;
}
