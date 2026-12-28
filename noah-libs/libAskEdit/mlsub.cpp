// MLsub: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void MLsub::setSpace()
{
    box1->setHspace(box2->getWidth() + 2);
    box1->setVspace(box2->getHeight() - 8);
    box2->setHspace(box1->getWidth() + 2);
    box2->setVspace(box1->getHeight() - 8);
}

void MLsub::paint(QPainter &p)
{
    SymbolBox::paint(p);
    box1->setLocation(x + box2->getWidth() + 2, y);
    box1->paint(p);
    box2->setLocation(x, y + box1->getHeight() - 8);
    box2->paint(p);
}

void MLsub::addBox()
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

MLsub::MLsub(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(18, 24);
    setminiSize(18, 24);
    addBox();
    resize();
    mainChild = box1;
    box2->setEast(box1);
    box1->setWest(box2);
}

MathMLParseTempletList MLsub::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#2#", QStringList("mrow")));
    return list;
}
