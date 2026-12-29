// A point that cannot be moved.

#include <iostream>     // vendor: not used

#include <qpen.h>

#include "dmsunmovepoint.h"

DMSUnMovePoint::DMSUnMovePoint(QCanvas *canvas)
    : DMSPoint(canvas)
{
    m_444 = 0;
    DMSPoint::SetFocus(false);
    setPen(QPen(Qt::red, 0, Qt::SolidLine));
    setDmsLineWidth(3);
    m_416 = true;
    m_412 = 0;
}

DMSUnMovePoint::~DMSUnMovePoint()
{
}

void DMSUnMovePoint::save(QDataStream &s)
{
    s << 1;             // version
    DMSPoint::save(s);
}

void DMSUnMovePoint::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSPoint::load(s);
}

void DMSUnMovePoint::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSPoint::saveBaseAttr(s);
}

void DMSUnMovePoint::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSPoint::loadBaseAttr(s);
}

int DMSUnMovePoint::rtti() const
{
    return 774;
}
