// UpBalance: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void UpBalance::setSpace()
{
    box1->setHspace(2);
    box1->setVspace(handle->getScale() * 10 + 6);
}

void UpBalance::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.drawLine(x, y + box1->getHeight() + 2, x + width, y + box1->getHeight() + 2);
    p.drawLine(x, y + box1->getHeight() + 4, x + width, y + box1->getHeight() + 4);
    box1->setLocation(x + (width - box1->getWidth()) / 2, y);
    box1->paint(p);
}

void UpBalance::allotMathML_to_children(QDomNode node)
{
    QDomNode first = node.firstChild();
    childrenFind("#1#")->allotMathML_to_children(first);
}

void UpBalance::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

UpBalance::UpBalance(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    int h = scale * (20 + 6 / scale);
    setSize(scale * 7, h);
    setminiSize(scale * 7, h);
    addBox();
    mainChild = box1;
}
