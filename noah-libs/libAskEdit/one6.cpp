// One6: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void One6::setSpace()
{
    box1->setHspace(0);
    box1->setVspace(box2->getHeight() + box3->getHeight() + 4);
    box2->setVspace(box1->getHeight() + box3->getHeight() + 4);
    box3->setVspace(box1->getHeight() + box2->getHeight() + 4);
}

void One6::paint(QPainter &p)
{
    SymbolBox::paint(p);
    box1->setLocation(x + (getWidth() - box1->getWidth()) / 2, y);
    box1->paint(p);
    box2->setLocation(x + (getWidth() - box2->getWidth()) / 2, y + box1->getHeight() + 2);
    box2->paint(p);
    box3->setLocation(x + (getWidth() - box3->getWidth()) / 2, y + box1->getHeight() + box2->getHeight() + 4);
    box3->paint(p);
}

void One6::addBox()
{
    box1 = BBox::createSmallBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
    box2 = BBox::createStandardBox(handle);
    box2->setID("#2#");
    box2->setParent(this);
    childrenAppend(box2->getID(), box2);
    box3 = BBox::createSmallBox(handle);
    box3->setID("#3#");
    box3->setParent(this);
    childrenAppend(box3->getID(), box3);
}

One6::One6(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 5, scale * 24);
    setminiSize(scale * 5, scale * 24);
    addBox();
    resize();
    mainChild = box2;
    box1->setSouth(box2);
    box2->setNorth(box1);
    box2->setSouth(box3);
    box3->setNorth(box2);
}

MathMLParseTempletList One6::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#2#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#3#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    return list;
}
