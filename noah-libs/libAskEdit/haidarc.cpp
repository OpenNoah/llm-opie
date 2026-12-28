// HaidArc: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void HaidArc::setSpace()
{
    box1->setHspace(0);
    box1->setVspace(8);
}

void HaidArc::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int w = box1->getWidth();
    p.drawLine(x + w / 2, y + 2, x + w / 2 - 1, y + 4);
    p.drawLine(x + w / 2 - 1, y + 4, x + 1, y + 4);
    p.drawLine(x + 1, y + 4, x, y + 5);
    p.drawLine(x + w / 2, y + 2, x + w / 2 + 1, y + 4);
    p.drawLine(x + w / 2 + 1, y + 4, x + w - 1, y + 4);
    p.drawLine(x + w - 1, y + 4, x + w, y + 5);
    box1->setLocation(x, y + 8);
    box1->paint(p);
}

void HaidArc::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

HaidArc::HaidArc(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 5, scale * 14);
    setminiSize(scale * 5, scale * 14);
    addBox();
    resize();
    mainChild = box1;
}

MathMLParseTempletList HaidArc::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet());
    return list;
}
