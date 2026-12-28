// Parallelogram: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>
#include <qpointarray.h>

Parallelogram::Parallelogram(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(30, 20);
    setminiSize(30, 20);
}

void Parallelogram::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int w = width / 10;
    int h = height / 5;
    QPointArray a(4);
    int ax[] = { x + w * 3, x + w * 9, x + w * 7, x + w };
    int ay[] = { y + h, y + h, y + h * 4, y + h * 4 };
    for (int i = 0; i < 4; i++)
        a.setPoint(i, ax[i], ay[i]);
    p.drawPolygon(a);
}
