// Per: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void Per::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x + (width / 11) * 8, y + (height / 18) * 3, x + (width / 11) * 3, y + (height / 18) * 16);
}

Per::Per(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(18, 23);
    setminiSize(18, 23);
}
