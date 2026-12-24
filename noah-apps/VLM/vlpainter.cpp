#include "vlpainter.h"

VLPainter::VLPainter() : QPainter()
{
}

VLPainter::VLPainter(const QPaintDevice *d) : QPainter(d)
{
}

/* setPenWidth: QPen p(pen); p.setWidth(w); setPen(p); ~p. (The vendor copies the painter's pen
 * member @this+32, sets the width, and re-sets the pen — preserving the other pen attributes.) */
void VLPainter::setPenWidth(int w)
{
    QPen p(pen());
    p.setWidth((uint)w);
    setPen(p);
}

/* setFontSize: QFont f(font); f.setPointSize(sz); setFont(f); ~f. */
void VLPainter::setFontSize(int sz)
{
    if (sz > 0) {          /* the vendor ignores sizes <= 0 */
        QFont f(font());
        f.setPointSize(sz);
        setFont(f);
    }
}

int VLPainter::TextWidth(const QString &s)
{
    QFontMetrics fm(font());
    return fm.width(s, -1);
}

/* TextHeight: QFontMetrics(font).height. */
int VLPainter::TextHeight()
{
    QFontMetrics fm(font());
    return fm.height();
}

/* TextOut: drawText(x, y + TextHeight, s, -1). (The y+height is the vendor's OWN — `addu a2,
 * v0(TextHeight), s1(y)` — a quirk reproduced faithfully; the -1 = the whole-string length.) */
void VLPainter::TextOut(int x, int y, const QString &s)
{
    drawText(x, y + TextHeight(), s, -1);
}

/* Rectangle: normalise the two corners (the vendor swaps so x1<=x2, y1<=y2), build the QRect
 * (Qt 2.3's QRect stores the CORNERS x1,y1,x2,y2 — qrect.h:130-133), then drawRect(x1, y1,
 * x2-x1+1, y2-y1+1) (= r.x, r.y, r.width, r.height — width=x2-x1+1, qrect.h). */
void VLPainter::Rectangle(int x1, int y1, int x2, int y2)
{
    int t;
    if (x2 < x1) { t = x1; x1 = x2; x2 = t; }   /* normalise */
    if (y2 < y1) { t = y1; y1 = y2; y2 = t; }
    QRect r(QPoint(x1, y1), QPoint(x2, y2));
    drawRect(r.x(), r.y(), r.width(), r.height());
}

/* Ellipse: ditto, drawEllipse(x1, y1, x2-x1+1, y2-y1+1). */
void VLPainter::Ellipse(int x1, int y1, int x2, int y2)
{
    int t;
    if (x2 < x1) { t = x1; x1 = x2; x2 = t; }   /* normalise */
    if (y2 < y1) { t = y1; y1 = y2; y2 = t; }
    QRect r(QPoint(x1, y1), QPoint(x2, y2));
    drawEllipse(r.x(), r.y(), r.width(), r.height());
}

/* Nobody calls it. */

#include <math.h>

double VLPainter::calArc(int a1, int a2)
{
    if (a1 == 0) {
        if (a2 > 0)
            return 90.0;
        else if (a2 == 0)
            return 0.0;
        else
            return 270.0;
    }
    int q = a2 / a1;                       /* integer division (a1 != 0) */
    double ang = vlatan((double)q) * 180.0 / M_PI;
    if (a1 < 0)
        ang += 180.0;
    return ang;
}

void VLPainter::Pie(int x1, int y1, int x2, int y2,
                    int px1, int py1, int px2, int py2)
{
    int minX = (x1 < x2) ? x1 : x2;
    int minY = (y1 < y2) ? y1 : y2;
    int w = x1 - x2; if (w < 0) w = -w;
    int h = y1 - y2; if (h < 0) h = -h;
    int ox = w/2 - minX;                   /* the vendor's inverted offset */
    int oy = h/2 - minY;
    int startAngle = (int)(calArc(px1 + ox, py1 + oy) * 16.0);
    int span = (int)((calArc(px2 + ox, py2 + oy) - startAngle) * 16.0);
    drawPie(minX, minY, w, h, startAngle, span);
}

void VLPainter::Arc(int x1, int y1, int x2, int y2,
                    int px1, int py1, int px2, int py2)
{
    int minX = (x1 < x2) ? x1 : x2;
    int minY = (y1 < y2) ? y1 : y2;
    int w = x1 - x2; if (w < 0) w = -w;
    int h = y1 - y2; if (h < 0) h = -h;
    int cx = minX + w/2, cy = minY + h/2;
    int startAngle = (int)(calArc(px1 - cx, py1 - cy) * 16.0);
    int span = (int)((calArc(px2 - cx, py2 - cy) - startAngle) * 16.0);
    drawArc(minX, minY, w, h, startAngle, span);
}

/* Nobody calls it. */
void VLPainter::Arc(const QRect& r, const QPoint& p1, const QPoint& p2)
{
    Arc(r.left(), r.top(), r.right(), r.bottom(),
        p1.x(), p1.y(), p2.x(), p2.y());
}

void VLPainter::Pie(const QRect& r, const QPoint& p1, const QPoint& p2)
{
    Pie(r.left(), r.top(), r.right(), r.bottom(),
        p1.x(), p1.y(), p2.x(), p2.y());
}
