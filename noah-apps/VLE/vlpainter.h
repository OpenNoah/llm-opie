#ifndef VLPAINTER_H
#define VLPAINTER_H

/* VLPainter — the suite's QPainter subclass: a thin drawing helper with
 * text/rectangle/ellipse/arc convenience methods (the virtuallab suite's
 * 2D canvas API).
 *
 * ROUND 8eE (§38dp, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (@0x462ca0-0x463728). **VLPainter : QPainter** — NO Q_OBJECT, NO own
 * vtable (the vendor emits no _ZTV7VLPainter — every method is NON-virtual),
 * NO data members. The two ctors (@0x4633ec/0x463424) are pure tail-forwards
 * to QPainter() / QPainter(const QPaintDevice*).
 *
 * The +36 secondary vptr question does NOT arise — QPainter is single-
 * inheritance-ish for this purpose (VLPainter adds nothing).
 *
 * IMPLEMENTED (the clean QPainter/QPen/QFont/QFontMetrics/QRect delegations):
 *   setPenWidth(w)   @0x463124 — QPen p(pen()@this+32); p.setWidth(w); setPen(p)
 *   setFontSize(sz)  @0x463650 — QFont f(font()@this+28); f.setPointSize(sz); setFont(f)
 *   TextWidth(s)     @0x463330 — QFontMetrics(font()).width(s, -1)
 *   TextHeight()     @0x4631f8 — QFontMetrics(font()).height()
 *   TextOut(x,y,s)   @0x4632ac — drawText(x, y + TextHeight(), s, -1)  (the
 *                     y+height is the vendor's own — a quirk, reproduced)
 *   Rectangle(x1,y1,x2,y2) @0x46345c — normalize the two corners (swap so
 *                     x1<=x2, y1<=y2), QRect(QPoint,QPoint) [Qt 2.3's QRect
 *                     stores the CORNERS x1,y1,x2,y2 — qrect.h:130-133], then
 *                     drawRect(r.x(), r.y(), r.width()=x2-x1+1, r.height())
 *   Ellipse(x1,y1,x2,y2)   @0x46351c — ditto, drawEllipse
 *
 * STUBBED (the FP arc-geometry trio — they need the vlatan(double) atan
 * free-function, itself one of the 243 unreconstructed free functions; the
 * decode blueprint is in vlpainter.cpp):
 *   calArc(int,int)  @0x462ca0 — double; div(a2/a1) + cvt.d.w + the
 *                     vlatan(double)@0x4620b0 call + mul.d/div.d against the
 *                     .rodata double constants @0x5d0000-9648..-9664 (the
 *                     angle<->pixel conversion)
 *   Pie(int x8)      @0x462d8c — calArc twice (the start + the span angles)
 *                     → QPainter::drawPie(int x6)
 *   Arc(int x8)      @0x462f58 — calArc twice → QPainter::drawArc(int x6)
 * The arc trio + vlatan form a cohesive FUTURE round. */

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

    /* --- implemented (round 8eE) --- */
    void setPenWidth(int w);
    void setFontSize(int sz);
    int  TextWidth(const QString &s);
    int  TextHeight();
    void TextOut(int x, int y, const QString &s);
    void Rectangle(int x1, int y1, int x2, int y2);
    void Ellipse(int x1, int y1, int x2, int y2);

    /* --- STUBBED (the FP arc geometry — needs vlatan; future round) --- */
    double calArc(int a, int b);
    void   Pie(int x1, int y1, int x2, int y2, int a, int b, int c, int d);
    void   Arc(int x1, int y1, int x2, int y2, int a, int b, int c, int d);
};

#endif /* VLPAINTER_H */