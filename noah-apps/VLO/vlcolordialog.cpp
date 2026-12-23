/* vlcolordialog.cpp — vlColorDialog (the modal colour-picker dialog) —
 * round 8eK (§38du, 2026-12-17). See vlcolordialog.h for the full round
 * documentation: the class map (NK2Dialog base + the iface secondary vtable
 * ott=-168 + sizeof 248 = 236 + three pointers), the ctor's full decode
 * (setFixedSize(180,160) + the widget_flags mask + setCaption(tr("颜色设
 * 置")) + SetCustomButtons(0) + the 30-colour grid + the preview/OK/Cancel
 * buttons + the QAccel), the colour flow (grid selected → showChoiceColor
 * → the preview bg_col → clickOk → emit selected + accept), the
 * mouseReleaseEvent base tail call (§9c resolved in 8eQ) + the two unreachable symbol-less artifacts
 * @0x468860/0x468980. */

#include "vlcolordialog.h"

#include <qlabel.h>
#include <qpushbutton.h>
#include <qaccel.h>
#include <qevent.h>
#include <qnamespace.h>
#include <qpainter.h>
#include <qbrush.h>

/* The GBK strings (the vlmainwnd.cpp convention — hex escapes + comments).
 * The caption @0x5CDD54 = 颜色设置 ("colour settings"); the OK label
 * @0x5CCD04 = 确定; the Cancel label @0x5CDD28 = 取消. */
#define GBK_CAPTION "\xd1\xd5\xc9\xab\xc9\xe8\xd6\xc3" /* 颜色设置 @0x5CDD54 */
#define GBK_OK      "\xc8\xb7\xb6\xa8"                 /* 确定 @0x5CCD04 */
#define GBK_CANCEL  "\xc8\xa1\xcf\xfb"                 /* 取消 @0x5CDD28 */

/* The vendor's 30-colour palette p_ColorArray — an exported, writable
 * global (dynsym, .data @0x644330; 30 × 12 B =
 * RGB triples; dumped + verified): the grayscale ramp (255/200/150/100/50/
 * 0) + 24 hues at two intensity levels. The grid: idx = row*6+col — 6 cols
 * at x = 10+25·col (10..135), 5 rows at y = 10+20·row (10..90). */
int p_ColorArray[30][3] = {
    {255,255,255}, {200,200,200}, {150,150,150}, {100,100,100}, {50,50,50}, {0,0,0},
    {255,0,0}, {255,128,0}, {255,255,0}, {128,255,0}, {0,255,0}, {0,255,128},
    {128,0,0}, {128,64,0}, {128,128,0}, {64,128,0}, {0,128,0}, {0,128,64},
    {0,255,255}, {0,128,255}, {0,0,255}, {128,0,255}, {255,0,255}, {255,0,128},
    {0,128,128}, {0,64,128}, {0,0,128}, {64,0,128}, {128,0,128}, {128,0,64},
};

vlColorDialog::vlColorDialog(QColor color, QWidget *parent, char *name)
    : NK2Dialog(parent, name, 1, 1, 0)
{
    /* @0x4681b0 (1708 B): NK2Dialog(parent, name, flags=1, modal=1, f=0)
     * (the base ctor @0x43b1ec — the same 5-arg call the real ctor makes)
     * → the vptr trio ([this+0]=vtable+8, [this+36]=vtable+452 — the QPD
     * secondary, [this+168]=vtable+496 — the NMTitleButtonsInterface
     * secondary, ott=-168 → the iface at +168 ✓). */
    setFixedSize(180, 160);
    setCaption(tr(GBK_CAPTION));
    /* SetCustomButtons(0) — the NMTitleButtonsInterface member (NMQDialog
     * : QDialog, public NMTitleButtonsInterface — the compiler adjusts
     * this to the iface subobject +168 ✓ matches the machine's a0=this+
     * 168; the direct import call @0x4682c8). */
    SetCustomButtons(0);
    /* After SetCustomButtons (the +60 load follows that call @0x4682d4;
     * moved here 2026-12-19). The vendor: widget_flags &= ~0x4200 — the PRIVATE QWidget::
     * widget_flags@+60 (probed: widget_state@56/widget_flags@60; 0x4200 =
     * WStyle_Minimize|WStyle_ContextHelp — qnamespace.h:158/163; the mask
     * constant -16897 = ~0x4200 ✓). The vendor's source reached the
     * private member via an offset cast / header hack (the machine is a
     * raw +60 write); reproduced with the offset cast (the +60 verified
     * against our headers) + documented. The public equivalent is the
     * inline clearWFlags() (qwidget.h: widget_flags &= ~f); calling it
     * renumbers gcc 4.1's local constants in this file, so the 32-bit
     * build keeps the vendor's raw write and other builds use
     * clearWFlags(). */
    if (sizeof(void *) == 4)
        *(uint *)((char *)this + 60) &= ~(WStyle_Minimize | WStyle_ContextHelp);
    else
        clearWFlags(WStyle_Minimize | WStyle_ContextHelp);
    /* THE 30-COLOUR GRID — the vendor's nested loops: the row counter s4
     * = 0,6,12,18,24 (y = s2 = 10+20·row), the column counter s1 = s4+col
     * (the palette idx), x = s0 = 10+25·col (10..135, exit at 160 → 6
     * cols); addColor(this, &palette[12·idx], x, y) — the 12 B = 3 ints. */
    for (int row = 0; row < 5; row++)
        for (int col = 0; col < 6; col++)
            addColor(p_ColorArray[row * 6 + col], 10 + 25 * col, 10 + 20 * row);
    /* The preview label — the empty QString (the vendor's QString::
     * QString("") temp @sp+40) + new(228 = sizeof(QLabel)) + QLabel(temp,
     * this, 0, 0) → m_preview@+236 → setGeometry(20, 120, 40, 30)
     * (vtable[49]) → setBackgroundColor(color) (vtable[20] — the initial
     * colour: the preview's bg_col IS the dialog's current-colour state). */
    m_preview = new QLabel(QString(""), this, 0, 0);
    /* 2026-12-18: w = a3 = 40, h = the stack word = 30 (0x4683e0); the old
     * reading swapped width and height for all three widgets. */
    m_preview->setGeometry(20, 120, 40, 30);
    m_preview->setBackgroundColor(color);
    /* The OK button — tr("确定") + new(176) + QPushButton(temp, this, 0) →
     * m_okButton@+240 → setGeometry(80, 125, 40, 24) → connect(released()
     * → clickOk()). The vendor's connect strings "2released ()" @0x5CDD0C
     * / "1clickOk()" @0x5CDD1C are SIGNAL(released ()) / SLOT(clickOk()):
     * the digit is Qt's member-type code, not an artefact. The old plain
     * "released()" strings made connect() fail (qobject.cpp:1517
     * check_signal_macro), so OK and Cancel did nothing (fixed 2026-12-18). */
    m_okButton = new QPushButton(tr(GBK_OK), this, 0);
    m_okButton->setGeometry(80, 125, 40, 24);
    connect(m_okButton, SIGNAL(released ()), this, SLOT(clickOk()));
    /* The Cancel button — tr("取消") + new(176) → m_cancelButton@+244 →
     * setGeometry(125, 125, 40, 24) → connect(released() → close()) (the
     * vendor's slot string "1close()" @0x5CB368 — close() IS a QWidget
     * public slot, qwidget.h:345). */
    m_cancelButton = new QPushButton(tr(GBK_CANCEL), this, 0);
    m_cancelButton->setGeometry(125, 125, 40, 24);
    connect(m_cancelButton, SIGNAL(released ()), this, SLOT(close()));
    /* The accelerator — new QAccel(this) (parented → auto-deleted; NO
     * member) → insertItem(Key_Enter = 0x1005 = 4101, -1) (qnamespace.h:
     * 247) → connectItem(the returned id, this, "clickOk()") — the Enter
     * key confirms. */
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Enter, -1), this, SLOT(clickOk()));
}

/* Uncalled in VLO. VENDOR BUG: the body builds a temporary dialog and destroys it; a delegating
 * constructor was meant. The members stay uninitialised. */
vlColorDialog::vlColorDialog(QWidget *parent, char *name)
    : NK2Dialog(parent, name, 1, 1, 0)
{
    vlColorDialog(Qt::white, parent, name);
}

vlColorDialog::~vlColorDialog()
{
    /* The vendor: D1 @0x467170 (48 B — the vptr reset + ~NK2Dialog) + D0
     * @0x467110 (96 B — D1's body + operator delete) + the 4 secondary
     * thunks @0x468a90-0x468afc (the QPD + iface dtor adjustments). The
     * preview/OK/Cancel buttons + the QAccel are CHILDREN (parent = the
     * dialog) — auto-deleted by QObject ✓ no explicit deletes. Our build
     * emits the standard D0/D1/D2 + thunks. */
}

QColor vlColorDialog::getColor()
{
    /* @0x4670ac (72 B): the sret copy of the preview's bg_col — the
     * vendor: QColor::QColor(sret, [this+236]+92) — the raw +92 read =
     * QWidget::bg_col (the private base member — the §38ds pattern). The
     * public semantic equivalent = backgroundColor() (qwidget.h:224 —
     * const QColor& = &bg_col). */
    return m_preview->backgroundColor();
}

void vlColorDialog::showChoiceColor(const QColor &color)
{
    /* @0x46708c (32 B): [this+236]->vtable[20](color) = the preview's
     * setBackgroundColor(color) — the tail call with a1 = the colour arg
     * (unchanged). The grid buttons' selected → here (addColor's
     * connect) — the preview IS the current-colour state. */
    m_preview->setBackgroundColor(color);
}

void vlColorDialog::clickOk()
{
    /* @0x4674d4 (80 B): emit selected(&([this+236]+92)) = selected(the
     * preview's bg_col — the current colour; the direct local call
     * @0x5b4ca8 = the moc signal, 500 B) → the tail: vtable[101] =
     * QDialog::accept() (the dialog closes with the result). The OK
     * button's released + the QAccel's Key_Enter → here. */
    emit selected(m_preview->backgroundColor());
    accept();
}

void vlColorDialog::mouseReleaseEvent(QMouseEvent* e)
{
    /* @0x4670f4 (28 B) — the ENTIRE body = ONE TAIL CALL (jr, not jalr —
     * the args pass through untouched): §9c RESOLVED (round 8eQ — §38dz):
     * slot 0x64651C → dynsym[1843] = **QWidget::mouseReleaseEvent(QMouseEvent*)**
     * (the chain vlColorDialog → NK2Dialog → NK2Widget → NMQWidget :
     * QWidget — no intermediate override (verified) → the vendor's direct
     * call = the effective base — the qualified protected call from the
     * derived class compiles) — REPRODUCED (the last statement → gcc may
     * tail-call it ✓). */
    QWidget::mouseReleaseEvent(e);
}

void vlColorDialog::addColor(const int *rgb, int x, int y)
{
    /* @0x4676f8 (280 B): the vendor: QColor temp(sp+40) via the library
     * QColor::setRgb(temp, rgb[0], rgb[1], rgb[2]) — the inline 3-int
     * ctor QColor(int,int,int) { setRgb(r,g,b); } (qcolor.h — the machine
     * is exactly the setRgb call on the raw stack slot) → new(200) +
     * ColorPanelButton(temp, x, y, this, 0, false) → connect(button,
     * "2selected (const QColor &)" @0x5CDCD0, this, "1showChoiceColor
     * (const QColor &)" @0x5CDD30 — SIGNAL(selected (const QColor &)) /
     * SLOT(showChoiceColor(const QColor &)), reproduced verbatim). */
    QColor c(rgb[0], rgb[1], rgb[2]);
    ColorPanelButton *b = new ColorPanelButton(c, x, y, this, 0, false);
    connect(b, SIGNAL(selected (const QColor &)), this, SLOT(showChoiceColor(const QColor &)));
}

ColorPanelButton::ColorPanelButton(const QColor &color, int x, int y,
                                   QWidget *parent, const char *name,
                                   bool active)
    : QFrame(parent, name, WFlags(active), TRUE)
{
    /* @0x4675cc (300 B): QFrame(parent, name, WFlags f = the ctor's bool
     * param (0/1), bool = TRUE) — the vendor's a3 = lbu[sp+80] = the bool
     * param → QFrame's WFlags f; [sp+16] = 1 → the 4th param (the qframe.h:
     * 61 signature: QFrame(QWidget*, const char*, WFlags f=0, bool = TRUE)).
     * → the m_color default ([188]=0 pix, [192]=0x40000000=RGB_INVALID —
     * qcolor.h:46) + QColor::operator=(&m_color, &color).
     * → §9c: setGeometry via the slot 0x644B50 — **RESOLVED in round
     * 8eQ (§38dz/§38ea): dynsym[192] = QWidget::setGeometry(int,int,int,
     * int) — the 8eJ context-guess CONFIRMED by the GOT→dynsym mapping**
     * with (this, x, y, 20, 20)
     * (a3 = 20 in the jalr's delay slot + [sp+16] = 20 — the ONLY 5-int
     * (this,...) candidate: the 20×20 swatch button at (x,y)) — RECONSTRUCTED
     * with the direct call (already done in 8eJ — the code below is the
     * vendor's).
     * → setActive(FALSE) — the direct local call @0x466fd0 with a1 = zero
     * in the delay slot — UNCONDITIONAL (the ctor's bool param does NOT
     * reach setActive — it went to QFrame's WFlags).
     * (setActive(false) stores m_active = 0 — corrected 2026-12-18.) */
    m_color = color;
    setGeometry(x, y, 20, 20);
    setActive(false);
}

ColorPanelButton::~ColorPanelButton()
{
    /* The vendor: D1 @0x46757c (40 B — the vptr reset + ~QFrame) + D0
     * @0x467524 (88 B — D1's body + operator delete) + the QPD-secondary
     * thunks @0x468b20/0x468b44 (36 B each). Our build emits the standard
     * D0/D1/D2 + thunks (gcc 4.1). */
}

void ColorPanelButton::setActive(bool b)
{
    /* @0x466fd0 (84 B), re-read 2026-12-18: word = (word & ~1) | (b & 1)
     * with the sw in the branch delay slot (stored on BOTH paths); then
     * setFrameStyle(50) when active, setFrameStyle(0) when not (the
     * second path's "move a1,zero" sits in the jr delay slot). The old
     * reading (mask ~2, store only when activating, always 50) missed
     * both delay slots. */
    m_active = b;
    if (m_active)
        setFrameStyle(50);
    else
        setFrameStyle(0);
}

void ColorPanelButton::paintEvent(QPaintEvent* e)
{
    /* @0x467208 (416 B): §9c base-paint call (this, event) via 0x6448A4 —
     * THE SAME slot as vlColorLabel::paintEvent's (the family's shared
     * broken import; the intent = the base QFrame/QWidget::paintEvent
     * extend-call — documented, not reproduced) → QPainter p(sp+40) →
     * p.begin((QPaintDevice*)(this+36)) → QBrush brush(sp+32, &m_color,
     * style=1 = **Qt::SolidPattern** (qnamespace.h:557-559: NoBrush=0,
     * SolidPattern=1)) → p.fillRect(2, 2, 18, 18, brush) (the swatch fill
     * — the 20×20 button minus the 2px margin) → ~QBrush → §9c:
     * p.setPen(*[0x646F10]) (THE SAME broken data slot as vlColorLabel's
     * — NULL deref if run; the target unresolvable; reconstructed with
     * m_color, consistent with vlColorLabel) → p.drawRect(2, 2, 18, 18)
     * (the border) → p.end() + ~QPainter.
     *
     * §9c RESOLVED (round 8eQ — §38dz): the base-paint call via slot
     * 0x6448A4 → dynsym[21] = **QFrame::paintEvent** (the qualified
     * protected call from the derived class compiles — the machine's
     * FIRST action: (this, event) pass-through) — REPRODUCED; the setPen
     * data via slot 0x646F10 → dynsym[2480] = **Qt::black** (the 4-B
     * OBJECT — the `QT_STATIC_CONST QColor& black` static member of class
     * Qt (qnamespace.h:54) — reference storage = the QColor* — the
     * machine's double deref ✓ — the SAME pattern as qApp) — the border
     * is drawn in BLACK, not m_color — REPRODUCED literally. */
    QFrame::paintEvent(e);    /* §9c-resolved — the base extend-call FIRST */
    QPainter p;
    p.begin(this);
    p.fillRect(2, 2, 18, 18, QBrush(m_color, Qt::SolidPattern));   /* temporary */
    p.setPen(Qt::black);      /* §9c-resolved — the border colour = Qt::black */
    p.drawRect(2, 2, 18, 18);
    p.end();
}

void ColorPanelButton::enterEvent(QEvent *)
{
    /* @0x467024 (52 B): v0 = m_active (bit 0 of +196); beqz v0 → 0x467040 with the
     * DELAY SLOT li a1,50 executing on BOTH paths: active → plain return
     * (the a1 = 50 dead); NOT active → the vtable[100] tail
     * setFrameStyle(50). I.e.: the hover highlight applies only when
     * NOT active (the selected button keeps its own frame). */
    if (m_active)
        return;
    setFrameStyle(50);
}

void ColorPanelButton::leaveEvent(QEvent *)
{
    /* @0x467058 (52 B): the mirror — the delay slot move a1,zero:
     * active → return; not active → setFrameStyle(0) (the tail). */
    if (m_active)
        return;
    setFrameStyle(0);
}

void ColorPanelButton::mousePressEvent(QMouseEvent* e)
{
    /* @0x4671d0 (28 B) — the ENTIRE body = ONE tail call with (this,
     * event). §9c RESOLVED (round 8eQ — §38dz): slot 0x647574 →
     * dynsym[2889] = **QWidget::mousePressEvent(QMouseEvent*)** (the 8eJ
     * context-guess CONFIRMED — the chain ColorPanelButton → QFrame →
     * QWidget — QFrame declares no mousePressEvent override → the
     * vendor's direct call = the effective base — the qualified
     * protected call from the derived class compiles) — REPRODUCED (the
     * last statement → gcc may tail-call it ✓ — the 28-B surface). */
    QWidget::mousePressEvent(e);
}

void ColorPanelButton::mouseReleaseEvent(QMouseEvent *)
{
    /* @0x4671ec (28 B): emit selected(&m_color) — the direct local call
     * @0x5b4ab4 (the moc signal, 500 B) with a1 = this+188 in the jr's
     * delay slot. The click reaches vlColorDialog::showChoiceColor (the
     * addColor connect: "2selected (const QColor &)" → "1showChoiceColor
     * (const QColor &)"). */
    emit selected(m_color);
}
