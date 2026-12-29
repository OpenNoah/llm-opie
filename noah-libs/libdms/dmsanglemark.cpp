// The mark of an angle: arc, double arc or right angle at three points.

#include <iostream>     // vendor: not used
#include "dmscolors.h"
#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>

#include "dmsanglemark.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmshostinit.h"

// Vendor bug: a mark that has not blinked yet reads m_416, which the constructor does not set; only the timer started in
// AnimateFocus() gets here, so it is set in time.
void DMSAngleMark::timerEvent(QTimerEvent *)
{
    if (m_416 & 1)
        setDmsColor(Qt::red);
    else
        setDmsColor(s_colorFocus);
    if (m_416 > 0) {
        m_416--;
    } else {
        killTimers();
        setDmsPen(m_40);
    }
    if (canvas())
        canvas()->update();
}

void DMSAngleMark::ComputePoint()
{
    if (!m_400 || !m_404 || !m_408)
        return;
    if (m_400->dmsExist() && m_404->dmsExist() && m_408->dmsExist()) {
        setExist(true);
        int px = dmsPix(m_404->m_368);
        int py = dmsPix(m_404->m_376);
        if (px <= 0 || py <= 0 || px >= DmsWidth || py > DmsHeigth) {
            m_393 = false;
            return;
        }
        m_368->type = m_412;
        m_393 = true;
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
        if ((int)m_phandle->m_600 < 2 && m_384 >= 180)
            m_384 -= 360;
        tag_CDMSPOINT right;    // to the right of the vertex
        double y = m_404->m_376;
        right.x = ScreenXtoX(m_404->m_368 + 20);
        right.y = ScreenYtoY(y);
        tag_CDMSANGLEVALUE start = TreePointAngle(right, p2, p1);
        m_376 = start.angle * 180 / M_PI;
        double length1 = PointPointdistance(p1, p2) * DmsZoom;
        double length2 = PointPointdistance(p3, p2) * DmsZoom;
        double shorter = length1 < length2 ? length1 : length2;
        double radius = length1 > length2 ? length1 / 5 : length2 / 5;
        if (shorter / 3 < radius)
            radius = shorter / 3;
        m_372 = radius > 15 ? 15 : dmsPix(radius);
    } else {
        setExist(false);
        return;
    }
}

void DMSAngleMark::save(QDataStream &s)
{
    s << 1;             // version
    s << m_400->m_76;
    s << m_404->m_76;
    s << m_408->m_76;
    s << m_412;
    DMSAngle::save(s);
}

DMSAngleMark::DMSAngleMark(QCanvas *canvas)
    : DMSAngle(canvas)
{
    m_400 = 0;
    m_404 = 0;
    m_408 = 0;
    m_412 = 3;
}

DMSAngleMark::~DMSAngleMark()
{
    hide();
    if (m_400)
        m_400->RemovefromList(this);
    if (m_404)
        m_404->RemovefromList(this);
    if (m_408)
        m_408->RemovefromList(this);
}

void DMSAngleMark::AnimateFocus(int count, int interval)
{
    m_416 = count;
    m_40 = dmsPen();
    startTimer(interval);
}

void DMSAngleMark::load(QDataStream &s)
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
        s >> id;
        item = m_pDMSObjectList->find(id);
        if (!item) {
            bLoadSuccess = false;
            qWarning("load DMSThreePointAngle third Point!!!");
            return;
        }
        m_408 = (DMSPoint *)item;
        m_408->AddToList(this);
        s >> m_412;
    }
    DMSAngle::load(s);
}

void DMSAngleMark::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_412;
    DMSAngle::saveBaseAttr(s);
}

void DMSAngleMark::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_412;
    DMSAngle::loadBaseAttr(s);
}

void DMSAngleMark::setAngleArcType(int type)
{
    m_412 = type;
}
