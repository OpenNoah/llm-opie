// RightLineSquareBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void RightLineSquareBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x + 2, y + 1, x + 6, y + 1);
    p.drawLine(x + 6, y + 1, x + 6, y + height - 1);
    p.drawLine(x + 2, y + height - 1, x + 6, y + height - 1);
    p.drawLine(x + 2, height / 2 + y, x + width, height / 2 + y);
}

RightLineSquareBracket::RightLineSquareBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MS_rightLineMiddleBracket);
}
