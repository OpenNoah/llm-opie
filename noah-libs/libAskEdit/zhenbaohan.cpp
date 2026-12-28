// ZhenBaoHan: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"

#include <qpainter.h>
#include <qpointarray.h>

ZhenBaoHan::ZhenBaoHan(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(20, 23);
    setminiSize(20, 23);
    setFont(InputFont::getSymbol(handle));
    addBox();
    resize();
}

void ZhenBaoHan::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int w = width / 10;
    int h = height / 18;
    p.setBrush(p.pen().color());
    QPointArray a(6);
    int ax[] = { x + w * 3, x + w * 2, x + w * 2, x + w * 3, x + w * 3, x + w * 3 };
    int ay[] = { y + h * 4, y + h * 5, y + h * 8, y + h * 9, y + h * 8, y + h * 5 };
    for (int i = 0; i < 6; i++)
        a.setPoint(i, ax[i], ay[i]);
    p.drawPolygon(a);
    QPointArray b(4);
    int bx[] = { x + w * 6, x + w * 3, x + w * 4, x + w * 7 };
    int by[] = { y + h * 9, y + h * 16, y + h * 16, y + h * 9 };
    for (int i = 0; i < 4; i++)
        b.setPoint(i, bx[i], by[i]);
    p.drawPolygon(b);
    p.drawRect(x + w * 3, y + h * 4, w * 5, h);
    p.drawRect(x + w * 3, y + h * 8, w * 5, h);
    p.drawRect(x + w * 2, y + h * 11, w * 6, h);
    p.drawRect(x + w * 2, y + h * 14, w * 6, h);
    p.setBrush(Qt::NoBrush);
}
