// LeftLineSquareBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void LeftLineSquareBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x + 3, y + 1, x + 7, y + 1);
    p.drawLine(x + 3, y + 1, x + 3, y + height - 1);
    p.drawLine(x + 3, y + height - 1, x + 7, y + height - 1);
    p.drawLine(x, height / 2 + y, x + width - 4, height / 2 + y);
}

LeftLineSquareBracket::LeftLineSquareBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MS_leftLineMiddleBracket);
}
