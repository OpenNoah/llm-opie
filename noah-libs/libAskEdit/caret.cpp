// The caret of the formula (libAskEdit.so).
#include "caret.h"
#include "bbox.h"
#include "inputhandle.h"
#include "inputcolor.h"
#include "askeditconst.h"

#include <qpainter.h>

Caret::Caret(InputHandle *handle)
{
    visible = TRUE;
    blinkRate = 2;
    width = BOX_MIN_WIDTH;
    height = BOX_MIN_HEIGHT;
    x = 0;
    y = 0;
    lightColor = InputColor_caretLight;
    darkColor = InputColor_caretDark;
    this->handle = handle;
}

long Caret::getBlinkRate()
{
    return blinkRate;
}

QPoint Caret::getMagicCaretPosition()
{
    return magicCaretPosition;
}

bool Caret::isSelectionVisible()
{
    return selectionVisible;
}

void Caret::setSelectionVisible(bool b)
{
    selectionVisible = b;
}

bool Caret::isVisible()
{
    return visible;
}

void Caret::setVisible(bool b)
{
    visible = b;
}

// RE: vendor: empty.
void Caret::moveDot(long)
{
}

void Caret::setBlinkRate(long rate)
{
    blinkRate = rate;
}

void Caret::setMagicCaretPosition(const QPoint &p)
{
    magicCaretPosition = p;
}

long Caret::getHeight()
{
    return height;
}

void Caret::setHeight(long height)
{
    this->height = height;
}

QPoint Caret::getLocation()
{
    return QPoint(x, y);
}

void Caret::setLocation(long x, long y)
{
    this->x = x;
    this->y = y;
}

QSize Caret::getSize()
{
    return QSize(width, height);
}

void Caret::setSize(long width, long height)
{
    this->width = width;
    this->height = height;
}

long Caret::getWidth()
{
    return width;
}

void Caret::setWidth(long width)
{
    this->width = width;
}

long Caret::getX()
{
    return x;
}

void Caret::setX(long x)
{
    this->x = x;
}

long Caret::getY()
{
    return y;
}

void Caret::setY(long y)
{
    this->y = y;
}

void Caret::setBounds(long x, long y, long width, long height)
{
    this->x = x;
    this->y = y;
    this->width = width;
    this->height = height;
}

// A line under the box and one at the place in the text; each call takes the other colour.
void Caret::paint(QPainter &p)
{
    if (visible)
        p.setPen(lightColor);
    else
        p.setPen(darkColor);
    visible = !visible;
    BBox *box = handle->getCurrentBox();
    int cx = box->getCaretX() + box->getX();
    int cy = box->getCaretY() + box->getY();
    int bx = box->getX();
    int by = box->getY() + box->getHeight();
    p.drawLine(bx, by, bx + box->getWidth(), by);
    p.drawLine(cx, cy, cx, cy + box->getHeight());
}

QString Caret::toString()
{
    return QString("Caret: [x=") + QString::number(x) + " | y=" + QString::number(y) + " | width=" + QString::number(width) + " | height=" + QString::number(height) + "]";
}
