// YuJi: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"

#include <qpainter.h>
#include <qpointarray.h>

YuJi::YuJi(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(14, 23);
    setminiSize(14, 23);
    setFont(InputFont::getSymbol(handle));
    addBox();
    resize();
}

void YuJi::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int w = width / 7;
    int h = height / 9;
    QPointArray a(4);
    QPointArray b(4);
    int ax[] = { x + w * 4, x + w * 3, x + w * 2, x + w * 5 };
    int ay[] = { y + 1, y + 1, y + h + 1, y + h + 1 };
    int bx[] = { x + w * 2, x + w * 5, x + w * 4, x + w * 3 };
    int by[] = { y + h * 8 - 1, y + h * 8 - 1, y + h * 9 - 1, y + h * 9 - 1 };
    for (int i = 0; i < 4; i++) {
        a.setPoint(i, ax[i], ay[i]);
        b.setPoint(i, bx[i], by[i]);
    }
    p.setBrush(p.pen().color());
    p.drawRect(x + w * 4, y + h, w, h * 2);
    p.drawPolygon(a);
    p.drawRect(x + w * 2, y + h, w, h * 7);
    p.drawPolygon(b);
    p.drawRect(x + w * 4, y + h * 6, w, h * 2);
    p.setBrush(Qt::NoBrush);
}
