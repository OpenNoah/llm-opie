// AtomicNucleusnucleus: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void AtomicNucleusnucleus::setSpace()
{
    box1->setHspace(8);
    box1->setVspace(8);
}

void AtomicNucleusnucleus::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawEllipse(x, y, width, height);
    box1->setLocation(x + 4, y + 4);
    box1->paint(p);
}

void AtomicNucleusnucleus::allotMathML_to_children(QDomNode node)
{
    QDomNode first = node.firstChild();
    childrenFind("#1#")->allotMathML_to_children(first.childNodes());
}

void AtomicNucleusnucleus::addBox()
{
    box1 = BBox::createSmallBox(handle);
    box1->setMiniWidth(12);
    box1->setWidth(12);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

AtomicNucleusnucleus::AtomicNucleusnucleus(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(20, 20);
    setminiSize(20, 20);
    addBox();
    mainChild = box1;
}
