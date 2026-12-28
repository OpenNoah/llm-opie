// UpArrow: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void UpArrow::setSpace()
{
    box1->setHspace(2);
    box1->setVspace(handle->getScale() * 10 + 6);
}

void UpArrow::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int scale = handle->getScale();
    p.drawLine(x, y + box1->getHeight() + 3, x + width, y + box1->getHeight() + 3);
    p.drawLine(width + x, y + box1->getHeight() + 3, width + x - scale, ((y + box1->getHeight()) - scale) + 3);
    p.drawLine(width + x, y + box1->getHeight() + 3, width + x - scale, y + box1->getHeight() + scale + 3);
    box1->setLocation(x + (width - box1->getWidth()) / 2, y);
    box1->paint(p);
}

void UpArrow::allotMathML_to_children(QDomNode node)
{
    QDomNode first = node.firstChild();
    childrenFind("#1#")->allotMathML_to_children(first);
}

void UpArrow::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

UpArrow::UpArrow(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    int h = scale * (20 + 6 / scale);
    setSize(scale * 7, h);
    setminiSize(scale * 7, h);
    addBox();
    mainChild = box1;
}
