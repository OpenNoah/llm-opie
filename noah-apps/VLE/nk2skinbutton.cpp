/* NK2SkinButton — round 8eB (§38dl): the structure DECODED from the vendor
 * bin/VLE (base chain QPushButton : QButton : QWidget; the +36 secondary
 * vptr = the QPaintDevice sub-object of Qt 2.3.10's `QWidget : QObject,
 * QPaintDevice` — standard MI, NOT a vendor contradiction; see
 * notes/16-vle.md §38dl). The fully-decoded methods are implemented;
 * drawButton/setIconSet/pixmap are decoded-and-documented stubs. All dead
 * behind the integrity gate. */

#include "nk2skinbutton.h"
#include <qpopupmenu.h>
/* round 8eN (§38dx) — drawButton's needs */
#include <qpainter.h>
#include <qpen.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qimage.h>
#include <qsize.h>
#include <qnamespace.h>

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

/* hide @0x43c12c: QWidget::hide() via [0x646230] (AUDIT 2026-12-18: a
 * loader-bound global .got entry → dynsym QWidget::hide() — not a dead
 * "zero-slot artifact"; the call below was already the right one). Then, IF
 * m_captionButton, tail-call repaintTitleBar() (machine-confirmed:
 * [0x646e64] = 0x5af0e4). */
void NK2SkinButton::hide()
{
    QWidget::hide();
    if (m_captionButton)
        repaintTitleBar();
}

/* show @0x43c18c: ditto — [0x647400] = QWidget::show() (loader-bound) +
 * the machine-confirmed conditional repaintTitleBar. */
void NK2SkinButton::show()
{
    QWidget::show();
    if (m_captionButton)
        repaintTitleBar();
}

/* enabledChange(bool) @0x43c1ec (QWidget vtable slot 85 override):
 *   setPixmap(e ? m_pmState2(+208) : m_pmNormal(+176))  [vtable[101]]
 *   + QButton::enabledChange(this, e) via [0x644f24] — AUDIT 2026-12-18:
 *     a loader-bound global .got entry → dynsym QButton::enabledChange(bool)
 *     (the base extend-call; earlier read as an unresolvable zero slot and
 *     OMITTED — now REPRODUCED)
 *   + IF m_captionButton, tail-call repaintTitleBar (machine-confirmed). */
void NK2SkinButton::enabledChange(bool e)
{
    setPixmap(e ? m_pmState2 : m_pmNormal);
    QButton::enabledChange(e);
    if (m_captionButton)
        repaintTitleBar();
}

/* --- drawButton: IMPLEMENTED (round 8eN — §38dx) --- */

/* QPixmap::data / the QWS data struct — the PROTECTED/internal reads
 * (the offset pattern of §38dv/8eL): QPixmap::data @12 (PROTECTED —
 * qpixmap.h:171/213; sizeof(QPixmap) = 16 = QPaintDevice(12) + data(4) —
 * probed); the QWS data struct (qpixmap.h:204-212): {int id@0; QRgb*
 * clut@4; int numcols@8; int rw@12; int rh@16; bool hasAlpha@20;
 * Optimization optim@24;} — the vendor's source reached these via offset
 * hacks (the machine reads the raw offsets). */
static inline void* nk2PmData(const QPixmap& pm)
{
    return *(void* const*)((char*)&pm + 12);
}

static inline void* nk2PmClut(const QPixmap& pm)
{
    void* d = nk2PmData(pm);
    return d ? *(void* const*)((char*)d + 4) : 0;
}

/* drawButton @0x43dc1c (1564 B) — RECONSTRUCTED (round 8eN, §38dx): the
 * custom renderer — §38dv scoped the shape; §38dx resolved the remainder
 * (the clut paths, flag253/254, the geometry, QStringData+12, the §9c
 * disabled-setPen). The full flow:
 *   if (!p) return → pixmap() (the direct call) → the crect dims
 *   (geometry() — crect@76 — the inlined public accessor) → if
 *   (!m_ctorFlag): the clut pixmap → THE CLUT SIZE PATH (the vendor's
 *   NONSENSE: w = (int)clut + 2·margin — the POINTER as the width! —
 *   h = numcols + 2·margin → the size check always mismatches →
 *   setFixedSize + return; suspected intent: rw/rh + 2·margin — an
 *   off-by-8 offsets bug; reproduced literally + documented) else the
 *   font size-to-fit (w = fm.width(m_caption, -1) + 2·margin; h =
 *   fm2.height() + 2·margin — two QFont+QFontMetrics pairs) → the merge
 *   (0x43dddc): if the dims differ → setFixedSize(QSize(w,h)) + return
 *   (the size-to-fit resize — the repaint re-enters) → the draw: if
 *   (parentWidget()) — (QWidget*)parentObj@+12 — qobject.h:131 inline —
 *   EXACT { QPixmap bg(w,h,-1,DefaultOptim); bg.fill(parent, fpos.x@+68,
 *   fpos.y@+72) — fpos PRIVATE — the offset reads — the parent-background
 *   blend; p->drawPixmap(QPoint(0,0), bg) } → if (pm clut) → THE CLUT
 *   DRAW PATH (0x43e090 — reached via the ctorFlag path — the !ctorFlag+
 *   clut case went to the size path): QImage img = *pm; img = img.
 *   smoothScale(w-2·margin, h-2·margin); p->drawImage(margin, margin,
 *   img) (sx/sy/sw/sh = the defaults 0,0,-1,-1 ✓) + return → the text
 *   path: if (m_caption.isEmpty()) return ([caption.data+12] =
 *   QStringData::len — qstring.h:337-354 {ref@0, unicode@4, ascii@8,
 *   len@12,...} — EXACT) → QPen penTemp = p->pen() (the const QPen& —
 *   qpainter.h:90/398 inline — the QPen copy from the painter's pen@+32)
 *   → yOff = isDown()*2 — THE SLL @0x43df58 IS THE BEQZ'S DELAY SLOT —
 *   BOTH PATHS → yOff = 2·isDown ALWAYS → if (!isEnabled()) { §9c: the
 *   vendor's setPen(*[0x647160]) — the permanently-zero GOT slot (zero +
 *   no reloc — the family's broken import; the disabled pen colour,
 *   unresolvable) → CRASH-IF-DISABLED — NOT reproduced (documented; the
 *   §38ds precedent) } → drawText(0, yOff, w, h-yOff, AlignCenter — 36 =
 *   AlignVCenter(0x20)|AlignHCenter(0x04) — qnamespace.h:98-102, &m_
 *   caption, -1, 0, 0) → if (m_flag253) drawLine(0, h-1, w-1, h-1) (the
 *   BOTTOM EDGE LINE — the hidden `sw s3,16(sp)` @0x43e16c reloads the
 *   4th arg) → if (m_flag254) drawRect(0, 0, w, h) (the border) →
 *   p->setPen(penTemp) (the restore @0x43e018 + ~QPen). */
void NK2SkinButton::drawButton(QPainter* p)
{
    if (!p)
        return;
    /* the by-value copy (the 8eB pixmap() signature — the vendor's
     * QPixmap* return is an optimisation; the copy shares the same data
     * pointer (refcounted) — behaviourally identical). The vendor's
     * pm-null checks are DEAD (its pixmap() never returns null — the
     * member address) — dropped (a by-value object is never null). */
    QPixmap pm = pixmap();                        /* the direct local call */
    const QRect& r = geometry();                  /* crect@76 — the inline accessor */
    int w = r.width();                            /* x2-x1+1 → [sp+76] */
    int h = r.height();                           /* y2-y1+1 → [sp+80] */
    if (!m_ctorFlag) {
        if (nk2PmClut(pm)) {
            /* THE CLUT SIZE PATH @0x43e04c — the vendor's NONSENSE
             * (reproduced literally): w = (int)clut + 2·margin (the
             * POINTER as the width!), h = numcols + 2·margin → the size
             * check below always mismatches → setFixedSize + return.
             * Suspected intent: rw/rh ([data+12]/[data+16]) + 2·margin —
             * an off-by-8 offsets bug. */
            void* data = nk2PmData(pm);
            w = (int)(unsigned)nk2PmClut(pm) + 2 * m_margin;
            h = *(int*)((char*)data + 8) + 2 * m_margin;   /* numcols */
        } else {
            /* the font size-to-fit (two QFont+QFontMetrics pairs — the
             * machine's exact sequence) */
            {
                QFont f = font();
                QFontMetrics fm(f);
                w = fm.width(m_caption, -1) + 2 * m_margin;
            }
            {
                QFont f2 = font();
                QFontMetrics fm2(f2);
                h = fm2.height() + 2 * m_margin;
            }
        }
    }
    /* the merge @0x43dddc: the size-to-fit resize (the repaint
     * re-enters drawButton with the matching dims) */
    if (r.width() != w || r.height() != h) {
        setFixedSize(QSize(w, h));
        return;
    }
    /* the draw @0x43de40: the parent-background blend */
    QWidget* par = parentWidget();                /* (QWidget*)parentObj@+12 — EXACT */
    if (par) {
        QPixmap bg(QSize(w, h), -1, QPixmap::DefaultOptim);
        /* fpos PRIVATE (qwidget.h:565/579 — fpos@68) — the vendor's raw
         * reads; the offset cast (the established pattern) */
        bg.fill(par, *(int*)((char*)this + 68), *(int*)((char*)this + 72));
        p->drawPixmap(QPoint(0, 0), bg);
    }
    if (nk2PmClut(pm)) {
        /* THE CLUT DRAW PATH @0x43e090 (reached via the ctorFlag path —
         * the !ctorFlag+clut case went to the size path): the clut pixmap
         * replaces the text entirely. */
        QImage img;
        img = pm;                                 /* QImage::operator=(QPixmap const&) */
        img = img.smoothScale(w - 2 * m_margin, h - 2 * m_margin);
        p->drawImage(m_margin, m_margin, img);    /* sx/sy/sw/sh = the defaults */
        return;
    }
    /* the text path */
    if (m_caption.isEmpty())                      /* [caption.data+12] = len == 0 — EXACT */
        return;
    QPen penTemp = p->pen();                      /* the painter's pen@+32 copy */
    int yOff = isDown() * 2;                      /* the sll is the beqz's DELAY SLOT —
                                                     BOTH paths → 2·isDown ALWAYS */
    if (!isEnabled()) {
        /* §9c RESOLVED (round 8eQ — §38dz): the "disabled-setPen" call —
         * the 8eN note's slot address (0x647160) was a TRANSCRIPTION
         * ERROR; the real slot = **0x6474a0** (−21056(gp) @0x43df5c —
         * NO .text reference to 0x647160 exists) → dynsym[2836] =
         * **Qt::gray** (the 4-B OBJECT — the `QColor& gray` static member
         * of class Qt — reference storage = the QColor* — the machine's
         * double deref: v0 = [slot] → a1 = [v0] → setPen(QColor const&)
         * @0x43df68 — the SAME pattern as Qt::black/qApp). So: the
         * disabled button's caption draws with the GRAY pen (then the
         * pen restore @0x43e018 undoes it) — REPRODUCED. The yOff
         * doubling is unconditional (the delay slot) and IS reproduced. */
        p->setPen(Qt::gray);
    }
    p->drawText(0, yOff, r.width(), r.height() - yOff, Qt::AlignCenter,
                m_caption, -1, 0, 0);
    if (m_flag253)
        /* the bottom edge line @0x43e16c (the `sw s3,16(sp)` reloads the
         * 4th arg → drawLine(0, h-1, w-1, h-1)) */
        p->drawLine(0, r.height() - 1, r.width() - 1, r.height() - 1);
    if (m_flag254)
        p->drawRect(0, 0, r.width(), r.height()); /* the border @0x43e000 */
    p->setPen(penTemp);                           /* the restore @0x43e018 + ~QPen */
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