// FLine: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void FLine::setSpace()
{
    box1->setHspace(1);
    box1->setVspace(box2->getHeight() + 4);
    box2->setVspace(box1->getHeight() + 4);
}

void FLine::paint(QPainter &p)
{
    SymbolBox::paint(p);
    // RE: vendor: prints a line at each paint.
    qDebug(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>");
    p.drawLine(x, y + box1->getHeight() + 2, x + getWidth() - 3, y + box1->getHeight() + 2);
    box1->setLocation(x + (getWidth() - box1->getWidth()) / 2, y);
    box1->paint(p);
    box2->setLocation(x + (getWidth() - box2->getWidth()) / 2, y + box1->getHeight() + 4);
    box2->paint(p);
}

void FLine::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
    box2 = BBox::createStandardBox(handle);
    box2->setID("#2#");
    box2->setParent(this);
    childrenAppend(box2->getID(), box2);
}

FLine::FLine(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(10, 44);
    setminiSize(10, 44);
    addBox();
    resize();
    mainChild = box1;
    box1->setSouth(box2);
    box2->setNorth(box1);
}

MathMLParseTempletList FLine::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#2#", QStringList("mrow")));
    return list;
}
