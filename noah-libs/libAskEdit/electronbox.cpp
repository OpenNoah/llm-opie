// ElectronBox: a symbol of the formula (libAskEdit.so).
#include "electronbox.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

#include <qpainter.h>

bool ElectronBox::isElectronBox()
{
    return 1;
}

void ElectronBox::click()
{
    status++;
    if (status > 2)
        status = 0;
}

void ElectronBox::setStatus(long n)
{
    if (n >= 0 && n <= 2)
        status = n;
    else
        status = 0;
}

QString ElectronBox::getMathML()
{
    return mathTag;
}

void ElectronBox::setStatus(const QString &s)
{
    setStatus(s.toInt());
}

void ElectronBox::paint(QPainter &p)
{
    BBox::paint(p);
    int cx = x + (width - 2) / 2;
    int cy = y + (height - 2) / 2;
    switch (status) {
    case 1:
        p.drawArc(cx, cy, 2, 2, 0, 360 * 16);
        setMathTag(MT_VALUE1);
        break;
    case 2:
        p.drawLine(x, y, x + width, y + height);
        p.drawLine(x, y + height, x + width, y);
        setMathTag(MT_VALUE2);
        break;
    default:
        setMathTag(MT_VALUE0);
        break;
    }
}

ElectronBox::ElectronBox(InputHandle *handle)
    : BBox(handle)
{
    status = 0;
    setEditable(FALSE);
    setSize(8, 8);
    setminiSize(8, 8);
    setMathTag(MT_VALUE0);
}
