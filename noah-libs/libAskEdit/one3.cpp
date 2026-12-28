// One3: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void One3::setSpace()
{
    int w = QMAX(box2->getWidth(), box3->getWidth());
    box1->setHspace(w + 2);
    box1->setVspace(0);
    box2->setVspace(box3->getHeight() + 5);
    box3->setVspace(box2->getHeight() + 5);
}

void One3::paint(QPainter &p)
{
    SymbolBox::paint(p);
    box1->setLocation(x, y + (getHeight() - box1->getHeight()) / 2);
    box1->paint(p);
    box2->setLocation(x + box1->getWidth() + 2, y + (((getHeight() - box2->getHeight()) - box3->getHeight()) - 5) / 2);
    box2->paint(p);
    box3->setLocation(x + box1->getWidth() + 2, box2->getY() + box2->getHeight() + 5);
    box3->paint(p);
}

void One3::addBox()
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

One3::One3(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 9, scale * 15);
    setminiSize(scale * 9, scale * 15);
    addBox();
    resize();
    mainChild = box1;
    box1->setEast(box2);
    box2->setWest(box1);
    box2->setSouth(box3);
    box3->setNorth(box2);
    box3->setWest(box1);
}

MathMLParseTempletList One3::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#3#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#2#", QStringList("mrow")));
    return list;
}
