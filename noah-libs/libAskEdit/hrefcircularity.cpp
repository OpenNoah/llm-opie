// HrefCircularity: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void HrefCircularity::setSpace()
{
    box1->setHspace(0);
    box1->setVspace(8);
}

void HrefCircularity::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int w = box1->getWidth();
    p.drawLine(w / 2 + x, y + 2, x, y + 4);
    p.drawLine(w / 2 + x, y + 2, x + w, y + 4);
    box1->setLocation(x, y + 8);
    box1->paint(p);
}

void HrefCircularity::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

HrefCircularity::HrefCircularity(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 5, scale * 14);
    setminiSize(scale * 5, scale * 14);
    addBox();
    resize();
    mainChild = box1;
}

MathMLParseTempletList HrefCircularity::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList("mrow")));
    list.append(MathMLParseTemplet());
    return list;
}
