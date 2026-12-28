// The base of all symbols that have a picture or boxes of their own (libAskEdit.so).
#include "caret.h"
#include "symbolbox.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "askeditconst.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include "picturedata.h"

#include <qregexp.h>
#include <qfileinfo.h>
#include <qbitmap.h>
#include <stdlib.h>
#include <string.h>

SymbolBox::SymbolBox(InputHandle *handle)
    : BBox(handle)
{
    setEditable(FALSE);
    setFont(InputFont::getSymbol(handle));
}

void SymbolBox::addBox()
{
}

void SymbolBox::setSpace()
{
}

void SymbolBox::paint(QPainter &)
{
    if (selection) {
        QDictIterator<BBox> it(*children);
        it.toFirst();
        while (it.current()) {
            it.current()->setSelection(TRUE);
            ++it;
        }
    }
}

void SymbolBox::resize()
{
    setSize(0, 0);
    setSpace();
    QDictIterator<BBox> it(*children);
    it.toFirst();
    while (it.current()) {
        BBox *box = it.current();
        int w = box->getWidth() + box->getHspace();
        int h = box->getHeight() + box->getVspace();
        if (width < w)
            width = w;
        if (height < h)
            height = h;
        ++it;
    }
    if (width < miniWidth)
        width = miniWidth;
    if (height < miniHeight)
        height = miniHeight;
    if (parent)
        parent->resize();
}

QString SymbolBox::getMathML()
{
    QString s = mathTag;
    QDictIterator<BBox> it(*children);
    it.toFirst();
    while (it.current()) {
        s = s.replace(QRegExp(it.currentKey()), it.current()->getMathML());
        ++it;
    }
    return s;
}

QPixmap SymbolBox::loadPixmap(const QString &name, bool)
{
    char s[255] = "\0";
    strcpy(s, name.latin1());
    strcat(s, ".png");
    QString path(SYMBOL_SYS_PATH + s);
    QString file = qembed_findData(path.latin1());
    return QPixmap(file);
}

void SymbolBox::drawSelectionPixmap(QPainter &p, const QString &name)
{
    QPixmap pix = loadPixmap(name, TRUE);
    p.drawPixmap(x + (width - 18) / 2, y + (height - 18) / 2, pix, (pix.width() - 18) / 2, (pix.height() - 18) / 2, 18, 18);
}

void SymbolBox::drawNormalPixmap(QPainter &p, const QString &name)
{
    QPixmap pix = loadPixmap(name, FALSE);
    p.drawPixmap(x + (width - 18) / 2, y + (height - 18) / 2, pix, (pix.width() - 18) / 2, (pix.height() - 18) / 2, 18, 18);
}

void SymbolBox::allotMathML_to_children(QDomNode node)
{
    MathMLParseTempletList list = getMathMLParseTemplet();
    QDomNodeList nodes = node.childNodes();
    if (list.count() == 1 && list.first().getName() != MT_SKIP_TAG && list.first().getTemplet().count() == 0 && list.first().getType() == -1) {
        BBox *box = children->find("#1#");
        box->setMathMLParseTemplet(list.first());
        handle->setCurrentBox(box);
        box->allotMathML_to_children(node.childNodes());
    } else {
        for (uint i = 0; i < list.count(); i++) {
            MathMLParseTemplet templet = list[i];
            if (templet.getName() == MT_SKIP_TAG)
                continue;
            QDomNode child = nodes.item(i);
            allotMathML_to_child(templet, child, 0);
        }
    }
}

void SymbolBox::allotMathML_to_child(MathMLParseTemplet templet, QDomNode node, int depth)
{
    QDomNodeList nodes = node.childNodes();
    QStringList tags = templet.getTemplet();
    if (depth + 1 >= tags.count()) {
        BBox *box = children->find(templet.getName());
        if (box) {
            box->setMathMLParseTemplet(templet);
            handle->setCurrentBox(box);
            box->allotMathML_to_children(node.childNodes());
        }
    } else {
        for (uint i = 0; i < nodes.length(); i++) {
            if (nodes.item(i).nodeName() == tags[depth])
                allotMathML_to_child(templet, nodes.item(i), depth + 1);
        }
    }
}
