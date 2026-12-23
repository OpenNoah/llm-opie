#ifndef VLCOLORDIALOG_H
#define VLCOLORDIALOG_H

#include "nk2dialog.h"

#include <qcolor.h>
#include <qframe.h>

class QLabel;
class QPushButton;
class QMouseEvent;

/* ColorPanelButton — the colour-swatch BUTTON of the colour-dialog family
 * (the dialog's colour grid: vlColorDialog::addColor @0x4676f8 creates one
 * per colour — `operator new(200)` → **sizeof = 200 = QFrame(188) +
 * QColor m_color @+188 + m_active bit @+196** — and connects each button's
 * selected(const QColor&) → the dialog's showChoiceColor(const QColor&)
 * (the vendor's connect strings "2selected (const QColor &)" @0x5CDCD0 /
 * "1showChoiceColor(const QColor &)" @0x5CDD30 — the digit-prefix + space
 * artefact, the nk2dialog precedent). LIVE code (the ctor is loaded at
 * addColor @0x467788; the §38dr-corrected scanner).
 *
 * ROUND 8eJ (§38dt, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (@0x466fd0-0x46757c + the moc @0x5b4590-0x5b4ca8 + the vtable @0x63f558,
 * 492 B = 108 primary fns + the QPD secondary @word 110 — vptrs
 * [this+0]=vtable+8 / [this+36]=vtable+456 — standard MI §38dl).
 * **ColorPanelButton : QFrame** (NOT QPushButton — the vtable's [52]/[54]/
 * [75]/[83]/[100-109] = the QFrame group; vtable[100] =
 * QFrame::setFrameStyle(int)).
 *
 * THE §9c FAMILY — **RESOLVED in round 8eQ (§38dz/§38ea)**: the ctor's
 * setGeometry call (slot 0x644B50 → dynsym[192] = QWidget::setGeometry
 * (int,int,int,int) — the 8eJ guess CONFIRMED) + paintEvent's base-paint
 * call (0x6448A4 → dynsym[21] = QFrame::paintEvent — the qualified
 * protected call compiles) + the setPen data (0x646F10 → dynsym[2480] =
 * Qt::black — the border is BLACK, not m_color — reproduced literally) +
 * mousePress's whole body (0x647574 → dynsym[2889] = QWidget::
 * mousePressEvent — the qualified base call) — the GOT→dynsym mapping
 * (sym = got_idx − 88) names them ALL: the "crash-if-run" signature was
 * the vendor-linker's missing-stub artifact (the patched rootfs loader
 * fills the slots at run time). All reproduced.
 *
 * THE QUIRKS (all reproduced literally):
 * - setActive stores bit 0 of +196 on both paths and sets frame style 50
 *   (active) or 0; the ctor's setActive(false) initialises the bit.
 *   (Corrected 2026-12-18: the earlier reading missed the delay slots.)
 * - enter/leave: the hover frame applies only when NOT active (the beqz
 *   delay-slot pattern: a1 = 50/0 set on BOTH paths; active → plain
 *   return).
 * - the ctor's bool param goes to QFrame's WFlags f param (0/1) + the
 *   4th param TRUE — NOT to setActive (the ctor calls setActive(FALSE)
 *   unconditionally).
 */
class ColorPanelButton : public QFrame
{
    Q_OBJECT
public:
    /* @0x4675cc (300 B) — the vendor's signature (const QColor& — the
     * RK6QColor mangling ✓). The addColor call site passes
     * (color, x, y, dialog, 0, false). */
    ColorPanelButton(const QColor &color, int x, int y, QWidget *parent,
                     const char *name, bool active);
    ~ColorPanelButton();

    /* @0x466fd0 (84 B) — m_active = b; setFrameStyle(active ? 50 : 0) */
    void setActive(bool b);

protected:
    void paintEvent(QPaintEvent *);        /* @0x467208 (416 B) */
    void enterEvent(QEvent *);             /* @0x467024 (52 B) */
    void leaveEvent(QEvent *);             /* @0x467058 (52 B) */
    void mousePressEvent(QMouseEvent *);   /* @0x4671d0 (28 B) — §9c stub */
    void mouseReleaseEvent(QMouseEvent *); /* @0x4671ec (28 B) — emit selected */

signals:
    /* The moc signature string @0x5D36E4 = 'selected(const QColor&)' —
     * emitted by mouseReleaseEvent with &m_color (a1 = this+188 in the
     * jr's delay slot). The dialog's showChoiceColor receives it. */
    void selected(const QColor &color);

private:
    QColor m_color;   /* +188 — the invalid QColor() default, then the ctor's
                       * operator= (the [188]=0/[192]=RGB_INVALID words —
                       * qcolor.h:46 — same pattern as vlColorLabel) */
    unsigned int m_active : 1;  /* +196 bit 0 — written by every setActive()
                       * (the ctor's setActive(false) initialises it); the
                       * vendor's lw/and ~1/or/sw sequence. Corrected
                       * 2026-12-18 (was an int, bit 1 cleared, stored only
                       * when activating). */
};


/* vlColorDialog — the modal colour-picker dialog of the colour-dialog
 * family (LIVE: the ctor is loaded at vlColorLabel::mouseReleaseEvent
 * @0x466ba8 — stubbed pending this class — + VLEMainWindow::
 * procBackgroundColor @0x51c5c8 — both stack-allocate + exec()).
 *
 * ROUND 8eK (§38du, 2026-12-17) — RECONSTRUCTED from the vendor bin/VLE
 * (@0x46708c-0x46885C + the moc @0x5b45a8-0x5b52a0 + the vtable @0x63f348,
 * 528 B). **vlColorDialog : NK2Dialog** — the vtable embeds NK2Dialog's
 * titlebar surface (setCaption/hide/keyPressEvent/resizeEvent/closeEvent/
 * the GetButton-* overrides + ButtonClicked + the 5 thunks — all
 * reconstructed §3a/8eF) +
 * the NMTitleButtonsInterface secondary vtable @word 120 (**ott = -168** —
 * the iface subobject at +168 in NMQDialog : QDialog, public
 * NMTitleButtonsInterface) + the QWidget::setGeometry(QRect)/setWState/
 * setWFlags LOCAL trio (the vendor link artifact — behaviourally identical
 * to our libqt imports).
 *
 * sizeof = 248 = NK2Dialog(236 — m_caption@+232, QString = 4 B) + THREE own
 * members: QLabel* m_preview @+236, QPushButton* m_okButton @+240,
 * QPushButton* m_cancelButton @+244.
 *
 * THE DIALOG (the ctor @0x4681b0, 1708 B — fully decoded): NK2Dialog
 * (parent, name, flags=1, modal=1, f=0) → setFixedSize(180, 160) →
 * widget_flags &= ~(WStyle_Minimize|WStyle_ContextHelp) (the vendor's raw
 * write to the PRIVATE widget_flags@+60 — probed; reproduced with the
 * offset cast + documented) → setCaption(tr("颜色设置")) →
 * SetCustomButtons(0) (the iface member — the compiler adjusts this to
 * +168 ✓ matches the machine) → **the 30-colour grid** (the .data palette
 * @0x644330 = 30 RGB triples — 6 cols × 5 rows at x=10+25·col, y=10+
 * 20·row, idx = row·6+col — each a ColorPanelButton via addColor) → the
 * preview QLabel (empty text, (20,120) 30×40, the initial colour) → the
 * OK button tr("确定") ((80,125) 24×40, released → clickOk) → the Cancel
 * button tr("取消") ((125,125) 24×40, released → close) → QAccel(this):
 * Key_Enter (0x1005) → clickOk.
 *
 * THE COLOUR FLOW: a grid button's selected(m_color) → showChoiceColor →
 * the preview's setBackgroundColor (the preview's bg_col IS the dialog's
 * current colour) → clickOk → emit selected(preview bg_col) + accept().
 *
 * §9c RESOLVED (round 8eQ — §38dz): mouseReleaseEvent = ONE tail call —
 * slot 0x64651C → dynsym[1843] = QWidget::mouseReleaseEvent (the chain
 * NK2Dialog → NK2Widget → NMQWidget : QWidget — no intermediate override
 * — the qualified protected call compiles) → REPRODUCED (the body = the
 * base call — the 28-B surface, ours 28 ✓). The two symbol-less
 * functions @0x468860/0x468980 (NK2Dialog base ctor + vtable + a QColor
 * copy from a global GOT entry (0 in the file, bound at load; not NULL) + a
 * stack-dialog ctor/dtor) are UNREACHABLE
 * dead artifacts (no slot, no baked reference, no caller — crash-if-run
 * anyway) — documented, not reconstructed.
 */
class vlColorDialog : public NK2Dialog
{
    Q_OBJECT
public:
    /* @0x4681b0 — QColor BY VALUE (the E-mangled
     * _ZN13vlColorDialogC1E6QColorP7QWidgetPc — the non-trivial-class
     * hidden-pointer ABI §38ds). The initial colour = the preview's
     * background (the dialog's current-colour state lives in the preview
     * widget's bg_col). */
    vlColorDialog(QColor color, QWidget *parent = 0, char *name = 0);
    vlColorDialog(QWidget *parent, char *name);   /* uncalled in VLO */
    ~vlColorDialog();

    /* @0x4670ac (72 B) — sret copy of the preview's bg_col (the vendor's
     * raw +92 read — reproduced via the public backgroundColor()
     * accessor, the §38ds pattern). */
    QColor getColor();

protected:
    void mouseReleaseEvent(QMouseEvent *);   /* @0x4670f4 — tail call to QWidget::mouseReleaseEvent */

public slots:
    /* @0x46708c (32 B) — the grid buttons' selected → the preview's
     * setBackgroundColor (the connect: "selected(const QColor&)" →
     * "showChoiceColor(const QColor&)" — addColor @0x467788). */
    void showChoiceColor(const QColor &color);
    /* @0x4674d4 (80 B) — emit selected(preview bg_col) + accept() (the
     * OK button's released + the QAccel's Key_Enter). */
    void clickOk();

signals:
    /* The moc signature string @0x5D36E4 = 'selected(const QColor&)' —
     * the SAME signal signature as ColorPanelButton's + vlColorLabel's
     * dialog connect (the family's shared "2selected (const QColor &)"
     * @0x5CDCD0 string). */
    void selected(const QColor &color);

private:
    /* @0x4676f8 (280 B) — one grid button: QColor c(rgb[0..2]) (the
     * inline 3-int ctor → the library setRgb — matches the machine) +
     * new ColorPanelButton(c, x, y, this, 0, false) + the selected →
     * showChoiceColor connect. */
    void addColor(const int *rgb, int x, int y);

    QLabel      *m_preview;       /* +236 — the colour preview swatch */
    QPushButton *m_okButton;      /* +240 — tr("确定") */
    QPushButton *m_cancelButton;  /* +244 — tr("取消") */
};

#endif /* VLCOLORDIALOG_H */