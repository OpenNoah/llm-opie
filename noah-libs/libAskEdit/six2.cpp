// Six2: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"

#include <qpainter.h>

void Six2::setSpace()
{
    box1->setVspace(box2->getHeight() + 5);
}

void Six2::paint(QPainter &p)
{
    SymbolBox::paint(p);
    box1->setLocation(x + (width - box1->getWidth()) / 2, y);
    box1->paint(p);
    box2->setLocation(x + (width - box2->getWidth()) / 2, y + box1->getHeight() + 5);
    box2->paint(p);
}

void Six2::init()
{
    int scale = handle->getScale();
    setSize(scale * 5, scale * 23);
    setminiSize(scale * 5, scale * 23);
    addBox();
    resize();
    mainChild = box1;
    box1->setSouth(box2);
    box2->setNorth(box1);
}

Six2::Six2(InputHandle *handle, const QString &tag)
    : SymbolBox(handle)
{
    init();
    mathTag = tag;
}

Six2::Six2(InputHandle *handle)
    : SymbolBox(handle)
{
    init();
}

void Six2::addBox()
{
    box1 = BBox::createStandardBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
    box2 = BBox::createStandardBox(handle);
    box2->setID("#2#");
    box2->setParent(this);
    childrenAppend(box2->getID(), box2);
}

void Six2::allotMathML_to_children(QDomNode node)
{
    QDomNodeList rows = node.childNodes();
    int n = 1;
    for (uint i = 0; i < rows.length(); i++) {
        QDomNode row = rows.item(i);
        QDomNodeList cells = row.childNodes();
        for (uint j = 0; j < cells.length(); j++) {
            QDomNode cell = cells.item(j);
            BBox *box = childrenFind(QString("#") + QString::number(n) + QString("#"));
            box->allotMathML_to_children(cell.childNodes());
            n++;
        }
    }
}
