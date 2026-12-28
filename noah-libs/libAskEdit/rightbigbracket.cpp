// RightBigBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void RightBigBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawArc(x, y + 1, 5, 5, 0, 90 * 16);
    p.drawLine(x + 4, y + 3, x + 4, y + height / 2 - 2);
    p.drawLine(x + 4, y + height / 2 - 2, x + 6, y + height / 2);
    p.drawLine(x + 4, y + height / 2 + 2, x + 6, y + height / 2);
    p.drawLine(x + 4, y + height / 2 + 2, x + 4, y + height - 2);
    p.drawArc(x, y + height - 5, 5, 5, 270 * 16, 90 * 16);
}

RightBigBracket::RightBigBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MT_RIGHT_BIG);
}
