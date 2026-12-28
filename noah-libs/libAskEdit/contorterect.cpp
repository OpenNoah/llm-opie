// ContortErect: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void ContortErect::setSpace()
{
    box1->setHspace(0);
    box1->setVspace(8);
}

void ContortErect::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawText(x + box1->getWidth() - 4, y + 15, "'");
    box1->setLocation(x, y + 8);
    box1->paint(p);
}

void ContortErect::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

ContortErect::ContortErect(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 5, scale * 14);
    setminiSize(scale * 5, scale * 14);
    addBox();
    resize();
    mainChild = box1;
}

MathMLParseTempletList ContortErect::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet());
    return list;
}
