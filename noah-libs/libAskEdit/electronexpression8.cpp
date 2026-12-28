// ElectronExpression8: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void ElectronExpression8::setSpace()
{
    box1->setHspace((e6->getWidth() + space) * 2);
    box1->setVspace((e6->getHeight() + space) * 2);
}

void ElectronExpression8::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int middleX = x + width / 2;
    int middleY = y + height / 2;
    e6->setLocation(middleX - space - e6->getWidth(), y);
    e7->setLocation(middleX + space, y);
    e4->setLocation(x + width - e4->getWidth(), middleY - space - e4->getHeight());
    e5->setLocation(x + width - e5->getWidth(), middleY + space);
    e9->setLocation(middleX + space, y + height - e9->getHeight());
    e8->setLocation(middleX - space - e8->getWidth(), y + height - e8->getHeight());
    e3->setLocation(x, middleY + space);
    e2->setLocation(x, middleY - e2->getHeight() - space);
    box1->setLocation(middleX - box1->getWidth() / 2, middleY - box1->getHeight() / 2);
    QDictIterator<BBox> it(*children);
    it.toFirst();
    while (it.current()) {
        it.current()->paint(p);
        ++it;
    }
}

ElectronBox *ElectronExpression8::addBox(long n)
{
    ElectronBox *box = new ElectronBox(handle);
    box->setID(QString("#%1#").arg(n));
    box->setParent(this);
    childrenAppend(box->getID(), box);
    return box;
}

void ElectronExpression8::addBox()
{
    e2 = addBox(2);
    e3 = addBox(3);
    e4 = addBox(4);
    e5 = addBox(5);
    e6 = addBox(6);
    e7 = addBox(7);
    e8 = addBox(8);
    e9 = addBox(9);
    box1 = BBox::createStandardBox(handle);
    box1->setMiniWidth(20);
    box1->setWidth(20);
    box1->setID("#1#");
    box1->setMathTag(MT_VALUE);
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

ElectronExpression8::ElectronExpression8(InputHandle *handle)
    : SymbolBox(handle)
{
    space = 2;
    setSize(40, 40);
    setminiSize(40, 40);
    addBox();
    mainChild = box1;
}

void ElectronExpression8::allot(QDomNodeList list, long n)
{
    QString s;
    for (int i = 0; i < list.count(); i++) {
        QDomNode node = list.item(i);
        s = node.toElement().text();
        ((ElectronBox *)childrenFind(QString("#%1#").arg(i + n)))->setStatus(s);
    }
}

void ElectronExpression8::allotMathML_to_children(QDomNode node)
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
            allot(child.childNodes(), 4);
        else if (child.nodeName() == "up")
            allot(child.childNodes(), 6);
        else if (child.nodeName() == "down")
            allot(child.childNodes(), 8);
    }
}
