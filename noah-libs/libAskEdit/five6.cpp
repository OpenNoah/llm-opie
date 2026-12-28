// Five6: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qtextcodec.h>
#include "mathmlimagecreator.h"

void Five6::setSpace()
{
    int w = QMAX(box1->getWidth(), box2->getWidth());
    w = QMAX(w, 16);
    box3->setHspace(w);
    int h = box3->getHeight() / 2;
    int top = 0;
    int bottom = 0;
    if (h < box1->getHeight() + 10) {
        top = box1->getHeight() + 10;
        top -= h;
    }
    if (h < box2->getHeight() + 10) {
        bottom = box2->getHeight() + 10;
        bottom -= h;
    }
    box3->setVspace(top + bottom);
}

void Five6::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol2(handle));
    int middle = y + (height - box1->getHeight() - box2->getHeight()) / 2 + box1->getHeight();
    if (middle - y < box3->getHeight() / 2)
        middle = box3->getHeight() / 2 + y;
    else if (y + height - middle < box3->getHeight() / 2)
        middle = y + height - box3->getHeight() / 2;
    int center = x + (width - box3->getWidth()) / 2;
    p.drawText(center - 8, middle + 6, QTextCodec::codecForName("gb2312")->toUnicode("∑"));
    box1->setLocation(center - box1->getWidth() / 2, middle - box1->getHeight() - 10);
    box2->setLocation(center - box2->getWidth() / 2, middle + 10);
    box3->setLocation(x + (width - box3->getWidth()), middle - box3->getHeight() / 2);
    box1->paint(p);
    box2->paint(p);
    box3->paint(p);
}

void Five6::addBox()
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

Five6::Five6(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(30, 44);
    setminiSize(30, 44);
    addBox();
    resize();
    mainChild = box3;
    box1->setSouth(box2);
    box1->setEast(box3);
    box2->setNorth(box1);
    box2->setEast(box3);
    box3->setWest(box1);
}

void Five6::allotMathML_to_children(QDomNode node)
{
    QDomNodeList list1;
    QDomNodeList list2;
    QDomNodeList list3 = node.childNodes();
    QDomNodeList list = list3.item(0).childNodes();
    list1 = list.item(2).childNodes();
    list2 = list.item(1).childNodes();
    childrenFind("#3#")->setMathMLParseTemplet(MathMLParseTemplet("#3#", QStringList(), "munderover", QString::null, QStringList()));
    childrenFind("#1#")->allotMathML_to_children(list1);
    childrenFind("#2#")->allotMathML_to_children(list2);
    childrenFind("#3#")->allotMathML_to_children(list3);
}
