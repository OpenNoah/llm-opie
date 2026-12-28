// A single sign (fu hao): a character of the font of symbols, or a picture when the table has none (libAskEdit.so).
#include "fuhao.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "symtable.h"

#include <qpainter.h>
#include <qfontmetrics.h>

FuHao::FuHao(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(16, 23);
    setminiSize(16, 23);
    setFont(InputFont::getSymbol(handle));
    addBox();
    resize();
}

FuHao *FuHao::createFuHao(InputHandle *handle, const QString &key)
{
    FuHao *box = new FuHao(handle);
    box->setKey(key);
    return box;
}

FuHao *FuHao::createFuHao(InputHandle *handle, const QString &key, const QString &tag)
{
    FuHao *box = new FuHao(handle);
    box->setKey(key);
    box->setMathTag(tag);
    return box;
}

void FuHao::setKey(const QString &key)
{
    this->key = key;
}

void FuHao::paint(QPainter &p)
{
    SymbolBox::paint(p);
    if ("" == key)
        return;
    QString s = SymTable::getValue(key);
    if (s == "") {
        if (selection)
            drawSelectionPixmap(p, key);
        else
            drawNormalPixmap(p, key);
    } else {
        p.setFont(InputFont::getSymbol(handle));
        int w = getStringBounds(s).width();
        int ascent = QFontMetrics(font).ascent();
        p.drawText(x + (width - w) / 3, y + ascent, s);
    }
}
