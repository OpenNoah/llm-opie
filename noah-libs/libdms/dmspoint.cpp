// The point: base of all points of a drawing, and the ends of lines and corners of polygons.

#include <iostream>     // vendor: not used
#include "dmscolors.h"
#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include <qpainter.h>

#include "dmscanvas.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmshostinit.h"
#include <qapplication.h>  // not needed; with it the compiler makes the same code as the vendor's

static QColor s_colorSelected(Qt::blue);    // not used
QColor DISSELECTEDCOLOR(Qt::black);
std::vector<PointeAttribute *> *DMSPoint::m_pPointList;

DMSPoint::DMSPoint(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasEllipse(canvas)
{
    if (isIntegerPoint == 1)
        m_444 = 1;
    else
        m_444 = 0;
    SetFocus(false);
    setDmsBrush(QBrush(Qt::red));
    setDmsColor(s_colorPoint);
    setDmsLineWidth(3);
    m_484 = false;
    m_416 = false;
    m_384 = 0;
    m_392 = 0;
    m_412 = 1;
    m_448 = 0;
}

DMSPoint::~DMSPoint()
{
}

int DMSPoint::rtti() const
{
    return 769;
}

// The place on the screen, limited to -500 ... 1000. With m_484 the point stays on whole
// coordinates.
void DMSPoint::setXY(double x, double y, bool store)
{
    if (x > 1000)
        x = 1000;
    else if (x < -500)
        x = -500;
    if (y > 1000)
        y = 1000;
    else if (y < -500)
        y = -500;
    if (m_484) {
        double dx = x;
        double dy = y;
        ScreenXYtoXY(&dx, &dy);
        if (fabs(dx - dmsInt(dx)) >= 0.5)
            dx = dmsInt(dx) + dx / fabs(dx);
        else
            dx = dmsInt(dx);
        if (fabs(dy - dmsInt(dy)) >= 0.5)
            dy = dmsInt(dy) + dy / fabs(dy);
        else
            dy = dmsInt(dy);
        XYtoScreenXY(&dx, &dy);
        x = dx;
        y = dy;
        m_392 = ScreenXtoX(x);
        m_384 = ScreenYtoY(y);
    }
    m_368 = x;
    m_376 = y;
    QCanvasEllipse::move(dmsInt(m_84 / 2 + x), dmsInt(y + m_84 / 2));
    if (m_132) {
        if (m_440.count() > 2000)
            m_440.clear();
        m_440.append(QPoint(dmsPix(m_368), dmsPix(m_376)));
    }
    if (store) {
        m_392 = ScreenXtoX(m_368);
        m_384 = ScreenYtoY(m_376);
    }
    setModified(true);
}

void DMSPoint::setRightXY(double x, double y)
{
    m_392 = x;
    m_384 = y;
    RectifyXY();
}

// the place on the screen after the axes have changed
void DMSPoint::RectifyXY()
{
    m_368 = XtoScreenX(m_392);
    m_376 = YtoScreenY(m_384);
    setXY(m_368, m_376, false);
}

void DMSPoint::draw(QPainter &p)
{
    if (m_132 && m_pTracePixmap) {
        QPainter trace(m_pTracePixmap->getPixmap());
        QPen pen(m_100);
        pen.setWidth(1);
        trace.setPen(pen);
        trace.setBrush(dmsBrush());
        trace.setBrush(dmsPen().color());
        switch (m_228) {
        case 0:
            trace.drawEllipse(dmsPix(QCanvasEllipse::x() - 1 + 0.5), dmsPix(QCanvasEllipse::y() - 1 + 0.5), 2, 2);
            break;
        case 1:
            trace.drawLine(dmsPix(m_424), dmsPix(m_432), dmsPix(m_368), dmsPix(m_376));
            m_440.clear();
            break;
        case 2:
            break;
        default:
            trace.drawEllipse(dmsPix(QCanvasEllipse::x() - 1 + 0.5), dmsPix(QCanvasEllipse::y() - 1 + 0.5), 2, 2);
            m_440.clear();
            break;
        }
    }
    m_424 = m_368;
    m_432 = m_376;
    int size = m_84;
    QColor color = m_92;
    if (m_416)
        color = s_colorConstrainPoint;
    else if (m_412 == 0)
        color = s_colorMPoint;
    draw(p, dmsPix(m_368), dmsPix(m_376), getCurrrntPoint(size), color);
}

void DMSPoint::draw(QPainter &p, int x, int y, PointeAttribute *shape, QColor color)
{
    int size = shape->size;
    int width = size * 2 - 1;
    unsigned char *pixels = shape->pixels;
    p.setPen(color);
    int left = x - size;
    unsigned int top = y - size;
    for (int i = 1; i <= width; i++) {
        for (int j = 1; j <= width; j++) {
            if (pixels[(i - 1) * width + j - 1])
                p.drawPoint(left + j, top + i);
        }
    }
}

PointeAttribute *DMSPoint::getCurrrntPoint(unsigned char size)
{
    if (!m_pPointList)
        m_pPointList = new std::vector<PointeAttribute *>;
    if (m_pPointList) {
        std::vector<PointeAttribute *>::iterator it;
        for (it = m_pPointList->begin(); it != m_pPointList->end(); ++it) {
            if ((*it)->size == size)
                return *it;
        }
    }
    return CreatePoint(size);
}

// a filled circle
PointeAttribute *DMSPoint::CreatePoint(unsigned char size)
{
    int width = size * 2 - 1;
    PointeAttribute *shape = new PointeAttribute;
    shape->size = size;
    shape->pixels = new unsigned char[width * width];
    memset(shape->pixels, 0, width * width);
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < width; j++) {
            if (sqrt((i - size + 1) * (i - size + 1) + (j - size + 1) * (j - size + 1)) - 0.5 <= size - 1)
                shape->pixels[i * width + j] = 1;
        }
    }
    if (m_pPointList)
        m_pPointList->push_back(shape);
    return shape;
}

void DMSPoint::FreePointVector()
{
    if (m_pPointList) {
        std::vector<PointeAttribute *>::iterator it;
        for (it = m_pPointList->begin(); it != m_pPointList->end(); ++it) {
            PointeAttribute *shape = *it;
            if (shape->pixels)
                delete [] shape->pixels;
            delete shape;
        }
        delete m_pPointList;
        m_pPointList = 0;
    }
}

// the name and the formula follow the point
void DMSPoint::ComputePoint()
{
    if (m_212) {
        if (!m_165)
            return;
        char text[100];
        switch (m_72) {
        case 0:
            sprintf(text, "(%s,%s)", PointSavePos(ScreenXtoX(m_368)).latin1(),
                    PointSavePos(ScreenYtoY(m_376)).latin1());
            setExpression(text);
            break;
        case 1: {
            QString expression("(");
            tag_CDMSPOINT p;
            p.x = ScreenXtoX(m_368);
            p.y = ScreenYtoY(m_376);
            p = DirectorToPolar(p);
            sprintf(text, "%s;", PointSavePos(p.x).latin1());
            expression += QString(text);
            strcpy(text, PointSavePos(p.y).latin1());
            expression += QString(text);
            expression += QString(")");
            setExpression(expression);
            break;
        }
        }
        setFormulaPos(dmsInt(m_368 + 16), dmsInt(m_376));
    }
    if (m_116) {
        QCanvasItem *name = m_128;
        if (name) {
            name->setX(m_368 + m_56);
            name->setY(m_376 + m_64);
        }
    }
}

void DMSPoint::compute()
{
    ComputePoint();
    setModified(false);
    DMSBaseAttribute::compute();
}

void DMSPoint::setModified(bool on)
{
    DMSBaseAttribute::setModified(on);
    if (on)
        ModifyItems();
}

// the objects that depend on the point
void DMSPoint::ModifyItems()
{
    QListIterator<DMSBaseAttribute> it(m_452);
    for (DMSBaseAttribute *item = it.toFirst(); item; item = ++it)
        item->setModified(true);
}

void DMSPoint::AddToList(DMSBaseAttribute *item)
{
    for (int i = 0; i < (int)m_452.count(); i++) {
        if (item == m_452.at(i))
            return;
    }
    m_452.append(item);
}

void DMSPoint::RemovefromList(DMSBaseAttribute *item)
{
#ifndef __mips__
    if (!exists(this))      // vendor: a line takes itself out of the list of a point that is already deleted
        return;
#endif
    m_452.remove(item);
}

// the distance of the name from the point
void DMSPoint::setDetXY(double x, double y)
{
    m_56 = x - m_368;
    m_64 = y - m_376;
    m_128->move(x, y);
}

void DMSPoint::setDmsLineWidth(int width)
{
    setSize(width * 2 - 1, width * 2 - 1);
    m_84 = width;
    m_100.setWidth(width);
}

void DMSPoint::SetFocus(bool on)
{
    DMSBaseAttribute::SetFocus(on);
}

// blinks red and blue
void DMSPoint::AnimateFocus(int count, int interval)
{
    if (m_448 <= 0)
        m_40 = dmsPen();
    m_448 = count;
    startTimer(interval);
}

void DMSPoint::timerEvent(QTimerEvent *)
{
    if (m_448 & 1)
        setDmsColor(Qt::red);
    else
        setDmsColor(Qt::blue);
    m_448--;
    if (m_448 <= 0) {
        killTimers();
        setDmsPen(m_40);
        m_448 = 0;
    }
    if (canvas())
        canvas()->update();
}

void DMSPoint::updateItem()
{
}

void DMSPoint::drawMoveCartoon()
{
}

DMSPoint *DMSPoint::getCopy()
{
    DMSPoint *copy = new DMSPoint(canvas());
    copy->setXY(m_368, m_376, true);
    QString name = dmsName() + "'";
    while (nameCollionCheck(name))
        name += QString("'");
    copy->setDmsNameStr(name);
    m_pDMSObjectList->addToList(copy);
    copy->setDmsHideName(false);
    copy->setDmsHide(false);
    copy->setDmsPen(dmsPen());
    copy->setDmsBrush(dmsBrush());
    return copy;
}

void DMSPoint::save(QDataStream &s)
{
    s << 3;             // version
    s << m_400;
    s << m_392;
    s << m_384;
    s << (int)m_416;
    s << m_412;
    s << m_444;
    s << (int)m_484;
    DMSBaseAttribute::save(s);
}

void DMSPoint::load(QDataStream &s)
{
    int version, i;
    s >> version;
    if (version > 0) {
        s >> m_400;
        s >> m_392;
        s >> m_384;
        m_424 = XtoScreenX(m_392);
        m_432 = YtoScreenY(m_384);
    }
    if (version > 1) {
        s >> i;
        m_416 = i == 1;
        s >> m_412;
        s >> m_444;
    }
    if (version > 2) {
        s >> i;
        m_484 = i == 1;
    }
    DMSBaseAttribute::load(s);
    RectifyXY();
    if (m_117)
        QCanvasEllipse::show();
}

void DMSPoint::saveBaseAttr(QDataStream &s)
{
    s << 5;             // version
    s << m_424;
    s << m_432;
    s << m_400;
    s << m_392;
    s << m_384;
    s << (int)m_416;
    s << m_412;
    s << m_444;
    s << (int)m_484;
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSPoint::loadBaseAttr(QDataStream &s)
{
    int version, i;
    s >> version;
    if (version > 1) {
        s >> m_424;
        s >> m_432;
    }
    if (version > 2) {
        s >> m_400;
        s >> m_392;
        s >> m_384;
        m_424 = XtoScreenX(m_392);
        m_432 = YtoScreenY(m_384);
    }
    if (version > 3) {
        s >> i;
        m_416 = i == 1;
        s >> m_412;
        s >> m_444;
    }
    if (version > 4) {
        s >> i;
        m_484 = i == 1;
    }
    DMSBaseAttribute::loadBaseAttr(s);
    RectifyXY();
}
