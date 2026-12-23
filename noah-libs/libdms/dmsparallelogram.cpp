// A parallelogram on three points.

#include "dmspublic.h"
#include "dmscolors.h"

#include "dmsparallelogram.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmshostinit.h"

DMSParallelogram::DMSParallelogram(QCanvas *canvas)
    : DMS4P(canvas)
{
}

void DMSParallelogram::ComputePoint()
{
    DMSPoint *point = m_368.at(3);
    point->setXY(m_368.at(0)->m_368 + m_368.at(2)->m_368 - m_368.at(1)->m_368,
                 m_368.at(0)->m_376 + m_368.at(2)->m_376 - m_368.at(1)->m_376, true);
    point->setBrush(QBrush(m_432, Qt::SolidPattern));
}

void DMSParallelogram::save(QDataStream &s)
{
    s << 1;             // version
    DMS4P::save(s);
}

void DMSParallelogram::load(QDataStream &s)
{
    int version;
    s >> version;
    DMS4P::load(s);
}

void DMSParallelogram::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMS4P::saveBaseAttr(s);
}

void DMSParallelogram::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMS4P::loadBaseAttr(s);
}
