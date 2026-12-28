// LeftBigBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void LeftBigBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawArc(x + 4, y + 1, 5, 5, 90 * 16, 90 * 16);
    p.drawLine(x + 4, y + 3, x + 4, y + height / 2 - 2);
    p.drawLine(x + 4, y + height / 2 - 2, x + 2, y + height / 2);
    p.drawLine(x + 2, y + height / 2, x + 4, y + height / 2 + 2);
    p.drawLine(x + 4, y + height / 2 + 2, x + 4, y + height - 2);
    p.drawArc(x + 4, y + height - 5, 5, 5, 180 * 16, 90 * 16);
}

LeftBigBracket::LeftBigBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MT_LEFT_BIG);
}
