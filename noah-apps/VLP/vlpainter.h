#ifndef VLPAINTER_H
#define VLPAINTER_H

/* Nobody calls it. Qt's QRect. */

#include <qpainter.h>
#include <qstring.h>
#include <qrect.h>
#include <qpoint.h>
#include <qfontmetrics.h>
#include <qpen.h>
#include <qfont.h>

class VLPainter : public QPainter
{
public:
    VLPainter();                              /* → QPainter() */
    VLPainter(const QPaintDevice *d);         /* → QPainter(const QPaintDevice*) */

    void setPenWidth(int w);
    void setFontSize(int sz);
    int  TextWidth(const QString &s);
    int  TextHeight();
    void TextOut(int x, int y, const QString &s);
    void Rectangle(int x1, int y1, int x2, int y2);
    void Ellipse(int x1, int y1, int x2, int y2);

    /* calArc — low-precision atan2(a2, a1) in degrees. */
    double calArc(int a1, int a2);
    /* Pie / Arc — rect + two points → drawPie/drawArc. NOTE: Pie's center-offset sign is INVERTED
     * vs Arc's (the vendor's copy-paste bug — Arc has the correct geometry); both literal. */
    void   Pie(int x1, int y1, int x2, int y2,
               int px1, int py1, int px2, int py2);
    void   Arc(int x1, int y1, int x2, int y2,
               int px1, int py1, int px2, int py2);
    /* uncalled in VLP (names ours): rect + two points, forwarded */
    void   Arc(const QRect& r, const QPoint& p1, const QPoint& p2);
    void   Pie(const QRect& r, const QPoint& p1, const QPoint& p2);
};

/* vlatan (used by calArc) and the rest of the vendor's math library. */
#include "vlmath.h"

#endif /* VLPAINTER_H */