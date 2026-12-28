// BidirectionalPrintingArrowhead: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void BidirectionalPrintingArrowhead::setSpace()
{
    box1->setHspace(0);
    box1->setVspace(8);
}

void BidirectionalPrintingArrowhead::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x, y + 3, x + box1->getWidth(), y + 3);
    p.drawLine(x + box1->getWidth(), y + 3, x + box1->getWidth() - 4, y + 1);
    p.drawLine(x, y + 3, x + 4, y + 1);
    p.drawLine(x, y + 3, x + 4, y + 5);
    p.drawLine(x + box1->getWidth(), y + 3, x + box1->getWidth() - 4, y + 5);
    box1->setLocation(x, y + 8);
    box1->paint(p);
}

void BidirectionalPrintingArrowhead::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

BidirectionalPrintingArrowhead::BidirectionalPrintingArrowhead(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 5, scale * 14);
    setminiSize(scale * 5, scale * 14);
    addBox();
    resize();
    mainChild = box1;
}

MathMLParseTempletList BidirectionalPrintingArrowhead::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet());
    return list;
}
