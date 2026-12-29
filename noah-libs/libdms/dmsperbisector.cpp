// The perpendicular bisector of two points or of a segment.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <math.h>
#include <stdlib.h>

#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmsperbisector.h"
#include "dmspoint.h"

DMSPerBisector::DMSPerBisector(QCanvas *canvas)
    : DMSLine(canvas)
{
    setPen(QPen(s_colorTwoLine, 2, SolidLine));
    m_80 = 0;
    m_480 = 0;
    m_484 = 0;
    m_488 = 0;
    m_492 = 0;
    m_368 = new DMSPoint(0);
    m_368->setDmsHide(false);
    m_372 = new DMSPoint(0);
    m_372->setDmsHide(false);
}

DMSPerBisector::~DMSPerBisector()
{
    if (m_368)
        delete m_368;
    if (m_372)
        delete m_372;
}

void DMSPerBisector::ComputePoint()
{
    if (m_492 == 2) {
        if (!m_488)
            return;
        if (!m_488->dmsExist()) {
            setExist(false);
            return;
        }
    } else if (m_492 == 1) {
        if (!m_480 || !m_484)
            return;
        if (!m_480->dmsExist() || !m_484->dmsExist()) {
            setExist(false);
            return;
        }
    }
    if (!dmsExist())
        setExist(true);
    double y1, x1, y2, x2;
    if (m_492 == 1) {
        if (!m_480)
            return;
        x1 = m_480->m_368;
        y1 = m_480->m_376;
        if (!m_484)
            return;
        x2 = m_484->m_368;
        y2 = m_484->m_376;
    } else if (m_492 == 2) {
        if (!m_488)
            return;
        x1 = m_488->m_368->m_368;
        y1 = m_488->m_368->m_376;
        x2 = m_488->m_372->m_368;
        y2 = m_488->m_372->m_376;
    } else {
        return;
    }
    tag_CDMSPOINT p1, p2;
    p1.x = x1;
    p1.y = y1;
    p2.x = x2;
    p2.y = y2;
    Tag_CDMSLine bisector;
    bisector = PerpendicularBisector_two(p1, p2);
    m_416 = bisector.x1;
    m_424 = bisector.y1;
    m_432 = bisector.x2;
    m_440 = bisector.y2;
    m_368->setXY(bisector.x1, bisector.y1, true);
    m_368->setModified(false);
    m_372->setXY(bisector.x2, bisector.y2, true);
    m_372->setModified(false);
    // the middle and the tip of an equilateral triangle as the points of the line
    double x, y;
    p1.x = x1;
    p1.y = y1;
    p2.x = x2;
    p2.y = y2;
    tag_CDMSPOINT *corner = TwoPointTwoAngleFormTrianglePoint(p1, p2, M_PI / 3, M_PI / 3);
    if (corner) {
        x = corner->x;
        y = corner->y;
        free(corner);
    } else {
        x = (bisector.x1 + bisector.x2) / 2;
        y = (bisector.y1 + bisector.y2) / 2;
    }
    m_368->setXY((x1 + x2) / 2, (y1 + y2) / 2, true);
    m_368->setModified(false);
    m_372->setXY(x, y, true);
    m_372->setModified(false);
}

void DMSPerBisector::save(QDataStream &s)
{
    s << 2;             // version
    s << m_492;
    if (m_492 == 1) {
        s << m_480->m_76;
        s << m_484->m_76;
    } else if (m_492 == 2) {
        s << m_488->m_76;
    }
    DMSBaseAttribute::save(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSPerBisector::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_492;
        int id = 0;
        if (m_492 == 1) {
            s >> id;
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSPerBisector Point!!!");
                return;
            }
            m_480 = (DMSPoint *)item;
            m_480->AddToRel(this);
            s >> id;
            item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSPerBisector Point!!!");
                return;
            }
            m_484 = (DMSPoint *)item;
            m_484->AddToRel(this);
        } else if (m_492 == 2) {
            s >> id;
            DMSBaseAttribute *item = m_pDMSObjectList->find(id);
            if (!item) {
                bLoadSuccess = false;
                qWarning("load DMSPerBisector Point!!!");
                return;
            }
            m_488 = (DMSLine *)item;
            m_488->AddToRel(this);
        }
    }
    DMSBaseAttribute::load(s);
    ComputePoint();
    setModified(true);
    if (dmsShown())
        QCanvasLine::show();
    if (version == 1) {
        if (!m_368 || !m_372) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        m_368->setDmsID(DMSBaseAttribute::iAdjustID++);
        m_372->setDmsID(DMSBaseAttribute::iAdjustID++);
    } else if (version > 1) {
        if (!m_368 || !m_372) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        m_368->loadBaseAttr(s);
        m_372->loadBaseAttr(s);
    }
}

void DMSPerBisector::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSLine::saveBaseAttr(s);
}

void DMSPerBisector::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSLine::loadBaseAttr(s);
}

int DMSPerBisector::rtti() const
{
    return 0x512;
}
