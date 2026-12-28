// Five2: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include "askeditconst.h"

void Five2::setSpace()
{
    box1->setHspace(13);
    box1->setVspace(20);
}

void Five2::addBox()
{
    box1 = BBox::createSmallBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

Five2::Five2(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 10, scale * 17);
    setminiSize(scale * 10, scale * 17);
    addBox();
    resize();
    mainChild = box1;
}

void Five2::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol(handle));
    p.drawLine(x, y + 17, x + box1->getWidth() + 10, y + 17);
    p.drawText(x + (box1->getWidth() + 6) / 2, y + 15, "d");
    p.drawText(x, y + (box1->getHeight() - 16) / 2 + 35, "d");
    box1->setLocation(x + 13, y + 20);
    box1->paint(p);
}

void Five2::allotMathML_to_children(QDomNode node)
{
    QDomNodeList list = node.firstChild().lastChild().childNodes();
    childrenFind("#1#")->setMathMLParseTemplet(MathMLParseTemplet("#1#", QStringList(), "mo", QString::null, QStringList()));
    childrenFind("#1#")->allotMathML_to_children(list);
}
