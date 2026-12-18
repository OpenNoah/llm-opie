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
    if (sz > 0) {          /* the vendor ignores sizes <= 0 (2026-12-18) */
        QFont f(font());
        f.setPointSize(sz);
        setFont(f);
    }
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

/* --- the FP arc-geometry trio + vlatan (round 8eH, §38dr) ---
 *
 * REACHABILITY (CORRECTED post-8eH — the original "dead code" claim was a
 * scanner bug: the GOT-load scan checked lw's rt field instead of its base
 * field): the trio IS reachable — Pie is called by VLEDraw::Draw_ZLFDJ
 * (x2), VLEDraw::Draw_ZLDDJ (x2) + a symbol-less wrapper @0x463728; Arc by
 * makeFactImageSymbol + a wrapper @0x4635dc. The wrappers take
 * (VLPainter*, QRect*, QPoint*, QPoint*) — forwarding a0 unchanged and
 * expanding rect+points to the 8 ints — and have no callers themselves
 * (refactoring leftovers; only .eh_frame/.pdr reference them). calArc's
 * only callers are Pie/Arc; vlatan's only caller is calArc; vlatan2's only
 * caller is vlatan. Whether the vendor's dimensional quirks below MANIFEST
 * depends on the caller args (VLEDraw round); the literal form is
 * preserved regardless. Everything is reproduced LITERALLY (quirks + the
 * Pie copy-paste bug included); the gate never executes any of it.
 *
 * vlatan/vlatan2: the vendor's atan pair (both GLOBAL: _Z6vlatand /
 * _Z7vlatan2d). vlatan @0x4620b0 (216 B) = the wrapper: odd-function sign
 * handling (x<0 → store -1 to the shared sign flag, negate x, negate the
 * result) + the |x|>1 range reduction atan(x) = ±(pi/2 - atan(1/x))
 * (constants 1.0 @0x5CD3B0, pi/2 @0x5CD1E8) → calls vlatan2. vlatan2
 * @0x461ab0 (1536 B) = a piecewise/binary-search atan approximation
 * (repeated c.lt.d threshold comparisons over .rodata intervals). The sign
 * flag lives in a shared .bss slot reached via the pointer slot at
 * GOT-0x646704 → 0x647ae0 — shared with the vendor's vlasin/vltan2 trig
 * family (5 slot refs, all inside that family; no other readers) — dead
 * state an implementation artifact of their hand-written odd-function
 * symmetry. (The earlier intent-level libm atan was replaced by the
 * literal approximation on 2026-12-18.) */
#include <math.h>

/* Literal since 2026-12-18 (was libm atan): vlatan2 @0x461ab0 is a
 * piecewise degree-7 polynomial over [0, 1] (Horner, the vendor's exact
 * operation order and constants; x < 1e-6 returns x, x > 1 or NaN
 * returns 0.0); vlatan @0x4620b0 folds the sign through the global
 * x_sign (0x647ae0, shared with the trig family) and maps |x| > 1 to
 * pi/2 - vlatan2(1/x). */
int x_sign;   /* 0x647ae0 (.bss, GLOBAL) */

double vlatan2(double x)
{
    double r;
    if (x < 1e-06)
        return x;
    if (x < 0.03) {
        r = x * -0.14195498580907737;
        r = r - 5.4754595880338085e-05;
        r = x * r; r = r + 0.20000138254023772;
        r = x * r; r = r - 1.6343364534431547e-08;
        r = x * r; r = r - 0.333333333260738;
        r = x * r; r = r + 1.0064345190574642e-13;
        r = x * r; r = r + 0.9999999999999988;
        r = x * r; r = r + 9.4284849038787e-19;
        return r;
    }
    if (x < 0.1) {
        r = x * -0.12620683654117174;
        r = r - 0.004911650137680163;
        r = x * r; r = r + 0.20068473297369677;
        r = x * r; r = r - 5.531901407048248e-05;
        r = x * r; r = r - 0.3333306064915654;
        r = x * r; r = r - 8.087398913059207e-08;
        r = x * r; r = r + 1.0000000013249866;
        r = x * r; r = r - 9.200775558104723e-12;
        return r;
    }
    if (x < 0.2) {
        r = x * -0.06650047636997998;
        r = r - 0.05112110118050926;
        r = x * r; r = r + 0.21656351577734725;
        r = x * r; r = r - 0.003175817318762021;
        r = x * r; r = r - 0.3329543128915229;
        r = x * r; r = r - 2.7759049588925444e-05;
        r = x * r; r = r + 1.000001145419585;
        r = x * r; r = r - 2.042971838922547e-08;
        return r;
    }
    if (x < 0.4) {
        r = x * 0.046181875451849756;
        r = r - 0.2223690250380704;
        r = x * r; r = r + 0.33125721852117695;
        r = x * r; r = r - 0.04693740766391552;
        r = x * r; r = r - 0.32271791981769987;
        r = x * r; r = r - 0.0014899276429021363;
        r = x * r; r = r + 1.000118784589232;
        r = x * r; r = r - 4.1185767688245445e-06;
        return r;
    }
    if (x < 0.6) {
        r = x * 0.0645412302126713;
        r = r - 0.256472689031872;
        r = x * r; r = r + 0.35275709272184264;
        r = x * r; r = r - 0.048884670274871464;
        r = x * r; r = r - 0.326792290937401;
        r = x * r; r = r + 0.0006570328638064865;
        r = x * r; r = r + 0.9996723611532312;
        r = x * r; r = r + 3.0996727206134e-05;
        return r;
    }
    if (x < 0.8) {
        r = x * 0.015305425139346804;
        r = r - 0.05034006736232699;
        r = x * r; r = r - 0.01958328913696583;
        r = x * r; r = r + 0.32723327086984116;
        r = x * r; r = r - 0.5562206452336429;
        r = x * r; r = r + 0.0851468153208555;
        r = x * r; r = r + 0.9822846926030654;
        r = x * r; r = r + 0.0015730674578866566;
        return r;
    }
    if (x <= 1.0) {
        r = x * -0.007074596181701766;
        r = r + 0.0711932301649704;
        r = x * r; r = r - 0.3034288485050042;
        r = x * r; r = r + 0.6968734199711375;
        r = x * r; r = r - 0.8461246921900307;
        r = x * r; r = r + 0.22209013287839754;
        r = x * r; r = r + 0.9462071659713243;
        r = x * r; r = r + 0.00566235128873771;
        return r;
    }
    return 0.0;
}

double vlatan(double x)
{
    double r;
    x_sign = 1;
    if (x < 0.0) {
        x_sign = -1;
        x = -x;
    }
    if (1.0 < x)
        r = 1.5707963267948966 - vlatan2(1.0 / x);
    else
        r = vlatan2(x);
    if (x_sign < 0)
        r = -r;
    return r;
}

/* calArc @0x462ca0 (236 B) — a low-precision atan2(a2, a1) in degrees
 * (a0/this UNUSED — a pure function). Machine: a1==0 → the cardinal
 * constants (90.0 @0x5CDA40 / 0.0 @0x5CDA38 / 270.0 @0x5CDA48); else
 * q = a2/a1 (INTEGER div — `div rs=a2, rt=a1`, trunc toward zero),
 * ang = vlatan((double)q) * 180.0 (180.0 @0x5CDA50); a1>=0 → return ang;
 * a1<0 → return ang/pi + 180.0 (pi @0x5CD1F0).
 *
 * THE FP QUIRK (reproduced literally): the a1>=0 path returns atan(q)*180
 * — MISSING the /pi the a1<0 path has (radians*180, i.e. degrees*pi, not
 * degrees; calArc(1,1) → 141.37 instead of 45). The a1<0 path IS the
 * correct atan2 quadrant fix in degrees. Dimensionally inconsistent — a
 * vendor bug in live code (reached via Pie/Arc ← VLEDraw etc.). */
double VLPainter::calArc(int a1, int a2)
{
    if (a1 == 0) {
        if (a2 > 0)
            return 90.0;
        if (a2 == 0)
            return 0.0;
        return 270.0;
    }
    int q = a2 / a1;                       /* integer division (a1 != 0) */
    double ang = vlatan((double)q) * 180.0;
    if (a1 >= 0)
        return ang;                        /* the vendor's missing-/pi quirk */
    return ang / M_PI + 180.0;             /* the atan2 quadrant fix, degrees */
}

/* Pie @0x462d8c (460 B, int x8) — the rect (x1,y1)-(x2,y2) normalised to
 * (minX, minY, w, h) [the 8eE Rectangle/Ellipse corner-swap pattern], then
 * TWO calArc calls → QPainter::drawPie(minX, minY, w, h, startAngle, span)
 * in 1/16-degree units (the x16.0 @0x5CDA58 + the cfc1-dance cvt.w.d —
 * the toolchain's trunc.w.d macro, verified instruction-identical to ours).
 *
 * QUIRK 1 (the vendor's copy-paste bug — reproduced literally): the center
 * offset is computed as (w/2 - minX) and ADDED to the point coords, where
 * Arc's (correct) shape is (minX + w/2) SUBTRACTED — so Pie measures the
 * angle from (minX - w/2, minY - h/2) instead of the rect's center.
 * QUIRK 2: span = (int)((end_deg - startAngle16) * 16.0) — a scale
 * mismatch (1/16-degree units subtracted from degrees); correct only when
 * startAngle == 0. Both are live-code vendor bugs (reached via VLEDraw
 * etc. — see the reachability correction above). */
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

/* Arc @0x462f58 (460 B, int x8) — the same shape as Pie with the CORRECT
 * center offset: cx = minX + w/2, cy = minY + h/2, and the angle = calArc
 * of (px - cx, py - cy) — the standard center-to-point vector →
 * QPainter::drawArc (the tail call). Same two quirks as Pie for the span
 * formula; the geometry itself is right (Pie's inversion is the bug). */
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