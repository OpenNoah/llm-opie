// TRadicalSign: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void TRadicalSign::setSpace()
{
    box1->setHspace(17);
    box1->setVspace(7);
}

void TRadicalSign::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int w = width;
    int h = height;
    int w1 = box1->getWidth();
    int left = w + x - w1 - 1;
    int h1 = box1->getHeight();
    int top = h + y - h1 - 1;
    handle->getScale();
    p.drawLine(left, top - 5, left + w1 - 3, top - 5);
    p.drawLine(left, top - 5, left - 7, h + y);
    p.drawLine(left - 7, h + y, left - 13, top + h1 / 2 - 1);
    p.drawLine(left - 13, top + h1 / 2 - 1, left - 15, top + h1 / 2 + 2);
    box1->setLocation(left, top);
    box1->paint(p);
}

void TRadicalSign::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

TRadicalSign::TRadicalSign(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(27, 27);
    setminiSize(27, 27);
    int scale = handle->getScale();
    setSize(scale * 14, scale * 14);
    setminiSize(scale * 14, scale * 14);
    addBox();
    resize();
    mainChild = box1;
}

MathMLParseTempletList TRadicalSign::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    return list;
}
