// ElectronExpression2: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

void ElectronExpression2::setSpace()
{
    box1->setHspace(e3->getWidth() + space);
    box1->setVspace(0);
}

void ElectronExpression2::paint(QPainter &p)
{
    SymbolBox::paint(p);
    int middle = y + height / 2;
    e2->setLocation(x, middle - e2->getHeight() - space);
    e2->paint(p);
    e3->setLocation(x, middle + space);
    e3->paint(p);
    box1->setLocation(x + e2->getWidth() + space, y);
    box1->paint(p);
}

ElectronBox *ElectronExpression2::addBox(long n)
{
    ElectronBox *box = new ElectronBox(handle);
    box->setID(QString("#%1#").arg(n));
    box->setParent(this);
    childrenAppend(box->getID(), box);
    return box;
}

void ElectronExpression2::addBox()
{
    e2 = addBox(2);
    e3 = addBox(3);
    box1 = BBox::createStandardBox(handle);
    box1->setMathTag(MT_VALUE);
    box1->setMiniWidth(20);
    box1->setWidth(20);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

ElectronExpression2::ElectronExpression2(InputHandle *handle)
    : SymbolBox(handle)
{
    space = 2;
    setSize(32, 20);
    setminiSize(32, 20);
    addBox();
    mainChild = box1;
}

void ElectronExpression2::allotMathML_to_children(QDomNode node)
{
    QDomNode first = node.firstChild();
    QDomNodeList list = first.childNodes();
    QString s = "";
    for (uint i = 0; i < list.length(); i++) {
        QDomNode child = list.item(i);
        qDebug("ele.nodeName(): " + child.nodeName());
        if (child.nodeName() == "value")
            childrenFind("#1#")->allotMathML_to_children(child);
        else if (child.nodeName() == "left") {
            s = child.firstChild().toElement().text();
            ((ElectronBox *)childrenFind("#2#"))->setStatus(s);
            qDebug("child1 text: " + s);
            s = child.lastChild().toElement().text();
            ((ElectronBox *)childrenFind("#3#"))->setStatus(s);
            qDebug("child2 text: " + s);
        }
    }
}
