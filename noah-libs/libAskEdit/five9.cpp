// Five9: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qtextcodec.h>

void Five9::setSpace()
{
    box1->setHspace(22);
    box1->setVspace(0);
}

void Five9::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol(handle));
    int left = x + 2;
    p.drawText(left, y + (height - 15) / 2 + 15, QTextCodec::codecForName("gb2312")->toUnicode("▽"));
    left += 15;
    p.drawText(left, y + (height - 15) / 2 + 15, QTextCodec::codecForName("gb2312")->toUnicode("·"));
    left += 5;
    box1->setLocation(left, y + (height - box1->getHeight()) / 2);
    box1->paint(p);
}

void Five9::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

Five9::Five9(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(32, 20);
    setminiSize(32, 20);
    addBox();
    resize();
    mainChild = box1;
}

MathMLParseTempletList Five9::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet("#1#", QStringList(), -1, "mo", QString::null, QStringList()));
    return list;
}
