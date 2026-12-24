// Base of the conics: the coefficients, the Bezier curve through four points, and a smoothed polyline.

#include <iostream>     // vendor: not used
#include "dmscolors.h"
#include "dmsnames.h"
#include "dmscolortable.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <qpainter.h>
#ifdef Q_WS_QWS
#include <qgfx_qws.h>
#endif

#include "dmathview.h"
#include "dmsconicbase.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"

#include "dmshostinit.h"

#ifdef NOAH_HOST_PORT
QColor hostPixel(QPainter &p, int x, int y);    // dmsline.cpp
#endif

DMSConicBase::DMSConicBase(QCanvas *canvas)
    : DMSBaseAttribute(canvas), QCanvasPolygon(canvas)
{
    m_356 = new tag_CDMSCONIC HOST_NEW_ZERO;
}

DMSConicBase::~DMSConicBase()
{
    delete m_356;
}

void DMSConicBase::save(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::save(s);
}

void DMSConicBase::load(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::load(s);
    if (dmsShown())
        QCanvasPolygon::show();
}

void DMSConicBase::saveBaseAttr(QDataStream &s)
{
    s << 1;             // version
    DMSBaseAttribute::saveBaseAttr(s);
}

void DMSConicBase::loadBaseAttr(QDataStream &s)
{
    int version;
    s >> version;
    DMSBaseAttribute::loadBaseAttr(s);
}

// "ax+by+c=0"
QString DMSConicBase::getLineExpession(Tag_CDMSLine line)
{
    QString exp;
    char text[HOST_TEXT(24)];    // vendor: overflows for numbers of more than 19 characters in front of the point
    if (fabs(line.a) >= 0.001) {
        sprintf(text, "%.2fx", line.a);
        exp += QString(text);
    }
    if (fabs(line.b) >= 0.01) {
        if (!exp.isNull() && line.b > 0)
            exp += QString("+");
        sprintf(text, "%.2fy", line.b);
        exp += QString(text);
    }
    if (fabs(line.c) >= 0.01) {
        if (line.c > 0)
            exp += QString("+");
        sprintf(text, "%.2f", line.c);
        exp += QString(text);
    }
    exp += QString("=0");
    return exp;
}

// 20 points of the Bezier curve with the four points in; if there are not four, just these.
QPointArray DMSConicBase::myBezier(QPointArray &in)
{
    if (in.size() != 4) {
        QPointArray same(in);
        return same;
    }
    int x0 = in[0].x();
    int y0 = in[0].y();
    int x1 = in[1].x();
    int y1 = in[1].y();
    int x2 = in[2].x();
    int y2 = in[2].y();
    int x3 = in[3].x();
    int y3 = in[3].y();
    QPointArray out(20);
    out.setPoint(0, x0, y0);
    for (int i = 1; i < 19; i++) {
        double t = i * 0.05;
        double x = x0 - 3 * x0 * t + 3 * x0 * pow(t, 2) + 3 * x1 * t - 6 * x1 * pow(t, 2) + 3 * x2 * pow(t, 2)
                   - x0 * pow(t, 3) + 3 * x1 * pow(t, 3) - 3 * x2 * pow(t, 3) + x3 * pow(t, 3);
        double y = y0 - 3 * y0 * t + 3 * y0 * pow(t, 2) + 3 * y1 * t - 6 * y1 * pow(t, 2) + 3 * y2 * pow(t, 2)
                   - y0 * pow(t, 3) + 3 * y1 * pow(t, 3) - 3 * y2 * pow(t, 3) + y3 * pow(t, 3);
        out.setPoint(i, dmsPix(x), dmsPix(y));
    }
    out.setPoint(19, x3, y3);
    return out;
}

// The colour now on the screen at a place of the drawing. Only on the device; elsewhere the
// frame buffer cannot be read, the drawing is taken as white.
QColor DMSConicBase::getPixel(const QPoint &pos)
{
#ifdef Q_WS_QWS
    int width = gScreenWidth;
    QColor color;
    QPoint p = m_pDMathView->viewport()->mapToGlobal(pos);
#ifndef __mips__
    // the window begins below the title bar: the last rows of the caller lie behind the screen
    if (p.x() < 0 || p.x() >= width || p.y() < 0 || p.y() >= gScreenHeight)
        return QColor(Qt::white);
#endif
    int offset = width * p.y() + p.x();
    int bytes = qt_screen->depth() / 8;
    if (bytes == 2) {
        unsigned short v = *((unsigned short *)qt_screen->base() + offset);
        color = QColor((((v & 0x7e0) << 5) | 0xff000000) | (((v & 0xf800) << 8) | ((v & 0x1f) << 3)),
                       0xffffffff);
    } else if (bytes == 4) {
        unsigned char *v = qt_screen->base() + offset * 4;
        color = QColor(v[2], v[1], v[0]);
    }
    return color;
#else
    return QColor(Qt::white);
#endif
}

void DMSConicBase::AlphaBlendPixel(QPainter &p, int x, int y, int r, int g, int b, double alpha)
{
    if (x < 0 || x >= gDrawWidth || y < 0 || y >= gDrawHeight)
        return;
    int r0, g0, b0;
#ifdef NOAH_HOST_PORT
    hostPixel(p, x, y).rgb(&r0, &g0, &b0);
#else
    getPixel(QPoint(x, y)).rgb(&r0, &g0, &b0);
#endif
    p.setPen(QColor((int)(alpha * r + (1 - alpha) * r0), (int)(alpha * g + (1 - alpha) * g0),
                    (int)(alpha * b + (1 - alpha) * b0)));
    p.drawPoint(x, y);
}

// A polyline with smoothed edges (Wu's algorithm).
void DMSConicBase::aliasedDrawshape(QPainter &p, QPointArray &points)
{
    int count = points.size();
    for (int i = 0; i < count - 1;) {
        int x1 = points[i].x();
        int y1 = points[i].y();
        i++;
        int x2 = points[i].x();
        int y2 = points[i].y();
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
                AlphaBlendPixel(p, x, dmsInt(whole), r, g, b, 1 - part);
                AlphaBlendPixel(p, x, dmsInt(whole) + 1, r, g, b, part);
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
                AlphaBlendPixel(p, dmsInt(whole), y, r, g, b, 1 - part);
                AlphaBlendPixel(p, dmsInt(whole) + 1, y, r, g, b, part);
                x += step;
            }
        }
    }
}

// 20 points of the Bezier curve with the four points in, from out[index] on.
void DMSConicBase::myBezier(tag_CDMSPOINT *in, tag_CDMSPOINT *out, int index)
{
    double x0 = in[0].x;
    double y0 = in[0].y;
    double x1 = in[1].x;
    double y1 = in[1].y;
    double x2 = in[2].x;
    double y2 = in[2].y;
    double x3 = in[3].x;
    double y3 = in[3].y;
    out[index].x = x0;
    out[index].y = y0;
    for (int i = 1; i < 19; i++) {
        double t = i * 0.05;
        double x = x0 - 3 * x0 * t + 3 * x0 * pow(t, 2) + 3 * x1 * t - 6 * x1 * pow(t, 2) + 3 * x2 * pow(t, 2)
                   - x0 * pow(t, 3) + 3 * x1 * pow(t, 3) - 3 * x2 * pow(t, 3) + x3 * pow(t, 3);
        double y = y0 - 3 * y0 * t + 3 * y0 * pow(t, 2) + 3 * y1 * t - 6 * y1 * pow(t, 2) + 3 * y2 * pow(t, 2)
                   - y0 * pow(t, 3) + 3 * y1 * pow(t, 3) - 3 * y2 * pow(t, 3) + y3 * pow(t, 3);
        out[index + i].x = x;
        out[index + i].y = y;
    }
    out[index + 19].x = x3;
    out[index + 19].y = y3;
}

int DMSConicBase::fround(double value)
{
    int i = dmsInt(value);
    if (value - i >= 0.5)
        i++;
    return i;
}
