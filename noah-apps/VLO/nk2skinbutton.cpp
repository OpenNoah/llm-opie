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
      m_ctorFlag(b)
{
    initVar();
}

/* Uncalled in VLO (np1380 0x43A3A4/0x43A5EC, 584 B): the same with the
 * fourth pixmap given. The 4th argument goes to +224 and the 5th to
 * +208, as in the vendor. */
NK2SkinButton::NK2SkinButton(QWidget* parent, const QPixmap& pm0,
                             const QPixmap& pm1, const QPixmap& pm3,
                             const QPixmap& pm2, const QString& caption,
                             bool b, const char* name)
    : QPushButton(parent, name),
      m_pmNormal(pm0),
      m_pmPressed(pm1),
      m_pmState2(pm2),
      m_pmFallback(pm3),
      m_caption(caption),
      m_ctorFlag(b)
{
    initVar();
}

/* Uncalled in VLO (np1380 0x439B70/0x43ACBC, 608 B): the pixmaps from an
 * icon set. */
NK2SkinButton::NK2SkinButton(QWidget* parent, const QIconSet& ic,
                             const QString& caption, bool b, const char* name)
    : QPushButton(parent, name),
      m_caption(caption),
      m_ctorFlag(b)
{
    setIconSet(ic);
    initVar();
}

NK2SkinButton::~NK2SkinButton()
{
}

/* initVar @0x43c060: QButton::setPixmap(m_pmNormal) [vtable[101]] +
 * m_margin = 2 + m_captionButton/m_flag253/m_flag254 = 0. */
void NK2SkinButton::initVar()
{
    setPixmap(m_pmNormal);
    m_margin = 2;
    m_captionButton = 0;
    m_flag253 = 0;
    m_flag254 = 0;
}

/* Uncalled in VLO (no caller, so no dynamic symbol; the names are ours),
 * np1380 0x4393B0..0x4393F4, in this order around setMargin and
 * setCaptionButton. */
void NK2SkinButton::setFlag253(bool b)
{
    m_flag253 = b;
}

void NK2SkinButton::setFlag254(bool b)
{
    m_flag254 = b;
}

/* setMargin @0x43c0c0 (tail-store form): m_margin = m. */
void NK2SkinButton::setMargin(int m)
{
    m_margin = m;
}

int NK2SkinButton::margin() const
{
    return m_margin;
}

void NK2SkinButton::setCtorFlag(bool b)
{
    m_ctorFlag = b;
}

bool NK2SkinButton::ctorFlag() const
{
    return m_ctorFlag;
}

/* setCaptionButton @0x43c0e8 (tail-store form): m_captionButton = b. */
void NK2SkinButton::setCaptionButton(bool b)
{
    m_captionButton = (char)b;
}

bool NK2SkinButton::isCaptionButton() const
{
    return m_captionButton;
}

/* --- drawButton: IMPLEMENTED (round 8eN — §38dx) --- */

/* QPixmap::data / the QWS data struct — the PROTECTED/internal reads
 * (the offset pattern of §38dv/8eL): QPixmap::data @12 (PROTECTED —
 * qpixmap.h:171/213; sizeof(QPixmap) = 16 = QPaintDevice(12) + data(4) —
 * probed); QPixmapData (qpixmap.h:182): {QShared count@0; QCOORD w@4,
 * h@8; short d@12; bitfields; int ser_no@16; QBitmap* mask@20; QWS: id@24,
 * clut@28, numcols@32, ...}. (Corrected 2026-12-18: +4/+8 are w/h; they
 * were misread as clut/numcols, which made the size path look like
 * nonsense.) The vendor reads these raw offsets, including a data != 0
 * check that the public isNull()/width() do not have. */
/* The raw reads [pm+12] / [data+4] / [data+8] are QPixmap::isNull()
 * (the vendor's patched header: !data || data->w == 0), width() and
 * height(). */

/* drawButton @0x43dc1c (1564 B) — RECONSTRUCTED (round 8eN, §38dx): the
 * custom renderer — §38dv scoped the shape; §38dx resolved the remainder
 * (the clut paths, flag253/254, the geometry, QStringData+12, the §9c
 * disabled-setPen). Source shape refined 2026-12-19 (behaviour
 * unchanged): w/h live in a QSize local (size(), compared with
 * size() != sz, passed by address to setFixedSize/QPixmap), the font
 * metrics come from fontMetrics() temporaries, parentWidget() is read
 * twice, and yOff, w, h are read before the pen copy. The full flow:
 *   if (!p) return → pixmap() (the direct call) → the crect dims
 *   (geometry() — crect@76 — the inlined public accessor) → if
 *   (!m_ctorFlag): a non-null pixmap → THE PIXMAP SIZE PATH: w =
 *   pm->width() + 2·margin, h = pm->height() + 2·margin (corrected
 *   2026-12-18: data+4/+8 are w/h, not clut/numcols) else the
 *   font size-to-fit (w = fm.width(m_caption, -1) + 2·margin; h =
 *   fm2.height() + 2·margin — two QFont+QFontMetrics pairs) → the merge
 *   (0x43dddc): if the dims differ → setFixedSize(QSize(w,h)) + return
 *   (the size-to-fit resize — the repaint re-enters) → the draw: if
 *   (parentWidget()) — (QWidget*)parentObj@+12 — qobject.h:131 inline —
 *   EXACT { QPixmap bg(w,h,-1,DefaultOptim); bg.fill(parent, fpos.x@+68,
 *   fpos.y@+72) — fpos PRIVATE — the offset reads — the parent-background
 *   blend; p->drawPixmap(QPoint(0,0), bg) } → if (pm non-null) → THE
 *   PIXMAP DRAW PATH (0x43e090): QImage img = *pm; img = img.
 *   smoothScale(w-2·margin, h-2·margin); p->drawImage(margin, margin,
 *   img) (sx/sy/sw/sh = the defaults 0,0,-1,-1 ✓) + return → the text
 *   path: if (m_caption.isEmpty()) return ([caption.data+12] =
 *   QStringData::len — qstring.h:337-354 {ref@0, unicode@4, ascii@8,
 *   len@12,...} — EXACT) → QPen penTemp = p->pen() (the const QPen& —
 *   qpainter.h:90/398 inline — the QPen copy from the painter's pen@+32)
 *   → yOff = isDown()*2 — THE SLL @0x43df58 IS THE BEQZ'S DELAY SLOT —
 *   BOTH PATHS → yOff = 2·isDown ALWAYS → if (!isEnabled())
 *   setPen(Qt::gray) (the .got entry at -21056(gp) = 0x6474a0; the old
 *   "zero slot 0x647160, crash if disabled" reading was a transcription
 *   error, see the body) → drawText(0, yOff, w, h-yOff, AlignCenter — 36 =
 *   AlignVCenter(0x20)|AlignHCenter(0x04) — qnamespace.h:98-102, &m_
 *   caption, -1, 0, 0) → if (m_flag253) drawLine(0, h-1, w-1, h-1) (the
 *   BOTTOM EDGE LINE — the hidden `sw s3,16(sp)` @0x43e16c reloads the
 *   4th arg) → if (m_flag254) drawRect(0, 0, w, h) (the border) →
 *   p->setPen(penTemp) (the restore @0x43e018 + ~QPen). */
void NK2SkinButton::drawButton(QPainter* p)
{
    if (!p)
        return;
    /* the vendor's QPixmap* return; its pm-null checks are dead (the
     * member address is never null) but kept, as in the binary */
    QPixmap* pm = pixmap();                       /* the direct local call */
    const QRect& r = geometry();                  /* crect@76 — the inline accessor */
    QSize sz = size();                            /* [sp+76]/[sp+80]; its address
                                                     goes to setFixedSize and QPixmap */
    if (!m_ctorFlag) {
        if (pm && !pm->isNull()) {
            /* THE PIXMAP SIZE PATH @0x43e04c: size to the pixmap plus the
             * margins. */
            sz.setWidth(pm->width() + 2 * m_margin);
            sz.setHeight(pm->height() + 2 * m_margin);
        } else {
            /* the font size-to-fit: two QWidget::fontMetrics() temporaries
             * (inline QFontMetrics(font()); the QFont copy dies before the
             * width/height call) */
            sz.setWidth(fontMetrics().width(m_caption, -1) + 2 * m_margin);
            sz.setHeight(fontMetrics().height() + 2 * m_margin);
        }
    }
    /* the merge @0x43dddc: the size-to-fit resize (the repaint
     * re-enters drawButton with the matching dims) */
    if (size() != sz) {
        setFixedSize(sz);
        return;
    }
    /* the draw @0x43de40: the parent-background blend */
    if (parentWidget()) {                         /* (QWidget*)parentObj@+12, read twice */
        QPixmap bg(sz, -1, QPixmap::DefaultOptim);
        /* The vendor reads fpos (+68/+72). QWidget::x()/y() are the inline
         * fpos.x()/fpos.y() (qwidget.h), but using both accessors changes
         * gcc 4.1's output for this file (the raw read's `(char *)this`
         * temporary goes away and the C1/C2 constructor copies swap), so
         * the 32-bit build keeps the vendor's raw +72 read for y; other
         * builds use y(). */
        bg.fill(parentWidget(), x(),
                sizeof(void *) == 4 ? *(int*)((char*)this + 72) : y());
        p->drawPixmap(QPoint(0, 0), bg);
    }
    if (pm && !pm->isNull()) {
        /* THE PIXMAP DRAW PATH @0x43e090: a non-null pixmap replaces the
         * text entirely. */
        QImage img;
        img = *pm;                                /* QImage::operator=(QPixmap const&) */
        img = img.smoothScale(sz.width() - 2 * m_margin, sz.height() - 2 * m_margin);
        p->drawImage(m_margin, m_margin, img);    /* sx/sy/sw/sh = the defaults */
        return;
    }
    /* the text path */
    if (m_caption.isEmpty())                      /* [caption.data+12] = len == 0 — EXACT */
        return;
    /* yOff, w and h are read before the pen copy (vendor order) */
    int yOff = isDown() ? 2 : 0;
    int w = r.width(), h = r.height();
    QPen penTemp = p->pen();                      /* the painter's pen@+32 copy */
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
         * pen restore @0x43e018 undoes it) — REPRODUCED. yOff is set on
         * both paths (the sll in the beqz delay slot). */
        p->setPen(Qt::gray);
    }
    p->drawText(0, yOff, w, h - yOff, Qt::AlignCenter,
                m_caption, -1, 0, 0);
    if (m_flag253)
        /* the bottom edge line @0x43e16c (the `sw s3,16(sp)` reloads the
         * 4th arg → drawLine(0, h-1, w-1, h-1)) */
        p->drawLine(0, h - 1, w - 1, h - 1);
    if (m_flag254)
        p->drawRect(0, 0, r.width(), r.height()); /* the border @0x43e000 */
    p->setPen(penTemp);                           /* the restore @0x43e018 + ~QPen */
}

/* pixmap(E_STATE) @0x43cad0 (136 B) / pixmap() @0x43c720 — RECONSTRUCTED
 * (round 8eL, §38dv). The vendor returns QPixmap* (the member address);
 * so do we since 2026-12-18. The state selection (decoded from the beqz/bnez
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
 * .data (+236 = +224+12) and [data+4] = QPixmapData::w: the inline,
 * vendor-patched QPixmap::isNull() (!data || data->w == 0; corrected
 * 2026-12-18 — earlier read as an offset hack on the QWS clut).
 * !m_pmFallback.isNull() → m_pmFallback, else
 * m_pmNormal. The m_pmFallback is default-constructed (data = 0) and
 * NOTHING in NK2SkinButton ever sets it (the ctor + setIconSet don't touch
 * +224) → the check is ALWAYS FALSE in the vendor (dead — the fallback is
 * never returned). Reproduced via isNull(). (The 8eB stub comment's fallback polarity was
 * REVERSED — an early guess; the delay-slot decode above is authoritative.) */
static inline bool nk2FallbackValid(const QPixmap& pm)
{
    return !pm.isNull();     /* [data] && [data+4]: the patched isNull() */
}

/* setIconSet(QPixmap x3) (VLO @0x4397f0, 176 B; VLM @0x444f00; VLE never
 * linked it): the three state pixmaps set directly, then the same repaint
 * as the QIconSet form. VLOMainWindow::updatePlayButtons calls it. */
void NK2SkinButton::setIconSet(const QPixmap& normal, const QPixmap& pressed,
                               const QPixmap& state2)
{
    m_pmNormal  = normal;
    m_pmPressed = pressed;
    m_pmState2  = state2;
    if (m_captionButton)
        emit repaintTitleBar();
}

/* click(QPoint) @0x43c7c4:
 *   if (m_captionButton) { menu = QPushButton::popup(); if (menu)
 *   menu->exec(p, 0); else clicked(); } else clicked();  — i.e.
 *   clicked() (the signal) only when no popup ran. */
void NK2SkinButton::click(QPoint p)
{
    /* The vendor does not emit clicked() after a popup menu ran
     * (2026-12-18; ours emitted it in both cases). Two clicked() calls
     * in the source: GCC hoists the shared GOT load, as in the vendor. */
    if (!m_captionButton) {
        clicked();
        return;
    }
    QPopupMenu* menu = popup();
    if (menu)
        menu->exec(p, 0);
    else
        clicked();
}

QPixmap* NK2SkinButton::pixmap(E_STATE state) const
{
    const QPixmap* pm;                  /* single exit (vendor v1) */
    if (state == ES_State2)
        pm = &m_pmState2;
    else if (state == ES_State1)
        pm = &m_pmPressed;
    else if (hasFocus() && nk2FallbackValid(m_pmFallback))
        pm = &m_pmFallback;
    else
        pm = &m_pmNormal;
    return (QPixmap*)pm;
}

QPixmap* NK2SkinButton::pixmap() const
{
    const QPixmap* pm;                  /* single exit (vendor v1) */
    if (!isEnabled())
        pm = &m_pmState2;
    else if (isDown())
        pm = &m_pmPressed;
    else if (hasFocus() && nk2FallbackValid(m_pmFallback))
        pm = &m_pmFallback;
    else
        pm = &m_pmNormal;
    return (QPixmap*)pm;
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

/* Uncalled in VLO (np1380 0x439720, 208 B; the name is ours): the three
 * pixmaps as an icon set, the inverse of setIconSet(const QIconSet&). */
QIconSet NK2SkinButton::iconSet() const
{
    QIconSet ic;
    ic.setPixmap(m_pmNormal, QIconSet::Automatic, QIconSet::Normal);
    ic.setPixmap(m_pmPressed, QIconSet::Automatic, QIconSet::Active);
    ic.setPixmap(m_pmState2, QIconSet::Automatic, QIconSet::Disabled);
    return ic;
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

/* Uncalled in VLO (np1380 0x4395E8, 216 B; the name is ours): the label
 * colour. */
void NK2SkinButton::setTextColor(const QColor& c)
{
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, c);
    setPalette(pal);
}

/* drawButtonLabel @0x43c2cc: an 8-BYTE PURE TAIL-CALL FORWARDER to
 * QPushButton::drawButtonLabel (the redundant-override pattern of the
 * app-side NK2 headers — cf. the NK2Dialog "5 redundant primary slots"). */
void NK2SkinButton::drawButtonLabel(QPainter* p)
{
    QPushButton::drawButtonLabel(p);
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

/* enabledChange(bool) @0x43c1ec (QWidget vtable slot 85 override):
 *   setPixmap(e ? m_pmState2(+208) : m_pmNormal(+176))  [vtable[101]]
 *   + QButton::enabledChange(this, e) via [0x644f24] — AUDIT 2026-12-18:
 *     a loader-bound global .got entry → dynsym QButton::enabledChange(bool)
 *     (the base extend-call; earlier read as an unresolvable zero slot and
 *     OMITTED — now REPRODUCED)
 *   + IF m_captionButton, tail-call repaintTitleBar (machine-confirmed). */
void NK2SkinButton::enabledChange(bool e)
{
    if (e)          /* if/else, not ?: (the vendor has two setPixmap calls) */
        setPixmap(m_pmState2);
    else
        setPixmap(m_pmNormal);
    QButton::enabledChange(e);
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

/* round 8dY — the .moc include (MOCGROUPS). round 8eB — the repaintTitleBar
 * signal: moc generates the activate_signal("repaintTitleBar()") body,
 * matching the vendor's 32 B emitter @0x5af0e4. */
