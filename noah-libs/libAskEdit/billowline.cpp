// BillowLine: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void BillowLine::setSpace()
{
    box1->setHspace(0);
    box1->setVspace(8);
}

void BillowLine::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int top = y;
    int right = box1->getWidth() + x;
    p.drawArc(x, top + 2, 6, 6, 90 * 16, 90 * 16);
    p.drawLine(x + 3, top + 2, right - 3, top + 5);
    p.drawArc(right - 6, top - 1, 6, 6, 270 * 16, 90 * 16);
    box1->setLocation(x, y + 8);
    box1->paint(p);
}

void BillowLine::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

BillowLine::BillowLine(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 5, scale * 14);
    setminiSize(scale * 5, scale * 14);
    addBox();
    resize();
    mainChild = box1;
}

MathMLParseTempletList BillowLine::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet());
    return list;
}
