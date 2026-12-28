// Five7: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qtextcodec.h>

void Five7::setSpace()
{
    box1->setHspace(box2->getWidth() + 19);
    box1->setVspace(box2->getHeight() - 10);
}

void Five7::allotMathML_to_children(QDomNode node)
{
    QDomNodeList list = node.firstChild().childNodes();
    QDomNodeList list1 = list.item(0).lastChild().childNodes();
    QDomNodeList list2 = list.item(1).childNodes();
    childrenFind("#1#")->allotMathML_to_children(list1);
    childrenFind("#2#")->allotMathML_to_children(list2);
}

void Five7::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol2(handle));
    int left = x + 2;
    p.drawText(left, y + box2->getHeight() / 2 + 6, QTextCodec::codecForName("gb2312")->toUnicode("∑"));
    left += 15;
    box1->setLocation(left, y + box2->getHeight() - 10);
    box1->paint(p);
    left += box1->getWidth() + 2;
    box2->setLocation(left, y);
    box2->paint(p);
}

void Five7::addBox()
{
    box1 = BBox::createSmallBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
    box2 = BBox::createStandardBox(handle);
    box2->setID("#2#");
    box2->setParent(this);
    childrenAppend(box2->getID(), box2);
}

Five7::Five7(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(34, 23);
    setminiSize(34, 23);
    addBox();
    resize();
    mainChild = box2;
    box1->setEast(box2);
    box2->setWest(box1);
}
