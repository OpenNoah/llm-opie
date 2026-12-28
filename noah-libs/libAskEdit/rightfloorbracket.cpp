// RightFloorBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void RightFloorBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x + 8, y + 1, x + 8, y + height - 1);
    p.drawLine(x + 3, y + height - 1, x + 8, y + height - 1);
}

RightFloorBracket::RightFloorBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MS_rfloor);
}
