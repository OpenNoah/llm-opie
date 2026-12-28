// Five3: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "symtable.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qframe.h>

void Five3::setSpace()
{
    box1->setHspace(13);
    box1->setVspace(20);
}

void Five3::addBox()
{
    box1 = BBox::createSmallBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
}

Five3::Five3(InputHandle *handle)
    : SymbolBox(handle)
{
    int scale = handle->getScale();
    setSize(scale * 11, scale * 18);
    setminiSize(scale * 11, scale * 18);
    addBox();
    resize();
    mainChild = box1;
}

void Five3::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol(handle));
    QString s = SymTable::getValue("0506");
    p.drawText(x + (box1->getWidth() + 6) / 2, y + 15, s);
    p.drawText(x, y + (box1->getHeight() - 16) / 2 + 35, s);
    p.drawLine(x, y + 17, x + box1->getWidth() + 10, y + 17);
    box1->setLocation(x + 13, y + 19);
    box1->paint(p);
}

void Five3::allotMathML_to_children(QDomNode node)
{
    QDomNodeList list = node.firstChild().lastChild().childNodes();
    childrenFind("#1#")->setMathMLParseTemplet(MathMLParseTemplet("#1#", QStringList(), "mo", QString::null, QStringList()));
    childrenFind("#1#")->allotMathML_to_children(list);
}
