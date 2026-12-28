// Five5: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qtextcodec.h>

void Five5::setSpace()
{
    box1->setHspace(box3->getWidth() + box4->getWidth() + 20);
    box2->setHspace(box3->getWidth() + box4->getWidth() + 20);
    int w = QMAX(box1->getWidth(), box2->getWidth());
    box3->setHspace(w + box4->getWidth() + 20);
    box4->setHspace(w + box3->getWidth() + 20);
    box1->setVspace(box2->getHeight() + 3);
    box2->setVspace(box1->getHeight() + 3);
}

void Five5::allotMathML_to_children(QDomNode node)
{
    QDomNodeList list = node.childNodes();
    QDomNodeList list3 = list.item(1).childNodes();
    QDomNodeList list4 = list.item(3).childNodes();
    list = list.item(0).childNodes();
    QDomNodeList list2 = list.item(1).childNodes();
    QDomNodeList list1 = list.item(2).childNodes();
    childrenFind("#1#")->allotMathML_to_children(list1);
    childrenFind("#2#")->allotMathML_to_children(list2);
    childrenFind("#3#")->allotMathML_to_children(list3);
    childrenFind("#4#")->allotMathML_to_children(list4);
}

void Five5::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol(handle));
    QPen pen = p.pen();
    int left = x + 2;
    p.drawText(left, y + (getHeight() + 13) / 2, QTextCodec::codecForName("gb2312")->toUnicode("∫"));
    box1->setLocation(left + 6, y + (getHeight() - box1->getHeight() - box2->getHeight() - 3) / 2);
    box1->paint(p);
    box2->setLocation(left + 6, box1->getY() + (box1->getHeight() + 3));
    box2->paint(p);
    int w;
    if (box1->getWidth() > box2->getWidth())
        w = left + 8 + box1->getWidth();
    else
        w = left + 8 + box2->getWidth();
    left = w;
    box3->setLocation(left, y + (getHeight() - box3->getHeight()) / 2);
    box3->paint(p);
    left += box3->getWidth();
    p.setPen(pen);
    p.drawText(left, y + (getHeight() + 13) / 2, "d");
    left += 12;
    box4->setLocation(left, y + (getHeight() - box4->getHeight()) / 2);
    box4->paint(p);
}

void Five5::addBox()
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
    box4 = BBox::createStandardBox(handle);
    box4->setID("#4#");
    box4->setParent(this);
    childrenAppend(box4->getID(), box4);
}

Five5::Five5(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 24, scale * 14);
    setminiSize(scale * 24, scale * 14);
    addBox();
    resize();
    mainChild = box3;
    box1->setSouth(box2);
    box1->setEast(box3);
    box2->setNorth(box1);
    box2->setEast(box3);
    box3->setWest(box1);
    box3->setEast(box4);
    box4->setWest(box3);
}
