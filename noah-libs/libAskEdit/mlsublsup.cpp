// MLsubLsup: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void MLsubLsup::setSpace()
{
    int w = QMAX(box2->getWidth(), box3->getWidth());
    box1->setHspace(w + 2);
    box1->setVspace(0);
    box2->setVspace(box3->getHeight() + 5);
    box3->setVspace(box2->getHeight() + 5);
}

void MLsubLsup::paint(QPainter &p)
{
    SymbolBox::paint(p);
    box1->setLocation(x + width - box1->getWidth(), y + (getHeight() - box1->getHeight()) / 2);
    box1->paint(p);
    box2->setLocation(x, y + (((getHeight() - box2->getHeight()) - box3->getHeight()) - 5) / 2);
    box2->paint(p);
    box3->setLocation(x, box2->getY() + box2->getHeight() + 5);
    box3->paint(p);
}

void MLsubLsup::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
    box2 = BBox::createSmallBox(handle);
    box2->setID("#2#");
    box2->setParent(this);
    childrenAppend(box2->getID(), box2);
    box3 = BBox::createSmallBox(handle);
    box3->setID("#3#");
    box3->setParent(this);
    childrenAppend(box3->getID(), box3);
}

MLsubLsup::MLsubLsup(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(18, 30);
    setminiSize(18, 30);
    addBox();
    resize();
    mainChild = box1;
    box1->setWest(box2);
    box2->setEast(box1);
    box2->setSouth(box3);
    box3->setNorth(box2);
    box3->setEast(box1);
}

MathMLParseTempletList MLsubLsup::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#2#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#3#", QStringList("mrow")));
    return list;
}
