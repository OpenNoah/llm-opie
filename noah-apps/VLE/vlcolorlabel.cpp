/* vlcolorlabel.cpp — vlColorLabel (the colour-swatch label) — round 8eI
 * (§38ds, 2026-12-17). See vlcolorlabel.h for the full round documentation:
 * the class map, the base member probe (bg_col@92 / crect@76 / QLabel@228),
 * the §9c zero-slot situation, and the mouseReleaseEvent stub pending
 * vlColorDialog (8eK).
 *
 * The §9c zero-slot calls are NOT reproduced (they would jump to 0 / deref
 * NULL — the vendor's crash-if-run artifacts); the resolvable intent is
 * reconstructed + the unresolvable parts documented as blueprints, per the
 * §9c precedent. */

#include "vlcolorlabel.h"

#include "vlcolordialog.h"

#include <qpainter.h>
#include <qevent.h>
#include <qrect.h>

vlColorLabel::vlColorLabel(QColor color, QWidget *parent, char *name)
    : QLabel(parent, name, 0)
{
    /* @0x46679c (248 B): QLabel::QLabel(parent, name, 0) → the vptr pair
     * ([this+0]=vtable+8, [this+36]=vtable+488 — the QPD secondary) → the
     * m_color default (the vendor writes [this+228]=0 (pix) +
     * [this+232]=0x40000000 (RGB_INVALID, qcolor.h:46) = the invalid
     * QColor() state, qcolor.h:152) → QColor::operator=(&m_color, color).
     * In C++ the member's default construction is implicit; gcc may
     * optimise the invalid words away (immediately overwritten) — the
     * semantics are identical.
     *
     * §9c: the vendor makes TWO permanently-zero GOT-slot calls here —
     * (a0=this, a1=&m_color) via slot 0x6453EC and (a0=this, a1=36) via
     * slot 0x64631C (both zero + no reloc, readelf-verified → the ctor
     * would jump to 0 — the family's crash-if-run signature). Intent
     * UNRESOLVABLE; candidates documented: (a1=&m_color): a
     * setBackgroundColor(m_color)-ish / emit-ish initialiser; (a1=36): a
     * frame/flags-ish setter (36 = 0x24 — under QFrame's MShape=0xf
     * encoding, shape 4 + shadow 2-ish, or a WFlags value). STUBBED +
     * documented (§9c precedent). */
    m_color = color;
}

vlColorLabel::~vlColorLabel()
{
    /* The vendor: D1 @0x46674c (40 B — the vptr reset + ~QLabel) + D0
     * @0x4666f4 (88 B — D1's body + operator delete) + the QPD-secondary
     * dtor thunks @0x466f80/0x466fa4 (36 B each). Our build emits the
     * standard D0/D1/D2 + thunks (gcc 4.1) — sizes may differ slightly
     * (the NK2Window D2 precedent). */
}

QColor vlColorLabel::getColor()
{
    /* @0x4665ec (108 B): the vendor does QColor::operator=(&m_color(+228),
     * this+92) then returns a copy of m_color (sret). this+92 =
     * **QWidget::bg_col** (qwidget.h:582 — probed: crect@76..92, bg_col
     * @92..100, pal@100) — the widget's background colour. bg_col is
     * PRIVATE, so the vendor's source reached it via an offset cast /
     * header hack (the machine is a raw +92 read). The public semantic
     * equivalent = backgroundColor() (qwidget.h:224 — `const QColor&` =
     * &bg_col). Reproduced with the accessor: same value + same side
     * effect (m_color synced from bg_col), robust codegen; the vendor's
     * raw-offset read is not reconstructable without the header hack. */
    m_color = backgroundColor();
    return m_color;
}

void vlColorLabel::paintEvent(QPaintEvent *)
{
    /* @0x4664b8 (308 B): the vendor: §9c call (this, event) via the
     * permanently-zero slot 0x6448A4 (intent: the base QWidget::paintEvent
     * extend-call — the only (this, QPaintEvent*) candidate — NOT
     * reproduced, it would jump to 0) → QPainter p(sp+32) →
     * p.begin((QPaintDevice*)(this+36)) [the implicit QPaintDevice*
     * conversion — the QPD sub-object ✓] → §9c: setPen's colour =
     * *[0x646F10] (a permanently-zero DATA import — a QColor* from
     * somewhere unresolvable; the machine double-derefs → NULL deref if
     * run) → the rect math: w = [this+84]-[this+76]+1, h = [this+88]-
     * [this+80]+1 = **crect's** x2-x1+1 / y2-y1+1 (the inlined rect()
     * accessor — crect@76 ✓) → drawRect(0, 0, w, h) → p.end() + ~QPainter.
     *
     * Reconstruction: the setPen colour semantically = the label's colour
     * → m_color (the class's own member — kept in sync by the ctor +
     * drawNewColor; setBackgroundColor(m_color) in drawNewColor makes
     * bg_col == m_color anyway). The §9c base-call + the §9c setPen target
     * are documented, not reproduced. */
    QPainter p;
    p.begin(this);
    p.setPen(m_color);
    QRect r = rect();
    /* the vendor's machine: w = [this+84]-[this+76]+1, h = [this+88]-
     * [this+80]+1 = crect's corner reads — the INLINED public width()/
     * height() accessors (Qt 2.3.10: width() = x2-x1+1, height() =
     * y2-y1+1 — the corners x1/y1/x2/y2 are PRIVATE, qrect.h:130-133,
     * so the vendor's source used the public accessors — inlined to the
     * raw corner reads ✓). */
    p.drawRect(0, 0, r.width(), r.height());
    p.end();
}

void vlColorLabel::mouseReleaseEvent(QMouseEvent *)
{
    /* @0x466b5c (292 B) — the blueprint was decoded in 8eI (§38ds); the
     * wiring landed with vlColorDialog (8eK, §38du):
     *   QColor tmp = bg_col (the vendor's raw +92 read — reproduced via
     *   the public backgroundColor() accessor, the §38ds pattern) →
     *   stack vlColorDialog dlg(tmp, this, 0) (the vendor: sp+32, the
     *   ctor @0x4681b0) → connect(&dlg, "selected(const QColor&)", this,
     *   "drawNewColor(const QColor&)") (the vendor's strings "2selected
     *   (const QColor &)" @0x5CDCD0 / "1drawNewColor(const QColor &)"
     *   @0x5CDECC — the digit+space artefact, plain names per the
     *   nk2dialog precedent; the moc signature strings match: 'selected
     *   (const QColor&)' @0x5D36E4 / 'drawNewColor(const QColor&)'
     *   @0x5D3664) → dlg.exec() (NK2Dialog::exec @0x43a5f4 — modal: the
     *   grid's selected → drawNewColor updates the swatch + re-emits
     *   retrnColor) → the dlg dtor on scope exit (the vendor: the normal
     *   path @0x467170 + the exception path).
     * §9c: the vendor's trailing permanently-zero GOT-slot call (0x64651C
     * — THE SAME slot as vlColorDialog::mouseReleaseEvent's — the
     * family's shared broken import; the intent = the base
     * QLabel/QWidget::mouseReleaseEvent pass-down) — NOT reproduced (it
     * would jump to 0); documented (§38ds precedent). */
    QColor tmp = backgroundColor();
    vlColorDialog dlg(tmp, this, 0);
    connect(&dlg, "selected(const QColor&)", this, "drawNewColor(const QColor&)");
    dlg.exec();
}

void vlColorLabel::drawNewColor(const QColor &color)
{
    /* @0x466658 (156 B): QColor::operator=(&m_color(+228), &color) →
     * vtable[20] = QWidget::setBackgroundColor(&m_color) (the virtual call
     * — sets bg_col; the swatch's background IS the colour) → the emit:
     * QColor temp = copy of m_color (QColor::QColor(sp+24, &m_color)) +
     * retrnColor(&temp) — the direct local call @0x5b402c (528 B — the moc
     * signal; by-value param → the hidden-pointer temp ✓). The typo'd
     * signal name is preserved (vlcolorlabel.h). */
    m_color = color;
    setBackgroundColor(m_color);
    emit retrnColor(m_color);
}

#include "vlcolorlabel.moc"