// RadicalSign: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void RadicalSign::setSpace()
{
    box2->setHspace(17);
    box2->setVspace(7);
    box1->setHspace(box2->getWidth() + 11);
    box1->setVspace(box2->getHeight() / 2 + 4);
}

void RadicalSign::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int w = width;
    int h = height;
    int w2 = box2->getWidth();
    int left = w + x - w2 - 1;
    int h2 = box2->getHeight();
    int top = h + y - h2 - 1;
    p.drawLine(left, top - 5, left + w2 - 3, top - 5);
    p.drawLine(left, top - 5, left - 7, h + y);
    p.drawLine(left - 7, h + y, left - 13, top + h2 / 2 - 1);
    p.drawLine(left - 13, top + h2 / 2 - 1, left - 15, top + h2 / 2 + 2);
    box2->setLocation(left, top);
    box2->paint(p);
    int left1 = left - box1->getWidth() - 8;
    int top1 = top + h2 / 2 - box1->getHeight() - 3;
    box1->setLocation(left1, top1);
    box1->paint(p);
}

void RadicalSign::addBox()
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

RadicalSign::RadicalSign(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(28, 28);
    setminiSize(28, 28);
    addBox();
    resize();
    mainChild = box2;
    box1->setEast(box2);
    box2->setWest(box1);
}

MathMLParseTempletList RadicalSign::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#2#", QStringList("mrow")));
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    return list;
}
