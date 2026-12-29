// Sliders ("gugan", lever): an angle at a point that is turned with a handle, and a line with a handle for a number.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include <iostream>     // vendor: not used

#include <math.h>

#include <qcolor.h>
#include <qpainter.h>

#include "dmscirclegugan.h"
#include "dmsconstrainpoint.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmsunmovepoint.h"
#include "dmsvariables.h"

#include "dmshostinit.h"

// Vendor: not used.
static QColor s_colorSelected(Qt::blue);
static QColor s_colorNormal(Qt::darkGreen);

DMSCircleGugan::DMSCircleGugan(QCanvas *canvas)
    : DMSThreePointAngle(canvas)
{
    m_476 = 0;
    m_488 = 0;
    m_496 = 2 * M_PI;
    m_504 = M_PI / 180;
    m_464 = (m_496 - m_488) / 2;
    m_480 = 0;
    m_516 = 0;
    m_520 = 0;
    m_400 = 0;
    m_404 = 0;
    m_408 = 0;
    m_456 = new DMSVariables(canvas);
    m_456->m_408 = true;
    m_456->setText("");
    m_456->setColor(QColor(Qt::red));
    m_456->setDmsHide(true);
    allotmeasureTextPos();
    m_456->m_432 = true;
    m_456->setXY(m_dmeasureTextx, m_dmeasureTexty);
}

DMSCircleGugan::~DMSCircleGugan()
{
    hide();
    if (m_516) {
        delete m_516;
        m_516 = 0;
        m_400 = 0;
    }
    if (m_520) {
        delete m_520;
        m_520 = 0;
        m_408 = 0;
    }
    if (m_456) {
        delete m_456;
        m_456 = 0;
    }
}

void DMSCircleGugan::setAnglePoints(QCanvas *canvas, DMSPoint *point)
{
    tag_CDMSPOINT p1, p2, p3;
    p2.x = ScreenXtoX(point->m_368);
    p2.y = ScreenYtoY(point->m_376);
    p1.x = ScreenXtoX(point->m_368 + 50);
    p1.y = p2.y;
    p3 = AngleSpinFormPoint(p1, p2, m_464);
    m_516 = new DMSUnMovePoint(canvas);
    m_516->setDmsNameStr(allotName(NamePoint));
    m_520 = new DMSConstrainPoint(canvas);
    m_520->setDmsNameStr(allotName(NamePoint));
    m_520->AddToRel(this);
    DMSConstrainPoint *handle = m_520;
    handle->settype(0x809);
    handle->setItem(this);
    handle->m_412 = 1;
    m_516->setXY(XtoScreenX(p1.x), YtoScreenY(p1.y), true);
    m_516->setDmsHide(true);
    ((DMSPoint *)m_520)->setXY(XtoScreenX(p3.x), YtoScreenY(p3.y), true);
    m_520->setDmsHide(true);
    m_400 = m_516;
    m_400->AddToList(this);
    m_404 = point;
    m_404->AddToList(this);
    m_408 = m_520;
    m_408->AddToList(this);
    m_424 = m_404->m_368;
    m_432 = m_404->m_376;
    m_440 = m_408->m_368;
    m_448 = m_408->m_376;
    double angle;
    if (m_476 == 0)
        angle = ArcToAngle(m_464);
    else
        angle = m_464;
    m_456->setvariablename(dmsName());
    m_456->setvariableexp(QString::number(angle, 'g', 15));
    m_456->setvariablevalue(m_464);         // vendor: not the angle in degrees; ComputePoint() sets that
    variablelist.append(m_456);
    if (!m_404->dmsExist())
        m_456->setExist(false);
}

void DMSCircleGugan::setAngle(double angle)
{
    m_464 = AngleToArc(angle);
    if (m_464 < m_488)
        m_464 = m_488;
    else if (m_464 > m_496)
        m_464 = m_496;
    if (m_400 && m_404 && m_408) {
        tag_CDMSPOINT p1, p2, p3;
        p1.x = ScreenXtoX(m_400->m_368);
        p1.y = ScreenYtoY(m_400->m_376);
        p2.x = ScreenXtoX(m_404->m_368);
        p2.y = ScreenYtoY(m_404->m_376);
        p3.x = ScreenXtoX(m_408->m_368);
        p3.y = ScreenYtoY(m_408->m_376);
        p3 = AngleSpinFormPoint(p1, p2, m_464);
        ((DMSPoint *)m_408)->setXY(XtoScreenX(p3.x), YtoScreenY(p3.y), true);
        m_440 = m_408->m_368;
        m_448 = m_408->m_376;
    }
}

void DMSCircleGugan::ComputePoint()
{
    if (!m_404->dmsExist()) {
        if (dmsExist()) {
            setExist(false);
            m_456->setvariableexp("1e+300");
            m_456->setExist(false);
        }
        return;
    }
    if (!dmsExist()) {
        setExist(true);
        m_456->setExist(true);
    }
    if (m_424 == m_404->m_368 && m_432 == m_404->m_376) {
        tag_CDMSPOINT p1, p2, p3;
        tag_CDMSANGLEVALUE value;
        int moved = m_440 != m_408->m_368 || m_448 != m_408->m_376;
        if (moved) {
            p1.x = ScreenXtoX(m_400->m_368);
            p1.y = ScreenYtoY(m_400->m_376);
            p2.x = ScreenXtoX(m_404->m_368);
            p2.y = ScreenYtoY(m_404->m_376);
            p3.x = ScreenXtoX(m_408->m_368);
            p3.y = ScreenYtoY(m_408->m_376);
            value = TreePointAngle(p1, p2, p3);
            double angle = value.angle;
            if (angle < m_488)
                angle = m_488;
            else if (angle > m_496)
                angle = m_496;
            m_464 = m_488 + m_504 * dmsInt((angle - m_488) / m_504);
            p3 = AngleSpinFormPoint(p1, p2, angle);
            ((DMSPoint *)m_408)->setXY(XtoScreenX(p3.x), YtoScreenY(p3.y), true);
            m_440 = m_408->m_368;
            m_448 = m_408->m_376;
        } else {
            p1.x = ScreenXtoX(m_400->m_368);
            p1.y = ScreenYtoY(m_400->m_376);
            p2.x = ScreenXtoX(m_404->m_368);
            p2.y = ScreenYtoY(m_404->m_376);
            p3.x = ScreenXtoX(m_408->m_368);
            p3.y = ScreenYtoY(m_408->m_376);
            value = TreePointAngle(p1, p2, p3);
            double angle = value.angle;
            if (angle < m_488)
                angle = m_488;
            else if (angle > m_496)
                angle = m_496;
            p3 = AngleSpinFormPoint(p1, p2, angle);
            ((DMSPoint *)m_408)->setXY(XtoScreenX(p3.x), YtoScreenY(p3.y), true);
            m_440 = m_408->m_368;
            m_448 = m_408->m_376;
        }
    } else {
        int dx = dmsInt(m_404->m_368 - m_424);
        int dy = dmsInt(m_404->m_376 - m_432);
        m_400->setXY(dx + m_400->m_368, dy + m_400->m_376, true);
        ((DMSPoint *)m_408)->setXY(dx + m_408->m_368, dy + m_408->m_376, true);
        m_424 = m_404->m_368;
        m_432 = m_404->m_376;
        m_440 = m_408->m_368;
        m_448 = m_408->m_376;
    }
    double angle;
    if (m_476 == 0) {
        angle = ArcToAngle(m_464);
        m_456->setAngleLabel(1);
    } else {
        angle = m_464;
        m_456->setAngleLabel(0);
    }
    m_456->setvariableexp(QString::number(angle, 'g', 15));
    m_456->setvariablevalue(angle);
    m_456->setvariablename(dmsName());
    DMSThreePointAngle::ComputePoint();
    m_416->setDms80(0);
    m_412->setDms80(0);
}

void DMSCircleGugan::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        s >> m_488;
        s >> m_496;
        s >> m_504;
        s >> m_480;
        s >> m_464;
        s >> m_476;
        int id;
        s >> id;
        DMSPoint *point = (DMSPoint *)m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            return;
        }
        m_404 = point;
        m_404->AddToList(this);
    }
#ifndef __mips__
    // Vendor: a version of 0 or less reads from address 0.
    if (!m_404) {
        bLoadSuccess = false;
        return;
    }
#endif
    tag_CDMSPOINT p1, p2, p3;
    p2.x = ScreenXtoX(m_404->m_368);
    p2.y = ScreenYtoY(m_404->m_376);
    p1.x = ScreenXtoX(m_404->m_368 + 50);
    p1.y = p2.y;
    p3 = AngleSpinFormPoint(p1, p2, m_464);
    m_516 = new DMSUnMovePoint(canvas());
    m_516->setXY(XtoScreenX(p1.x), YtoScreenY(p1.y), true);
    m_520 = new DMSConstrainPoint(canvas());
    m_520->setDmsNameStr(m_404->dmsName() + "_");
    ((DMSPoint *)m_520)->setXY(XtoScreenX(p3.x), YtoScreenY(p3.y), true);
    DMSConstrainPoint *handle = m_520;
    handle->settype(0x809);
    handle->setItem(this);
    m_520->show();
    m_400 = m_516;
    m_400->AddToList(this);
    m_408 = m_520;
    m_408->AddToList(this);
    DMSThreePointAngle::ComputePoint();
    m_424 = m_404->m_368;
    m_432 = m_404->m_376;
    m_440 = m_408->m_368;
    m_448 = m_408->m_376;
    double angle;
    if (m_476 == 0)
        angle = ArcToAngle(m_464);
    else
        angle = m_464;
    if (version == 1)
        DMSAngle::load(s);
    else if (version > 1)
        DMSThreePointAngle::load(s);
    m_456->setvariablename(dmsName());
    m_456->setvariableexp(QString::number(angle, 'g', 8));
    variablelist.append(m_456);
    setAangle();
    if (dmsShown())
        show();
    if (version > 0) {
        if (!m_516 || !m_520) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");        // the vendor's text
            return;
        }
        m_516->loadBaseAttr(s);
        m_520->loadBaseAttr(s);
        if (version < 3)
            m_520->m_412 = 1;
    }
    if (version > 1) {
        if (!m_456) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        m_456->loadBaseAttr(s);
    }
    delOneMeasureTextPos();
}

void DMSCircleGugan::setDmsRelHide(bool on)
{
    if (m_516) {
        m_516->setDmsHide(on);
        m_516->setDmsHideName(on);
    }
    if (m_520) {
        m_520->setDmsHide(on);
        m_520->setDmsHideName(on);
    }
    if (m_456)
        m_456->setDmsHide(on);
    DMSThreePointAngle::setDmsRelHide(on);
}

void DMSCircleGugan::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(QBrush(Qt::NoBrush));
    drawShape(p);
}

void DMSCircleGugan::drawShape(QPainter &p)
{
    DMSThreePointAngle::drawShape(p);
}

void DMSCircleGugan::save(QDataStream &s)
{
    s << 2;             // version
    s << m_488;
    s << m_496;
    s << m_504;
    s << m_480;
    s << m_464;
    s << m_476;
    s << m_404->m_76;
    DMSThreePointAngle::save(s);
    m_516->saveBaseAttr(s);
    m_520->saveBaseAttr(s);
    m_456->saveBaseAttr(s);
}

void DMSCircleGugan::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSThreePointAngle::saveBaseAttr(s);
    m_516->saveBaseAttr(s);
    m_520->saveBaseAttr(s);
}

void DMSCircleGugan::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSThreePointAngle::loadBaseAttr(s);
    if (version > 0) {
        m_516->loadBaseAttr(s);
        m_520->loadBaseAttr(s);
    }
}

DMSIntervalStepGugan::DMSIntervalStepGugan(QCanvas *canvas)
    : DMSLine(canvas)
{
    m_536 = 0;
    m_480 = 0;
    m_484 = 0;
    m_496 = 0;
}

DMSIntervalStepGugan::~DMSIntervalStepGugan()
{
    hide();
    if (m_480) {
        delete m_480;
        m_480 = 0;
    }
    if (m_484) {
        delete m_484;
        m_484 = 0;
    }
    if (m_372) {
        delete m_372;
        m_372 = 0;
    }
    if (m_368) {
        delete m_368;
        m_368 = 0;
    }
}

void DMSIntervalStepGugan::setGugan(QPoint pos, double step, double min, double max)
{
    m_528 = step;
    m_512 = min;
    m_520 = max;
    m_504 = max - min;
    double count = m_504 / step;
    if (count > 160)
        m_488 = 240;
    else if (count > 80)
        m_488 = 160;
    else
        m_488 = 80;
    DMSPoint *point = new DMSPoint(canvas());
    point->setDmsHide(false);
    setStartPoint(point);
    point->setXY(pos.x(), pos.y(), true);
    point = new DMSPoint(canvas());
    point->setDmsHide(false);
    setEndPoint(point);
    point->setXY(pos.x() + m_488, pos.y(), true);
    DMSConstrainPoint *handle = new DMSConstrainPoint(canvas());
    handle->settype(0x80a);
    handle->setItem(this);
    handle->setDmsLineWidth(4);
    handle->setDmsColor(Qt::blue);
    handle->setDmsNameStr(allotName(NamePoint));
    handle->setDmsHideName(true);
    handle->m_412 = 1;
    m_480 = handle;
    m_480->setDmsHide(true);
    ((DMSPoint *)m_480)->setXY(fabs(m_496) * DmsZoomX + m_368->m_368, pos.y(), true);
    m_484 = new DMSVariables(canvas());
    m_484->m_408 = true;
    m_484->setText("");
    m_484->setDmsHide(true);
    allotmeasureTextPos();
    m_484->m_432 = true;
    m_484->setXY(m_dmeasureTextx, m_dmeasureTexty);
    m_544 = m_368->m_368;
    m_552 = m_368->m_376;
    m_560 = m_372->m_368;
    m_568 = m_552;
    m_576 = m_480->m_368;
    m_584 = m_552;
    m_480->AddToList(this);
    setGuganText();
}

void DMSIntervalStepGugan::setGuganText()
{
    m_484->setvariablename(dmsName());
    m_484->setvariableexp(QString::number(m_496, 'g', 8));
    m_484->setText(dmsName() + "=" + PointSavePos(m_496));
    m_484->setvariablevalue(m_496);
    variablelist.append(m_484);
}

void DMSIntervalStepGugan::ComputePoint()
{
    double length = m_488;
    if (m_372->m_368 - m_368->m_368 == length) {
        if (m_368->m_368 == m_544 && m_368->m_376 == m_552) {
            if (m_480->m_368 != m_576 || m_480->m_376 != m_584) {
                m_584 = m_368->m_376;
                m_576 = m_480->m_368;
                if (m_576 == m_372->m_368)
                    m_496 = m_520;
                else
                    m_496 = m_512 + m_528 * dmsInt((m_480->m_368 - m_544) / m_488 * (m_520 - m_512) / m_528);
                ((DMSPoint *)m_480)->setXY(m_576, m_584, true);
            }
        } else {
            m_576 = m_368->m_368 + m_576 - m_544;
            m_544 = m_368->m_368;
            m_560 = m_544 + length;
            m_552 = m_368->m_376;
            m_568 = m_552;
            m_584 = m_552;
            m_372->setXY(m_560, m_568, true);
            ((DMSPoint *)m_480)->setXY(m_576, m_584, true);
        }
    } else {
        m_368->setXY(m_544, m_552, true);
        m_372->setXY(m_560, m_568, true);
        ((DMSPoint *)m_480)->setXY(m_576, m_584, true);
    }
    m_484->setvariablename(dmsName());
    m_484->setvariableexp(PointSavePos(m_496));
    m_484->setvariablevalue(m_496);
    DMSLine::ComputePoint();
}

void DMSIntervalStepGugan::setIntervalMinX(double min)
{
    m_512 = min;
    double count = (m_520 - m_512) / m_528;
    if (count > 160)
        m_488 = 240;
    else if (count > 80)
        m_488 = 160;
    else
        m_488 = 80;
    m_560 = m_488 + m_544;
    m_372->setXY(m_560, m_568, true);
    setLength(m_496);
}

void DMSIntervalStepGugan::setIntervalMaxX(double max)
{
    m_520 = max;
    double count = (m_520 - m_512) / m_528;
    if (count > 160)
        m_488 = 240;
    else if (count > 80)
        m_488 = 160;
    else
        m_488 = 80;
    m_560 = m_488 + m_544;
    m_372->setXY(m_560, m_568, true);
    setLength(m_496);
}

void DMSIntervalStepGugan::setIntervalStep(double step)
{
    m_528 = step;
    double count = (m_520 - m_512) / m_528;
    if (count > 160)
        m_488 = 240;
    else if (count > 80)
        m_488 = 160;
    else
        m_488 = 80;
    m_560 = m_488 + m_544;
    m_372->setXY(m_560, m_568, true);
    setLength(m_496);
}

void DMSIntervalStepGugan::setLength(double value)
{
    m_496 = value;
    m_576 = (value - m_512) / (m_520 - m_512) * m_488 + m_368->m_368;
    ((DMSPoint *)m_480)->setXY(m_576, m_584, true);
}

void DMSIntervalStepGugan::load(QDataStream &s)
{
    int version;
    s >> version;
    int x = 0;
    int y = 0;
    if (version > 0) {
        s >> m_536;
        s >> m_512;
        s >> m_520;
        s >> m_528;
        s >> m_496;
        if (version == 1) {
            int ix, iy;
            s >> ix;
            s >> iy;
            x = ix;
            y = iy;
        } else {
            double dx, dy;
            s >> dx;
            s >> dy;
            x = dmsPix(dx);
            y = dmsPix(dy);
        }
    }
    DMSBaseAttribute::load(s);
    setGugan(QPoint(x, y), m_528, m_512, m_520);
    setLength(m_496);
    if (dmsShown())
        show();
    if (version > 0) {
        if (!m_484 || !m_480) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        m_484->loadBaseAttr(s);
        m_480->loadBaseAttr(s);
        if (version < 3)
            m_480->m_412 = 1;
    }
    if (version > 1) {
        if (!m_368 || !m_372) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");
            return;
        }
        m_368->loadBaseAttr(s);
        m_372->loadBaseAttr(s);
    }
    setDmsHideName(false);
    delOneMeasureTextPos();
}

void DMSIntervalStepGugan::save(QDataStream &s)
{
    s << 2;             // version
    s << m_536;
    s << m_512;
    s << m_520;
    s << m_528;
    s << m_496;
    s << m_368->m_368;
    s << m_368->m_376;
    DMSBaseAttribute::save(s);
    m_484->saveBaseAttr(s);
    m_480->saveBaseAttr(s);
    m_368->saveBaseAttr(s);
    m_372->saveBaseAttr(s);
}

void DMSIntervalStepGugan::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSLine::saveBaseAttr(s);
    m_484->saveBaseAttr(s);
    m_480->saveBaseAttr(s);
}

void DMSIntervalStepGugan::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSLine::loadBaseAttr(s);
    if (version > 0) {
        m_484->loadBaseAttr(s);
        m_480->loadBaseAttr(s);
    }
}

void DMSIntervalStepGugan::setDmsRelHide(bool on)
{
    if (m_372) {
        m_372->setDmsHide(on);
        m_372->setDmsHideName(on);
    }
    if (m_480) {
        m_480->setDmsHide(on);
        m_480->setDmsHideName(on);
    }
    if (m_484)
        m_484->setDmsHide(on);
}

int DMSIntervalStepGugan::rtti() const
{
    return 0x574;
}
