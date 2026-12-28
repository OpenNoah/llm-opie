// Five8: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qtextcodec.h>

void Five8::setSpace()
{
    box1->setHspace(box3->getWidth() + 21);
    box1->setVspace(box2->getHeight() + 3);
    box2->setHspace(box3->getWidth() + 21);
    box2->setVspace(box1->getHeight() + 3);
    int w = QMAX(box1->getWidth(), box2->getWidth());
    box3->setHspace(w + 21);
}

void Five8::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol2(handle));
    int left = x + 2;
    p.drawText(left, y + (height - 15) / 2 + 15, QTextCodec::codecForName("gb2312")->toUnicode("∏"));
    box1->setLocation(left + 17, y + (height - box2->getHeight() - box1->getHeight() - 3) / 2);
    box2->setLocation(left + 17, box1->getY() + 3 + box1->getHeight());
    int w;
    if (box1->getWidth() > box2->getWidth())
        w = left + 19 + box1->getWidth();
    else
        w = left + 19 + box2->getWidth();
    box3->setLocation(w, y + (getHeight() - box3->getHeight()) / 2);
    box1->paint(p);
    box2->paint(p);
    box3->paint(p);
}

void Five8::addBox()
{
    box1 = BBox::createSmallBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
    box2 = BBox::createSmallBox(handle);
    box2->setID("#2#");
    box2->setParent(this);
    childrenAppend(box2->getID(), box2);
    box3 = BBox::createStandardBox(handle);
    box3->setID("#3#");
    box3->setParent(this);
    childrenAppend(box3->getID(), box3);
}

Five8::Five8(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(37, 29);
    setminiSize(37, 29);
    addBox();
    resize();
    mainChild = box3;
    box1->setSouth(box2);
    box1->setEast(box3);
    box2->setNorth(box1);
    box2->setEast(box3);
    box3->setWest(box1);
}

void Five8::allotMathML_to_children(QDomNode node)
{
    QDomNodeList list = node.childNodes();
    QDomNodeList list3 = list.item(1).childNodes();
    list = list.item(0).childNodes();
    QDomNodeList list1 = list.item(2).childNodes();
    QDomNodeList list2 = list.item(1).childNodes();
    childrenFind("#1#")->allotMathML_to_children(list1);
    childrenFind("#2#")->allotMathML_to_children(list2);
    childrenFind("#3#")->allotMathML_to_children(list3);
}
