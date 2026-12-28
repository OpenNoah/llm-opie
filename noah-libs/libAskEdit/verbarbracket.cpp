// VerbarBracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void VerbarBracket::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x + 4, y + 2, x + 4, y + height - 2);
    p.drawLine(x + 6, y + 2, x + 6, y + height - 2);
}

VerbarBracket::VerbarBracket(InputHandle *handle)
    : Bracket(handle)
{
    setMathTag(MS_Verbar);
}
