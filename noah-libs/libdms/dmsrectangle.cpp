// A rectangle on two points; the second side is m_472 times the first.

#include "dmspublic.h"
#include "dmscolors.h"

#include "dmsrectangle.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmstranslate.h"
#include "dmshostinit.h"

DMSRectangle::DMSRectangle(QCanvas *canvas)
    : DMS4P(canvas)
{
    m_472 = 2;
}

void DMSRectangle::setRate(double rate)
{
    m_472 = rate;
}

void DMSRectangle::ComputePoint()
{
    tag_CDMSPOINT p;
    DMSTranslate translate;
    p = translate.Rotate(m_368.at(0), 270, m_368.at(1));
    DMSPoint *third = m_368.at(2);
    third->setXY(p.x, p.y, true);
    p = translate.Scale(third, m_472, m_368.at(1));
    third->setXY(p.x, p.y, true);
    DMSPoint *point = m_368.at(3);
    point->setXY(m_368.at(0)->m_368 + m_368.at(2)->m_368 - m_368.at(1)->m_368,
                 m_368.at(0)->m_376 + m_368.at(2)->m_376 - m_368.at(1)->m_376, true);
    point->setBrush(QBrush(m_432, Qt::SolidPattern));
}

void DMSRectangle::save(QDataStream &s)
{
    s << 1;             // version
    s << m_472;
    DMS4P::save(s);
}

void DMSRectangle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_472;
    DMS4P::load(s);
}

void DMSRectangle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMS4P::saveBaseAttr(s);
}

void DMSRectangle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMS4P::loadBaseAttr(s);
}
