#ifndef DMSHOSTCANVAS_H
#define DMSHOSTCANVAS_H

// Off MIPS only: the canvas items of the drawing with limits. QCanvas looks up the places of an
// item with a bitmap of the whole area and searches hits with a region of it: points far outside
// of the window end in a crash or take minutes (the vendor's program does so). Here such an area
// is cut to a square round the window first; what is seen in the window stays the same.

#include <qcanvas.h>

#ifndef __mips__

#include <math.h>
#include <qpointarray.h>
#include "dmshostint.h"

// The part of a polygon on one side of a line: SIGN * x (or y) <= LIMIT.
static inline QPointArray dmsCutSide(const QPointArray &area, bool vertical, int sign, double limit)
{
    QPointArray result;
    int count = 0, n = area.size();
    for (int i = 0; i < n; i++) {
        QPoint a = area.point(i), b = area.point((i + 1) % n);
        double da = limit - sign * (double)(vertical ? a.y() : a.x());
        double db = limit - sign * (double)(vertical ? b.y() : b.x());
        if (da >= 0)
            result.putPoints(count++, 1, a.x(), a.y());
        if ((da >= 0) != (db >= 0)) {
            double part = da / (da - db);
            result.putPoints(count++, 1, (int)floor(a.x() + part * ((double)b.x() - a.x()) + 0.5),
                             (int)floor(a.y() + part * ((double)b.y() - a.y()) + 0.5));
        }
    }
    return result;
}

static inline QPointArray dmsCutArea(const QPointArray &area)
{
    if (!area.size())
        return area;
    double left = area.point(0).x(), right = left, top = area.point(0).y(), bottom = top;
    for (int i = 1; i < (int)area.size(); i++) {
        double x = area.point(i).x(), y = area.point(i).y();
        left = x < left ? x : left;
        right = x > right ? x : right;
        top = y < top ? y : top;
        bottom = y > bottom ? y : bottom;
    }
    // 65536 pixels in both directions are no trouble, nor is a long thin line
    if (left >= -2.0 * DMS_PIX_MAX && right <= 2.0 * DMS_PIX_MAX && top >= -2.0 * DMS_PIX_MAX
        && bottom <= 2.0 * DMS_PIX_MAX && (right - left + 16) * (bottom - top + 16) <= 4294967296.0)
        return area;
    QPointArray result = dmsCutSide(area, false, 1, 16384);
    result = dmsCutSide(result, false, -1, 16384);
    result = dmsCutSide(result, true, 1, 16384);
    return dmsCutSide(result, true, -1, 16384);
}

template <class ITEM> class DMSHostItem : public ITEM
{
public:
    DMSHostItem(QCanvas *canvas) : ITEM(canvas) {}
    DMSHostItem(int width, int height, int start, int length, QCanvas *canvas)
        : ITEM(width, height, start, length, canvas) {}
    ~DMSHostItem() { this->hide(); }    // before Qt's own destructor does it without the limits

    virtual QPointArray areaPoints() const
    {
        if (!(fabs(this->x()) <= DMS_PIX_MAX && fabs(this->y()) <= DMS_PIX_MAX))
            return QPointArray();
        return dmsCutArea(ITEM::areaPoints());
    }
};

class DMSHostPolygon : public DMSHostItem<QCanvasPolygon>
{
public:
    DMSHostPolygon(QCanvas *canvas) : DMSHostItem<QCanvasPolygon>(canvas) {}
};

class DMSHostLine : public DMSHostItem<QCanvasLine>
{
public:
    DMSHostLine(QCanvas *canvas) : DMSHostItem<QCanvasLine>(canvas) {}
};

class DMSHostEllipse : public DMSHostItem<QCanvasEllipse>
{
public:
    DMSHostEllipse(QCanvas *canvas) : DMSHostItem<QCanvasEllipse>(canvas) {}
    DMSHostEllipse(int width, int height, int start, int length, QCanvas *canvas)
        : DMSHostItem<QCanvasEllipse>(width, height, start, length, canvas) {}
};

// Text: only the places inside of the canvas are walked through. A position that does not fit into an int counts
// as the end of int like on MIPS, where Qt then draws the text at the edge; an undefined one stays undefined.
class DMSHostText : public QCanvasText
{
public:
    DMSHostText(QCanvas *canvas) : QCanvasText(canvas), m_noX(false), m_noY(false) {}
    DMSHostText(const QString &text, QCanvas *canvas) : QCanvasText(text, canvas), m_noX(false), m_noY(false) {}
    ~DMSHostText() { hide(); }

    virtual void moveBy(double dx, double dy) { QCanvasText::moveBy(way(x(), dx, m_noX), way(y(), dy, m_noY)); }

private:
    bool m_noX, m_noY;

    static double way(double from, double by, bool &undefined)
    {
        double to = from + by;
        if (undefined)
            return 0;
        undefined = to != to;
        return to > -2147483649.0 && to < 2147483648.0 ? by : 2147483647.5 - from;
    }

    virtual void addToChunks() { walk(&QCanvas::addItemToChunk); }
    virtual void removeFromChunks() { walk(&QCanvas::removeItemFromChunk); }
    virtual void changeChunks() { walk(0); }

    void walk(void (QCanvas::*action)(QCanvasItem *, int, int))
    {
        if (!visible() || !canvas())
            return;
        QRect r = boundingRect();
        int size = canvas()->chunkSize();
        int right = QMIN(r.right(), canvas()->width() - 1) / size;
        int bottom = QMIN(r.bottom(), canvas()->height() - 1) / size;
        for (int j = QMAX(r.top() / size, 0); j <= bottom; j++)     // -3 / 16 is place 0, as in Qt
            for (int i = QMAX(r.left() / size, 0); i <= right; i++) {
                if (action)
                    (canvas()->*action)(this, i, j);
                else
                    canvas()->setChangedChunk(i, j);
            }
    }
};

#define QCanvasText    DMSHostText
#define QCanvasPolygon DMSHostPolygon
#define QCanvasLine    DMSHostLine
#define QCanvasEllipse DMSHostEllipse

#endif

#endif
