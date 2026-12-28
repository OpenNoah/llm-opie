// VerticalBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void VerticalBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x + 5, y + 2, x + 5, y + height - 2);
}

VerticalBracket::VerticalBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MT_VERTICAL);
}
