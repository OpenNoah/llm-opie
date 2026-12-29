// The ruler: a line that shows the distance of two points.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsmeasurementline.h"
#include "dmspoint.h"
#include "dmshostinit.h"

DMSMeasurementLine::DMSMeasurementLine(QCanvas *canvas)
    : DMSLine(canvas)
{
    m_480 = 0;
}

DMSMeasurementLine::~DMSMeasurementLine()
{
}

void DMSMeasurementLine::ComputePoint()
{
    if (m_368) {
        m_416 = m_368->m_368;
        m_424 = m_368->m_376;
    }
    if (m_372) {
        m_432 = m_372->m_368;
        m_440 = m_372->m_376;
    }
#ifdef __mips__
    if (dmsNameShown()) {
#else
    if (dmsNameShown() && dmsNameItem()) {      // the vendor does not ask for the text
#endif
        dmsNameItem()->setX((m_416 + m_432) / 2);
        dmsNameItem()->setY((m_424 + m_440) / 2);
        tag_CDMSPOINT p1, p2;
        p1.x = ScreenXtoX(m_416);
        p1.y = ScreenYtoY(m_424);
        p2.x = ScreenXtoX(m_432);
        p2.y = ScreenYtoY(m_440);
        m_480 = PointPointdistance(p1, p2);
        QString text = QString::number(m_480);
        int dot = text.find(".");
        if (Pointnumber == 0)
            text.truncate(dot);
        else
            text.truncate(dot + Pointnumber + 1);
        ((QCanvasText *)dmsNameItem())->setText(text);
    }
}

void DMSMeasurementLine::showrule()
{
    if (m_368) {
        m_416 = m_368->m_368;
        m_424 = m_368->m_376;
    }
    setPoints(dmsPix(m_416), dmsPix(m_424), dmsPix(m_432), dmsPix(m_440));
}

void DMSMeasurementLine::save(QDataStream &s)
{
    s << 1;             // version
    s << m_480;
    DMSLine::save(s);
}

void DMSMeasurementLine::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_480;
    DMSLine::load(s);
}

void DMSMeasurementLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSLine::saveBaseAttr(s);
}

void DMSMeasurementLine::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSLine::loadBaseAttr(s);
}

int DMSMeasurementLine::rtti() const
{
    return 0x560;
}
