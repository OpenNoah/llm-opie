// ElectronExpression10: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void ElectronExpression10::setSpace()
{
    box1->setHspace(e2->getWidth() + space + space + e5->getWidth() + space + e9->getWidth() + space + box7->getWidth() + space + e11->getWidth());
}

void ElectronExpression10::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int left = x;
    int middle = y + height / 2;
    e2->setLocation(left, middle - e2->getHeight() - space);
    e3->setLocation(left, middle + space);
    left += e2->getWidth() + space;
    box1->setLocation(left, middle - box1->getHeight() / 2);
    left += box1->getWidth() + space;
    e4->setLocation(left, middle - e5->getHeight() / 2 - space - e5->getHeight());
    e5->setLocation(left, middle - e5->getHeight() / 2);
    e6->setLocation(left, middle + e5->getHeight() / 2 + space);
    left += e4->getWidth() + space;
    e8->setLocation(left, middle - e9->getHeight() / 2 - space - e9->getHeight());
    e9->setLocation(left, middle - e9->getHeight() / 2);
    e10->setLocation(left, middle + e9->getHeight() / 2 + space);
    left += e8->getWidth() + space;
    box7->setLocation(left, middle - box7->getHeight() / 2);
    left += box7->getWidth() + space;
    e11->setLocation(left, middle - e11->getHeight() - space);
    e12->setLocation(left, middle + space);
    QDictIterator<BBox> it(*children);
    it.toFirst();
    while (it.current()) {
        it.current()->paint(p);
        ++it;
    }
}

ElectronBox *ElectronExpression10::addBox(long n)
{
    ElectronBox *box = new ElectronBox(handle);
    box->setID(QString("#%1#").arg(n));
    box->setParent(this);
    childrenAppend(box->getID(), box);
    return box;
}

void ElectronExpression10::addBox()
{
    e2 = addBox(2);
    e3 = addBox(3);
    e4 = addBox(4);
    e5 = addBox(5);
    e6 = addBox(6);
    e8 = addBox(8);
    e9 = addBox(9);
    e10 = addBox(10);
    e11 = addBox(11);
    e12 = addBox(12);
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setMathTag(MT_VALUE);
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
    box7 = BBox::createStandardBox(handle);
    box7->setID("#7#");
    box7->setMathTag(MT_VALUE);
    box7->setParent(this);
    childrenAppend(box7->getID(), box7);
    box1->setMiniWidth(20);
    box1->setWidth(20);
    box7->setMiniWidth(20);
    box7->setWidth(20);
}

ElectronExpression10::ElectronExpression10(InputHandle *handle)
    : SymbolBox(handle)
{
    space = 2;
    setSize(82, 28);
    setminiSize(82, 28);
    addBox();
    mainChild = box1;
    box1->setEast(box7);
    box7->setWest(box1);
}

void ElectronExpression10::allot(QDomNodeList list, long n)
{
    QString s;
    for (int i = 0; i < list.count(); i++) {
        QDomNode node = list.item(i);
        s = node.toElement().text();
        ((ElectronBox *)childrenFind(QString("#%1#").arg(i + n)))->setStatus(s);
    }
}

void ElectronExpression10::allotMathML_to_children(QDomNode node)
{
    qDebug("ElectronExpression10::allotMathML_to_children(QDomNode node)");
    QDomNode first = node.firstChild();
    QDomNodeList list = first.childNodes();
    for (uint i = 0; i < list.length(); i++) {
        QDomNode child = list.item(i);
        if (child.nodeName() == "value")
            childrenFind("#1#")->allotMathML_to_children(child);
        else if (child.nodeName() == "left")
            allot(child.childNodes(), 2);
        else if (child.nodeName() == "right")
            allot(child.childNodes(), 4);
    }
    QDomNode last = node.lastChild();
    list = last.childNodes();
    for (uint i = 0; i < list.length(); i++) {
        QDomNode child = list.item(i);
        if (child.nodeName() == "value")
            childrenFind("#7#")->allotMathML_to_children(child);
        else if (child.nodeName() == "left")
            allot(child.childNodes(), 8);
        else if (child.nodeName() == "right")
            allot(child.childNodes(), 11);
    }
}
