// TwoDot: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>
#include "bracket.h"

void TwoDot::setSpace()
{
    box1->setHspace(0);
    box1->setVspace(8);
}

void TwoDot::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setBrush(p.pen().color());
    p.drawRect(x + (box1->getWidth() - 3) / 2, y + 3, 2, 2);
    p.drawRect(x + (box1->getWidth() + 3) / 2, y + 3, 2, 2);
    p.setBrush(Qt::NoBrush);
    box1->setLocation(x, y + 8);
    box1->paint(p);
}

void TwoDot::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

TwoDot::TwoDot(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 5, scale * 14);
    setminiSize(scale * 5, scale * 14);
    addBox();
    resize();
    mainChild = box1;
}

MathMLParseTempletList TwoDot::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList(QString("mrow"))));
    list.append(MathMLParseTemplet());
    return list;
}
