/* NK2SkinButton — round 8eB (§38dl): the structure DECODED from the vendor
 * bin/VLE (base chain QPushButton : QButton : QWidget; the +36 secondary
 * vptr = the QPaintDevice sub-object of Qt 2.3.10's `QWidget : QObject,
 * QPaintDevice` — standard MI, NOT a vendor contradiction; see
 * notes/16-vle.md §38dl). The fully-decoded methods are implemented;
 * drawButton/setIconSet/pixmap are decoded-and-documented stubs. All dead
 * behind the integrity gate. */

#include "nk2skinbutton.h"
#include <qpopupmenu.h>

/* Vendor ctor @0x43d534 (580 B): QPushButton(parent, name) + the two vptrs
 * (primary @0x63d278, QPaintDevice secondary @0x63d454) + the member inits
 * (a2→+176, a3→+192, a4→+208 via QPixmap copy-ctors; +224 default QPixmap();
 * a5 caption→+240 via QString copy-ctor; a6 bool→+244) + initVar().
 * The +248/+252/+253/+254 members are left to initVar (vendor-faithful). */
NK2SkinButton::NK2SkinButton(QWidget* parent, const QPixmap& pm0,
                             const QPixmap& pm1, const QPixmap& pm2,
                             const QString& caption, bool b, const char* name)
    : QPushButton(parent, name),
      m_pmNormal(pm0),
      m_pmPressed(pm1),
      m_pmState2(pm2),
      m_caption(caption),
      m_ctorFlag((char)b)
{
    initVar();
}

/* initVar @0x43c060: QButton::setPixmap(m_pmNormal) [vtable[101]] +
 * m_margin = 2 + m_captionButton/m_flag253/m_flag254 = 0. */
void NK2SkinButton::initVar()
{
    setPixmap(m_pmNormal);
    m_margin = 2;
    m_flag254 = 0;
    m_captionButton = 0;
    m_flag253 = 0;
}

/* setMargin @0x43c0c0 (tail-store form): m_margin = m. */
void NK2SkinButton::setMargin(int m)
{
    m_margin = m;
}

/* setCaptionButton @0x43c0e8 (tail-store form): m_captionButton = b. */
void NK2SkinButton::setCaptionButton(bool b)
{
    m_captionButton = (char)b;
}

/* slotPressed @0x43c0fc: tail-call vtable[101] (QButton::setPixmap) with
 * a1 = this+192 → setPixmap(m_pmPressed). */
void NK2SkinButton::slotPressed()
{
    setPixmap(m_pmPressed);
}

/* slotReleased @0x43c114: tail-call vtable[101] (QButton::setPixmap) with
 * a1 = this+176 → setPixmap(m_pmNormal). */
void NK2SkinButton::slotReleased()
{
    setPixmap(m_pmNormal);
}

/* setText @0x43c404: tail-call QString::operator=(&m_caption, s) — the BASE
 * QButton::setText is NOT called (the skin button draws its own label via
 * drawButtonLabel/drawButton). */
void NK2SkinButton::setText(const QString& s)
{
    m_caption = s;
}

/* text() @0x43c3c0: QString copy-ctor of m_caption (+240), returned. */
QString NK2SkinButton::text() const
{
    return m_caption;
}

/* click(QPoint) @0x43c7c4:
 *   if (m_captionButton) { menu = QPushButton::popup(); if (menu)
 *   menu->exec(p, 0); }  then tail-call QButton::clicked() (the signal). */
void NK2SkinButton::click(QPoint p)
{
    if (m_captionButton) {
        QPopupMenu* menu = popup();
        if (menu)
            menu->exec(p, 0);
    }
    clicked();
}

/* drawButtonLabel @0x43c2cc: an 8-BYTE PURE TAIL-CALL FORWARDER to
 * QPushButton::drawButtonLabel (the redundant-override pattern of the
 * app-side NK2 headers — cf. the NK2Dialog "5 redundant primary slots"). */
void NK2SkinButton::drawButtonLabel(QPainter* p)
{
    QPushButton::drawButtonLabel(p);
}

/* hide @0x43c12c: the machine calls a PERMANENTLY-ZERO GOT slot [0x646230]
 * (the vendor-linker zero-slot artifact, note §9c — would trap if reached;
 * dead behind the integrity gate). The intended target is the base hide
 * (the override pattern); inferred QWidget::hide(). Then, IF
 * m_captionButton, tail-call repaintTitleBar() (machine-confirmed:
 * [0x646e64] = 0x5af0e4). */
void NK2SkinButton::hide()
{
    QWidget::hide();
    if (m_captionButton)
        repaintTitleBar();
}

/* show @0x43c18c: ditto — zero-slot [0x647400] (inferred QWidget::show) +
 * the machine-confirmed conditional repaintTitleBar. */
void NK2SkinButton::show()
{
    QWidget::show();
    if (m_captionButton)
        repaintTitleBar();
}

/* enabledChange(bool) @0x43c1ec (QWidget vtable slot 85 override):
 *   setPixmap(e ? m_pmState2(+208) : m_pmNormal(+176))  [vtable[101]]
 *   + X2(this, e) through a PERMANENTLY-ZERO slot [0x644f24] — target
 *     UNRESOLVED (not the base: enabledChange is a notification callback),
 *     OMITTED (documented deviation)
 *   + IF m_captionButton, tail-call repaintTitleBar (machine-confirmed). */
void NK2SkinButton::enabledChange(bool e)
{
    setPixmap(e ? m_pmState2 : m_pmNormal);
    if (m_captionButton)
        repaintTitleBar();
}

/* --- decoded-documented, STUBBED (future rounds) --- */

/* drawButton @0x43dc1c (1564 B) — the custom renderer. DECODE PENDING:
 * the full draw pipeline (the state-pixmap selection + the label + the
 * pressed offset). The local helper @0x43c2e8 (QPalette copy/setColor/
 * ~QPalette + vtable[22]) is likely its label-colour path. FUTURE round. */
void NK2SkinButton::drawButton(QPainter*)
{
}

/* setIconSet @0x43c5a0 — extracts the three state pixmaps from a QIconSet:
 *   temp = QIconSet::pixmap(Size, Mode) per state → m_pmNormal(+176)/
 *   m_pmPressed(+192)/m_pmState2(+208) via QPixmap::operator= (the states
 *   0/2/1 observed at the @0x43c420 local builder). DECODE PENDING (the
 *   exact Size/Mode per state). FUTURE round. */
void NK2SkinButton::setIconSet(const QIconSet&)
{
}

/* pixmap(E_STATE) @0x43cad0 / pixmap() @0x43c720 — the vendor returns a
 * QPixmap* (the member address). State selection:
 *   pixmap(E_STATE s): s==2 → &m_pmState2; s==1 → &m_pmPressed;
 *     s==0 → hasFocus() && ... → &m_pmNormal else &m_pmFallback.
 *   pixmap(): ([this+56]&2) → &m_pmState2; ([this+164]&4) → &m_pmPressed;
 *     else hasFocus() && [this+236] && [[this+236]+4] → &m_pmNormal else
 *     &m_pmFallback.
 * The [this+56]/[this+164]/[this+236] member identities are PENDING (the
 * QWidget/QButton state-bit fields). Kept by-value here (behaviour-
 * equivalent for the NK2Dialog caller). STUB. */
QPixmap NK2SkinButton::pixmap(E_STATE) const
{
    return QPixmap();
}

QPixmap NK2SkinButton::pixmap() const
{
    return QPixmap();
}

/* round 8dY — the .moc include (MOCGROUPS). round 8eB — the repaintTitleBar
 * signal: moc generates the activate_signal("repaintTitleBar()") body,
 * matching the vendor's 32 B emitter @0x5af0e4. */
#include "nk2skinbutton.moc"