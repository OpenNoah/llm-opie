// ElectronExpression6: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void ElectronExpression6::setSpace()
{
    box1->setHspace((e2->getWidth() + space) * 2);
    box1->setVspace(0);
}

void ElectronExpression6::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int left = x;
    int middle = y + height / 2;
    e2->setLocation(left, middle - e3->getHeight() / 2 - e2->getHeight() - space);
    e3->setLocation(left, middle - e3->getHeight() / 2);
    e4->setLocation(left, middle + e3->getHeight() / 2 + space);
    left += e2->getWidth() + space;
    box1->setLocation(left, middle - box1->getHeight() / 2);
    left += box1->getWidth() + space;
    e5->setLocation(left, middle - e6->getHeight() / 2 - space - e5->getHeight());
    e6->setLocation(left, middle - e6->getHeight() / 2);
    e7->setLocation(left, middle + e6->getHeight() / 2 + space);
    QDictIterator<BBox> it(*children);
    it.toFirst();
    while (it.current()) {
        it.current()->paint(p);
        ++it;
    }
}

ElectronBox *ElectronExpression6::addBox(long n)
{
    ElectronBox *box = new ElectronBox(handle);
    box->setID(QString("#%1#").arg(n));
    box->setParent(this);
    childrenAppend(box->getID(), box);
    return box;
}

void ElectronExpression6::addBox()
{
    e2 = addBox(2);
    e3 = addBox(3);
    e4 = addBox(4);
    e5 = addBox(5);
    e6 = addBox(6);
    e7 = addBox(7);
    box1 = BBox::createStandardBox(handle);
    box1->setMiniWidth(20);
    box1->setWidth(20);
    box1->setID("#1#");
    box1->setMathTag(MT_VALUE);
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

ElectronExpression6::ElectronExpression6(InputHandle *handle)
    : SymbolBox(handle)
{
    space = 2;
    setSize(40, 28);
    setminiSize(40, 28);
    addBox();
    mainChild = box1;
}

void ElectronExpression6::allot(QDomNodeList list, long n)
{
    QString s;
    for (int i = 0; i < list.count(); i++) {
        QDomNode node = list.item(i);
        s = node.toElement().text();
        ((ElectronBox *)childrenFind(QString("#%1#").arg(i + n)))->setStatus(s);
    }
}

void ElectronExpression6::allotMathML_to_children(QDomNode node)
{
    QDomNode first = node.firstChild();
    QDomNodeList list = first.childNodes();
    for (uint i = 0; i < list.length(); i++) {
        QDomNode child = list.item(i);
        if (child.nodeName() == "value")
            childrenFind("#1#")->allotMathML_to_children(child);
        else if (child.nodeName() == "left")
            allot(child.childNodes(), 2);
        else if (child.nodeName() == "right")
            allot(child.childNodes(), 5);
    }
}
