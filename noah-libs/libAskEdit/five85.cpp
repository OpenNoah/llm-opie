// Five85: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qtextcodec.h>

void Five85::setSpace()
{
    box1->setHspace(box2->getWidth() + 16);
    box1->setVspace(box2->getHeight() / 2);
    box2->setHspace(box1->getWidth() + 16);
}

void Five85::allotMathML_to_children(QDomNode node)
{
    QDomNodeList list1 = node.firstChild().lastChild().childNodes();
    QDomNodeList list2 = node.lastChild().childNodes();
    childrenFind("#1#")->allotMathML_to_children(list1);
    childrenFind("#2#")->allotMathML_to_children(list2);
}

void Five85::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol2(handle));
    int left = x + 2;
    p.drawText(left, y + box2->getHeight() / 2 + 6, QTextCodec::codecForName("gb2312")->toUnicode("∏"));
    left += 17;
    box1->setLocation(left, y + box2->getHeight() / 2);
    left += box1->getWidth() + 2;
    box2->setLocation(left, y);
    box1->paint(p);
    box2->paint(p);
}

void Five85::addBox()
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

Five85::Five85(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 19, scale * 12);
    setminiSize(scale * 19, scale * 12);
    addBox();
    resize();
    mainChild = box2;
    box1->setEast(box2);
    box2->setWest(box1);
}
