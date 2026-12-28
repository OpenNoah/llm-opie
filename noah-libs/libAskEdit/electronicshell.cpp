// ElectronicShell: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void ElectronicShell::setSpace()
{
    box1->setHspace(0);
    box1->setVspace(miniHeight - box1->getMiniHeight());
}

void ElectronicShell::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int w = miniWidth;
    int h = miniHeight;
    p.drawArc(x - w, y, w * 2, h, 25 * 16, 40 * 16);
    p.drawArc(x - w, y + height - h, w * 2, h, -25 * 16, -40 * 16);
    box1->setLocation(x, y + (h - box1->getMiniHeight()) / 2);
    box1->paint(p);
}

void ElectronicShell::allotMathML_to_children(QDomNode node)
{
    QDomNode first = node.firstChild();
    childrenFind("#1#")->allotMathML_to_children(first.childNodes());
}

void ElectronicShell::addBox()
{
    box1 = BBox::createSmallBox(handle);
    box1->setWidth(handle->getScale() * 5);
    box1->setMiniWidth(handle->getScale() * 5);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

ElectronicShell::ElectronicShell(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(10, 30);
    setminiSize(10, 30);
    addBox();
    mainChild = box1;
}
