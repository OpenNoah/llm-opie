// Five4: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qtextcodec.h>
#include <qimage.h>

void Five4::setSpace()
{
    if (box1->getHeight() > box2->getHeight())
        box1->setHspace(box2->getWidth() + 20);
    else
        box2->setHspace(box1->getWidth() + 20);
    box1->setVspace(0);
}

void Five4::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol(handle));
    QPen pen = p.pen();
    int left = x + 2;
    p.drawText(left, y + (getHeight() + 14) / 2, QTextCodec::codecForName("gb2312")->toUnicode("∫"));
    left += 6;
    box1->setLocation(left, y + (getHeight() - box1->getHeight()) / 2);
    box1->paint(p);
    left += box1->getWidth();
    p.setPen(pen);
    p.drawText(left, y + (getHeight() + 14) / 2, "d");
    left += 12;
    box2->setLocation(left, y + (getHeight() - box2->getHeight()) / 2);
    box2->paint(p);
}

void Five4::addBox()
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

Five4::Five4(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(39, 21);
    setminiSize(39, 21);
    addBox();
    resize();
    mainChild = box1;
    box1->setEast(box2);
    box2->setWest(box1);
}

MathMLParseTempletList Five4::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet());
    list.append(MathMLParseTemplet("#1#", QStringList("mrow"))),
        list.append(MathMLParseTemplet());
    list.append(MathMLParseTemplet("#2#", QStringList("mrow")));
    return list;
}
