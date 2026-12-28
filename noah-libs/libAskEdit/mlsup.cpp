// MLsup: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void MLsup::setSpace()
{
    int d = handle->getScale() * 7;
    box1->setHspace(box2->getWidth() + 2);
    box1->setVspace(box2->getHeight() - d);
    box2->setHspace(box1->getWidth() + 2);
    box2->setVspace(box1->getHeight() - d);
}

void MLsup::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int d = handle->getScale() * 7;
    box1->setLocation(x + box2->getWidth() + 2, y + box2->getHeight() - d);
    box1->paint(p);
    box2->setLocation(x, y);
    box2->paint(p);
}

void MLsup::addBox()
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

MLsup::MLsup(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 9, scale * 9);
    setminiSize(scale * 9, scale * 9);
    addBox();
    resize();
    mainChild = box1;
    box1->setWest(box2);
    box2->setEast(box1);
}

MathMLParseTempletList MLsup::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#2#", QStringList("mrow")));
    return list;
}
