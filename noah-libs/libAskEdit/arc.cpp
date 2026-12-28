// Arc: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void Arc::setSpace()
{
    box1->setHspace(0);
    box1->setVspace(8);
}

void Arc::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int w = box1->getWidth();
    p.drawArc(x, y + 2, 8, 8, 90 * 16, 90 * 16);
    p.drawLine(x + 4, y + 2, x + w - 4, y + 2);
    p.drawArc(x + w - 8, y + 2, 8, 8, 360 * 16, 90 * 16);
    box1->setLocation(x, y + 8);
    box1->paint(p);
}

void Arc::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

Arc::Arc(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 5, scale * 14);
    setminiSize(scale * 5, scale * 14);
    addBox();
    resize();
    mainChild = box1;
}

MathMLParseTempletList Arc::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet());
    return list;
}
