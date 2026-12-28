// One1: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void One1::setSpace()
{
    box1->setHspace(box2->getWidth() + 2);
    box1->setVspace(box2->getHeight() - 8);
    box2->setHspace(box1->getWidth() + 2);
    box2->setVspace(box1->getHeight() - 8);
}

void One1::paint(QPainter &p)
{
    SymbolBox::paint(p);
    box1->setLocation(x, y + (getHeight() - box1->getHeight()) / 2);
    box1->paint(p);
    box2->setLocation(x + box1->getWidth() + 2, y + box1->getHeight() - 8);
    box2->paint(p);
}

void One1::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
    box2 = BBox::createSmallBox(handle);
    box2->setID("#2#");
    box2->setParent(this);
    childrenAppend(box2->getID(), box2);
}

One1::One1(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 9, scale * 12);
    setminiSize(scale * 9, scale * 12);
    addBox();
    resize();
    mainChild = box1;
    box1->setEast(box2);
    box2->setWest(box1);
}

MathMLParseTempletList One1::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#2#", QStringList("mrow")));
    return list;
}
