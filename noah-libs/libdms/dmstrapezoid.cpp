// A trapezoid on three points; the side from the third to the fourth corner is m_472 times the first one.

#include "dmspublic.h"
#include "dmscolors.h"

#include "dmstrapezoid.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmstranslate.h"
#include "dmshostinit.h"

DMSTrapezoid::DMSTrapezoid(QCanvas *canvas)
    : DMS4P(canvas)
{
    m_472 = 2;
}

void DMSTrapezoid::ComputePoint()
{
    DMSPoint *point = m_368.at(3);
    point->setXY(m_368.at(0)->m_368 + m_368.at(2)->m_368 - m_368.at(1)->m_368,
                 m_368.at(0)->m_376 + m_368.at(2)->m_376 - m_368.at(1)->m_376, true);
    tag_CDMSPOINT p;
    DMSTranslate translate;
    p = translate.Scale(point, m_472, m_368.at(2));
    point->setXY(p.x, p.y, true);
}

void DMSTrapezoid::save(QDataStream &s)
{
    s << 2;             // version
    s << m_472;
    DMS4P::save(s);
}

void DMSTrapezoid::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 1)
        s >> m_472;
    DMS4P::load(s);
}

void DMSTrapezoid::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMS4P::saveBaseAttr(s);
}

void DMSTrapezoid::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMS4P::loadBaseAttr(s);
}
