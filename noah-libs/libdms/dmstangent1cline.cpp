// One of the two tangents of a DMSTangentLine.

#include "dmspublic.h"
#include "dmscolors.h"

#include "dmstangent1cline.h"
#include "dmscircle.h"
#include "dmsellipse.h"
#include "dmsfiveconic.h"
#include "dmsfunction.h"
#include "dmshyperbola.h"
#include "dmsparabola.h"
#include "dmstangentline.h"

DMSTangent1CLine::DMSTangent1CLine(QCanvas *canvas)
    : DMSTangentLineBase(canvas), m_492(0)
{
}

DMSTangent1CLine::~DMSTangent1CLine()
{
}

void DMSTangent1CLine::save(QDataStream &s)
{
    s << 1;             // version
    DMSTangentLineBase::save(s);
}

void DMSTangent1CLine::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSTangentLineBase::load(s);
}

void DMSTangent1CLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSTangentLineBase::saveBaseAttr(s);
}

void DMSTangent1CLine::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSTangentLineBase::loadBaseAttr(s);
}

// The curve this line touches. A function conic (m_384) is not looked at by the vendor either.
DMSBaseAttribute *DMSTangent1CLine::getTangentItem()
{
    if (!m_492)
        return 0;
    if (m_492->m_360)
        return m_492->m_360;
    if (m_492->m_364)
        return m_492->m_364;
    if (m_492->m_368)
        return m_492->m_368;
    if (m_492->m_372)
        return m_492->m_372;
    if (m_492->m_376)
        return m_492->m_376;
    if (m_492->m_380)
        return m_492->m_380;
    return 0;
}
