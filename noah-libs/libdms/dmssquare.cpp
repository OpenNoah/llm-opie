// A square on two points.

#include "dmspublic.h"
#include "dmscolors.h"

#include "dmssquare.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmstranslate.h"
#include "dmshostinit.h"

DMSSquare::DMSSquare(QCanvas *canvas)
    : DMS4P(canvas)
{
}

void DMSSquare::ComputePoint()
{
    tag_CDMSPOINT p;
    DMSTranslate translate;
    p = translate.Rotate(m_368.at(0), 270, m_368.at(1));
    DMSPoint *third = m_368.at(2);
    third->setXY(p.x, p.y, true);
    third->setBrush(QBrush(m_432, Qt::SolidPattern));
    p = translate.Rotate(m_368.at(1), 90, m_368.at(0));
    DMSPoint *point = m_368.at(3);
    point->setXY(p.x, p.y, true);
    point->setBrush(QBrush(m_432, Qt::SolidPattern));
}

void DMSSquare::save(QDataStream &s)
{
    s << 1;             // version
    DMS4P::save(s);
}

void DMSSquare::load(QDataStream &s)
{
    int version;
    s >> version;
    DMS4P::load(s);
}

void DMSSquare::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMS4P::saveBaseAttr(s);
}

void DMSSquare::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMS4P::loadBaseAttr(s);
}
