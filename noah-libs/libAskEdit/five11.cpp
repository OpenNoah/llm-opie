// Five11: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qtextcodec.h>

void Five11::setSpace()
{
    box1->setHspace(27);
    box1->setVspace(0);
}

void Five11::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol(handle));
    int left = x + 2;
    p.drawText(left, y + (height - 15) / 2 + 15, QTextCodec::codecForName("gb2312")->toUnicode("▽"));
    left += 15;
    p.drawText(left, y + (height - 15) / 2 + 15, QTextCodec::codecForName("gb2312")->toUnicode("×"));
    left += 10;
    box1->setLocation(left, y + (height - box1->getHeight()) / 2);
    box1->paint(p);
}

void Five11::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

Five11::Five11(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(37, 20);
    setminiSize(37, 20);
    addBox();
    resize();
    mainChild = box1;
}

MathMLParseTempletList Five11::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList(), -1, "mo", QString::null, QStringList()));
    return list;
}
