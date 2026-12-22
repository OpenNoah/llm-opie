#ifndef NK2SKINBUTTON_H
#define NK2SKINBUTTON_H

/* NK2SkinButton — the NK2 framework's skinned titlebar button (three
 * state pixmaps + text label; the WindowDecorationInterface button images
 * come from its pixmap(E_STATE)).
 *
 * ROUND 8eB (§38dl, 2026-12-17) — THE STRUCTURE DECODED from the vendor
 * bin/VLE (the +36 secondary-vptr mystery that blocked this and MyToolBar
 * is SOLVED — see notes/16-vle.md §38dl):
 *
 *   BASE CHAIN: NK2SkinButton : QPushButton : QButton : QWidget.
 *   (The machine ctor @0x43d534 calls QPushButton::QPushButton(QWidget*,
 *   char const*) @0x43d57c — the earlier "QWidget is a documented
 *   approximation" note is superseded.)
 *
 *   THE +36 VPTR = the QPaintDevice sub-object. Qt 2.3.10's QWidget is
 *   `class QWidget : public QObject, public QPaintDevice` (qwidget.h:61);
 *   QObject = 36 B, so the QPaintDevice sub-object's vptr sits at
 *   [this+36] with its vtable offset-to-top = -36 (0xffffffdc). This is
 *   STANDARD Itanium MI — our own gcc 4.1.2 + the tree Qt emit the
 *   IDENTICAL structure (verified: the probe objects + our VLE's
 *   _ZTV13NK2SkinButton). The old note's "offset-to-top = -4 / fits no
 *   secondary base / vendor-internal contradiction" was a MISREAD of
 *   0xffffffdc — there is no contradiction.
 *
 *   PRIMARY VTABLE (117 slots — _ZTV13NK2SkinButton @0x63d270):
 *     0-99    QObject(0-14) + QWidget(15-99)
 *     100-111 QButton: setText/setPixmap/setAccel/setDown/setAutoResize/
 *             setAutoRepeat/setToggleType/setState/hitButton/drawButton/
 *             drawButtonLabel/setGroup   (qbutton.h:73-156)
 *     112-116 QPushButton: setToggleButton/setAutoDefault/setDefault/
 *             setIsMenuButton/setOn      (qpushbutton.h:78-98)
 *     NK2SkinButton OVERRIDES (no new primary virtuals): setText@100,
 *     drawButton@109, drawButtonLabel@110.
 *
 *   MEMBER MAP (the ctor @0x43d534 + initVar @0x43c060 + the accessors):
 *     +176 QPixmap  m_pmNormal    (ctor pm1; initVar/slotReleased/
 *                                  enabledChange(false) set it)
 *     +192 QPixmap  m_pmPressed   (ctor pm2; slotPressed sets it)
 *     +208 QPixmap  m_pmState2    (ctor pm3; enabledChange(true) sets it;
 *                                  pixmap(ES_State2) returns it)
 *     +224 QPixmap  m_pmFallback  (ctor: default-constructed; pixmap()'s
 *                                  fallback)
 *     +240 QString  m_caption     (ctor caption copy; setText/text)
 *     +244 bool     m_ctorFlag    (ctor bool arg; accessors @0x43c0d4/dc)
 *     +248 int      m_margin      (setMargin; initVar = 2; getter @0x43c0c8)
 *     +252 char     m_captionButton (setCaptionButton; gates hide/show/
 *                                  enabledChange/click's repaintTitleBar)
 *     +253 bool     m_flag253     (initVar = 0; setter @0x43c0b0)
 *     +254 bool     m_flag254     (initVar = 0; setter @0x43c0b8)
 *     (the three flags are bool: the vendor reads them with lbu)
 *     (the vendor's pixmap members are 16 B apart; the skeleton's layout
 *      follows declaration order — offsets not load-bearing.)
 *
 *   THE {func,0} PAIR TABLE RESOLVED (§38dl — NOT a vendor artifact):
 *   past the 9 standard QPaintDevice slots sits one 8-byte {code,adj}
 *   entry per SIGNAL/Slot (repaintTitleBar/slotReleased/slotPressed).
 *   These are the STATIC MEMBER-FUNCTION-POINTER CONSTANTS that the
 *   moc-generated staticMetaObject() takes (&NK2SkinButton::repaintTitleBar
 *   etc.). The member-fn-ptr TYPE is 8 bytes {code, this-adjustment} for an
 *   MI class (QWidget : QObject, QPaintDevice) — adjustment 0 for
 *   most-derived members — so gcc emits a {func,0} constant per signal/slot
 *   in .data.rel.ro after the vtable, and staticMetaObject loads them (the
 *   three 8-byte-strided lw @0x41f2f8+). STANDARD gcc 4.1.2 + Qt 2.3.10
 *   behaviour — our build reproduces it EXACTLY (the earlier probes missed
 *   it: no Q_OBJECT → no staticMetaObject → no constants; and the region
 *   past the vtable was never dumped). The vendor's MyToolBar/NK2LineEdit/
 *   NK2MessageBox carry the same table for their signals.
 *
 * Bodies: the fully-decoded methods are IMPLEMENTED (round 8eB); the
 * setIconSet/pixmap/pixmap(E_STATE) trio IMPLEMENTED (round 8eL, §38dv —
 * the state-bit member identities resolved: widget_state&WState_Disabled
 * ≡ !isEnabled(), QButton::buttonDown ≡ isDown(), the fallback isNull()
 * check dead); drawButton IMPLEMENTED (round 8eN, §38dx — the full
 * renderer: size-to-fit + parent blend + pixmap/text paths + flag253/254;
 * the disabled-setPen = Qt::gray (§9c resolved in 8eQ); the pixmap size
 * path is width/height + 2·margin — the "clut nonsense" reading was a
 * QPixmapData misread, corrected 2026-12-18). NK2SkinButton is COMPLETE.
 * All dead behind the integrity gate. */

#include <qwidget.h>
#include <qpushbutton.h>
#include <qiconset.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qpoint.h>

class NK2SkinButton : public QPushButton
{
    /* round 8dY — Q_OBJECT (the vendor's meta machinery: metaObject/
     * className/initMetaObject/staticMetaObject). round 8eB — the
     * repaintTitleBar SIGNAL added (the vendor's @0x5af0e4 = the 32 B
     * moc body: QObject::activate_signal(this, "repaintTitleBar()") —
     * moc now generates the identical body). */
    Q_OBJECT
public:
    /* Vendor ctor @0x43d534 (580 B): QPushButton(parent, name) + the two
     * vptrs + the member inits (pm1/pm2/pm3 copies, fallback QPixmap(),
     * caption copy, ctorFlag) + initVar(). ODR MISMATCH (round 6b): the
     * VLFileBrowser::initTitleWidgets call site (@0x4d9e68) was compiled
     * against a wider declaration — documented, unchanged. */
    NK2SkinButton(QWidget* parent, const QPixmap& pm0, const QPixmap& pm1,
                  const QPixmap& pm2, const QString& caption,
                  bool b = false, const char* name = 0);
    /* Uncalled in VLO: with the fourth pixmap; from an icon set. */
    NK2SkinButton(QWidget* parent, const QPixmap& pm0, const QPixmap& pm1,
                  const QPixmap& pm3, const QPixmap& pm2, const QString& caption,
                  bool b, const char* name);
    NK2SkinButton(QWidget* parent, const QIconSet& ic, const QString& caption,
                  bool b, const char* name);
    /* Destructor: the vendor's is out of line (D0 @0x43cb58, D1
     * @0x43cd2c, exported GLOBAL; empty body). Ours stays implicit
     * (WEAK, same code): declaring it here shifts GCC's internal
     * numbering in every TU that includes this header, and
     * VLEVariantWnd::procNewClicked then schedules differently from the
     * vendor (0 -> 222; tried 2026-12-19 with five declaration
     * placements). */

    enum E_STATE { ES_State0 = 0, ES_State1 = 1, ES_State2 = 2, ES_State3 = 3 };

    /* --- implemented (round 8eB — fully decoded) --- */
    void    setCaptionButton(bool);       /* [this+252] = b (tail-store) */
    void    setMargin(int);               /* [this+248] = m (tail-store) */
    /* uncalled in VLO; names ours */
    void    setFlag253(bool);
    void    setFlag254(bool);
    int     margin() const;
    void    setCtorFlag(bool);
    bool    ctorFlag() const;
    bool    isCaptionButton() const;
    void    setTextColor(const QColor&);
    QIconSet iconSet() const;
    void    initVar();                    /* setPixmap(pmNormal); margin=2;
                                             flag252/253/254 = 0 */
    void    setText(const QString&);      /* m_caption = s — the BASE
                                             QButton::setText is NOT called
                                             (the skin button draws its own
                                             label) */
    QString text() const;                 /* return m_caption (copy) */
    void    click(QPoint p);              /* if (captionButton && popup())
                                             popup()->exec(&p, 0);
                                             else QButton::clicked() */
    void    drawButtonLabel(QPainter*);   /* PURE FORWARDER to
                                             QPushButton::drawButtonLabel
                                             (the 8 B tail-call @0x43c2cc —
                                             the redundant-override pattern
                                             of the app-side NK2 headers) */
    void    hide();                       /* [zero-slot call — inferred
                                             QWidget::hide] + if
                                             (captionButton) repaintTitleBar */
    void    show();                       /* ditto (show) */
    void    enabledChange(bool);          /* setPixmap(e ? pmState2 :
                                             pmNormal) + [zero-slot X2 —
                                             omitted] + if (captionButton)
                                             repaintTitleBar */

    /* --- implemented (round 8eL — §38dv) --- */
    void    setIconSet(const QPixmap&, const QPixmap&, const QPixmap&);  /* VLO @0x4397f0 */
    void    setIconSet(const QIconSet&);  /* @0x43c5a0 (384 B) — the three
                                             QIconSet::pixmap(Automatic,
                                             Mode) extractions: Normal →
                                             m_pmNormal (+176), Active →
                                             m_pmPressed (+192), Disabled →
                                             m_pmState2 (+208); then if
                                             (m_captionButton) emit
                                             repaintTitleBar() */
    /* The vendor's pixmap()/pixmap(E_STATE) return QPixmap* (the member
     * address). By-value until 2026-12-18; that was NOT equivalent for
     * GetButtonWidth (null pixmap: the vendor returns width 0, ours
     * delegated to the base class). The
     * state bits IDENTIFIED: [this+56]&2 = widget_state & WState_Disabled
     * (0x2 — qnamespace.h:115) ≡ !isEnabled() (qwidget.h:673 — EXACT
     * public equivalent); [this+164]&4 = QButton::buttonDown (the
     * bitfield word@164: toggleTyp:2/buttonDown:1 (bit 2)/stat:2/...) ≡
     * isDown() (qbutton.h:183 — EXACT). The fallback check reads
     * m_pmFallback.data (PROTECTED — qpixmap.h:171/213 — offset cast +
     * documented; +236 = +224+12, data@12 verified: sizeof(QPixmap) = 16 =
     * QPaintDevice(12) + data(4)) + [data+4] = QPixmapData::w, i.e. the
     * vendor-patched isNull() (corrected 2026-12-18; was misread as the QWS
     * clut) — and is DEAD (the fallback is never set). */
    QPixmap* pixmap(E_STATE) const;       /* @0x43cad0 (136 B) */
    QPixmap* pixmap() const;              /* @0x43c720 */

    /* --- implemented (round 8eN — §38dx) --- */
    void    drawButton(QPainter*);        /* @0x43dc1c (1564 B) — the custom
                                             renderer: the size-to-fit
                                             (font/pixmap) + setFixedSize +
                                             the parent-background blend +
                                             the pixmap-draw or centered-text
                                             path + flag253/254 decorations
                                             + the pen restore — the full
                                             flow in the cpp; the disabled-
                                             caption pen RESOLVED in 8eQ
                                             (§38dz/§38ea — the 8eN slot
                                             address 0x647160 was a
                                             TRANSCRIPTION ERROR; the real
                                             slot 0x6474a0 → dynsym[2836] =
                                             Qt::gray — reproduced); the
                                             pixmap size path = pixmap
                                             size + 2·margin (2026-12-18) */

protected slots:   /* vendor moc access 1 (both), 2026-12-18 */
    /* slotPressed/slotReleased — the state-pixmap swaps (QButton::
     * setPixmap). Declared slots: the vendor keeps them as T symbols and
     * in the dead secondary-vtable pair table; the connect surface may
     * reach them by name. */
    void    slotPressed();                /* QButton::setPixmap(m_pmPressed) */
    void    slotReleased();               /* QButton::setPixmap(m_pmNormal) */

signals:
    void repaintTitleBar();               /* the vendor's moc signal body
                                             = activate_signal("repaintTitleBar()") */

protected:
    /* the decoded member block (declaration order; the vendor's offsets
     * +176..+254 are documented in the file header — not load-bearing) */
    QPixmap m_pmNormal;                   /* +176 */
    QPixmap m_pmPressed;                  /* +192 */
    QPixmap m_pmState2;                   /* +208 */
    QPixmap m_pmFallback;                 /* +224 */
    QString m_caption;                    /* +240 */
    bool    m_ctorFlag;                   /* +244 (the ctor bool arg) */
    int     m_margin;                     /* +248 (setMargin; initVar = 2) */
    bool    m_captionButton;              /* +252 (setCaptionButton) */
    bool    m_flag253;                    /* +253 */
    bool    m_flag254;                    /* +254 */
};

#endif /* NK2SKINBUTTON_H */