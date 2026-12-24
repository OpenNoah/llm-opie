// A circle: base of all circles, fans and circle-like shapes.

#include "dmscolortable.h"
#include "dmsnames.h"
#include "dmscolors.h"
#include <iostream>     // vendor: not used

#include <math.h>
#include <qpainter.h>

#include "dmscircle.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmshostinit.h"

// larger circles are not drawn
#ifdef NOAH_HOST_PORT
#define MAX_RADIUS (gDrawWidth + gDrawHeight)
#else
#define MAX_RADIUS 400
#endif

#ifndef __mips__
// Three points on one line have no center: the vendor deletes it and then saves through the null pointer. Here a hidden
// point takes its place in the file, and is skipped when the file is read again.
static void saveNoCenter(QCanvas *canvas, QDataStream &s)
{
    DMSPoint none(canvas);
    none.setDmsHide(true);
    none.saveBaseAttr(s);
}
static void skipNoCenter(QCanvas *canvas, QDataStream &s)
{
    DMSPoint none(canvas);
    none.loadBaseAttr(s);
    none.setDmsHide(true);
}
#endif

DMSCircle::DMSCircle(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasEllipse(canvas), m_408(0)
{
    SetFocus(false);
    DMSBaseAttribute::setDmsColor(s_colorCircle);
    DMSBaseAttribute::setDmsLineWidth(1);
    setDmsBrush(QBrush(dmsColor(), NoBrush));
    m_364 = true;
    m_368 = 0;
    m_416 = 0;
    m_424 = 0;
    m_384 = 0;
    m_376 = 0;
}

void DMSCircle::compute()
{
    ComputePoint();
    if (dmsNameShown()) {
        QCanvasItem *name = dmsNameItem();
        if (name) {
            name->setX(m_368 - m_384);
            name->setY(m_376 + m_384);
        }
    }
    if (dmsHideExp()) {
        if (!dmsExist())
            return;
        QString exp;
        if (m_72 == 1)
            exp = FormExpession1();
        else
            exp = FormExpession0();
        setExpression(exp);
        setFormulaPos(dmsInt(m_368 - m_384 + 16), dmsInt(m_376 + m_384));
    }
    setModified(false);
}

// (x-a)^2+(y-b)^2=r^2
QString DMSCircle::FormExpession0()
{
    double x = ScreenXtoX(m_368);
    double y = ScreenYtoY(m_376);
    double r = m_384 / DmsZoom;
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
    return exp;
}

// x^2+y^2+dx+ey+f=0. Vendor bug: d and e have the wrong sign.
QString DMSCircle::FormExpession1()
{
    double x = ScreenXtoX(m_368);
    double y = ScreenYtoY(m_376);
    double r = m_384 / DmsZoom;
#ifdef NOAH_HOST_PORT
    double d = -2 * x;
    double e = -2 * y;
#else
    double d = 2 * x;
    double e = 2 * y;
#endif
    double f = x * x + y * y - r * r;
    QString exp("x^2+y^2");
    if (fabs(d) > 0.01) {
        if (d > 0)
            exp += QString("+");
        exp += QString::number(d, 'g', 2) + "x";
    }
    if (fabs(e) > 0.01) {
        if (e > 0)
            exp += QString("+");
        exp += QString::number(e, 'g', 2) + "y";
    }
    if (fabs(f) > 0.01) {
        if (f > 0)
            exp += QString("+");
        exp += QString::number(f, 'g', 2);
    }
    exp += QString("=0");
    return exp;
}

void DMSCircle::setCenter(DMSPoint *point)
{
    m_408 = point;
    m_368 = point->m_368;
    m_376 = point->m_376;
    point->AddToList(this);
    m_364 = false;
    m_432 = m_408->dmsName();
}

void DMSCircle::setisshowcenter(bool on)
{
    if (m_432 == "")
        m_432 = allotName(NamePoint);
    if (m_408)
        m_408->setDmsHideAndEnable(on);
}

DMSCircle::~DMSCircle()
{
    if (m_364) {
        if (m_408) {
            delete m_408;
            m_408 = 0;
        }
    } else {
        if (m_408)
            m_408->RemovefromList(this);
    }
}

void DMSCircle::setCenter(double x, double y)
{
    if (!m_408) {
        m_408 = new DMSPoint(canvas());
        m_408->AddToList(this);
        m_408->setDmsHide(true);
        m_432 = m_408->dmsName();
    }
    m_408->setXY(x, y, true);
}

void DMSCircle::drawShape(QPainter &p)
{
    setCircleName();
    int a1 = angleStart();
    int a2 = angleLength();
    int w = width();
    int h = height();
    if (!m_408)
        return;
    if (dmsTrace()) {
        if (m_pTracePixmap) {
            QPainter painter(m_pTracePixmap->getPixmap());
            QPen pen(dmsPen());
            pen.setColor(pen.color().light(150));
            pen.setWidth(1);
            painter.setPen(pen);
            QBrush brush(dmsBrush());
            if (dmsFillMode() == 2) {
                brush.setStyle(SolidPattern);
                painter.setRasterOp(XorROP);
                brush.setColor(brush.color().dark(200));
                painter.setPen(NoPen);
            }
            painter.setBrush(brush);
            if (m_384 > MAX_RADIUS)
                return;
            if (a1 == 0 && a2 == 16 * 360)
                painter.drawEllipse(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h);
            else
                painter.drawPie(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, a1, a2);
        }
    }
    QBrush brush(dmsBrush());
    RasterOp rop = p.rasterOp();
    if (brush.style() != NoBrush)
        p.setRasterOp((RasterOp)m_120);
    else
        p.setRasterOp(CopyROP);
    p.setBrush(dmsBrush());
    p.setPen(dmsPen());
    if (m_384 > MAX_RADIUS)
        return;
    if (a1 == 0 && a2 == 16 * 360)
        p.drawEllipse(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h);
    else
        p.drawPie(dmsPix(x() - w / 2.0 + 0.5), dmsPix(y() - h / 2.0 + 0.5), w, h, a1, a2);
    p.setRasterOp(rop);
}

// blinks red and yellow
void DMSCircle::AnimateFocus(int count, int interval)
{
    if (dmsBlinks() <= 0)
        m_40 = dmsPen();
    setDmsBlinks(count);
    startTimer(interval);
}

void DMSCircle::timerEvent(QTimerEvent *)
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

void DMSCircle::getHandlePoint(QList<DMSPoint> &list)
{
    getCenter();
    list.append(m_408);
}

void DMSCircle::load(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        double value;
        s >> value;
        m_384 = value * DmsZoom;
        s >> value;
        m_368 = XtoScreenX(value);
        s >> value;
        m_376 = YtoScreenY(value);
        int flag;
        s >> flag;
        m_364 = (flag == 1);
        s >> flag;
    }
    DMSBaseAttribute::load(s);
    compute();
    getCenter();
    if (dmsShown())
        QCanvasEllipse::show();
    if (version > 0) {
        if (m_364) {
            s >> m_432;
#ifdef __mips__
            if (m_408) {
                m_408->loadBaseAttr(s);
            } else {
                bLoadSuccess = false;
                qWarning("load DMSVectorOP first Line !!!");
                return;
            }
#else
            if (!m_408)
                skipNoCenter(canvas(), s);
            else
                m_408->loadBaseAttr(s);
#endif
        }
    }
}

DMSPoint *DMSCircle::getCenter()
{
    if (!m_408) {
        m_408 = new DMSPoint(canvas());
        m_408->setXY(0, 0, true);
        m_408->AddToList(this);
        m_408->setDmsHide(true);
    }
    return m_408;
}

void DMSCircle::ComputePoint()
{
    if (m_408 && m_364) {
        if (dmsExist()) {
            m_408->setExist(true);
        } else {
            m_408->setExist(false);
            return;
        }
    }
    if (m_408) {
        m_368 = m_408->m_368;
        m_376 = m_408->m_376;
    }
    move(m_368, m_376);
    double size = m_384 * 2;
    if (size - dmsInt(size) >= 0.55)
        size += 0.5;
    if (size < 1000)
        setSize(dmsPix(size), dmsPix(size));
}

void DMSCircle::save(QDataStream &s)
{
    s << 1;             // version
    s << m_384 / DmsZoom;
    s << ScreenXtoX(m_368);
    s << ScreenYtoY(m_376);
    s << (int)m_364;
    s << 1;
    DMSBaseAttribute::save(s);
    if (m_364) {
        s << m_432;
#ifndef __mips__
        if (!m_408)
            saveNoCenter(canvas(), s);
        else
#endif
        m_408->saveBaseAttr(s);
    }
}

void DMSCircle::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << (int)m_364;
    s << 1;
    DMSBaseAttribute::saveBaseAttr(s);
    if (m_364) {
        s << m_432;
#ifndef __mips__
        if (!m_408)
            saveNoCenter(canvas(), s);
        else
#endif
        m_408->saveBaseAttr(s);
    }
}

void DMSCircle::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    if (version > 0) {
        int flag;
        s >> flag;
        m_364 = (flag == 1);
        s >> flag;
    }
    DMSBaseAttribute::loadBaseAttr(s);
    if (version > 0) {
        if (m_364) {
            s >> m_432;
#ifndef __mips__
            if (!m_408)
                skipNoCenter(canvas(), s);
            else
#endif
            m_408->loadBaseAttr(s);
        }
    }
}

void DMSCircle::SetFocus(bool on)
{
    if (on) {
        setDmsPen(QPen(s_colorFocus, 0, SolidLine));
        m_436 = s_colorFocus;
    } else {
        setDmsPen(QPen(s_colorCircle, 0, SolidLine));
        m_436 = s_colorCircle;
    }
}

void DMSCircle::setCenterXY(double x, double y)
{
    m_408->setModified(true);
    m_368 = x;
    m_376 = y;
}

void DMSCircle::setCircleName()
{
}

void DMSCircle::setXYArea()
{
    setXYRadius();
    m_416 = M_PI * m_392 * m_392;
}

void DMSCircle::setXYCircle()
{
    setXYRadius();
    m_424 = 2 * M_PI * m_392;
}

void DMSCircle::setXYRadius()
{
    m_392 = m_384 / DmsZoom;
}

void DMSCircle::updateItem()
{
}

void DMSCircle::setRadius(double r)
{
    m_384 = r;
    m_392 = r / DmsZoom;
    setModified(true);
}

void DMSCircle::setDmsRelHide(bool hide)
{
    if (m_364 && m_408)
        m_408->setDmsHide(hide);
}

bool DMSCircle::getisshowcenter()
{
    if (m_408)
        return m_408->m_164;
    return false;
}
