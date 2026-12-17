/* VLPainter — round 8eE (§38dp): the real decode (a QPainter subclass, no
 * Q_OBJECT, no own vtable, no members; the seven clean delegations + the two
 * forwarding ctors; the FP arc-geometry trio stubbed — it needs vlatan).
 * Dead behind the integrity gate. See vlpainter.h + notes/16-vle.md §38dp. */

#include "vlpainter.h"

/* The two ctors are pure tail-forwards to the QPainter ctors (the vendor
 * @0x463424 / @0x4633ec — `jr` to QPainter::QPainter / QPainter::QPainter
 * (const QPaintDevice*) — no members, no extra init). */
VLPainter::VLPainter() : QPainter()
{
}

VLPainter::VLPainter(const QPaintDevice *d) : QPainter(d)
{
}

/* setPenWidth @0x463124: QPen p(pen()); p.setWidth(w); setPen(p); ~p.
 * (The vendor copies the painter's pen member @this+32, sets the width, and
 * re-sets the pen — preserving the other pen attributes.) */
void VLPainter::setPenWidth(int w)
{
    QPen p(pen());
    p.setWidth((uint)w);
    setPen(p);
}

/* setFontSize @0x463650: QFont f(font()); f.setPointSize(sz); setFont(f); ~f. */
void VLPainter::setFontSize(int sz)
{
    QFont f(font());
    f.setPointSize(sz);
    setFont(f);
}

/* TextWidth @0x463330: QFontMetrics(font()).width(s, -1) (the -1 = the whole
 * string; the vendor: li a2,-1). */
int VLPainter::TextWidth(const QString &s)
{
    QFontMetrics fm(font());
    return fm.width(s, -1);
}

/* TextHeight @0x4631f8: QFontMetrics(font()).height(). */
int VLPainter::TextHeight()
{
    QFontMetrics fm(font());
    return fm.height();
}

/* TextOut @0x4632ac: drawText(x, y + TextHeight(), s, -1). (The y+height is
 * the vendor's OWN — `addu a2, v0(TextHeight), s1(y)` — a quirk reproduced
 * faithfully; the -1 = the whole-string length.) */
void VLPainter::TextOut(int x, int y, const QString &s)
{
    drawText(x, y + TextHeight(), s, -1);
}

/* Rectangle @0x46345c: normalise the two corners (the vendor swaps so
 * x1<=x2, y1<=y2), build the QRect (Qt 2.3's QRect stores the CORNERS
 * x1,y1,x2,y2 — qrect.h:130-133), then drawRect(x1, y1, x2-x1+1, y2-y1+1)
 * (= r.x(), r.y(), r.width(), r.height() — width()=x2-x1+1, qrect.h). */
void VLPainter::Rectangle(int x1, int y1, int x2, int y2)
{
    int lox = (x1 < x2) ? x1 : x2, hix = (x1 < x2) ? x2 : x1;
    int loy = (y1 < y2) ? y1 : y2, hiy = (y1 < y2) ? y2 : y1;
    QRect r(QPoint(lox, loy), QPoint(hix, hiy));
    drawRect(r.x(), r.y(), r.width(), r.height());
}

/* Ellipse @0x46351c: ditto, drawEllipse(x1, y1, x2-x1+1, y2-y1+1). */
void VLPainter::Ellipse(int x1, int y1, int x2, int y2)
{
    int lox = (x1 < x2) ? x1 : x2, hix = (x1 < x2) ? x2 : x1;
    int loy = (y1 < y2) ? y1 : y2, hiy = (y1 < y2) ? y2 : y1;
    QRect r(QPoint(lox, loy), QPoint(hix, hiy));
    drawEllipse(r.x(), r.y(), r.width(), r.height());
}

/* --- STUBBED (the FP arc-geometry trio — FUTURE round with vlatan) ---
 *
 * calArc @0x462ca0 (236 B) → double: the angle<->pixel conversion. The
 *   machine: `div zero, a2, a1` (a2/a1) + mtc1/cvt.d.w (int→double) + a call
 *   to vlatan(double) @0x4620b0 (the atan free-function) + mul.d/div.d
 *   against the .rodata double constants @0x5d0000-9648..-9664 (the degree/
 *   radian or pixel factors). The exact constant values + operation order +
 *   the return (a single double in $f0, or a two-double pair — the lwc1 $f0/
 *   $f1 paths suggest a pair) are PENDING a full FP pass.
 *
 * Pie @0x462d8c (460 B, int x8) / Arc @0x462f58 (460 B, int x8): call calArc
 *   TWICE (the start + the span/extent angles) → QPainter::drawPie(int x6) /
 *   drawArc(int x6) (the tail call). The 8-arg → 6-arg mapping + which two
 *   calArc calls feed drawPie/drawArc are PENDING.
 *
 * These need vlatan(double) (the atan helper @0x4620b0 — one of the 243
 * unreconstructed free functions) reconstructed first. */
double VLPainter::calArc(int, int)
{
    return 0.0;
}

void VLPainter::Pie(int, int, int, int, int, int, int, int)
{
}

void VLPainter::Arc(int, int, int, int, int, int, int, int)
{
}