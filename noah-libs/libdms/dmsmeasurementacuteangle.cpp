// Measured angles: DMSMeasureMentAngle from 0 to 360 degrees, DMSMeasureMentAcuteAngle up to 180 degrees.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>

#include <qcolor.h>
#include <qpainter.h>

#include "dmsconstrainpoint.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsmeasurementacuteangle.h"
#include "dmspoint.h"
#include "dmsunmovepoint.h"
#include "dmsvariables.h"

#include "dmshostinit.h"

DMSMeasureMentAngle::DMSMeasureMentAngle(QCanvas *canvas)
    : DMSThreePointAngle(canvas)
{
    m_444 = 0;
    m_400 = 0;
    m_404 = 0;
    m_408 = 0;
    m_424 = 0;
    m_448 = true;
    m_392 = true;
    m_396 = 2;
}

DMSMeasureMentAngle::~DMSMeasureMentAngle()
{
    hide();
    if (m_424)
        delete m_424;
}

void DMSMeasureMentAngle::ComputePoint()
{
    if (!m_424) {
        m_424 = new DMSVariables(canvas());
        m_424->m_408 = true;
        m_424->setDmsHide(false);
        m_424->setText("");
        m_424->setColor(QColor(Qt::red));
        allotmeasureTextPos();
        m_424->m_432 = true;
        m_424->setXY(m_dmeasureTextx, m_dmeasureTexty);
    }
    if (!m_400->dmsExist() || !m_404->dmsExist() || !m_408->dmsExist()) {
        if (dmsExist()) {
            setExist(false);
            m_424->setvariableexp("1e+300");
            m_424->setExist(false);
        }
        return;
    }
    if (!dmsExist()) {
        setExist(true);
        m_424->setExist(true);
    }
    tag_CDMSPOINT p1, p2, p3;
    p1.x = ScreenXtoX(m_400->m_368);
    p1.y = ScreenYtoY(m_400->m_376);
    p2.x = ScreenXtoX(m_404->m_368);
    p2.y = ScreenYtoY(m_404->m_376);
    p3.x = ScreenXtoX(m_408->m_368);
    p3.y = ScreenYtoY(m_408->m_376);
    tag_CDMSANGLEVALUE value;
    value = TreePointAngle(p1, p2, p3);
    m_432 = value.angle;
    double angle;
    if (m_444 == 0) {
        angle = ArcToAngle(m_432);
        m_424->setAngleLabel(1);
    } else {
        angle = m_432;
        m_424->setAngleLabel(0);
    }
    if (CompareTwoDoubleData(m_432, M_PI / 2) == 0)
        setAngleArcType(2);
    else
        setAngleArcType(0);
    if (m_448) {
        m_424->setvariablename(dmsName());
        m_424->setvariableexp(QString::number(angle, 'g', 15));
        m_424->setDmsHide(true);
        m_424->m_408 = true;
        variablelist.append(m_424);
        m_448 = false;
    }
    m_424->setvariableexp(QString::number(angle, 'g', 15));
    m_424->setvariablevalue(angle);
    DMSThreePointAngle::ComputePoint();
}

void DMSMeasureMentAngle::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(QBrush(Qt::NoBrush));
    drawShape(p);
}

void DMSMeasureMentAngle::drawShape(QPainter &p)
{
    DMSThreePointAngle::drawShape(p);
}

void DMSMeasureMentAngle::save(QDataStream &s)
{
    s << 1;             // version
    s << m_444;
    DMSThreePointAngle::save(s);
    m_424->saveBaseAttr(s);
}

void DMSMeasureMentAngle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_444;
    DMSThreePointAngle::load(s);
    if (version > 0) {
        if (!m_424) {
            bLoadSuccess = false;
            qWarning("load DMSVectorOP first Line !!!");        // the vendor's text
            return;
        }
        m_424->loadBaseAttr(s);
        delOneMeasureTextPos();
    }
}

void DMSMeasureMentAngle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_444;
    DMSThreePointAngle::saveBaseAttr(s);
    m_424->saveBaseAttr(s);
}

void DMSMeasureMentAngle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_444;
    DMSThreePointAngle::loadBaseAttr(s);
    if (version > 0)
        m_424->loadBaseAttr(s);
}

void DMSMeasureMentAngle::setDmsRelHide(bool on)
{
    m_424->setDmsHide(on);
    DMSThreePointAngle::setDmsRelHide(on);
}

DMSMeasureMentAcuteAngle::DMSMeasureMentAcuteAngle(QCanvas *canvas)
    : DMSThreePointAngle(canvas)
{
    m_396 = 2;
    m_444 = 0;
    m_400 = 0;
    m_404 = 0;
    m_408 = 0;
    m_424 = 0;
    m_448 = true;
    m_392 = true;
    m_420 = true;
}

DMSMeasureMentAcuteAngle::~DMSMeasureMentAcuteAngle()
{
    hide();
    if (m_424)
        delete m_424;
}

void DMSMeasureMentAcuteAngle::ComputePoint()
{
    if (!m_424) {
        m_424 = new DMSVariables(canvas());
        m_424->m_408 = true;
        m_424->setDmsHide(false);
        m_424->setText("");
        m_424->setColor(QColor(Qt::red));
        allotmeasureTextPos();
        m_424->m_432 = true;
        m_424->setXY(m_dmeasureTextx, m_dmeasureTexty);
    }
    if (!m_400->dmsExist() || !m_404->dmsExist() || !m_408->dmsExist()) {
        if (dmsExist()) {
            setExist(false);
            m_424->setvariableexp("1e+300");
            m_424->setExist(false);
        }
        return;
    }
    if (!dmsExist()) {
        setExist(true);
        m_424->setExist(true);
    }
    tag_CDMSPOINT p1, p2, p3;
    p1.x = ScreenXtoX(m_400->m_368);
    p1.y = ScreenYtoY(m_400->m_376);
    p2.x = ScreenXtoX(m_404->m_368);
    p2.y = ScreenYtoY(m_404->m_376);
    p3.x = ScreenXtoX(m_408->m_368);
    p3.y = ScreenYtoY(m_408->m_376);
    tag_CDMSANGLEVALUE value;
    value = TreePointAngle(p1, p2, p3);
    double arc = value.angle;
    qDebug("ang.angle=%f", arc);
    if (arc >= M_PI)
        arc = 2 * M_PI - arc;
    m_432 = arc;
    double angle;
    if (m_444 == 0) {
        angle = ArcToAngle(m_432);
        m_424->setAngleLabel(1);
    } else {
        angle = m_432;
        m_424->setAngleLabel(0);
    }
    qDebug("angle=%f", m_432);
    if (CompareTwoDoubleData(m_432, M_PI / 2) == 0)
        setAngleArcType(2);
    else
        setAngleArcType(0);
    if (m_448) {
        m_424->setvariablename(dmsName());
        m_424->setvariableexp(QString::number(angle, 'g', 15));
        m_424->setDmsHide(true);
        m_424->m_408 = true;
        variablelist.append(m_424);
        m_448 = false;
    }
    m_424->setvariableexp(QString::number(angle, 'g', 15));
    m_424->setvariablevalue(angle);
    DMSThreePointAngle::ComputePoint();
}

void DMSMeasureMentAcuteAngle::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(QBrush(Qt::NoBrush));
    drawShape(p);
}

void DMSMeasureMentAcuteAngle::drawShape(QPainter &p)
{
    DMSThreePointAngle::drawShape(p);
}

void DMSMeasureMentAcuteAngle::save(QDataStream &s)
{
    s << 1;             // version
    s << m_444;
    DMSThreePointAngle::save(s);
    m_424->saveBaseAttr(s);
}

void DMSMeasureMentAcuteAngle::load(QDataStream &s)
{
    int version;
    s >> version;
    s >> m_444;
    DMSThreePointAngle::load(s);
    if (!m_424) {
        bLoadSuccess = false;
        qWarning("load DMSVectorOP first Line !!!");        // the vendor's text
        return;
    }
    m_424->loadBaseAttr(s);
    delOneMeasureTextPos();
}

void DMSMeasureMentAcuteAngle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << m_444;
    DMSThreePointAngle::saveBaseAttr(s);
    m_424->saveBaseAttr(s);
}

void DMSMeasureMentAcuteAngle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    s >> m_444;
    DMSThreePointAngle::loadBaseAttr(s);
    m_424->loadBaseAttr(s);
}

void DMSMeasureMentAcuteAngle::setDmsRelHide(bool on)
{
    m_424->setDmsHide(on);
    DMSThreePointAngle::setDmsRelHide(on);
}
