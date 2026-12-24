// Angles: base class, angle at three points, its bisectors, angles of a given size at two points and at a line.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <math.h>
#include <qpainter.h>

#include "dmsthreepointangle.h"
#include "dmscalculate.h"
#include "dmsconstrainpoint.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsobjectlist.h"
#include "dmsray.h"
#include "dmsunmovepoint.h"
#include "dmsvariables.h"
#include "dmshostinit.h"

/* Reads the attributes of a side of the angle. If the angle has no line of its own there (another line lies on that side), the
 * data is read into a line that is deleted again. In the vendor's code this is repeated at each place. */
#define LOAD_SIDE_LINE(line, start, end, canvas, setID) \
    if (line) { \
        line->loadBaseAttr(s); \
    } else { \
        line = new DMSLine(canvas); \
        line->setStartPoint(start); \
        line->setEndPoint(end); \
        line->loadBaseAttr(s); \
        setID; \
        removeFormListOne(line); \
        if (line) \
            delete line; \
        line = 0; \
    }
#define LOAD_SIDE(line, start, end, canvas) LOAD_SIDE_LINE(line, start, end, canvas, (void)0)
#define LOAD_SIDE_ID(line, start, end, canvas) LOAD_SIDE_LINE(line, start, end, canvas, line->setDmsID(iAdjustID++))

void DMSTwoPointConstAngle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreePointAngle First Point!!!");
            return;
        }
        m_400 = (DMSPoint *)item;
        m_400->AddToList(this);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreePointAngle second Point!!!");
            return;
        }
        m_404 = (DMSPoint *)item;
        m_404->AddToList(this);
        s >> m_420;
    }
    if (version > 1) {
        int id;
        s >> id;
        m_432 = (id == 1);
    }
    DMSAngle::load(s);
    setConstAngle(m_420);
    if (version == 1 || version == 2) {
        m_416->loadBaseAttr(s);
        LOAD_SIDE_ID(m_408, m_400, m_404, 0);
        m_412->loadBaseAttr(s);
    }
    if (version > 2) {
        removeObjectName(m_416->dmsName());
        m_416->loadBaseAttr(s);
        int saved = 0;
        s >> saved;
        if (saved == 1) {
            LOAD_SIDE_ID(m_408, m_400, m_404, 0);
        }
        m_412->loadBaseAttr(s);
    }
}

void DMSTwoPointConstAngle::setConstAngle(QString text)
{
    setAngleText(text);
    QString exp = text;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (exp.find(name) != -1) {
            variable->AddToRel(this);
            variable->setRelModified(true);
        }
    }
    ComputePoint();
}

void DMSTwoPointConstAngle::ComputePoint()
{
    if (m_432) {
        m_384 = m_420.toDouble();
    } else if (ReplaceVariables(m_428, m_420, m_424)) {
        int error;
        m_384 = FunctionValue(m_428.latin1(), &error);
        if (error == 0) {
        } else if (error == 1 || error == 2) {
            setDmsHide(false);
            m_384 = 0;
            m_393 = false;
            setExist(false);
            m_416->setExist(false);
            return;
        }
    } else {
        setDmsHide(false);
        m_384 = 0;
        m_393 = false;
        return;
    }
    m_393 = true;
    if (!m_400 || !m_404)
        return;
    if (!m_400->dmsExist() || !m_404->dmsExist()) {
        setExist(false);
        m_416->setExist(false);
    } else {
        setExist(true);
        m_416->setExist(true);
    }
    if (dmsExist()) {
        if (m_408)
            m_408->setExist(true);
        if (m_412)
            m_412->setExist(true);
    } else {
        if (m_408)
            m_408->setExist(false);
        if (m_412)
            m_412->setExist(false);
        return;
    }
    tag_CDMSPOINT p1, p2;
    toUser(p1, m_400);
    toUser(p2, m_404);
    tag_CDMSPOINT p3 = AngleSpinFormPoint(p1, p2, m_384 * M_PI / 180);
    m_416->setXY(XtoScreenX(p3.x), YtoScreenY(p3.y), true);
    m_368->line1.x1 = m_400->m_368;
    m_368->line1.y1 = m_400->m_376;
    m_368->line1.x2 = m_404->m_368;
    m_368->line1.y2 = m_404->m_376;
    m_368->line2.x1 = m_404->m_368;
    m_368->line2.y1 = m_404->m_376;
    m_368->line2.x2 = XtoScreenX(p3.x);
    m_368->line2.y2 = YtoScreenY(p3.y);
    tag_CDMSPOINT right;    // to the right of the vertex
    right.x = p2.x + 20;
    right.y = p2.y;
    tag_CDMSANGLEVALUE start = TreePointAngle(right, p2, p1);
    m_376 = start.angle * 180 / M_PI;
    double length1 = PointPointdistance(p1, p2) * DmsZoom;
    double length2 = PointPointdistance(p3, p2) * DmsZoom;
    double radius;
    if (length1 < length2)
        radius = length1 / 5;
    else
        radius = length2 / 5;
    m_372 = dmsPix(radius);
    if (!m_408 && !findLine(m_400, m_404)) {
        m_408 = new DMSLine(canvas());
        m_408->setStartPoint(m_400);
        m_408->setEndPoint(m_404);
        m_408->setLinePoints();
        m_408->setDmsHide(true);
        m_408->setDmsNameStr(m_408->m_368->dmsName() + m_408->m_372->dmsName());
        m_408->setDmsHideName(false);
        m_408->m_477 = true;
    }
    if (!m_412) {
        m_412 = new DMSLine(canvas());
        m_412->setStartPoint(m_416);
        m_412->setEndPoint(m_404);
        m_412->setLinePoints();
        m_412->setDmsHide(true);
        m_412->setDmsNameStr(m_412->m_368->dmsName() + m_412->m_372->dmsName());
        m_412->setDmsHideName(false);
        m_412->m_477 = true;
    }
}

DMSLineConstAngle::DMSLineConstAngle(QCanvas *canvas)
    : DMSAngle(canvas)
{
    m_400 = 0;
    m_404 = 0;
    m_408 = 0;
    m_412 = new DMSPoint(canvas);
    m_412->setDmsNameStr(allotName(NamePoint));
    m_412->setDmsHideAndEnable(false);
    m_392 = true;
    m_396 = 1;
    m_428 = false;
    m_420 = "";
    m_424 = "";
    m_416 = "";
}

DMSLineConstAngle::~DMSLineConstAngle()
{
    if (m_408) {
        delete m_408;
        m_408 = 0;
    }
    if (m_412) {
        delete m_412;
        m_412 = 0;
    }
    if (m_400)
        m_400->RemoveFromRel(this);
#ifndef __mips__
    // Vendor bug: this is missing, the point keeps a pointer to the deleted angle.
    if (m_404)
        m_404->RemovefromList(this);
#endif
}

void DMSLineConstAngle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_384;
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSLineConstAngle First Line!!! id =%d", id);
            return;
        }
        m_400 = (DMSLine *)item;
        m_400->AddToRel(this);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSLineConstAngle On Line Point!!!");
            return;
        }
        m_404 = (DMSPoint *)item;
        m_404->AddToList(this);
        s >> m_416;
    }
    if (version > 1) {
        int id;
        s >> id;
        m_428 = (id == 1);
    }
    DMSAngle::load(s);
    setConstAngle(m_416);
    setDmsHideName(false);
    if (!m_412 || !m_408) {
        bLoadSuccess = false;
        qWarning("load DMSVectorOP first Line !!!");    // the vendor's text
        return;
    }
    removeObjectName(m_412->dmsName());
    m_412->loadBaseAttr(s);
    if (version == 2) {
        // some files of version 2 end here
        QIODevice *device = s.device();
        int pos = device->at();
        int next = 0;
        s >> next;
        device->at(pos);
        if (next != 1)
            return;
    }
    m_408->loadBaseAttr(s);
}

void DMSLineConstAngle::setConstAngle(QString text)
{
    setAngleText(text);
    QString exp = text;
    for (int i = 0; i < (int)variablelist.count(); i++) {
        DMSVariables *variable = variablelist.at(i);
        QString name = variable->variableName();
        if (exp.find(name) != -1) {
            variable->AddToRel(this);
            variable->setRelModified(true);
        }
    }
    ComputePoint();
}

// Vendor bug: after an expression without a value m_393 is never set again, the angle is not drawn any more.
void DMSLineConstAngle::ComputePoint()
{
    if (m_428) {
        m_384 = m_416.toDouble();
    } else {
        if (ReplaceVariables(m_424, m_416, m_420)) {
            int error;
            m_384 = FunctionValue(m_424.latin1(), &error);
            if (error == 0) {
            } else if (error == 1 || error == 2) {
                setDmsHide(false);
                m_384 = 0;
                m_393 = false;
                return;
            }
        } else {
            m_384 = 0;
            setDmsHide(false);
            m_393 = false;
            return;
        }
    }
#ifndef __mips__
    m_393 = true;
#endif
    if (!m_400 || !m_404)
        return;
    if (!m_400->dmsExist() || !m_404->dmsExist()) {
        setExist(false);
        m_412->setExist(false);
    } else {
        setExist(true);
        m_412->setExist(true);
    }
    if (dmsExist()) {
        if (m_408)
            m_408->setExist(true);
    } else {
        if (m_408) {
            m_408->setExist(false);
            return;
        }
    }
    Tag_CDMSLine line HOST_ZERO;
    double x1 = ScreenXtoX(m_400->m_416);
    line.x1 = x1;
    double y1 = ScreenYtoY(m_400->m_424);
    line.y1 = y1;
    double x2 = ScreenXtoX(m_400->m_432);
    line.x2 = x2;
    double y2 = ScreenYtoY(m_400->m_440);
    line.y2 = y2;
    tag_CDMSPOINT p2, p3, p1;
    p2.x = ScreenXtoX(m_404->m_368);
    p2.y = ScreenYtoY(m_404->m_376);
    Tag_CDMSLine side = GetRotateLine(line, p2, m_384);
    if (fabs(p2.x - side.x1) < 1 && fabs(p2.y - side.y1) < 1)
        m_412->setXY(XtoScreenX(side.x2), YtoScreenY(side.y2), true);
    else
        m_412->setXY(XtoScreenX(side.x1), YtoScreenY(side.y1), true);
    p3.x = ScreenXtoX(m_412->m_368);
    p3.y = ScreenYtoY(m_412->m_376);
    m_412->m_412 = 0;
    if (m_404 == m_400->m_372) {
        m_368->line1.x1 = m_400->m_368->m_368;
        m_368->line1.y1 = m_400->m_368->m_376;
        m_368->line1.x2 = m_400->m_372->m_368;
        m_368->line1.y2 = m_400->m_372->m_376;
        m_368->line2.x1 = m_400->m_372->m_368;
        m_368->line2.y1 = m_400->m_372->m_376;
        m_368->line2.x2 = XtoScreenX(p3.x);
        m_368->line2.y2 = YtoScreenY(p3.y);
        p1.x = x1;
        p1.y = y1;
    } else {
        m_368->line1.x1 = m_400->m_372->m_368;
        m_368->line1.y1 = m_400->m_372->m_376;
        m_368->line1.x2 = m_400->m_368->m_368;
        m_368->line1.y2 = m_400->m_368->m_376;
        m_368->line2.x1 = m_400->m_368->m_368;
        m_368->line2.y1 = m_400->m_368->m_376;
        m_368->line2.x2 = XtoScreenX(p3.x);
        m_368->line2.y2 = YtoScreenY(p3.y);
        p1.x = x2;
        p1.y = y2;
    }
    tag_CDMSPOINT right;    // to the right of the vertex
    right.x = p2.x + 20;
    right.y = p2.y;
    tag_CDMSANGLEVALUE start = TreePointAngle(right, p2, p3);
    m_376 = start.angle * 180 / M_PI;
    double length1 = PointPointdistance(p1, p2) * DmsZoom;
    double length2 = PointPointdistance(p3, p2) * DmsZoom;
    double radius;
    if (length1 < length2)
        radius = length1 / 5;
    else
        radius = length2 / 5;
    m_372 = dmsPix(radius);
    if (!m_408) {
        m_408 = new DMSLine(canvas());
        m_408->setStartPoint(m_404);
        m_408->setEndPoint(m_412);
        m_408->setDmsHide(true);
        m_408->setDmsNameStr(m_408->m_368->dmsName() + m_408->m_372->dmsName());
        m_408->setDmsHideName(false);
        m_408->m_477 = true;
    }
}

void DMSBisectorAngle::ComputePoint()
{
    if (m_412 < 1 || !m_400 || !m_404 || !m_408)
        return;
    if (m_400->dmsExist() && m_404->dmsExist() && m_408->dmsExist()) {
        setExist(true);
        int count = m_416.count();
        for (int i = 0; i < count; i++)
            m_448.at(i)->setExist(true);
    } else {
        setExist(false);
        int count = m_416.count();
        for (int i = 0; i < count; i++)
            m_448.at(i)->setExist(false);
    }
    if (!dmsExist()) {
        if (m_480)
            m_480->setExist(false);
        if (m_484)
            m_484->setExist(false);
        return;
    }
    if (m_480)
        m_480->setExist(true);
    if (m_484)
        m_484->setExist(true);
    m_368->line1.x1 = m_400->m_368;
    m_368->line1.y1 = m_400->m_376;
    m_368->line1.x2 = m_404->m_368;
    m_368->line1.y2 = m_404->m_376;
    m_368->line2.x1 = m_404->m_368;
    m_368->line2.y1 = m_404->m_376;
    m_368->line2.x2 = m_408->m_368;
    m_368->line2.y2 = m_408->m_376;
    tag_CDMSPOINT p1, p2, p3;
    toUser(p1, m_400);
    toUser(p2, m_404);
    toUser(p3, m_408);
    tag_CDMSANGLEVALUE angle = TreePointAngle(p1, p2, p3);
    m_384 = angle.angle * 180 / M_PI;
    tag_CDMSPOINT right;    // to the right of the vertex
    double y = m_404->m_376;
    right.x = ScreenXtoX(m_404->m_368 + 20);
    right.y = ScreenYtoY(y);
    m_376 = (TreePointAngle(right, p2, p1)).angle * 180 / M_PI;
    double length1 = PointPointdistance(p1, p2) * DmsZoom;
    double length2 = PointPointdistance(p3, p2) * DmsZoom;
    double radius;
    if (length1 < length2)
        radius = length1 / 5;
    else
        radius = length2 / 5;
    if (radius < 1) {
        if (m_480)
            m_480->setExist(false);
        if (m_484)
            m_484->setExist(false);
        setExist(false);
        int count = m_416.count();
        for (int i = 0; i < count; i++)
            m_448.at(i)->setExist(false);
        return;
    }
    m_372 = dmsPix(radius);
    Tag_CDMSLine lines[m_412];
    AngularNBisector(p1, p2, p3, lines, m_412 + 1);
    for (int i = 0; i < m_412; i++)
#ifndef __mips__
        if (m_416.at(i))    // vendor: with setBisectorNumber(1) m_412 is 1 but there is no point, and it crashes
#endif
        m_416.at(i)->setXY(XtoScreenX(lines[i].x2), YtoScreenY(lines[i].y2), true);
    if (!m_480 && !findLine(m_400, m_404)) {
        m_480 = new DMSLine(canvas());
        m_480->setStartPoint(m_400);
        m_480->setEndPoint(m_404);
        m_480->setLinePoints();
        m_480->setDmsHideAndEnable(false);
        m_480->setDmsNameStr(m_480->m_368->dmsName() + m_480->m_372->dmsName());
        m_480->setDmsHideName(false);
        m_480->m_477 = true;
    }
    if (!m_484 && !findLine(m_404, m_408)) {
        m_484 = new DMSLine(canvas());
        m_484->setStartPoint(m_408);
        m_484->setEndPoint(m_404);
        m_484->setLinePoints();
        m_484->setDmsHideAndEnable(false);
        m_484->setDmsNameStr(m_484->m_368->dmsName() + m_484->m_372->dmsName());
        m_484->setDmsHideName(false);
        m_484->m_477 = true;
    }
}

void DMSBisectorAngle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_412;
        int id;
        s >> id;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSBisectorAngle First Point!!!, id=%d", id);
            return;
        }
        m_400 = (DMSPoint *)item;
        m_400->AddToList(this);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSBisectorAngle First Point!!!, id=%d", id);
            return;
        }
        m_404 = (DMSPoint *)item;
        m_404->AddToList(this);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSBisectorAngle First point!!!, id=%d", id);
            return;
        }
        m_408 = (DMSPoint *)item;
        m_408->AddToList(this);
    }
    setBisectorNumber(m_412 + 1);
    DMSAngle::load(s);
    if (version > 0) {
        int count = 0;
        s >> count;
        for (int i = 0; i < count; i++) {
            // The vendor tests the point twice, the second test was meant for the ray.
            if (!m_416.at(i) || !m_416.at(i)) {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");    // the vendor's text
                return;
            }
            m_416.at(i)->loadBaseAttr(s);
            m_448.at(i)->loadBaseAttr(s);
        }
    }
    if (version == 1) {
        LOAD_SIDE(m_480, m_400, m_404, 0);
        LOAD_SIDE(m_484, m_408, m_404, canvas());
    }
    if (version == 2) {
        if (m_480)
            m_480->setDmsID(iAdjustID++);
        if (m_484)
            m_484->setDmsID(iAdjustID++);
    }
    if (version > 2) {
        int saved = 0;
        s >> saved;
        if (saved == 1) {
            LOAD_SIDE(m_480, m_400, m_404, 0);
        }
        s >> saved;
        if (saved == 1) {
            LOAD_SIDE(m_484, m_400, m_404, 0);
        }
    }
}

// number: of the parts of the angle, one more than there are bisectors
void DMSBisectorAngle::setBisectorNumber(int number)
{
    if (number < 2)
        return;
    m_412 = number - 1;
    for (int i = 0; i < m_412; i++) {
        DMSPoint *point = new DMSPoint(canvas());
        m_416.insert(i, point);
        point->setDmsHide(false);
        DMSRay *ray = new DMSRay(canvas());
        ray->m_478 = true;
        m_448.insert(i, ray);
        ray->setStartPoint(m_404);
        ray->setEndPoint(point);
        ray->setDmsHide(true);
        ray->setModified(true);
        ray->setDmsNameStr(allotName((NameType)1));
        ray->setDmsHideName(false);
    }
}

void DMSThreePointAngle::ComputePoint()
{
    if (!m_400 || !m_404 || !m_408)
        return;
    if (!m_400->dmsExist() || !m_404->dmsExist() || !m_408->dmsExist())
        setExist(false);
    else
        setExist(true);
    if (!dmsExist()) {
        if (m_412)
            m_412->setExist(false);
        if (m_416)
            m_416->setExist(false);
        return;
    }
    if (m_412)
        m_412->setExist(true);
    if (m_416)
        m_416->setExist(true);
    m_368->line1.x1 = m_400->m_368;
    m_368->line1.y1 = m_400->m_376;
    m_368->line1.x2 = m_404->m_368;
    m_368->line1.y2 = m_404->m_376;
    m_368->line2.x1 = m_404->m_368;
    m_368->line2.y1 = m_404->m_376;
    m_368->line2.x2 = m_408->m_368;
    m_368->line2.y2 = m_408->m_376;
    tag_CDMSPOINT p1, p2, p3;
    toUser(p1, m_400);
    toUser(p2, m_404);
    toUser(p3, m_408);
    tag_CDMSANGLEVALUE angle = TreePointAngle(p1, p2, p3);
    m_384 = angle.angle * 180 / M_PI;
    if (m_420 && m_384 >= 180)
        m_384 -= 360;
    tag_CDMSPOINT right;    // to the right of the vertex
    double y = m_404->m_376;
    right.x = ScreenXtoX(m_404->m_368 + 20);
    right.y = ScreenYtoY(y);
    m_376 = TreePointAngle(right, p2, p1).angle * 180 / M_PI;
    double length1 = PointPointdistance(p1, p2) * DmsZoom;
    double length2 = PointPointdistance(p3, p2) * DmsZoom;
    double radius;
    if (length1 < length2)
        radius = length1 / 5;
    else
        radius = length2 / 5;
    m_372 = dmsPix(radius);
    if (!m_412 && !findLine(m_400, m_404)) {
        m_412 = new DMSLine(canvas());
        m_412->setStartPoint(m_400);
        m_412->setEndPoint(m_404);
        m_412->m_477 = true;
        m_412->setDmsHide(true);
        m_412->setDmsNameStr(m_412->m_368->dmsName() + m_412->m_372->dmsName());
        m_412->setDmsHideName(false);
        m_412->m_477 = true;
    }
    if (!m_416) {
        if (!findLine(m_404, m_408)) {
            m_416 = new DMSLine(canvas());
            m_416->setStartPoint(m_408);
            m_416->setEndPoint(m_404);
            m_416->m_477 = true;
            m_416->setDmsHide(true);
            m_416->setDmsNameStr(m_416->m_368->dmsName() + m_416->m_372->dmsName());
            m_416->setDmsHideName(false);
            m_416->m_477 = true;
        }
    }
}

DMSTwoPointConstAngle::DMSTwoPointConstAngle(QCanvas *canvas)
    : DMSAngle(canvas)
{
    m_400 = 0;
    m_404 = 0;
    m_408 = 0;
    m_412 = 0;
    m_416 = new DMSPoint(canvas);
    m_416->setDmsNameStr(allotName(NamePoint));
    m_416->setComputed();
    m_416->setDmsHideAndEnable(false);
    m_432 = false;
    m_424 = "";
    m_428 = "";
    m_420 = "";
    m_392 = true;
    m_396 = 1;
}

DMSTwoPointConstAngle::~DMSTwoPointConstAngle()
{
    if (m_408) {
        delete m_408;
        m_408 = 0;
    }
    if (m_412) {
        delete m_412;
        m_412 = 0;
    }
    if (m_416) {
        delete m_416;
        m_416 = 0;
    }
    if (m_400)
        m_400->RemovefromList(this);
    if (m_404)
        m_404->RemovefromList(this);
}

DMSBisectorAngle::~DMSBisectorAngle()
{
    if (m_400)
        m_400->RemovefromList(this);
    if (m_404)
        m_404->RemovefromList(this);
    if (m_408)
        m_408->RemovefromList(this);
    m_416.clear();
    m_448.clear();
    if (m_480) {
        delete m_480;
        m_480 = 0;
    }
    if (m_484) {
        delete m_484;
        m_484 = 0;
    }
}

DMSThreePointAngle::DMSThreePointAngle(QCanvas *canvas)
    : DMSAngle(canvas)
{
    m_400 = 0;
    m_404 = 0;
    m_408 = 0;
    m_412 = 0;
    m_416 = 0;
    m_420 = false;
}

DMSBisectorAngle::DMSBisectorAngle(QCanvas *canvas)
    : DMSAngle(canvas)
{
    m_400 = 0;
    m_404 = 0;
    m_408 = 0;
    m_412 = 1;
    m_416.setAutoDelete(true);
    m_448.setAutoDelete(true);
    m_480 = 0;
    m_484 = 0;
    m_393 = false;
}

DMSAngle::DMSAngle(QCanvas *canvas)
    : QCanvasEllipse(canvas), DMSBaseAttribute(canvas)
{
    m_368 = new tag_CDMSAngle HOST_NEW_ZERO;
    memset(m_368, 0, sizeof(tag_CDMSAngle));
    m_372 = 10;
    m_393 = true;
    m_368->type = 0;
    m_376 = 0;
    m_384 = 0;
    m_392 = false;
    m_396 = 0;
    DMSBaseAttribute::setDmsColor(s_colorAngle);
}

void DMSThreePointAngle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int id;
        s >> id;
        if (m_400)
            id = m_400->m_76;
        DMSBaseAttribute *item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreePointAngle First Point!!!");
            return;
        }
        m_400 = (DMSUnMovePoint *)item;
        m_400->AddToList(this);
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreePointAngle second Point!!!");
            return;
        }
        m_404 = (DMSPoint *)item;
        m_404->AddToList(this);
        s >> id;
        if (m_408)
            id = m_408->m_76;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreePointAngle third Point!!!");
            return;
        }
        m_408 = (DMSConstrainPoint *)item;
        m_408->AddToList(this);
    }
    if (version > 2) {
        int id;
        s >> id;
        m_420 = (id == 1);
    }
    DMSAngle::load(s);
    if (version == 1) {
        LOAD_SIDE(m_412, m_400, m_404, 0);
        LOAD_SIDE(m_416, m_400, m_404, 0);
    }
    if (version > 1) {
        int saved = 0;
        s >> saved;
        if (saved == 1) {
            LOAD_SIDE(m_412, m_400, m_404, 0);
        }
        s >> saved;
        if (saved == 1) {
            LOAD_SIDE(m_416, m_400, m_404, 0);
        }
    }
}

void DMSThreePointAngle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSAngle::loadBaseAttr(s);
    if (version == 1) {
        LOAD_SIDE(m_412, m_400, m_404, 0);
        LOAD_SIDE(m_416, m_400, m_404, 0);
    }
    if (version > 1) {
        int saved = 0;
        s >> saved;
        if (saved == 1) {
            LOAD_SIDE(m_412, m_400, m_404, 0);
        }
        s >> saved;
        if (saved == 1) {
            LOAD_SIDE(m_416, m_400, m_404, 0);
        }
    }
}

void DMSTwoPointConstAngle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_420;
    DMSAngle::loadBaseAttr(s);
    if (version == 1 || version == 2) {
        m_416->loadBaseAttr(s);
        LOAD_SIDE(m_408, m_400, m_404, 0);
        m_412->loadBaseAttr(s);
    }
    if (version > 2) {
        m_416->loadBaseAttr(s);
        int saved = 0;
        s >> saved;
        if (saved == 1) {
            LOAD_SIDE(m_408, m_400, m_404, 0);
        }
        m_412->loadBaseAttr(s);
    }
}

void DMSBisectorAngle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_412;
    DMSAngle::loadBaseAttr(s);
    if (version > 0) {
        int count = 0;
        s >> count;
        for (int i = 0; i < count; i++) {
            m_416.at(i)->loadBaseAttr(s);
            m_448.at(i)->loadBaseAttr(s);
        }
    }
    if (version == 1) {
        LOAD_SIDE(m_480, m_400, m_404, 0);
        LOAD_SIDE(m_484, m_408, m_404, canvas());
    }
    if (version == 2) {
        if (m_480)
            m_480->setDmsID(iAdjustID++);
        if (m_484)
            m_484->setDmsID(iAdjustID++);
    }
    if (version > 2) {
        int saved = 0;
        s >> saved;
        if (saved == 1) {
            LOAD_SIDE(m_480, m_400, m_404, 0);
        }
        s >> saved;
        if (saved == 1) {
            LOAD_SIDE(m_484, m_400, m_404, 0);
        }
    }
}

int DMSAngle::removeFormListOne(DMSBaseAttribute *item)
{
    QList<DMSBaseAttribute> *list = &m_ItemIdList;
    int count = list->count();
    for (int i = 0; i < count; i++) {
        if (item == list->at(i)) {
            list->remove(i);
            return 1;
        }
    }
    return 0;
}

void DMSBisectorAngle::saveBaseAttr(QDataStream &s)
{
    s << 3;             // version
    s << m_412;
    DMSAngle::saveBaseAttr(s);
    int count = m_416.count();
    s << count;
    for (int i = 0; i < count; i++) {
        m_416.at(i)->saveBaseAttr(s);
        m_448.at(i)->saveBaseAttr(s);
    }
    if (m_480) {
        s << 1;
        m_480->saveBaseAttr(s);
        if (m_484) {
            s << 1;
            m_484->saveBaseAttr(s);
        } else {
            s << 0;
        }
    } else {
        s << 0;
        if (m_484) {
            s << 1;
            m_484->saveBaseAttr(s);
        } else {
            s << 0;
        }
    }
}

void DMSBisectorAngle::setDmsRelHide(bool hidden)
{
    if (m_480)
        m_480->setDmsHide(hidden);
    if (m_484)
        m_484->setDmsHide(hidden);
    int count = m_416.count();
    for (int i = 0; i < count; i++)
        m_448.at(i)->setDmsHide(hidden);
}

void DMSBisectorAngle::save(QDataStream &s)
{
    s << 3;             // version
    s << m_412;
    s << m_400->m_76;
    s << m_404->m_76;
    s << m_408->m_76;
    DMSAngle::save(s);
    int count = m_416.count();
    s << count;
    for (int i = 0; i < count; i++) {
        m_416.at(i)->saveBaseAttr(s);
        m_448.at(i)->saveBaseAttr(s);
    }
    if (m_480) {
        s << 1;
        m_480->saveBaseAttr(s);
    } else {
        s << 0;
    }
    if (m_484) {
        s << 1;
        m_484->saveBaseAttr(s);
    } else {
        s << 0;
    }
}

// Shows the measured angle, or hides it.
void DMSAngle::setShowAngleText(bool on)
{
    m_392 = on;
    int count = variablelist.count();
    for (int i = 0; i < count; i++) {
        DMSVariables *variable = variablelist.at(i);
        if (variable->getRTTI() == 0xa02 && ((DMSCalculate *)variable)->m_456 == this)
            variable->setDmsHide(on);
    }
}

// Is there a line, segment or vector with these two points?
int DMSAngle::findLine(DMSPoint *p1, DMSPoint *p2)
{
    QList<DMSBaseAttribute> *list = &m_ItemIdList;
    int count = list->count();
    for (int i = 0; i < count; i++) {
        DMSBaseAttribute *item = list->at(i);
        int type = item->getRTTI();
        if ((type & 0xfff0) == 0x530 || (type & 0xfff0) == 0x540) {
            DMSLine *line = (DMSLine *)item;
            if ((line->m_368 == p1 && line->m_372 == p2) || (line->m_368 == p2 && line->m_372 == p1))
                return 1;
        }
    }
    return 0;
}

void DMSAngle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_368->type;
    if (version > 1) {
        int on = 0;
        s >> on;
        m_392 = (on == 1);
    }
    DMSBaseAttribute::load(s);
    setAangle();
    if (dmsShown())
        show();
}

void DMSAngle::save(QDataStream &s)
{
    s << 2;             // version
    s << m_368->type;
    s << (int)m_392;
    DMSBaseAttribute::save(s);
}

void DMSThreePointAngle::save(QDataStream &s)
{
    s << 3;             // version
    s << m_400->m_76;
    s << m_404->m_76;
    s << m_408->m_76;
    s << (int)m_420;
    DMSAngle::save(s);
    if (m_412) {
        s << 1;
        m_412->saveBaseAttr(s);
    } else {
        s << 0;
    }
    if (m_416) {
        s << 1;
        m_416->saveBaseAttr(s);
    } else {
        s << 0;
    }
}

void DMSTwoPointConstAngle::save(QDataStream &s)
{
    s << 3;             // version
    s << m_400->m_76;
    s << m_404->m_76;
    s << m_420;
    s << (int)m_432;
    DMSAngle::save(s);
    m_416->saveBaseAttr(s);
    if (m_408) {
        s << 1;
        m_408->saveBaseAttr(s);
    } else {
        s << 0;
    }
    m_412->saveBaseAttr(s);
}

DMSThreePointAngle::~DMSThreePointAngle()
{
    hide();
    if (m_400)
        m_400->RemovefromList(this);
    else
#ifndef __mips__
        if (m_412)    // vendor: a missing point together with a missing line (damaged file) crashes, here and twice below
#endif
        m_412->setStartPoint(0);
    if (m_404) {
        m_404->RemovefromList(this);
    } else {
#ifndef __mips__
        if (m_412)
#endif
        m_412->setEndPoint(0);
#ifndef __mips__
        if (m_416)
#endif
        m_416->setEndPoint(m_404);
    }
    if (m_408)
        m_408->RemovefromList(this);
    else
#ifndef __mips__
        if (m_416)
#endif
        m_416->setStartPoint(0);
    if (m_412) {
        delete m_412;
        m_412 = 0;
    }
    if (m_416) {
        delete m_416;
        m_416 = 0;
    }
}

DMSAngle::~DMSAngle()
{
    hide();
    delete m_368;
}

void DMSAngle::setAangle()
{
    ComputePoint();
    move(m_368->line1.x2, m_368->line1.y2);
    setSize(m_372 * 2, m_372 * 2);
    setModified(true);
}

void DMSAngle::compute()
{
    ComputePoint();
    if (dmsShown() && dmsNameShown()) {
        QCanvasItem *name = dmsNameItem();
        if (name) {
            double angle = (m_384 / 2 + m_376) * M_PI;
            double y = m_368->line1.y2 + (m_372 + 6) * sin(-angle / 180) - 6;
            double x = m_368->line1.x2 + (m_372 + 6) * cos(angle / 180);
            name->setX(x);
            name->setY(y);
        }
    }
    setModified(false);
}

void DMSAngle::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(QBrush(NoBrush));
    drawShape(p);
}

// The mark: 0 and 3 an arc, 1 two arcs, 2 a right angle; 4 is never set by setAngleArcType().
// Vendor bug: for 1 the second arc is a pie.
void DMSAngle::drawShape(QPainter &p)
{
    if (m_393) {
        move(m_368->line1.x2, m_368->line1.y2);
        setSize(m_372 * 2, m_372 * 2);
        int w = width();
        int h = height();
        if (m_368->type == 0) {
            p.drawArc(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, dmsPix(m_376 * 16), dmsPix(m_384 * 16));
        } else if (m_368->type == 3) {
            p.drawArc(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, dmsPix(m_376 * 16), dmsPix(m_384 * 16));
        } else if (m_368->type == 1) {
            p.setPen(QPen(Qt::blue, 1, SolidLine));
            p.drawArc(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, dmsPix(m_376 * 16), dmsPix(m_384 * 16));
            w += 4;
            h += 4;
#ifdef NOAH_HOST_PORT
            p.drawArc(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, dmsPix(m_376 * 16), dmsPix(m_384 * 16));
#else
            p.drawPie(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, dmsPix(m_376 * 16), dmsPix(m_384 * 16));
#endif
        } else if (m_368->type == 4) {
            p.setPen(QPen(Qt::blue, 1, SolidLine));
            p.drawArc(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, dmsPix(m_376 * 16), dmsPix(m_384 * 16));
            w += 4;
            h += 4;
            p.drawArc(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, dmsPix(m_376 * 16), dmsPix(m_384 * 16));
        } else if (m_368->type == 2) {
            drawRightArcMark(p);
        }
    } else {
        move(0, 0);
        setSize(1, 1);
    }
}

void DMSAngle::drawRightArcMark(QPainter &p)
{
    double start = m_376 * M_PI / 180;
    double cx = m_368->line1.x2;
    double angle = m_384 * M_PI / 180;
    double cy = m_368->line1.y2;
    int radius = m_372;
    int x2 = dmsPix(cx + radius * cos(start + angle));
    int y2 = dmsPix(cy - radius * sin(start + angle));
    double length = 2 * radius * cos(angle / 2);
    int x = dmsPix(cx + length * cos(start + angle / 2));
    int y = dmsPix(cy - length * sin(start + angle / 2));
    int x1 = dmsPix(cx + radius * cos(start));
    int y1 = dmsPix(cy - radius * sin(start));
    p.drawLine(x, y, x1, y1);
    p.drawLine(x, y, x2, y2);
}

void DMSAngle::updateItem()
{
    if (visible())
        show();
    else
        hide();
}

void DMSThreePointAngle::saveBaseAttr(QDataStream &s)
{
    s << 2;             // version
    DMSAngle::saveBaseAttr(s);
    if (m_412) {
        s << 1;
        m_412->saveBaseAttr(s);
    } else {
        s << 0;
    }
    if (m_416) {
        s << 1;
        m_416->saveBaseAttr(s);
    } else {
        s << 0;
    }
}

// Vendor bug: writes version 1 but the form of version 3, with a number in front of m_408; loadBaseAttr() then reads this number
// as the start of the line.
void DMSTwoPointConstAngle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_420;
    DMSAngle::saveBaseAttr(s);
    m_416->saveBaseAttr(s);
    if (m_408) {
        s << 1;
        m_408->saveBaseAttr(s);
    } else {
        s << 0;
    }
    m_412->saveBaseAttr(s);
}

void DMSLineConstAngle::saveBaseAttr(QDataStream &s)
{
    s << 3;             // version
    s << m_384;
    s << m_416;
    DMSAngle::saveBaseAttr(s);
    m_412->saveBaseAttr(s);
    m_408->saveBaseAttr(s);
}

void DMSAngle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_368->type;
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSLineConstAngle::save(QDataStream &s)
{
    s << 3;             // version
    s << m_384;
    s << m_400->m_76;
    s << m_404->m_76;
    s << m_416;
    s << (int)m_428;
    DMSAngle::save(s);
    m_412->saveBaseAttr(s);
    m_408->saveBaseAttr(s);
}

void DMSLineConstAngle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_384;
        s >> m_416;
    }
    DMSAngle::loadBaseAttr(s);
    m_412->loadBaseAttr(s);
    m_408->loadBaseAttr(s);
}

void DMSAngle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_368->type;
    DMSBaseAttribute::loadBaseAttr(s);
}

tag_CDMSAngle *DMSAngle::getAngleStruct()
{
    return m_368;
}

void DMSAngle::setAngleArcType(int type)
{
    if (type < 0 || type > 2)
        type = 0;
    m_368->type = type;
}

void DMSThreePointAngle::setDmsRelHide(bool hidden)
{
    if (m_412)
        m_412->setDmsHide(hidden);
    if (m_416)
        m_416->setDmsHide(hidden);
}

void DMSTwoPointConstAngle::setDmsRelHide(bool hidden)
{
    if (m_408)
        m_408->setDmsHide(hidden);
    if (m_412)
        m_412->setDmsHide(hidden);
    if (m_416)
        m_416->setDmsHide(hidden);
}

void DMSLineConstAngle::setDmsRelHide(bool hidden)
{
    if (m_408)
        m_408->setDmsHide(hidden);
    if (m_412)
        m_412->setDmsHide(hidden);
}

void DMSAngle::setAngleStruct(tag_CDMSAngle *angle)
{
    *m_368 = *angle;
}
