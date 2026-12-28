// BalanceHaru: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void BalanceHaru::setSpace()
{
    if (box1->getWidth() > box2->getWidth())
        box1->setHspace(2);
    else
        box2->setHspace(2);
    box1->setVspace(box2->getHeight() + 6);
}

void BalanceHaru::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int scale = handle->getScale();
    p.drawLine(x, y + box1->getHeight() + 2, x + width, y + box1->getHeight() + 2);
    p.drawLine(x, y + box1->getHeight() + 4, x + width, y + box1->getHeight() + 4);
    p.drawLine(width + x, y + box1->getHeight() + 2, width + x - scale, ((y + box1->getHeight()) - scale) + 2);
    p.drawLine(x, y + box1->getHeight() + 4, scale + x, y + box1->getHeight() + scale + 4);
    box1->setLocation(x + (width - box1->getWidth()) / 2, y);
    box1->paint(p);
    box2->setLocation(x + (width - box2->getWidth()) / 2, y + box1->getHeight() + 6);
    box2->paint(p);
}

void BalanceHaru::allotMathML_to_children(QDomNode node)
{
    QDomNode first = node.firstChild();
    QDomNode last = node.lastChild();
    childrenFind("#1#")->allotMathML_to_children(first);
    childrenFind("#2#")->allotMathML_to_children(last);
}

void BalanceHaru::addBox()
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

BalanceHaru::BalanceHaru(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    int h = scale * (20 + 6 / scale);
    setSize(scale * 7, h);
    setminiSize(scale * 7, h);
    addBox();
    mainChild = box1;
    box1->setSouth(box2);
    box2->setNorth(box1);
}
