// DownBalanceHaru: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void DownBalanceHaru::setSpace()
{
    box1->setHspace(2);
    box1->setVspace(handle->getScale() * 10 + 6);
}

void DownBalanceHaru::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int scale = handle->getScale();
    int h = handle->getScale() * 10;
    p.drawLine(x, y + h + 2, x + width, y + h + 2);
    p.drawLine(x, y + h + 4, x + width, y + h + 4);
    p.drawLine(width + x, y + h + 2, width + x - scale, y + h - scale + 2);
    p.drawLine(x, y + h + 4, scale + x, y + h + scale + 4);
    box1->setLocation(x + (width - box1->getWidth()) / 2, y + h + 6);
    box1->paint(p);
}

void DownBalanceHaru::allotMathML_to_children(QDomNode node)
{
    QDomNode first = node.firstChild();
    childrenFind("#1#")->allotMathML_to_children(first);
}

void DownBalanceHaru::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

DownBalanceHaru::DownBalanceHaru(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    int h = scale * (20 + 6 / scale);
    setSize(scale * 7, h);
    setminiSize(scale * 7, h);
    addBox();
    mainChild = box1;
}
