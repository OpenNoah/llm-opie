#ifndef NK2MULTILINEEDIT_H
#define NK2MULTILINEEDIT_H

#include <qmultilineedit.h>
#include <qevent.h>

/* NK2MultiLineEdit — the VLE's multi-line edit (the NK2LineEdit sibling;
 * DISTINCT from libscical's NK2MultiLineEdit — that one is the SciCal
 * calculator's display with the calculator_equ_process_signal/textChangeEvent
 * key filter; VLE's has the clicked/doubleClicked/focusIn/focusOut/keyPressed
 * signals + the six overrides. VLE does NOT link libscical — no clash).
 *
 * ROUND 8eO (§38dy, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (@0x457770-0x457b48 + the moc @0x5b1cb0-0x5b2380 + the vtable @0x63e688,
 * 680 B). **NK2MultiLineEdit : QMultiLineEdit** — the five event overrides
 * mirror NK2LineEdit's pattern (8eD): the QMultiLineEdit base handler FIRST
 * (the qualified protected-virtual call — the machine's direct import ✓),
 * THEN the tail-emitted signal:
 *   keyPressEvent         → QMultiLineEdit::keyPressEvent         + keyPressed(e)
 *   mousePressEvent       → QMultiLineEdit::mousePressEvent       + clicked()
 *   mouseDoubleClickEvent → QMultiLineEdit::mouseDoubleClickEvent + doubleClicked()
 *   focusInEvent          → QMultiLineEdit::focusInEvent          + focusIn()
 *   focusOutEvent         → QMultiLineEdit::focusOutEvent         + focusOut()
 * plus paintEvent (@0x457770, 28 B) — the vendor's TYPE-CONFUSED tail call
 * to QTableView::paintEvent (via the .MIPS.stubs entry @0x5C9910 — QMultiLineEdit
 * has NO paintEvent override (qmultilineedit.h) — the vendor's copy-paste
 * bug; QTableView::paintEvent is PROTECTED (qtableview.h:124-128) so the
 * literal form is not compilable without an access hack — the class is
 * never instantiated → STUBBED + documented (§38ds precedent)).
 *
 * THE DEAD CLASS (the §38dn "no ctor" question RESOLVED): the vendor has
 * TWO UNNAMED identical ctor bodies (@0x4579b4/0x457a5c — QMultiLineEdit
 * (parent, name) + the vptr pair + the §9c zero(this,0) call via the
 * permanently-zero slot 0x647230 — crash-if-run + [this+328] = 1) — with
 * **NO callers** (no GOT slot, no baked reference, whole-file scan) — the
 * class is NEVER instantiated (the vtable/dtors/moc/handlers exist via the
 * key-function rule only). The ctor is declared INLINE here (never
 * instantiated → no code → no symbol — matching the vendor's surface; the
 * §38dq NK2Window precedent). sizeof(QMultiLineEdit) = 328 (probed) →
 * [this+328] = the FIRST OWN MEMBER: char m_flag328 (set to 1 in the ctor;
 * the vendor's meaning unknowable — the class is dead).
 *
 * The §9c zero(this,0) call in the vendor's ctor bodies is skipped +
 * documented (the intent unresolvable — a 2-arg init-ish call).
 */
class NK2MultiLineEdit : public QMultiLineEdit
{
    Q_OBJECT
public:
    /* the inline ctor (the §38dq precedent — the vendor's two UNNAMED ctor
     * bodies have no callers; never instantiated → no code → no symbol).
     * The body: the vendor's [this+328] = 1 (m_flag328); the §9c
     * zero(this,0) call skipped + documented (the cpp). */
    NK2MultiLineEdit(QWidget* parent = 0, const char* name = 0)
        : QMultiLineEdit(parent, name)
    {
        m_flag328 = 1;
    }
    ~NK2MultiLineEdit();

protected:
    void paintEvent(QPaintEvent *);            /* @0x457770 — §9c-adjacent STUB */
    void keyPressEvent(QKeyEvent *);           /* @0x45778c (84 B) */
    void mousePressEvent(QMouseEvent *);       /* @0x4577e0 (72 B) */
    void mouseDoubleClickEvent(QMouseEvent *); /* @0x457828 (72 B) */
    void focusInEvent(QFocusEvent *);          /* @0x4578b8 (72 B) */
    void focusOutEvent(QFocusEvent *);         /* @0x457870 (72 B) */

signals:
    void clicked();             /* the moc emitters @0x5b1d54/0x5b1d74/
                                   0x5b1d94/0x5b1db4 (32 B each) */
    void doubleClicked();
    void focusIn();
    void focusOut();
    void keyPressed(QKeyEvent*); /* @0x5b2154 (500 B — the signal body) */

private:
    char m_flag328;   /* +328 — the first (only) own member (sizeof(QMultiLineEdit)
                       * = 328 probed) — set to 1 in the ctor; the vendor's
                       * meaning unknowable (the dead class) */
};

#endif /* NK2MULTILINEEDIT_H */