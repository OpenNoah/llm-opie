// A rhombus on two points, with the angle m_472.

#include "dmspublic.h"
#include "dmscolors.h"

#include "dmsdiamond.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmshostinit.h"

DMSDiamond::DMSDiamond(QCanvas *canvas)
    : DMS4P(canvas)
{
    m_472 = 60;
}

void DMSDiamond::ComputePoint()
{
    tag_CDMSPOINT p, p1, p2;
    p1.x = m_368.at(0)->m_368;
    p1.y = m_368.at(0)->m_376;
    p2.x = m_368.at(1)->m_368;
    p2.y = m_368.at(1)->m_376;
    p = GetRotatePoint(p1, p2, 360 - m_472);
    m_368.at(2)->setXY(p.x, p.y, true);
    DMSPoint *point = m_368.at(3);
    point->setXY(m_368.at(0)->m_368 + m_368.at(2)->m_368 - m_368.at(1)->m_368,
                 m_368.at(0)->m_376 + m_368.at(2)->m_376 - m_368.at(1)->m_376, true);
    point->setBrush(QBrush(m_432, Qt::SolidPattern));
}

void DMSDiamond::save(QDataStream &s)
{
    s << 1;             // version
    s << m_472;
    DMS4P::save(s);
}

void DMSDiamond::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0)
        s >> m_472;
    DMS4P::load(s);
}

void DMSDiamond::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMS4P::saveBaseAttr(s);
}

void DMSDiamond::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMS4P::loadBaseAttr(s);
}
