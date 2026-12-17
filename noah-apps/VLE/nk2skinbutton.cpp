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

/* --- drawButton: DECODED-SHAPED, STUBBED (deferred — the intricate
 * remainder is scoped below + in note §38dv) --- */

/* drawButton @0x43dc1c (1564 B) — the custom renderer. Round 8eL (§38dv)
 * decoded the SHAPE; the stub stays (the remainder is intricate — deferred
 * per the quality-first policy). DECODED SO FAR:
 *   if (!p) return;
 *   QPixmap* pm = pixmap();                    (the direct local call)
 *   crect dims: w = x2-x1+1, h = y2-y1+1 → [sp+76]/[sp+80] (the inlined
 *     geometry() — crect@76)
 *   if (!m_ctorFlag (+244)):
 *       if (pm && pm->data && pm->data->clut) → 0x43e04c (the clut
 *         size-to-fit path — NOT decoded)
 *       else the font size-to-fit:
 *         { QFont f = font(); QFontMetrics fm(f);
 *           w = fm.width(m_caption (+240), -1) + 2*m_margin (+248); }
 *         { QFont f2 = font(); QFontMetrics fm2(f2);
 *           h = fm2.height() + 2*m_margin; }
 *   merge 0x43dddc: if (rectW != w || rectH != h) { setFixedSize(QSize(w, h));
 *     return; }                                (the size-to-fit resize —
 *                                              the repaint re-enters drawButton)
 *   draw: if (parentObj (QObject::parentObj@+12 — qobject.h:178)) {
 *     QPixmap bg(QSize(w,h), -1, 0); bg.fill(parentObj, fpos.x (+68),
 *     fpos.y (+72));   (fpos PRIVATE — the offset reads; the parent
 *     background blend at the button's position)
 *     p->drawPixmap(QPoint(0,0), bg); }
 *   if (pm && pm->data && pm->data->clut) → 0x43e090 (the clut draw path —
 *     NOT decoded)
 *   text path: if (!m_caption.data || [caption.data+12] == 0) return;
 *     (QStringData+12 — NOT decoded); QPen penTemp = the painter's pen
 *     (painter+32 — the QPen copy); s1 = isDown(); if (!isEnabled()) {
 *     §9c: setPen(*[zero slot]) — CRASH-IF-DISABLED (the family's broken
 *     import — the disabled pen colour, unresolvable); s1 *= 2; }
 *     ...offset math (s3/s4/s5/s7 — NOT fully tracked)...
 *     p->drawText(0, s1, s4+1, (s3-s1)+1, 36, m_caption, -1, 0, 0);
 *     (the buttonDown y-offset + align 36 = AlignTop|AlignHCenter-ish)
 *     if (m_flag253) → 0x43e16c (NOT decoded); if (m_flag254)
 *     p->drawRect(0, 0, crect.x2-x1+1, crect.y2-y1+1); p->setPen(penTemp);
 *     ~penTemp.
 * REMAINING for the future round: 0x43e04c (the clut size path), 0x43e090
 * (the clut draw path), 0x43e16c (flag253), the s3/s4/s5/s7 geometry
 * tracking, QStringData+12, the §9c disabled-setPen slot documentation. */
void NK2SkinButton::drawButton(QPainter*)
{
}

/* setIconSet @0x43c5a0 (384 B) — RECONSTRUCTED (round 8eL, §38dv): the
 * three state-pixmap extractions, each via a stack QPixmap temp +
 * QPixmap::operator= + ~QPixmap (the sret materialisation):
 *   m_pmNormal  = iconSet.pixmap(Automatic, Normal);    (+176)
 *   m_pmPressed = iconSet.pixmap(Automatic, Active);    (+192)
 *   m_pmState2  = iconSet.pixmap(Automatic, Disabled);  (+208)
 * (QIconSet::Size {Automatic=0, Small=1, Large=2} / Mode {Normal=0,
 * Disabled=1, Active=2} — qiconset.h:52-54; the Size arg = 0 = Automatic
 * in all three). Then: if (m_captionButton) emit repaintTitleBar() (the
 * moc signal body @0x5af0e4 — 8eB). The m_pmFallback (+224) is NOT
 * touched (it stays null — the pixmap() fallback check is dead). The
 * Mode mapping is consistent with pixmap(): Disabled-mode → m_pmState2 =
 * the WState_Disabled pixmap. */
void NK2SkinButton::setIconSet(const QIconSet& iconSet)
{
    m_pmNormal  = iconSet.pixmap(QIconSet::Automatic, QIconSet::Normal);
    m_pmPressed = iconSet.pixmap(QIconSet::Automatic, QIconSet::Active);
    m_pmState2  = iconSet.pixmap(QIconSet::Automatic, QIconSet::Disabled);
    if (m_captionButton)
        emit repaintTitleBar();
}

/* pixmap(E_STATE) @0x43cad0 (136 B) / pixmap() @0x43c720 — RECONSTRUCTED
 * (round 8eL, §38dv). The vendor returns QPixmap* (the member address —
 * not a by-value copy); kept by-value here (the 8eB decision —
 * behaviour-equivalent for the NK2Dialog caller; the pointer return is an
 * optimisation). The state selection (decoded from the beqz/bnez
 * delay-slot preloading — the delay slots set the return register v1 on
 * BOTH paths):
 *   pixmap(E_STATE s): s==ES_State2 → m_pmState2 (+208 — the Disabled-mode
 *     pixmap); s==ES_State1 → m_pmPressed (+192 — the Active-mode pixmap);
 *     !hasFocus() → m_pmNormal (+176); the fallback check → m_pmFallback
 *     (+224); else m_pmNormal.
 *   pixmap(): the LIVE-state selector — !isEnabled() (the vendor's raw
 *     [this+56]&2 = widget_state & WState_Disabled (0x2 — qnamespace.h:
 *     115; widget_state@56 probed; isEnabled() = !testWState(WState_
 *     Disabled) — qwidget.h:673 — EXACT public equivalent) → m_pmState2;
 *     isDown() (the vendor's raw [this+164]&4 = QButton::buttonDown — the
 *     bitfield word@164: toggleTyp:2/buttonDown:1 (bit 2)/stat:2/... —
 *     isDown() = `return buttonDown` (qbutton.h:183) — EXACT) →
 *     m_pmPressed; !hasFocus() → m_pmNormal; the fallback check; else
 *     m_pmNormal.
 * THE FALLBACK CHECK (both): the vendor reads [this+236] = m_pmFallback
 * .data (QPixmap::data — PROTECTED (qpixmap.h:171/213) — the vendor's
 * source reaches it via an offset hack; +236 = +224+12 — data@12 verified:
 * sizeof(QPixmap) = 16 = QPaintDevice(12) + data(4), probed) and [data+4]
 * = the QWS data struct's clut (QRgb* — the colour table — qpixmap.h:
 * 204-212: {int id; QRgb* clut; int numcols; int rw; int rh; bool
 * hasAlpha; Optimization optim;}). data && clut → m_pmFallback, else
 * m_pmNormal. The m_pmFallback is default-constructed (data = 0) and
 * NOTHING in NK2SkinButton ever sets it (the ctor + setIconSet don't touch
 * +224) → the check is ALWAYS FALSE in the vendor (dead — the fallback is
 * never returned). Reproduced literally via the offset cast (the same
 * memory the vendor reads). (The 8eB stub comment's fallback polarity was
 * REVERSED — an early guess; the delay-slot decode above is authoritative.) */
static inline bool nk2FallbackValid(const QPixmap& pm)
{
    void* data = *(void* const *)((char*)&pm + 12);      /* QPixmap::data @12 */
    return data != 0 && *(void* const *)((char*)data + 4) != 0;  /* clut @4 */
}

QPixmap NK2SkinButton::pixmap(E_STATE state) const
{
    if (state == ES_State2)
        return m_pmState2;
    if (state == ES_State1)
        return m_pmPressed;
    if (!hasFocus())
        return m_pmNormal;
    if (nk2FallbackValid(m_pmFallback))
        return m_pmFallback;
    return m_pmNormal;
}

QPixmap NK2SkinButton::pixmap() const
{
    if (!isEnabled())
        return m_pmState2;
    if (isDown())
        return m_pmPressed;
    if (!hasFocus())
        return m_pmNormal;
    if (nk2FallbackValid(m_pmFallback))
        return m_pmFallback;
    return m_pmNormal;
}

/* round 8dY — the .moc include (MOCGROUPS). round 8eB — the repaintTitleBar
 * signal: moc generates the activate_signal("repaintTitleBar()") body,
 * matching the vendor's 32 B emitter @0x5af0e4. */
#include "nk2skinbutton.moc"