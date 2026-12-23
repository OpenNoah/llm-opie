// A right-angled trapezoid on three points: the fourth corner lies on the perpendicular at the first one. The vendor
// does not free the points of IntersectLines(), nor the count when the lines do not meet.

#include "dmspublic.h"
#include "dmscolors.h"

#include "dmstrapezoidra.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmstranslate.h"
#include "dmshostinit.h"

DMSTrapezoidRA::DMSTrapezoidRA(QCanvas *canvas)
    : DMS4P(canvas)
{
}

void DMSTrapezoidRA::ComputePoint()
{
    tag_CDMSPOINT p, p2;
    Tag_CDMSLine line2, line;
    DMSTranslate translate;
    line = translate.GetLineBy2P(m_368.at(1), m_368.at(0));
    translate.FillStruct(m_368.at(2), &p);
    line2 = Line(p, line);
    translate.FillStruct(m_368.at(0), &p);
    line = GetRotateLine(line, p, 90);
    p2.x = line.x1;
    p2.y = line.y1;
    line = Coefficient_two(p2, p);
    translate.FillStruct(m_368.at(2), &p);
    p2.x = line2.x1;
    p2.y = line2.y1;
    line2 = Coefficient_two(p2, p);
    int *count = new int;
    *count = 0;
    tag_CDMSPOINT *points = IntersectLines(line, line2, count);
    if (*count == 2) {
        DMSPoint *point = m_368.at(3);
        point->setXY(points[0].x, points[0].y, true);
        point->setBrush(QBrush(m_432, Qt::SolidPattern));
        delete count;
    }
}

void DMSTrapezoidRA::save(QDataStream &s)
{
    s << 1;             // version
    DMS4P::save(s);
}

void DMSTrapezoidRA::load(QDataStream &s)
{
    int version;
    s >> version;
    DMS4P::load(s);
}

void DMSTrapezoidRA::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMS4P::saveBaseAttr(s);
}

void DMSTrapezoidRA::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMS4P::loadBaseAttr(s);
}
