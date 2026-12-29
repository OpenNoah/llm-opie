// An arc: base of all arcs.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"

#include <qpainter.h>

#include "dmsarc.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmshostinit.h"

DMSArc::DMSArc(QCanvas *canvas)
    : QCanvasEllipse(canvas), DMSBaseAttribute(canvas), m_408(0), m_412(0), m_416(0)
{
    setVisible(false);
    m_376 = 1;
    m_457 = true;
    m_392 = 0;
    m_384 = 0;
    m_432 = 0;
    m_400 = 0;
    m_368 = 0;
    m_372 = 0;
    m_440 = 0;
    DMSBaseAttribute::setDmsColor(s_colorArc);
    DMSBaseAttribute::setDmsLineWidth(1);
    setDmsPen(QPen(s_colorArc, 1, SolidLine));
    m_448 = 0;
}

DMSArc::~DMSArc()
{
    if (m_457) {
        if (m_408) {
            delete m_408;
            m_408 = 0;
        }
    }
}

void DMSArc::ComputePoint()
{
    if (m_408) {
        m_384 = m_408->m_368;
        m_392 = m_408->m_376;
    }
    move(m_384, m_392);
    setSize(dmsPix(m_400) * 2, dmsPix(m_400) * 2);
}

void DMSArc::compute()
{
    ComputePoint();
    if (dmsNameShown()) {
        QCanvasItem *name = dmsNameItem();
        if (name) {
            name->setX(m_384);
            name->setY(m_392 + 16);
        }
    }
    if (dmsHideExp()) {
        if (!dmsExist())
            return;
        double x = ScreenXtoX(m_384);
        double y = ScreenYtoY(m_392);
        double r = m_400 / DmsZoom;
        QString exp;
        if (x < -0.01)
            exp += "(x+" + QString::number(-x, 'g', 2) + ")^2+";
        else if (x > 0.01)
            exp += "(x-" + QString::number(x, 'g', 2) + ")^2+";
        else
            exp += QString("x^2+");
        if (y < -0.01)
            exp += "(y+" + QString::number(-y, 'g', 2) + ")^2";
        else if (y > 0.01)
            exp += "(y-" + QString::number(y, 'g', 2) + ")^2";
        else
            exp += QString("y^2");
        exp += "=" + QString::number(r * r, 'g', 2);
        setExpression(exp);
        setFormulaPos(dmsInt(m_384 + 16), dmsInt(m_392 + 16));
    }
    setModified(false);
}

void DMSArc::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(dmsBrush());
    drawShape(p);
    if (dmsTrace() && m_pTracePixmap) {
        QPainter painter;
        painter.begin(m_pTracePixmap->getPixmap());
        QPen pen(dmsPen());
        pen.setColor(pen.color().dark(200));
        pen.setWidth(1);
        painter.setPen(pen);
        QBrush brush(dmsBrush());
        brush.setColor(brush.color().dark(200));
        if (dmsFillMode() == 2) {
            painter.setRasterOp(XorROP);
            brush.setStyle(Dense3Pattern);
        }
        painter.setBrush(brush);
        if (!m_408)
            return;
        int a1 = angleStart();
        int a2 = angleLength();
        int w = width();
        int h = height();
        painter.drawArc(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, a1, a2);
        painter.end();
    }
}

void DMSArc::drawShape(QPainter &p)
{
    if (!m_408)
        return;
    int a1 = angleStart();
    int a2 = angleLength();
    int w = width();
    int h = height();
    p.drawArc(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, a1, a2);
}

// blinks red and yellow
void DMSArc::AnimateFocus(int count, int interval)
{
    if (dmsBlinks() <= 0)
        m_40 = dmsPen();
    setDmsBlinks(count);
    startTimer(interval);
}

void DMSArc::timerEvent(QTimerEvent *)
{
    int count = dmsBlinks();
    setDmsColor(count & 1 ? Qt::red : Qt::yellow);
    count--;
    setDmsBlinks(count);
    if (count <= 0) {
        killTimers();
        setDmsPen(m_40);
        setDmsBlinks(0);
    }
    if (canvas())
        canvas()->update();
}

void DMSArc::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
}

DMSPoint *DMSArc::getCenter()
{
    if (!m_408) {
        m_408 = new DMSPoint(canvas());
        m_408->AddToList(this);
        m_408->setDmsHide(false);
        m_408->m_412 = 0;
    }
    return m_408;
}

void DMSArc::setCenter(DMSPoint *point)
{
    m_408 = point;
    point->AddToList(this);
    m_384 = m_408->m_368;
    m_392 = m_408->m_376;
}

void DMSArc::setFirstPoint(DMSPoint *point)
{
    m_412 = point;
    point->AddToList(this);
}

void DMSArc::setSecondPoint(DMSPoint *point)
{
    m_416 = point;
    point->AddToList(this);
    setModified(true);
}

void DMSArc::save(QDataStream &s)
{
    s << 2;             // version
    s << m_400 / DmsZoom;
    s << ScreenXtoX(m_384);
    s << ScreenYtoY(m_392);
    s << m_376;
    DMSBaseAttribute::save(s);
}

void DMSArc::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        double value;
        s >> value;
        m_400 = value * DmsZoom;
        s >> value;
        m_384 = XtoScreenX(value);
        s >> value;
        m_392 = YtoScreenY(value);
    }
    if (version > 1)
        s >> m_376;
    DMSBaseAttribute::load(s);
    ComputePoint();
    if (dmsShown())
        QCanvasEllipse::show();
}

void DMSArc::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSArc::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
}

void DMSArc::setDmsRelHide(bool hide)
{
    if (m_408)
        m_408->setDmsHide(hide);
}

void DMSArc::setXYArc()
{
}

void DMSArc::setXYCircle()
{
}

void DMSArc::setXYRadius()
{
    m_440 = 0;
}

void DMSArc::setArcName()
{
}

void DMSArc::setSecondPoint(double x, double y)
{
    if (m_416)
        m_416->setXY(x, y, true);
}

void DMSArc::setFirstPoint(double x, double y)
{
    if (m_412)
        m_412->setXY(x, y, true);
}

void DMSArc::updateItem()
{
}

void DMSArc::setArc()
{
}

void DMSArc::SwapFirstAndSecondPoints()
{
    DMSPoint *point = m_412;
    m_412 = m_416;
    m_416 = point;
}
