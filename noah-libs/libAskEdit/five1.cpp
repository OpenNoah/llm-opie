// Five1: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qtextcodec.h>

void Five1::setSpace()
{
    if (box1->getWidth() > box2->getWidth())
        box1->setHspace(box2->getWidth() + 16);
    else
        box2->setHspace(box1->getWidth() + 16);
    if (box1->getHeight() > box2->getHeight())
        box1->setVspace(17);
    if (box1->getHeight() < box2->getHeight())
        box2->setVspace(17);
}

void Five1::paint(QPainter &p)
{
    SymbolBox::paint(p);
    p.setFont(InputFont::getSymbol(handle));
    int w = box1->getWidth();
    int h1 = box1->getHeight();
    int h2 = box2->getHeight();
    p.drawText(x + width / 2 - 12, y + 16, "lim");
    p.setFont(InputFont::getSmallFont(handle));
    if (h1 > h2) {
        p.drawText(x + w + 2, y + h1 / 2 + 22, QTextCodec::codecForName("gb2312")->toUnicode("→"));
        box1->setLocation(x, y + 17);
        box1->paint(p);
        box2->setLocation(x + w + 14, y + (h1 - h2) / 2 + 17);
        box2->paint(p);
    } else {
        p.drawText(x + w + 2, y + h2 / 2 + 22, QTextCodec::codecForName("gb2312")->toUnicode("→"));
        box1->setLocation(x, y + (h2 - h1) / 2 + 17);
        box1->paint(p);
        box2->setLocation(x + w + 14, y + 17);
        box2->paint(p);
    }
}

void Five1::addBox()
{
    box1 = BBox::createSmallBox(handle);
    box1->setID("#1#");
    box1->setParent(this);
    childrenAppend(box1->getID(), box1);
    box2 = BBox::createSmallBox(handle);
    box2->setID("#2#");
    box2->setParent(this);
    childrenAppend(box2->getID(), box2);
}

Five1::Five1(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(16, 30);
    setminiSize(16, 30);
    addBox();
    resize();
    mainChild = box1;
    box1->setEast(box2);
    box2->setWest(box1);
}

QDomNodeList Five1::breakNodelist(QDomNode node, const QString &tag, const QString &value, int part)
{
    qDebug(node.nodeName().latin1());
    QDomNodeList list = node.childNodes();
    qDebug("%d", list.count());
    bool found = FALSE;
    for (int i = 0; i < list.count(); i++) {
        qDebug("%d", list.count());
        QDomNode child = list.item(i);
        qDebug(child.nodeName().latin1());
        if (part == 0) {
            if (!found && child.isElement() && !child.firstChild().isNull() && child.firstChild().isText() && child.nodeName() == tag && child.firstChild().nodeValue() == value)
                found = TRUE;
            if (found) {
                node.removeChild(list.item(i));
                i--;
                if (i >= (int)list.count())
                    break;
            }
        } else {
            node.removeChild(list.item(i));
            i--;
            if (i >= (int)list.count()) {
                qDebug("%d", list.count());
                break;
            }
            if (child.isElement() && !child.firstChild().isNull() && child.firstChild().isText() && child.nodeName() == tag && child.firstChild().nodeValue() == value)
                break;
        }
    }
    return list;
}

void Five1::allotMathML_to_children(QDomNode node)
{
    QDomNode last = node.lastChild();
    qDebug(last.nodeName().latin1());
    QDomNodeList list1 = breakNodelist(last.cloneNode(), "mo", "&rarr;", 0);
    qDebug("%d", list1.length());
    QDomNodeList list2 = breakNodelist(last.cloneNode(), "mo", "&rarr;", 1);
    qDebug("%d", list1.length());
    childrenFind("#1#")->allotMathML_to_children(list1);
    childrenFind("#2#")->allotMathML_to_children(list2);
}
