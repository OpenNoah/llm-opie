#ifndef VLCOLORLABEL_H
#define VLCOLORLABEL_H

#include <qlabel.h>
#include <qcolor.h>

/* vlColorLabel — the colour-swatch label (the colour-dialog family's first
 * class; LIVE code — its ctor is loaded at 8 sites incl. VLNoteEdit::
 * initUI @0x4693bc, getColor at 10 sites incl. VLNoteEdit::saveData; the
 * reachability was confirmed by the CORRECTED scanner — see §38dr's
 * correction for the rt-vs-base field bug that briefly misreported the
 * family as dead).
 *
 * ROUND 8eI (§38ds, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (@0x4664b8-0x466c94 + the moc @0x5b3d20-0x5b4590 + the vtable @0x63f128,
 * 524 B = 116 primary fns + the QPaintDevice secondary @word 118 — the
 * vptrs [this+0]=vtable+8 / [this+36]=vtable+488 — standard MI §38dl).
 * **vlColorLabel : QLabel** — sizeof = 236 = QLabel(228) + EXACTLY ONE own
 * member: QColor m_color @+228 (the vendor's VLNoteEdit::initUI does
 * `operator new(236)` — verified).
 *
 * The base member map (probed against the qt-2.3.10 headers, sizeof
 * test-compiled under qemu): fpos@68, crect@76 (QRect — the swatch rect in
 * paintEvent), **bg_col@92 (QColor — the widget's background colour —
 * qwidget.h:582)**, pal@100 (QPalette = 4 B PIMPL), frect@156 (QFrame),
 * ltext@188, lpixmap@192, lmovie@196, lbuddy@200.
 *
 * Swatch semantics: drawNewColor sets m_color + setBackgroundColor (→
 * bg_col) + emits retrnColor; getColor returns the current colour (the
 * vendor syncs m_color from bg_col first); mouseReleaseEvent opens a modal
 * vlColorDialog on the current colour and connects selected→drawNewColor;
 * paintEvent draws the swatch rect (the crect dims).
 *
 * §9c NOTE: the class is riddled with PERMANENTLY-ZERO GOT slots — the
 * ctor's two calls (0x6453EC / 0x64631C), paintEvent's call (0x6448A4) +
 * the setPen data load (0x646F10 → NULL deref), mouseRelease's call
 * (0x64651C) — zero + no reloc (readelf-verified): the vendor's code
 * CRASHES if executed → the family never ran in a working shipped app (or
 * the app crashes in those flows). Per the §9c precedent the calls are
 * stubbed + documented (intent where resolvable, blueprint where not).
 * mouseReleaseEvent — the blueprint was decoded in 8eI; the WIRING landed
 * with vlColorDialog (8eK, §38du): bg_col → stack dlg → connect(selected
 * → drawNewColor) → dlg.exec() (modal) — the §9c trailing base-call
 * (0x64651C, shared with vlColorDialog's mRE) documented, not reproduced.
 */
class vlColorLabel : public QLabel
{
    Q_OBJECT
public:
    /* @0x46679c (248 B) — the vendor's signature: QColor BY VALUE (the
     * E-mangled _ZN12vlColorLabelC1E6QColorP7QWidgetPc — a non-trivial
     * class by value = the o32 hidden-pointer ABI; our gcc 4.1.2 mangles
     * it identically — verified by test compile). */
    vlColorLabel(QColor color, QWidget *parent = 0, char *name = 0);
    ~vlColorLabel();

    /* @0x4665ec (108 B) — sret (QColor has a user-defined copy ctor →
     * the hidden-pointer return rule — verified by test compile). */
    QColor getColor();

protected:
    void paintEvent(QPaintEvent *);          /* @0x4664b8 (308 B) */
    void mouseReleaseEvent(QMouseEvent *);   /* @0x466b5c (292 B) — STUB, 8eK */

public slots:
    /* @0x466658 (156 B) — the connect target of vlColorDialog's selected
     * (the vendor's connect string "1drawNewColor(const QColor &)"; the
     * moc signature string @0x5d3664 = 'drawNewColor(const QColor&)'). */
    void drawNewColor(const QColor &color);

signals:
    /* THE VENDOR'S TYPO — preserved ("retrn", not "return"): the moc
     * signature string @0x5d3680 = 'retrnColor(QColor)' — QColor BY VALUE
     * (the same E-rule hidden pointer: drawNewColor's emit copies m_color
     * to a stack temp + passes its address — matches the machine). */
    void retrnColor(QColor);

private:
    QColor m_color;   /* +228 — the ONLY own member (new(236) = 228+8 ✓) */
};

#endif /* VLCOLORLABEL_H */