// RightAngleBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void RightAngleBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x + 1, y + 1, x + 8, y + height / 2);
    p.drawLine(x + 1, y + height - 1, x + 8, y + height / 2);
}

RightAngleBracket::RightAngleBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MS_rangle);
}
