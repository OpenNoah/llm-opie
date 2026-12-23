// One of the two tangents of a DMSTangentTwoCricleLine.

#include "dmstangent2cline.h"
#include "dmstangenttwocricleline.h"

DMSTangent2CLine::DMSTangent2CLine(QCanvas *canvas)
    : DMSTangentLineBase(canvas), m_492(0)
{
}

DMSTangent2CLine::~DMSTangent2CLine()
{
}

void DMSTangent2CLine::save(QDataStream &s)
{
    s << 1;             // version
    DMSTangentLineBase::save(s);
}

void DMSTangent2CLine::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSTangentLineBase::load(s);
}

void DMSTangent2CLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSTangentLineBase::saveBaseAttr(s);
}

void DMSTangent2CLine::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSTangentLineBase::loadBaseAttr(s);
}

DMSCircle *DMSTangent2CLine::getTangentItem2()
{
    if (!m_492)
        return 0;
    return m_492->m_356;
}

DMSCircle *DMSTangent2CLine::getTangentItem1()
{
    if (!m_492)
        return 0;
    return m_492->m_352;
}
