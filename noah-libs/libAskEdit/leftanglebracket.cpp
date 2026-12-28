// LeftAngleBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void LeftAngleBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x + 2, y + height / 2, x + 8, y + 1);
    p.drawLine(x + 2, y + height / 2, x + 8, y + height - 1);
}

LeftAngleBracket::LeftAngleBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MS_langle);
}
