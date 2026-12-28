// LeftMiddleBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void LeftMiddleBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x + 3, y + 1, x + 7, y + 1);
    p.drawLine(x + 3, y + 1, x + 3, y + height - 1);
    p.drawLine(x + 3, y + height - 1, x + 7, y + height - 1);
    p.drawLine(x + 3, y + 1, x + 7, y + 1);
    p.drawLine(x + 3, y + 1, x + 3, y + height - 1);
    p.drawLine(x + 3, y + height - 1, x + 7, y + height - 1);
}

LeftMiddleBracket::LeftMiddleBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MT_LEFT_MIDDLE);
}
