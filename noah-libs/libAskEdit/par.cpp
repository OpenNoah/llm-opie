// Par: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void Par::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int w = width / 11;
    int h = height / 18;
    p.drawLine(x + w * 5, y + h * 4, x + w * 4, y + h * 17);
    p.drawLine(x + w * 7, y + h * 4, x + w * 6, y + h * 17);
}

Par::Par(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(20, 23);
    setminiSize(20, 23);
}
