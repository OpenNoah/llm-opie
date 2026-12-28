// RightSmallBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qpointarray.h>

RightSmallBracket::RightSmallBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MT_RIGHT_SMALL);
}

void RightSmallBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    QPointArray a(10);
    a.setPoint(0, x + 2, y + 2);
    a.setPoint(1, x + 6, y + 5);
    a.setPoint(2, x + 8, y + 8);
    a.setPoint(3, x + 8, y + height - 8);
    a.setPoint(4, x + 6, y + height - 5);
    a.setPoint(5, x + 2, y + height - 2);
    a.setPoint(6, x + 5, y + height - 5);
    a.setPoint(7, x + 6, y + height - 8);
    a.setPoint(8, x + 6, y + 8);
    a.setPoint(9, x + 5, y + 5);
    p.setBrush(p.pen().color());
    p.drawPolygon(a);
    p.setBrush(Qt::NoBrush);
}
