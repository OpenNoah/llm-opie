// Negative1: a symbol of the formula (libAskEdit.so).
#include "symbols.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "mathmltemplets.h"

#include <qpainter.h>

Negative1::Negative1(InputHandle *handle)
    : SymbolBox(handle)
{
}

Negative1 *Negative1::createNegative1(InputHandle *handle)
{
    Negative1 *box = new Negative1(handle);
    box->setSize(14, 14);
    box->setminiSize(14, 14);
    box->setFont(InputFont::getSmallFont(handle));
    box->setMathTag(MT_NEGATIVE1);
    return box;
}

void Negative1::paint(QPainter &p)
{
    p.setFont(font);
    p.drawText(x, y + handle->getScale() * 6, "-1");
}
