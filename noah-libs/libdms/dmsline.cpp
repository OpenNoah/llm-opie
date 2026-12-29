// The segment between two points, and the base of all other straight objects.

#include "dmscolors.h"
#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef Q_WS_QWS
#include <qgfx_qws.h>
#endif

#ifdef NOAH_HOST_PORT
#include <qpainter.h>
#include <qpixmap.h>
#endif

#include "dmathview.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmstracepixmap.h"
#include "dmszline.h"

#include "dmshostinit.h"

static QColor s_colorLineFocus(Qt::red);
static QColor s_colorLineNormal(Qt::darkGreen);

bool DMSLine::AntiSawTooth = false;

static inline void screenColor(int x, int y, int *r, int *g, int *b);

#ifdef NOAH_HOST_PORT
// The colour below a place of the drawing. A window has no frame buffer of its own there; the canvas is painted into a
// pixmap first, which has what lies below (the device takes the colour of the picture before).
QColor hostPixel(QPainter &p, int x, int y)
{
    if (p.device() && p.device()->devType() == QInternal::Pixmap) {
        QPixmap *pixmap = (QPixmap *)p.device();
        const QPoint at = p.xForm(QPoint(x, y));
        if (pixmap->depth() == 32 && pixmap->rect().contains(at))
            return QColor(*((QRgb *)pixmap->scanLine(at.y()) + at.x()) | 0xff000000);
    }
    return QColor(Qt::white);
}
#endif

// one point of a smoothed line: alpha of its colour over what is on the screen
static inline void drawAlphaPoint(QPainter &p, int x, int y, double alpha, int r, int g, int b)
{
    if (x >= DmsWidth || x < 0 || y >= DmsHeigth || y < 0)
        return;
    int r0, g0, b0;
#ifdef NOAH_HOST_PORT
    hostPixel(p, x, y).rgb(&r0, &g0, &b0);
#else
    screenColor(x, y, &r0, &g0, &b0);
#endif
    p.setPen(QColor((int)(alpha * r + (1 - alpha) * r0), (int)(alpha * g + (1 - alpha) * g0),
                    (int)(alpha * b + (1 - alpha) * b0)));
    p.drawPoint(x, y);
}

// The colour now on the screen at a place of the drawing. Only on the device; elsewhere the
// frame buffer cannot be read, the drawing is taken as white.
static inline void screenColor(int x, int y, int *r, int *g, int *b)
{
#ifdef Q_WS_QWS
    int width = gScreenWidth;
    QPoint p = m_pDMathView->viewport()->mapToGlobal(QPoint(x, y));
    int pos = width * p.y() + p.x();
#ifndef __mips__
    // the vendor reads behind the screen when a part of the window is outside
    if (p.x() < 0 || p.x() >= qt_screen->width() || p.y() < 0 || p.y() >= qt_screen->height()) {
        *r = *g = *b = 255;
        return;
    }
#endif
    QColor color;
    int bytes = qt_screen->depth() / 8;
    if (bytes == 2) {
        unsigned short v = *((unsigned short *)qt_screen->base() + pos);
        color = QColor((((v & 0x7e0) << 5) | 0xff000000) | (((v & 0xf800) << 8) | ((v & 0x1f) << 3)),
                       0xffffffff);
    } else if (bytes == 4) {
        unsigned char *v = qt_screen->base() + pos * 4;
        color = QColor(v[2], v[1], v[0]);
    }
#else
    QColor color(Qt::white);
#endif
    color.rgb(r, g, b);
}

// a x + b y + c = 0
QString DMSLine::FormExpession0()
{
    if (m_416 == m_432 && m_424 == m_440)
        return "";
    QString exp;
    if (fabs(m_376) >= 0.001)
        exp += PointSavePos(m_376) + "x";
    if (fabs(m_384) >= 0.01) {
        if (!exp.isNull() && m_384 > 0)
            exp += QString("+");
        exp += PointSavePos(m_384) + "y";
    }
    if (fabs(m_392) >= 0.01) {
        if (m_392 > 0)
            exp += QString("+");
        exp += PointSavePos(m_392);
    }
    exp += QString("=0");
    return exp;
}

// The expression without "=0", with the factor of y (or, for a vertical line, of x) made 1.
QString DMSLine::getSpecExpress()
{
    if (m_416 == m_432 && m_424 == m_440)
        return "";
    getcoef();
    QString exp;
    if (fabs(m_384) < 0.001) {
        exp = "x";
        if (m_392 / m_376 > 0.001)
            exp += QString("+");
        exp = exp + PointSavePos(m_392 / m_376);
    } else {
        exp = "y";
        if (fabs(m_376 / m_384) >= 0.0001) {
            if (m_376 / m_384 > 0.0001)
                exp += QString("+");
            exp += PointSavePos(m_376 / m_384) + "x";
        }
        if (fabs(m_392 / m_384) >= 0.0001) {
            if (m_392 / m_384 > 0.0001)
                exp += QString("+");
            exp += PointSavePos(m_392 / m_384);
        }
    }
    return exp;
}

DMSLine *DMSLine::getCopy()
{
    DMSLine *copy;
    if (rtti() == 0x511)
        copy = new DMSZLine(canvas());
    else
        copy = new DMSLine(canvas());
    copy->setStartPoint(m_368->getCopy());
    copy->setEndPoint(m_372->getCopy());
    QString name = dmsName() + "'";
    while (nameCollionCheck(name))
        name += QString("'");
    copy->setDmsNameStr(name);
    copy->setDmsHideName(false);
    copy->setDmsPen(dmsPen());
    copy->setDmsBrush(dmsBrush());
    return copy;
}

// y = k x + b
QString DMSLine::FormExpession1()
{
    if (m_416 == m_432 && m_424 == m_440)
        return "";
    QString exp;
    if (fabs(m_384) < 1e-5) {
        exp = "x=%1";
        exp = exp.arg(PointSavePos(-m_392 / m_376));
    } else {
        exp = "";
        if (fabs(m_376 / m_384) >= 0.01)
            exp += PointSavePos(-m_376 / m_384) + "x";
        if (fabs(m_392 / m_384) >= 0.01 || exp == "") {
            if (-m_392 / m_384 > 0.01 && !(exp == ""))
                exp += QString("+");
            exp += PointSavePos(-m_392 / m_384);
        }
        exp = "y=" + exp;
    }
    return exp;
}

// A point and the direction. Vendor bug: the direction is taken as cos(a/b), sin(a/b).
QString DMSLine::FormExpession2()
{
    if (m_416 == m_432 && m_424 == m_440)
        return "";
    QString exp("x=");
    char buf[100];
    double x = 0;
    double y = 0;
    if (m_368) {
        x = ScreenXtoX(m_368->m_368);
        y = ScreenYtoY(m_368->m_376);
    }
#ifdef NOAH_HOST_PORT
    // the unit vector along the line, to the right
    double dx = m_432 - m_416;
    double dy = m_424 - m_440;
    if (dx < 0) {
        dx = -dx;
        dy = -dy;
    }
    const double length = sqrt(dx * dx + dy * dy);
    exp = "(x,y)=(" + PointSavePos(x) + "," + PointSavePos(y) + ")+t(" + PointSavePos(dx / length) + ","
          + PointSavePos(dy / length) + ")";
    return exp;
#endif
    if (fabs(m_384) > 0.0001)
        sprintf(buf, "(%s,%s)+t(%s,%s)", PointSavePos(x).latin1(), PointSavePos(y).latin1(),
                PointSavePos(cos(m_376 / m_384)).latin1(), PointSavePos(sin(m_376 / m_384)).latin1());
    else
        sprintf(buf, "(%s,%s)+t(0,1)", PointSavePos(x).latin1(), PointSavePos(y).latin1());
    exp += QString(buf);
    return exp;
}

void DMSLine::compute()
{
    ComputePoint();
#ifndef __mips__
    if (!m_368 || !m_372)       // DMSVectorOP of the kinds 528 and 530: the vendor's program crashes here
        return;
#endif
    if (m_368->m_368 == m_372->m_368 && m_368->m_376 == m_372->m_376)
        setExist(false);
    if (m_477) {
        bool on = dmsNameShown();
        setDmsNameStr(m_368->dmsName() + m_372->dmsName());
        setDmsHideName(on);
    }
    if (dmsHideExp()) {
        if (!dmsExist())
            return;
        getcoef();
        QString exp;
        switch (m_72) {
        case 2:
            exp = FormExpession2();
            break;
        case 1:
            exp = FormExpession1();
            break;
        case 0:
            exp = FormExpession0();
            break;
        default:
            exp = FormExpession0();
            break;
        }
        setExpression(exp);
        setFormulaPos(dmsInt((m_416 + m_432) / 2 + 16), dmsInt((m_424 + m_440) / 2));
    }
    setModified(false);
    if (dmsNameShown()) {
        QCanvasItem *name = dmsNameItem();
        if (name) {
            name->setX((m_416 + m_432) / 2 + dmsNameX());
            name->setY((m_424 + m_440) / 2 + dmsNameY());
        }
        if (m_416 != m_432 || m_424 != m_440) {
            setPoints(dmsPix(m_416), dmsPix(m_424), dmsPix(m_432), dmsPix(m_440));
            DMSBaseAttribute::compute();
        }
    } else {
        if (m_416 != m_432 || m_424 != m_440) {
            setPoints(dmsPix(m_416), dmsPix(m_424), dmsPix(m_432), dmsPix(m_440));
            DMSBaseAttribute::compute();
        }
    }
}

void DMSLine::draw(QPainter &p)
{
    p.setPen(dmsPen());
    p.setBrush(dmsBrush());
    p.drawLine(dmsPix(m_416), dmsPix(m_424), dmsPix(m_432), dmsPix(m_440));
    if (AntiSawTooth)
        aliasedDrawshape(p);
    if (dmsTrace() && m_pTracePixmap) {
        QPainter painter;
        painter.begin(m_pTracePixmap->getTracePainter());
        QPen pen(m_100);
        pen.setWidth(1);
        painter.setPen(pen);
        painter.drawLine(dmsPix(m_416), dmsPix(m_424), dmsPix(m_432), dmsPix(m_440));
        painter.end();
    }
}

// The line with smoothed edges (Wu's algorithm). Switched on in the settings.
void DMSLine::aliasedDrawshape(QPainter &p)
{
    int x1 = dmsPix(m_416);
    int y1 = dmsPix(m_424);
    int x2 = dmsPix(m_432);
    int y2 = dmsPix(m_440);
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    double whole;
    int r, g, b;
    QColor color = dmsPen().color();
    color.rgb(&r, &g, &b);
    if (dx > dy) {
        double step, y;
        int from, to;
        if (y1 < y2)
            step = -((double)dy / dx);
        else
            step = (double)dy / dx;
        if (x2 < x1) {
            y = y2;
            from = x2;
            to = x1;
        } else {
            y = y1;
            step = -step;
            from = x1;
            to = x2;
        }
        for (int x = from; x <= to; x++) {
            double part = modf(y, &whole);
            drawAlphaPoint(p, x, dmsInt(whole), 1 - part, r, g, b);
            drawAlphaPoint(p, x, dmsInt(whole) + 1, part, r, g, b);
            y += step;
        }
    } else {
        double step, x;
        int from, to;
        if (x1 < x2)
            step = -((double)dx / dy);
        else
            step = (double)dx / dy;
        if (y2 < y1) {
            x = x2;
            from = y2;
            to = y1;
        } else {
            x = x1;
            step = -step;
            from = y1;
            to = y2;
        }
        for (int y = from; y <= to; y++) {
            double part = modf(x, &whole);
            drawAlphaPoint(p, dmsInt(whole), y, 1 - part, r, g, b);
            drawAlphaPoint(p, dmsInt(whole) + 1, y, part, r, g, b);
            x += step;
        }
    }
}

DMSLine::DMSLine(QCanvas *canvas)
    : QCanvasLine(canvas), DMSBaseAttribute(canvas), m_368(0), m_372(0)
{
    m_476 = false;
    DMSBaseAttribute::setDmsColor(s_colorLine);
    DMSBaseAttribute::setDmsLineWidth(1);
    m_416 = 0;
    m_424 = 0;
    m_432 = 0;
    m_440 = 0;
    m_472 = 0;
    m_477 = false;
}

void DMSLine::AnimateFocus(int count, int interval)
{
    if (m_472 <= 0)
        m_40 = dmsPen();
    m_472 = count;
    startTimer(interval);
}

void DMSLine::load(QDataStream &s)
{
    int version, id, i;
    s >> version;
    if (version > 0) {
        s >> id;
        DMSBaseAttribute *point = m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSLine start Point!!!");
            return;
        }
        setStartPoint((DMSPoint *)point);
        s >> id;
        point = m_pDMSObjectList->find(id);
        if (!point) {
            bLoadSuccess = false;
            qWarning("load DMSLine end Point!!!");
            return;
        }
        setEndPoint((DMSPoint *)point);
        s >> i;
        m_477 = i == 1;
    }
    DMSBaseAttribute::load(s);
    if (dmsShown())
        QCanvasLine::show();
}

void DMSLine::setDetXY(double x, double y)
{
    m_56 = x - (m_416 + m_432) / 2;
    m_64 = y - (m_424 + m_440) / 2;
    m_128->move(x, y);
}

void DMSLine::save(QDataStream &s)
{
    s << 1;             // version
    s << m_368->m_76;
    s << m_372->m_76;
    s << (int)m_477;
    DMSBaseAttribute::save(s);
}

void DMSLine::timerEvent(QTimerEvent *)
{
    setDmsColor((m_472 & 1) ? Qt::red : Qt::yellow);
    m_472--;
    if (m_472 <= 0) {
        killTimers();
        setDmsPen(m_40);
        m_472 = 0;
    }
    if (canvas())
        canvas()->update();
}

bool DMSLine::AdjustExist()
{
#ifndef __mips__
    if (!m_368 || !m_372)       // GDK's lines without points yet
        return false;
#endif
    if (!m_368->dmsExist() || !m_372->dmsExist()) {
        if (dmsExist())
            setExist(false);
        return false;
    }
    if (dmsExist())
        return true;
    setExist(true);
    return true;
}

double DMSLine::getLinek()
{
    if (fabs(m_368->m_368 - m_372->m_368) < 0.001) {
        m_400 = 1e100;
    } else {
        Tag_CDMSLine line;
        line.x1 = ScreenXtoX(m_368->m_368);
        line.y1 = ScreenYtoY(m_368->m_376);
        line.x2 = ScreenXtoX(m_372->m_368);
        line.y2 = ScreenYtoY(m_372->m_376);
        m_400 = Slope(line);
        if (fabs(m_400) < 1e-6)
            m_400 = 0;
    }
    return m_400;
}

double DMSLine::getLength()
{
    tag_CDMSPOINT p1, p2;
    p1.x = ScreenXtoX(m_368->m_368);
    p1.y = ScreenYtoY(m_368->m_376);
    p2.x = ScreenXtoX(m_372->m_368);
    p2.y = ScreenYtoY(m_372->m_376);
    m_408 = Segment(p1, p2);
    return m_408;
}

void DMSLine::getcoef()
{
    Tag_CDMSLine line;
    line.x1 = ScreenXtoX(m_368->m_368);
    line.y1 = ScreenYtoY(m_368->m_376);
    line.x2 = ScreenXtoX(m_372->m_368);
    line.y2 = ScreenYtoY(m_372->m_376);
    Tag_CDMSLine c = Coefficient(line);
    m_376 = c.a;
    m_384 = c.b;
    m_392 = c.c;
}

DMSLine::~DMSLine()
{
    if (m_368)
        m_368->RemovefromList(this);
    if (m_372)
        m_372->RemovefromList(this);
}

void DMSLine::SetFocus(bool on)
{
    if (on) {
        m_468 = 3;
        m_456 = s_colorLineFocus;
    } else {
        m_468 = 2;
        m_456 = s_colorLineNormal;
    }
    setDmsColor(m_456);
    setDmsBrush(QBrush(m_456, SolidPattern));
    updateItem();
}

void DMSLine::setEndPoint(DMSPoint *point)
{
    m_372 = point;
    if (point) {
        point->AddToList(this);
        m_372->ModifyItems();
    }
}

void DMSLine::setStartPoint(DMSPoint *point)
{
    m_368 = point;
    if (point)
        point->AddToList(this);
}

void DMSLine::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    s << (int)m_477;
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSLine::loadBaseAttr(QDataStream &s)
{
    int version, i;
    s >> version;
    s >> i;
    m_477 = i == 1;
    DMSBaseAttribute::loadBaseAttr(s);
}

bool DMSLine::IsSetPoint(DMSPoint *point)
{
    return point != 0;
}

int DMSLine::rtti() const
{
    return 0x530;
}

void DMSLine::setLinePoints(DMSPoint *start, DMSPoint *end)
{
    setStartPoint(start);
    setEndPoint(end);
}

void DMSLine::setLinePoints()
{
    ComputePoint();
}

void DMSLine::setStartPoint(double x, double y)
{
    if (m_368)
        m_368->setXY(x, y, true);
}

void DMSLine::setEndPoint(double x, double y)
{
    if (m_372)
        m_372->setXY(x, y, true);
}

void DMSLine::updateItem()
{
}

bool DMSLine::getModified()
{
    if (m_368 && m_372) {
        if (!m_368->m_165 || !m_372->m_165)
            setVisible(false);
        else
            setVisible(m_117);
    }
    return m_44;
}

void DMSLine::ComputePoint()
{
    if (!dmsExist() && m_477)
        return;
    if (!AdjustExist())
        return;
    if (m_368) {
        m_416 = m_368->m_368;
        m_424 = m_368->m_376;
    }
    if (m_372) {
        m_432 = m_372->m_368;
        m_440 = m_372->m_376;
    }
}
