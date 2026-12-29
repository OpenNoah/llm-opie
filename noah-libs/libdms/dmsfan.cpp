// A sector: base of all sectors.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include <iostream>     // vendor: not used
#include "dmsfan.h"
#include "dmsglobals.h"
#include "dmspoint.h"

DMSFan::DMSFan(QCanvas *canvas)
    : DMSCircle(canvas)
{
    SetFocus(false);
    setVisible(false);
    DMSBaseAttribute::setDmsColor(s_colorFan);
    DMSBaseAttribute::setDmsLineWidth(1);
    m_364 = true;
    m_448 = 0;
    m_452 = 0;
}

DMSFan::~DMSFan()
{
    if (m_364) {
        if (m_408) {
            delete m_408;
            m_408 = 0;
        }
    }
}

DMSFan *DMSFan::getCopy()
{
    DMSFan *copy = new DMSFan(canvas());
    copy->setCenter(getCenter()->getCopy());
    copy->m_448 = m_448;
    copy->m_452 = m_452;
    copy->setAngles(m_448 * 16, m_452 * 16);
    copy->setRadius(m_384);
    return copy;
}

void DMSFan::ComputePoint()
{
    DMSCircle::ComputePoint();
}

void DMSFan::compute()
{
    DMSCircle::compute();
}

void DMSFan::drawShape(QPainter &p)
{
    DMSCircle::drawShape(p);
}

void DMSFan::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
}

// blinks red and blue
void DMSFan::AnimateFocus(int count, int interval)
{
    if (dmsBlinks() <= 0)
        m_40 = dmsPen();
    setDmsBlinks(count);
    startTimer(interval);
}

void DMSFan::timerEvent(QTimerEvent *)
{
    int count = dmsBlinks();
    if (count & 1)
        setDmsColor(Qt::red);
    else
        setDmsColor(Qt::blue);
    count--;
    setDmsBlinks(count);
    if (count <= 0) {
        killTimers();
        setDmsPen(m_40);
        setDmsBlinks(0);
    }
    if (canvas())
        canvas()->update();
}

void DMSFan::save(QDataStream &s)
{
    s << 1;             // version
    DMSCircle::save(s);
}

void DMSFan::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSCircle::load(s);
}

void DMSFan::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSCircle::saveBaseAttr(s);
}

void DMSFan::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSCircle::loadBaseAttr(s);
}
