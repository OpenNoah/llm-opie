// One5: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void One5::setSpace()
{
    box1->setHspace(0);
    box1->setVspace(box2->getHeight() + 2);
    box2->setVspace(box1->getHeight() + 2);
}

void One5::paint(QPainter &p)
{
    SymbolBox::paint(p);
    box1->setLocation(x + (getWidth() - box1->getWidth()) / 2, y);
    box1->paint(p);
    box2->setLocation(x + (getWidth() - box2->getWidth()) / 2, y + box1->getHeight() + 2);
    box2->paint(p);
}

void One5::addBox()
{
    box1 = BBox::createSmallBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
    box2 = BBox::createStandardBox(handle);
    box2->setID("#2#");
    box2->setParent(this);
    childrenAppend(box2->getID(), box2);
}

One5::One5(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 5, scale * 17);
    setminiSize(scale * 5, scale * 17);
    addBox();
    resize();
    mainChild = box2;
    box1->setSouth(box2);
    box2->setNorth(box1);
}

MathMLParseTempletList One5::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#2#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    return list;
}
