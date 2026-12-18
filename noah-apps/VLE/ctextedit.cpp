/* CTextEdit — the rich-text display area (VLInstructor's +244 member).
 * The vendor map is in the header; the CRichText parser/formatter
 * cluster (createRichText/doSelection/drawContentsOffset/the virtual
 * setText/the two resize-timer connects) lands with the cluster
 * rounds. Round 8ax: the engine struct + the CTextEdit foundation
 * (C1/init/the engine field) + the well-understood accessors. */

#include "ctextedit.h"
#include <qmime.h>        /* QMimeSourceFactory — mimeSourceFactory */
#include <qtimer.h>       /* QTimer — the init() resize machinery */
#include <qcursor.h>       /* QCursor::pos — doAutoScroll (round 8dJ) */
#include <qsize.h>         /* QSize — viewportSize (round 8dJ) */
#include <qregexp.h>       /* QRegExp — copy (round 8dR) */
#include <qapplication.h>  /* QApplication::clipboard — copy (round 8dR) */
#include <qclipboard.h>    /* QClipboard — copy (round 8dR) */
#include <qstylesheet.h>  /* QStyleSheet — styleSheet/setText sources */
#include <string.h>       /* memset — the engine's opaque tail */

CTextEdit::CTextEdit(QWidget* parent, const char* name)
    : QScrollView(parent, name, 0x800000)
{
    /* vendor C1 @0x4e6564 (156 B): the QScrollView(parent, name,
     * 0x800000) base via the [0x6460C4] stub (the flags a3 = 0x800000
     * — lui a3,0x80) + the vptr stores (the +0 = _ZTV9CTextEdit+8 and
     * the +36 = _ZTV+568 secondary — the nk2 MI-family artifact, the
     * conforming single inheritance here) + init() @0x4e65a0. */
    init();
}

CTextEdit::~CTextEdit()
{
    /* vendor ~CTextEdit @0x4e5b04 (1016 B) / @0x4e8180 (1036 B),
     * completed 2026-12-18 — Qt 2.3's ~QTextView (qtextview.cpp:200):
     * the formatter, then the rich text with its format dict taken
     * first (neither destructor owns the dict), then the engine (its
     * implicit dtor: the two QColorGroups and three QStrings). */
    delete m_engine->m_formatter72;
    CTextFormatCollection* formats =
        m_engine->m_richText ? m_engine->m_richText->m_dict4 : 0;
    delete m_engine->m_richText;
    delete formats;
    delete m_engine;
}

void CTextEdit::init()
{
    /* vendor @0x4e5efc (1640 B) — round 8ax: the raw new(124) engine
     * → [this+192] (@0x4e5f34-0x4e6000) + the field init (the QString
     * text/context = shared_null — the ctor's default QStrings; the
     * vendor's explicit copies of [0x6467D4 = &QString::shared_null]
     * into +12/+16/+20 @0x4e5f44-0x4e5f9c with the makeSharedNull()
     * fallback @0x4e6374; the +24/+32 QColorGroups — the ctor's
     * default-constructed members). The CRichTextEngine ctor
     * value-initializes +0/+4/+8 (the vendor's explicit zero stores
     * @0x4e60e8-0x4e60f0 — equivalent). Rounds 8az/8ba: the timer
     * machinery + the QColor legs + the flags + the widget config +
     * '<p></p>' (below). The +84 color group / -1 sentinel legs are
     * pending. */
    m_engine = new CRichTextEngine();

    /* vendor @0x4e602c/0x4e6044 — THE COLOR-GROUP INIT: QColorGroup::
     * operator=(&eng+24, &pal.data->active) (@0x4e602c — a1 =
     * [this+100]+20 = QPalData::active, the same +20 leg as
     * paletteChange) + the TAIL operator=(&eng+32, &eng+24)
     * (@0x4e6044). (The nine -1 sentinel words @+84..116 — the
     * vendor stores them @0x4e6004-0x4e6030; the struct ctor sets
     * them.) */
    m_engine->m_cg24 = palette().active();
    m_engine->m_paper = m_engine->m_cg24;

    /* vendor @0x4e6050-0x4e607c — THE QColor LEGS: QColor::
     * operator=(&eng+40, Qt::blue) (@0x4e6050-0x4e6064 — the source
     * [0x645098] = &Qt::blue, a GOT slot runtime-verified to resolve
     * to libqte VA 0x526300 = Qt::blue, the QColor& reference to
     * stdcol[9], qcolor.cpp:139/qnamespace.h:52) AND QColor::
     * operator=(&eng+48, &eng+40) (@0x4e606c-0x4e607c). QColor =
     * 8 B {uint pix@0; QRgb rgbVal@4} (qcolor.h:146-147). */
    m_engine->m_color40 = Qt::blue;
    m_engine->m_color48 = m_engine->m_color40;

    /* vendor @0x4e608c-0x4e6094: [eng+56] = 1 (the `sb v0,56` byte
     * store) and [eng+72] = 0 (the `sw zero,72` — the ctor covers
     * +72). Then the widget config: setKeyCompression(true)
     * (@0x4e609c — vtable slot 98 @0x643b08 = QWidget::
     * setKeyCompression), setVScrollBarMode(Auto=0) (@0x4e60b4 —
     * slot 113 @0x643b44), setHScrollBarMode(Auto=0) (@0x4e60cc —
     * slot 114 @0x643b48; the ScrollBarMode enum {Auto, AlwaysOff,
     * AlwaysOn}, qscrollview.h:83 — the a1 = zero delay slots). */
    m_engine->m_flag56 = 1;
    setKeyCompression(true);
    setVScrollBarMode(QScrollView::Auto);
    setHScrollBarMode(QScrollView::Auto);

    /* vendor @0x4e60e0-0x4e6118 — '<p></p>': QString::fromLatin1
     * (str@0x5cfeb0, -1) into the local @sp+24, then QString::
     * operator=(&eng+16, local) — the parse SOURCE starts as an
     * empty paragraph. (The +0/+4/+8 zero stores @0x4e60e8-0x4e60f0
     * are covered by the ctor.) */
    m_engine->m_q16 = QString::fromLatin1("<p></p>", -1);

    /* vendor @0x4e6160-0x4e616c: [eng+68] = 2 — the DEFAULT format
     * is 2 (the auto/sniff mode of setText). */
    m_engine->m_format = 2;

    /* vendor @0x4e6170-0x4e61c0 — the flag120 choreography (four
     * literal read-modify-writes, each reloading [eng+120]):
     * |= 2; &= ~1; &= ~5; &= ~9. */
    m_engine->m_flag120 |= 2;
    m_engine->m_flag120 &= ~1;
    m_engine->m_flag120 &= ~5;
    m_engine->m_flag120 &= ~9;

    /* vendor @0x4e61b4-0x4e6238 — THE VIEWPORT CONFIG (three virtual
     * calls through the VIEWPORT's vtable — the plain QWidget's,
     * libqte's _ZTV7QWidget @0x52e2a8, slots resolved from its
     * relocations): setBackgroundMode(PaletteBase=11) (@0x4e61bc —
     * slot 19 @0x52e2fc; the enum qwidget.h:213-216 — the viewport
     * paints the palette's BASE color = the paper); setFocusProxy
     * (this) (@0x4e6204 — slot 37 @0x52e344); setFocusPolicy(7 =
     * TabFocus|ClickFocus|StrongFocus) (@0x4e6234 — slot 36
     * @0x52e340). */
    viewport()->setBackgroundMode(QWidget::PaletteBase);
    viewport()->setFocusProxy(this);
    viewport()->setFocusPolicy(static_cast<QWidget::FocusPolicy>(
        QWidget::TabFocus | QWidget::ClickFocus | QWidget::StrongFocus));

    /* vendor @0x4e6244-0x4e6300 — THE TIMER MACHINERY (the last leg
     * of init()): TWO new(44) QTimers PARENTED TO THIS (the a1 = s2 =
     * CTextEdit in both QTimer::QTimer(QObject*, char const*) calls):
     *   - timer1 NAMED 'qt_resizetimer' (the a2 = str@0x5cfeb8,
     *     @0x4e6268-0x4e6280) stored at engine+60 (@0x4e6280
     *     `sw s0,60(s1)`), then QObject::connect(timer1,
     *     '2timeout()', this, '1doResize()') (@0x4e628c — the slot
     *     string @0x5cfec8);
     *   - timer2 UNNAMED (the a2 = zero, @0x4e62d8) stored at
     *     engine+64 (@0x4e62e4 `sw s0,64(s1)`), then connect(timer2,
     *     '2timeout()', this, '1doAutoScroll()') (@0x4e62ec — the
     *     slot string @0x5cfed4).
     * NO start() in init() — the timers are started from the resize
     * path (the resizeEvent round). The SIGNAL/SLOT strings the
     * vendor passes are exactly what Qt 2.3.10's SIGNAL()/SLOT()
     * macros produce (qobjectdefs.h:102-107 — "2"#a / "1"#a), and
     * the moc stringdata stores the plain names ('doResize()'
     * @0x613ea4) — the connects bind through CTextEdit's Q_OBJECT
     * meta-object (added round 8az). */
    m_engine->m_timer60 = new QTimer(this, "qt_resizetimer");
    connect(m_engine->m_timer60, SIGNAL(timeout()), this, SLOT(doResize()));
    m_engine->m_timer64 = new QTimer(this);
    connect(m_engine->m_timer64, SIGNAL(timeout()), this, SLOT(doAutoScroll()));
}

void CTextEdit::doResize()
{
    /* vendor @0x4ec5c0 (308 B) — the 'qt_resizetimer' timeout slot —
     * round 8dJ, IMPLEMENTED (**the full decode** — the 8?? stub's
     * "[eng+72] annotation suspect" RESOLVED: [eng+72] = the
     * CRichTextFormatter* (the 8dJ m_formatter72 — updateLayout
     * creates it) + the "[f_vptr+100] addend" = [f->m_rt0+100] =
     * paragraph->m_height100 (NOT a vtable — f+0 = m_rt0) + the
     * "autoscroll decision?" = the resizeContents QMAX). THE
     * STRUCTURE:
     *   f = m_engine->m_formatter72;               (@0x4ec5f0)
     *   ymax = f->m_yQuery84 + 1000 + f->m_rt0->m_height100;
     *                                               (@0x4ec5f8-610 —
     *                                                the +1000 addiu
     *                                                — the resize
     *                                                slack)
     *   if (!f->updateLayout(0, ymax))             (@0x4ec60c — the
     *       m_engine->m_timer60->start(0, TRUE);   8dJ bool — the
     *                                               beqz v0 ' ' the
     *                                               li a2,1 DELAY
     *                                               SLOT @0x4ec620-24
     *                                               — unconditional —
     *                                               the re-arm on
     *                                               "more paragraphs
     *                                               remain")
     *   flow = richText()->flow();
     *   w = flow->m_x4 - 1;                        (widthUsed-1)
     *   if (visibleWidth() < w)                    (@0x4ec678 slt —
     *       resizeContents(w, flow->m_x8);         the FIRST
     *   else                                       visibleWidth call
     *       resizeContents(visibleWidth(),         @0x4ec66c)
     *           flow->m_x8);                       **the SECOND call
     *                                               on the else path
     *                                               @0x4ec6e0 —
     *                                               transcribed
     *                                               literally** — the
     *                                               QMAX(vw, w)
     *                                               pattern; the
     *                                               tail call via
     *                                               vtable[464] =
     *                                               slot 116 =
     *                                               resizeContents)
     * NO null guards on f / m_rt0 (the machine derefs unconditionally
     * @0x4ec5f8-600 — a crash if the formatter is absent — literal). */
    CRichTextFormatter* f = m_engine->m_formatter72;
    int ymax = f->m_yQuery84 + 1000 + f->m_rt0->m_height100;
    if (!f->updateLayout(0, ymax))
        m_engine->m_timer60->start(0, TRUE);
    CTextFlow* flow = richText()->flow();
    int w = flow->m_x4 - 1;
    if (visibleWidth() < w)
        resizeContents(w, flow->m_x8);
    else
        resizeContents(visibleWidth(), flow->m_x8);
}

void CTextEdit::doAutoScroll()
{
    /* vendor @0x4e9f34 (252 B) — the autoscroll timeout slot —
     * round 8dJ, IMPLEMENTED. **THE ANOMALY (documented)**: the
     * machine calls viewport() @0x4e9f64 and **DISCARDS the result**
     * (v0 clobbered by the QCursor::pos call @0x4e9f7c before any
     * save) + then calls mapFromGlobal with **a1 = the pos() return
     * = the QPoint buffer address** (@0x4e9f94 — `move a1,s1` with
     * s1 = v0 = the SRET buffer — libqte's pos returns the buffer in
     * v0) — i.e. mapFromGlobal receives **the point buffer as `this`**
     * (it reads [a1+60]/[a1+76]/[a1+80]/[a1+12] — stack garbage —
     * the vendor's own latent bug; the result is nondeterministic
     * garbage — NOT reproducible). Per the QChar::null precedent
     * (the machine artifact documented, the SOURCE INTENT
     * implemented): `viewport()->mapFromGlobal(p)` (the
     * QScrollView::doDragAutoScroll pattern — qscrollview.cpp:
     * `d->viewport.mapFromGlobal(QCursor::pos())`). THE STRUCTURE
     * (the delay-slot mechanics RESOLVED — the ±32):
     *   p = QCursor::pos();  mp = viewport()->mapFromGlobal(p);
     *   y = mp.y();
     *   if (y < 0)                    bltz @0x4e9fbc — the li a2,-32
     *       scrollBy(0, -32);         DELAY @0x4e9fc0 (the cursor
     *                                 above → scroll up)
     *   else if (visibleHeight() < y) bnez @0x4e9fe4 — the li a2,32
     *       scrollBy(0, 32);          DELAY @0x4e9fe8 — **the delay
     *                                 slot executes on the TAKEN
     *                                 path too** → a2 = 32 at
     *                                 0x4ea01c (the cursor below →
     *                                 scroll down — the +32 is NOT
     *                                 dead)
     *   doSelection(mp);              (@0x4e9fec — a1 = s3 = &mp via
     *                                 the delay @0x4e9ff8; the
     *                                 scrollBy paths b 4e9fec @
     *                                 0x4ea028)
     * The scrollBy calls: (this, 0, ±32) — a0 = s2 = this, a1 = 0
     * (@0x4e9fb4/4e9fe0). */
    QPoint p = QCursor::pos();
    QPoint mp = viewport()->mapFromGlobal(p);
    int y = mp.y();
    if (y < 0)
        scrollBy(0, -32);
    else if (visibleHeight() < y)
        scrollBy(0, 32);
    doSelection(mp);
}

void CTextEdit::showEvent(QShowEvent*)
{
    /* vendor @0x4ea75c (56 B): v1 = eng; v0 = [eng+120] & 2; if
     * (v0) TAIL updateLayout() (@0x4ea8c `jr t9`), else return. The
     * QWidget::showEvent base is SUPPRESSED (no base call). */
    if (m_engine->m_flag120 & 2)
        updateLayout();
}

void CTextEdit::focusInEvent(QFocusEvent*)
{
    /* vendor @0x4e5398 (108 B): the QWidget::focusInEvent base is
     * SUPPRESSED (no base call). The four ints @this+76..+88 =
     * crect (QWidget::crect @+76 — offsetof-verified under qemu:
     * widget_state=56 widget_flags=60 crect=76 bg_col=92 pal=100
     * fnt=104; QRect = {x1,y1,x2,y2} corner coords, qrect.h):
     * dx = crect.x2-crect.x1 (the width), dy = crect.y2-crect.y1
     * (the height); the call = vtable slot 99 @0x643b0c = QWidget::
     * setMicroFocusHint(int x, int y, int w, int h, bool text)
     * (qwidget.h:523) with x = ((dx+1) + sign) >> 1 — the vendor's
     * srl 31 / addu / sra 1 sequence (sign = 1 for negative),
     * y = 0, w = 1, h = dy+1, text = FALSE. */
    int w = geometry().width() + 1;          /* the +1 @0x4e53c0 */
    int x = (w + (int)((unsigned)w >> 31)) >> 1;
    setMicroFocusHint(x, 0, 1, geometry().height() + 1, FALSE);
}

void CTextEdit::paletteChange(const QPalette& p)
{
    /* vendor @0x4e5494 (136 B): FIRST the base — QWidget::
     * paletteChange(p) via the DIRECT call @0x4e54b8 (the
     * devirtualized qualified base call — the GOT slot 0x646c7c
     * runtime-verified to resolve to libqte VA 0x2e7668 = QWidget::
     * paletteChange, 8 B). Then: if (([eng+120] & 8) == 0) — bit 3
     * CLEAR (no custom colors): QColorGroup::operator=(&eng+24,
     * &pal.data->active) (@0x4e54ec — a0 = eng+24 set in the BEQZ's
     * delay slot @0x4e54d8; a1 = [this+100] = pal.data — QPalette =
     * {QPalData* data} 4 B, offsetof-verified; QPalData : QShared
     * {count@0, normal@4, disabled@12, ACTIVE@20, ser_no@28,
     * inactive@32} (qpalette.h:152-158) — so +20 = active;
     * pal.data->active == palette().active()). Then the TAIL
     * QColorGroup::operator=(&eng+32, &eng+24) (@0x4e54fc-0x4e5510).
     * Bit 3 SET → early return (the custom colors — setPaper etc. —
     * survive the palette change). The vendor reads its OWN pal
     * member ([this+100]), not the arg — palette() reproduces it
     * (the inline `return pal`). */
    QWidget::paletteChange(p);
    if (!(m_engine->m_flag120 & 8)) {
        m_engine->m_cg24 = palette().active();
        m_engine->m_paper = m_engine->m_cg24;
    }
}

void CTextEdit::resizeEvent(QResizeEvent* e)
{
    /* vendor @0x4ec428 (408 B):
     * if (e->size().height() != e->oldSize().height()) — the [e+12]
     * vs [e+20] compare (QEvent base 8 B {vptr,type}; s@8 {w@8,
     * h@12}; olds@16 {w@16,h@20}; qevent.h:296-307):
     *   setUpdatesEnabled(FALSE) (@0x4ec478 — vtable slot 38
     *   @0x643a18 = QWidget::setUpdatesEnabled);
     *   QScrollView::resizeEvent(e) (@0x4ec490);
     *   setUpdatesEnabled(TRUE) (@0x4ec4a8);
     *   → the relayout block (@0x4ec4b8): richText()->
     *     invalidateLayout(); richText()->flow()->
     *     initialize(visibleWidth()); updateLayout() (the TAIL).
     * else (@0x4ec564): oldW = visibleWidth(); QScrollView::
     *   resizeEvent(e); if (visibleWidth() != oldW) → the relayout
     *   block (@0x4ec5a0 bne → 0x4ec4b8) — oldW saved in the delay
     *   slot @0x4ec580 BEFORE the base call (the decode trap: the
     *   `move s0,v0` carries the FIRST visibleWidth, not the base's
     *   void result).
     * The relayout block's two richText() calls cache to one
     * pointer (the 2nd returns the cached value — as in setText). */
    if (e->size().height() != e->oldSize().height()) {
        setUpdatesEnabled(FALSE);
        QScrollView::resizeEvent(e);
        setUpdatesEnabled(TRUE);
        CTextParagraph* par = richText();
        par->invalidateLayout();
        par->flow()->initialize(visibleWidth());
        updateLayout();
    } else {
        int oldW = visibleWidth();
        QScrollView::resizeEvent(e);
        if (visibleWidth() != oldW) {
            CTextParagraph* par = richText();
            par->invalidateLayout();
            par->flow()->initialize(visibleWidth());
            updateLayout();
        }
    }
}

int CTextEdit::heightForWidth(int width) const
{
    /* vendor @0x4e5988 (380 B) — FULLY DECODED (round 8bj):
     * **CRichText rt — a STACK local @sp+44 (156 B — the vendor
     * elides the new; the 6-arg ctor call @0x4e5a40 with a0 = s1 =
     * sp+44)**:
     *   source = eng+16 (s4 — the delay-slot save @0x4e59cc: v0 =
     *   eng BEFORE viewport() overwrites it — the trap family again;
     *   a1 = s4 @0x4e5a30);
     *   font = viewport()->font() (the [vp+104] = fnt copy ctor
     *   @0x4e59d8 — a1 = v0+104 with v0 = vp post-call);
     *   context = &eng+20 (s2 @0x4e59f4);
     *   margin = **8 HARDWIRED** (the `li v1,8` @0x4e5a1c → [sp+16]
     *   — NOT the crect check!);
     *   factory = mimeSourceFactory() (s0 @0x4e5a04); ss = styleSheet()
     *   (v0);
     *   ~QFont right after the ctor (@0x4e5a50 — the natural
     *   temporary's lifetime).
     * rt.doLayout(NULL, width) (@0x4e5a6c — a1 = 0 via the delay slot
     * @0x4e5a78, a2 = s5 = the width arg);
     * **return rt+100** ([sp+144] = sp+44+100 @0x4e5a80 — the height
     * field doLayout writes — the m_height100 field);
     * ~CRichText (@0x4e5a84 — the 396 B real teardown — skeleton).
     * The EH cleanup path @0x4e5ac8: ~QFont + [_Unwind_Resume via
     * the [0x644E18] slot — 8bh-confirmed] + ~CRichText — the
     * landing pad (exceptions ON). */
    CRichText rt(m_engine->m_q16, viewport()->font(), m_engine->m_context,
                 8, mimeSourceFactory(), styleSheet());
    rt.doLayout(0, width);
    return rt.m_height100;
}

QString CTextEdit::text() const
{
    /* vendor @0x4e5628 (72 B): returns engine->m_text (the +12
     * QString — the copy-ctor @0x4e5644 reads [this+192]+12). */
    return m_engine->m_text;
}

QString CTextEdit::context() const
{
    /* vendor @0x4e55e0 (72 B): returns engine->m_context (the +20
     * QString — the copy-ctor @0x4e55fc reads [this+192]+20). */
    return m_engine->m_context;
}

const QColorGroup& CTextEdit::paperColorGroup() const
{
    /* vendor @0x4e5304 (12 B): return engine+32 (the paper color
     * group — `lw v0,192(a0); addiu v0,v0,32; jr ra`). */
    return m_engine->m_paper;
}

QBrush CTextEdit::paper()
{
    /* vendor @0x4e57d4 (32 B): the TAIL (engine+32).brush(Base=9)
     * — the paper color group's Base brush. */
    return m_engine->m_paper.brush(QColorGroup::Base);
}

QMimeSourceFactory* CTextEdit::mimeSourceFactory() const
{
    /* vendor @0x4e5920 (52 B): v0 = engine->m_factory (the +8);
     * return v0 ? v0 : QMimeSourceFactory::defaultFactory() (the
     * beqz @0x4e593c → the defaultFactory tail @0x4e594c). */
    return m_engine->m_factory ? m_engine->m_factory
                               : QMimeSourceFactory::defaultFactory();
}

void CTextEdit::setText(const QString& text)
{
    /* vendor @0x4e52e0 (36 B): the TAIL of the virtual
     * setText(text, QString::null) via [vptr+540] = slot 135 — the
     * context arg = [0x6451bc] = &QString::null (a GOT slot,
     * runtime-verified via the gdb probe to resolve to libqte VA
     * 0x5432d4 = QString::null — the file value 0 is just the static
     * content; the loader fills it). */
    setText(text, QString::null);
}

void CTextEdit::setText(const QString& text, const QString& context)
{
    /* vendor @0x4ed5dc (1164 B) — vtable slot 135 — FULLY DECODED,
     * round 8ba:
     * 1. the OLD rich-text teardown (@0x4ed610-0x4ed6a0): rt =
     *    [eng+4]; if (rt) { d = [rt+4] (the QDict<CTextCharFormat>*);
     *    ~CRichText(rt) + operator delete (@0x4ed620-0x4ed644); if
     *    (d) { the vendor's vtable-switch (to _ZTV5QDictI15
     *    CTextCharFormatE) + QGDict::clear + QGDict::~QGDict +
     *    operator delete (@0x4ed654-0x4ed698) — exactly what
     *    `delete d` generates (QDict<T>::~QDict() { clear(); },
     *    qdict.h:52); then the engine reload (@0x4ed6a0). }
     * 2. @0x4ed6a8-0x4ed6e0: [eng+120] &= ~1 (the `li v1,-2; and`);
     *    [eng+4] = 0; QString::operator=(&eng+12, text);
     *    (&eng+20, context).
     * 3. the SOURCE selection (@0x4ed6e4-0x4ed9b0): if (text.len()
     *    == 0 — [text.d+12], the QStringData len field) → m_q16 =
     *    fromLatin1('<p></p>', -1) (@0x4ed8c0, str@0x5cfeb0); else
     *    fmt = [eng+68]: fmt==2 → mightBeRichText(text) ? text :
     *    convertFromPlainText(text) (@0x4ed920/0x4ed960); fmt==0 →
     *    convertFromPlainText (@0x4ed840); else (fmt==1) → text
     *    (@0x4ed718). All → QString::operator=(&eng+16, ...). The
     *    vendor's inlined local-QString dtors only store ref-1 when
     *    it reaches 0 (the shared case skips the decrement — a
     *    refcount quirk); the dead ref==1 path would read the
     *    shared_null GOT slot — never taken (the map/local are
     *    always shared after the operator=). Natural C++ locals are
     *    behaviourally equivalent.
     * 4. the COMMON tail (@0x4ed72c-0x4ed818): setContentsPos(0,0)
     *    (the vtable slot 117 @0x643b54 = QScrollView::setContentsPos
     *    — a virtual call); richText() (lazy-create);
     *    CTextParagraph::invalidateLayout; richText()->flow()
     *    ([par+120]) → CTextFlow::initialize(visibleWidth());
     *    updateLayout(); viewport()->update(). The vendor calls
     *    richText() twice — the second returns the cached pointer
     *    (the single cache here is behaviourally identical).
     * The unreachable tail block @0x4ed9b4-0x4eda64 (self-referential
     * only; calls a data-slot function pointer — suspected EH
     * cleanup) is NOT reproduced (dead vendor code). */
    CRichTextEngine* eng = m_engine;
    CRichText* rt = eng->m_richText;
    if (rt) {
        CTextFormatCollection* d = rt->m_dict4;
        delete rt;
        if (d)
            delete d;
        eng = m_engine;            /* the vendor's reload @0x4ed6a0 */
    }
    eng->m_flag120 &= ~1;
    eng->m_richText = 0;
    eng->m_text = text;
    eng->m_context = context;
    if (text.isEmpty()) {   /* vendor: [text.d+12] == 0 (the len field) */
        eng->m_q16 = QString::fromLatin1("<p></p>", -1);
    } else if (eng->m_format == 2) {
        if (QStyleSheet::mightBeRichText(text))
            eng->m_q16 = text;
        else
            eng->m_q16 = QStyleSheet::convertFromPlainText(text);
    } else if (eng->m_format == 0) {
        eng->m_q16 = QStyleSheet::convertFromPlainText(text);
    } else {
        eng->m_q16 = text;
    }
    setContentsPos(0, 0);
    CTextParagraph* par = richText();
    par->invalidateLayout();
    par->flow()->initialize(visibleWidth());
    updateLayout();
    viewport()->update();
}

void CTextEdit::setTextFormat(Qt::TextFormat fmt)
{
    /* vendor @0x4e5374 (28 B): [eng+68] = fmt (@0x4e5380 `sw a1,68`),
     * then the TAIL jump to the virtual setText via [vptr+540] with
     * a1 = eng+12, a2 = eng+20 (the delay-slot addiu's @0x4e5384/
     * 0x4e538c) — i.e. setText(m_text, m_context). */
    m_engine->m_format = fmt;
    setText(m_engine->m_text, m_engine->m_context);
}

QStyleSheet* CTextEdit::styleSheet() const
{
    /* vendor @0x4e5954 (52 B): v0 = [eng+0]; return v0 ? v0 :
     * QStyleSheet::defaultSheet() (the tail @0x4e5980 — the beqz
     * @0x4e5970). */
    return m_engine->m_styleSheet ? m_engine->m_styleSheet
                                  : QStyleSheet::defaultSheet();
}

CRichText* CTextEdit::richText() const
{
    /* vendor @0x4e978c (108 B): v1 = eng; v0 = [eng+4]; if (v0)
     * return [eng+4] (the reload @0x4e97c0); else createRichText()
     * (@0x4e97d4) and return [eng+4] (@0x4e97dc-0x4e97e4). The
     * vendor's richText() is CONST (_ZNK...) while createRichText()
     * is not — the const_cast reproduces that (the vendor's source
     * must have done the same). */
    if (!m_engine->m_richText)
        const_cast<CTextEdit*>(this)->createRichText();
    return m_engine->m_richText;
}

void CTextEdit::createRichText()
{
    /* vendor @0x4e858c (4608 B) — round 8ba SKELETON (the full decode
     * is in notes §38aa; the pending legs are upgraded by the cluster
     * rounds). The PROVEN head (implemented below):
     *  - @0x4e85c8-0x4e85dc: if (QColorGroup::operator==(&eng+24,
     *    &eng+32)) — i.e. m_cg24 == m_paper;
     *  - @0x4e85e8/0x4e8600: QColorGroup::operator=(&eng+32, &eng+24)
     *    (the self-assign — no-op) + QColor::operator=(&eng+48,
     *    &eng+40);
     *  - @0x4e8610-0x4e8630: the margin check — [this+84]-[this+76]+1
     *    = crect.width()+1 (crect @+76 — the 8bb layout unlock;
     *    QRect {x1,y1,x2,y2}) — (width+1) < 240 → margin 8 else 4
     *    (the `slti v1,240` int for the ctor);
     *  - @0x4e8634-0x4e8658: the local QFont = the copy-ctor of
     *    [viewport+104] (the QWidget `fnt` member, qwidget.h:585 —
     *    font() reads it);
     *  - @0x4e8664/0x4e867c: factory = mimeSourceFactory(); ss =
     *    styleSheet();
     *  - @0x4e8694-0x4e86e8: rt = new(156) CRichText; the 6-arg ctor
     *    @0x5174e8 (source = eng+16, the font, context = eng+20, s6,
     *    factory, ss — the stack args @0x4e86ac-0x4e86b4); ~QFont;
     *    [eng+4] = rt.
     * PENDING (decoded, stubbed): the style-attribute loop
     * @0x4e86ec-0x4e9194 — for each of 'bgcolor' (str@0x5cff28) /
     * 'link' (@0x5cff30) / 'text' (@0x5cb5f0) / ...: copy the
     * QMap<QString,QString> at [rt+80] (the QShared ref++ @0x4e870c),
     * the inlined QMapNode tree walk (operator<(node.key@+20, name);
     * left@+0/right@+4), if found: QMap::operator[] → value.latin1()
     * → QColor(char const*) → the engine color-group stores (the
     * 0x40000000 spec-mask logic @0x4e88ec) → ~QMap; the tail
     * @0x4e9194/0x4e923c. */
    if (m_engine->m_cg24 == m_engine->m_paper) {
        m_engine->m_paper = m_engine->m_cg24;
        m_engine->m_color48 = m_engine->m_color40;
    }
    QFont f = viewport()->font();
    int margin = (geometry().width() + 1 < 240) ? 8 : 4;
    CRichText* rt = new CRichText(m_engine->m_q16, f, m_engine->m_context,
                                  margin, mimeSourceFactory(), styleSheet());
    m_engine->m_richText = rt;
}

void CTextEdit::updateLayout()
{
    /* vendor @0x4ea420 (828 B, _ZN9CTextEdit12updateLayoutEv) —
     * round 8dJ, IMPLEMENTED (**the full decode** — the layout
     * driver; showEvent @0x4ea75c (8bb) + the setText tail call it).
     * THE STRUCTURE:
     *   if (!([this+56] & 4)) {              **the GATE** — the
     *       m_engine->m_flag120 |= 2;        opaque CTextEdit+56
     *       return;                          member bit 2 (the
     *   }                                    viewport-ready check —
     *                                        the raw word read — the
     *                                        house idiom): the
     *                                        DEFERRAL — flag120 bit 1
     *                                        = showEvent @0x4ea75c
     *                                        (8bb: `if ([eng+120] & 2)
     *                                        updateLayout()`) runs it
     *                                        later; the full path ends
     *                                        flag120 &= ~2.
     *   contentsWidth();                     **the result UNUSED —
     *                                        literal** (the machine
     *                                        discards it @0x4ea4a8 —
     *                                        the vendor quirk).
     *   QSize s = viewportSize(ch, ch);      **the vendor QUIRK —
     *                                        BOTH args = contents
     *                                        Height** (a2 = a3 = ch
     *                                        @0x4ea4cc/d4 — the
     *                                        contentsWidth result is
     *                                        NOT passed — transcribed
     *                                        literally).
     *   the formatter delete + new(112) + the ctor + the +72 store;
     *   initParagraph(0, richText());
     *   ymax = contentsY() + s.h() + 1;
     *   formatter->updateLayout(0, ymax);    (the CRichTextFormatter
     *                                        one — the 8dJ bool)
     *   flow = richText()->flow();
     *   QSize s2 = viewportSize(flow->m_x4, flow->m_x8);  (the CLEAN
     *                                        call — widthUsed, height
     *                                        @0x4ea614-1c)
     *   flow->initialize(s2.width());            (@0x4ea638 — the s3 =
     *                                        flow delay-slot capture
     *                                        @0x4ea62c)
     *   richText()->invalidateLayout();      (@0x4ea668)
     *   formatter->gotoParagraph(0, richText());  (@0x4ea698)
     *   formatter->updateLayout(0, ymax);    **the SAME ymax again**
     *                                        (@0x4ea6bc — s1 un-
     *                                        changed — the machine's
     *                                        two identical calls)
     *   the resize decision: w = flow->m_x4 - 1; QMAX(w, s2.w()) →
     *   resizeContents (the vtable[464] = slot 116 — the direct
     *   virtual call ≡);
     *   m_engine->m_timer60->start(0, TRUE); (@0x4ea700 — the li
     *                                        a2,1 DELAY SLOT)
     *   m_engine->m_flag120 &= ~2;           (@0x4ea710-720 — the
     *                                        li v1,-3 / and / sw) */
    const int* selfW = (const int*)this;
    if (!(selfW[14] & 4)) {            /* +56 = word 14 — the gate */
        m_engine->m_flag120 |= 2;
        return;
    }
    contentsWidth();                   /* the result UNUSED — literal */
    int ch = contentsHeight();
    QSize s = viewportSize(ch, ch);    /* the (ch, ch) quirk — literal */
    int cy = contentsY();
    CRichTextFormatter* f = m_engine->m_formatter72;
    if (f)
        delete f;                      /* ~D1 + operator delete */
    f = new CRichTextFormatter(*richText());   /* new(112) */
    m_engine->m_formatter72 = f;
    f->initParagraph(0, richText());
    int ymax = cy + s.height() + 1;
    f->updateLayout(0, ymax);
    CTextFlow* flow = richText()->flow();
    QSize s2 = viewportSize(flow->m_x4, flow->m_x8);
    flow->initialize(s2.width());
    richText()->invalidateLayout();
    f->gotoParagraph(0, richText());
    f->updateLayout(0, ymax);          /* the same ymax again */
    int w = flow->m_x4 - 1;
    if (w < s2.width())
        resizeContents(s2.width(), flow->m_x8);
    else
        resizeContents(w, flow->m_x8);
    m_engine->m_timer60->start(0, TRUE);
    m_engine->m_flag120 &= ~2;
}

void CTextEdit::setPaper(const QBrush& b)
{
    /* vendor @0x4e5854 (204 B) — FULLY DECODED (round 8bi — the
     * 8ay "[vp+8] quirk" was a DELAY-SLOT MISREAD): engine+24.
     * setBrush(Base=9, b) (@0x4e588c — the role 9 = `li a1,9`) AND
     * engine+32.setBrush(Base=9, b) (@0x4e58a8) — BOTH color groups
     * take the paper brush; THEN @0x4e58b0-0x4e58cc: **flag120 |= 8**
     * (the `ori v0,v0,8` + the delay-slot store [eng+120] — the
     * paletteChange bit-3 "custom colors" flag — THE SEMANTICS:
     * setPaper marks the colors custom so paletteChange stops
     * syncing); THEN @0x4e58d0-0x4e58e4: **viewport()->
     * setBackgroundColor(b.color())** — the viewport vtable slot 20
     * @0x52e300 (libqte _ZTV7QWidget) = QWidget::setBackgroundColor
     * (QColor const&), a1 = [s1]+8 = &QBrushData::color (QBrush =
     * {data@0} — the pointer wrapper; color() = data->color —
     * qbrush.h:61 — the same address); THEN the TAIL @0x4e58f0-
     * 0x4e5918: viewport()->update(). */
    m_engine->m_cg24.setBrush(QColorGroup::Base, b);
    m_engine->m_paper.setBrush(QColorGroup::Base, b);
    m_engine->m_flag120 |= 8;
    viewport()->setBackgroundColor(b.color());
    viewport()->update();
}

void CTextEdit::setMimeSourceFactory(QMimeSourceFactory* f)
{
    /* vendor @0x4e540c (68 B) — FULLY DECODED (round 8bi — the
     * 8ax "[vp+8] mismatch" was a DELAY-SLOT MISREAD): v0 = eng
     * (@0x4e5424); the `sw a1,8(v0)` @0x4e5434 is the viewport()
     * JALR's DELAY SLOT — it runs BEFORE the callee, with v0 still
     * = ENGINE (the viewport() result hasn't overwritten it) →
     * **[engine+8] = f** — the CORRECT mimeSourceFactory field (no
     * quirk — the same trap family as resizeEvent's oldW save and
     * setText's flow save). Then the TAIL @0x4e5438-0x4e544c:
     * viewport()->update(). The twin @0x4e5450 ([engine+0] = a1 —
     * the m_styleSheet field — + update, the same delay-slot store)
     * has NO dynsym symbol and NO callers — dead, documented not
     * reproduced. */
    m_engine->m_factory = f;
    viewport()->update();
}
/* ---- round 8dO: CTextEdit::clearSelection + viewportMouseRelease
 * Event — IMPLEMENTED (the full decodes). Vendor clearSelection
 * @0x4ea030 (852 B / 213 inst): the flag120&1 GATE (selection
 * inactive → the early return @0x4ea070-094) + **flag120 &= ~1**
 * (@0x4ea098-a0a8 — the li -2 / and / sw) + it = CRichTextIterator
 * (*richText()) @sp+104 + **it.goTo(m_anchorC108)** (@0x4ea0cc-d4 —
 * the engine+108 leg) + g1 = it.lineGeometry() (@sp+68) +
 * **it.goTo(m_anchorB96)** (@004ea0fc-4ea10c — the engine+96 leg) +
 * g2 = it.lineGeometry() (@sp+52) + **s1 = g1.height() - g2.y()**
 * (@0x4ea104 lw s1,80(sp) = g1.h; @0x4ea12c lw v0,56(sp) = g2.y;
 * @0x4ea134 subu) vs visibleHeight() (@0x4ea140 slt): **the scroll
 * path** (g1.h-g2.y < vh @0x4ea1ec): g3 = it.lineGeometry() (@sp+84)
 * + **the walk loop: while (it.position() < m_anchorC108) { if
 * (!it.right(TRUE)) break; g3 = g3.unite(it.lineGeometry()); }**
 * (@0x4ea20c-4ea2a0 — **right(TRUE)** — doFormat = 1 — unlike
 * doAutoScroll's right(FALSE); the unite @0x4ea23c-270 with the
 * [sp+264] SRET copy-back) + **updateContents(g3)** (@0x4ea2a8-b8);
 * **the else path** (>= vh): **viewport()->update()** (@0x4ea150-
 * 4ea174). THE TEARDOWN: the vendor's [sp+224] QList vtable store +
 * **the [0x644d9c] CRASH-SLOT call** (@0x4ea184-4ea190 — the 8dK
 * artifact) + QGListD2 + ~fc(@sp+112 = it.fc) — **the skeleton's
 * AUTOMATIC destructor = the intended teardown** (the artifact
 * omitted — the QChar::null/garbage-this precedent). Vendor
 * viewportMouseReleaseEvent @0x4ea384 (156 B): **ev->button() !=
 * LeftButton → return** ([ev+28] = b — **QEvent::posted@8 shifts the
 * QMouseEvent layout: t@4, posted@8, p@12, g@20, b@28, s@32** — the
 * 8dO identification; LeftButton = 0x0001 qnamespace.h:75) +
 * **m_timer64->stop()** (@0x4ea3c4-3d0 — the autoscroll stop on
 * release) + **the flag120 bit-2 gate**: bit 2 set → **flag120 &=
 * ~4** + return (the suppressor CONSUMED — the setter: viewportMouse
 * Press @0x4ec254 `ori v1,v1,0x4` — press→release PRESERVES the
 * selection); bit 2 clear → **the clearSelection() TAIL** (@0x4ea418
 * jr t9). ---- */

/* ---- round 8dP: CTextEdit::viewportMousePressEvent — IMPLEMENTED
 * (**the full decode**). Vendor @0x4ec100 (808 B / 202 inst):
 *   1. **the LeftButton gate** (@0x4ec12c-158): [ev+28] = b != 1 →
 *      return (the 8dO QMouseEvent layout).
 *   2. **THE CACHE POINT STORE** (@0x4ec160-4ec1ac): **contentsX()
 *      — the result DISCARDED** (@0x4ec168 — v0 overwritten by the
 *      contentsY call @0x4ec180 — **the doSelection formula bug,
 *      CONSISTENT**: x = contentsY() + p.x(), y = contentsY() +
 *      p.y() — the pos() legs [ev+12]/[ev+16] = p.x()/p.y() — the
 *      8dO layout: p@12) → **[engine+76] = x, [engine+80] = y — the
 *      m_cachePt76 QPoint** (the 8dP conversion).
 *   3. it = CRichTextIterator(*richText()) @sp+48 + **it.goTo
 *      (&m_cachePt76)** — **the QPoint form** (the slot -31544
 *      @0x4ec1d0 ≡ doSelection's it2.goTo(&cache76)) → **s1 = the
 *      within result**.
 *   4. **THE flag120&1 BRANCH** (@0x4ec1e8-f4): **ACTIVE (bit 0
 *      set)** → @0x4ec2e8: pos = it.position() (@sp+36) + **operator
 *      >= (pos, m_anchorB96)** (@0x4ec304-310 — the engine+96 leg) +
 *      if false → the clearSelection path; if true: pos2 =
 *      it.position() (@sp+24 — **the SECOND position call** —
 *      literal) + **operator< (pos2, m_anchorC108)** (@0x4ec33c-348
 *      — the engine+108 leg) + if false → the clear path; if true:
 *      **if (within) → the selection PRESERVED** (@0x4ec358 bnez s1
 *      → the teardown @0x4ec274 + return — **no clearSelection, no
 *      flag write**); else → the clear path. **INACTIVE** → the
 *      clear path.
 *   5. **THE CLEAR PATH** (@0x4ec1fc): **clearSelection()** +
 *      pos = it.position() (@sp+208 — **AFTER** the clear) +
 *      **A ← pos** (@0x4ec238-240 — [84]/[88]/[92]) + **flag120 |= 4
 *      ** (@0x4ec254 — **the 8dO bit-2 suppressor SETTER** — press→
 *      release PRESERVES the selection) + **C ← A** (@0x4ec25c-264 —
 *      [108]/[112]/[116]) + **B ← A** (@0x4ec268-270 — [96]/[100]/
 *      [104]) — **all three anchors ← the press position**.
 *   6. THE TEARDOWN (@0x4ec274-4ec2c0): the [sp+168] QList vtable
 *      store + **the [0x644d9c] CRASH-SLOT call** (the 8dK artifact)
 *      + QGListD2 + ~fc(@sp+56 = it.fc) — **the skeleton's AUTOMATIC
 *      destructor = the intended teardown** (the artifact omitted —
 *      the precedent). ---- */

void CTextEdit::viewportMousePressEvent(QMouseEvent* ev)
{
    if (ev->button() != Qt::LeftButton)
        return;
    contentsX();                   /* the result UNUSED — literal (the
                                    * doSelection formula bug) */
    int cy = contentsY();
    m_engine->m_cachePt76 = QPoint(cy + ev->pos().x(),
                                   cy + ev->pos().y());
    CRichTextIterator it(*richText());
    bool within = it.goTo(m_engine->m_cachePt76);
    bool preserve = FALSE;
    if (m_engine->m_flag120 & 1) {
        CQtTriple pos = it.position();
        if (pos >= m_engine->m_anchorB96) {
            CQtTriple pos2 = it.position();   /* the second call — literal */
            if (pos2 < m_engine->m_anchorC108)
                preserve = within;
        }
    }
    if (preserve)
        return;                    /* the selection PRESERVED */
    clearSelection();
    CQtTriple pos = it.position();
    m_engine->m_anchorA84 = pos;
    m_engine->m_anchorB96 = m_engine->m_anchorA84;
    m_engine->m_anchorC108 = m_engine->m_anchorA84;
    m_engine->m_flag120 |= 4;      /* the 8dO suppressor SETTER */
}

/* ---- round 8dU: clipboardChanged — the OUT-OF-LINE empty (the
 * vendor's 8 B `jr ra; nop` @0x4e5390 — the T symbol match; the
 * skeleton's former inline {} emitted none). ---- */

void CTextEdit::clipboardChanged()
{
}

/* ---- round 8dV: CTextEdit::drawContentsOffset — IMPLEMENTED
 * (**THE 8dU BLUEPRINT REALIZED** — the DRAW entry, vtable slot
 * [130]). The o32 arg convention (the 8dU empirical find): the first
 * stack arg at [entry_sp+16] → cx/cy/cw/ch = the 4 stack args —
 * passed through to drawLine/drawFloatingItems VERBATIM. THE
 * [sp+228] = fmt.m_yQuery84 via the frame offset (the formatter
 * @sp+144 — 144+84 = 228 — the compiler's direct-member shortcut —
 * the skeleton reads fmt.m_yQuery84 — identical semantics).
 * THE PREP deviations (documented): (1) the machine's prep paper()
 * call — **the result DISCARDED** (the 4th discarded-call artifact —
 * the skeleton omits the call — no observable effect); (2) the TWO
 * QColor copies of m_color48 (copy1 @sp+60 — the intermediate;
 * copy2 @sp+100 = **linkColor**) — the skeleton's single assignment
 * ≡; (3) **the paper slot [sp+96] = the copy-ctor#1's v0 =
 * m_color48.pix** (libqte's QColor copy-ctor returns src.pix in v0 —
 * verified: the tail `lw v1,4(s0); sw v0,0(s1); sw v1,4(s1); jr ra` —
 * v0 = [s0+0] = src.pix) — **the pix field is LAZY (0 until pixel()
 * is called — qcolor.cpp doc) → 0 in practice → the skeleton's
 * paper = 0 ≡ (the erase() null-check path identical — documented**;
 * the skeleton's CTextOptions default ctor leaves paper = 0 ✓);
 * (4) the selstart/selend UNINITIALIZED when flag120&1 clear (the
 * machine's stack garbage — the skeleton's C++ default: the members
 * uninitialized ≡ — the inSelection garbage-read equivalence
 * documented); (5) the **QFontMetrics dead construction** (built
 * @sp+68, &fm @sp+260, NEVER read in the loop — only the ~QFontMetrics
 * teardowns — kept literal: the skeleton constructs it (the import
 * call survives) + (void)fm). THE GATES: the paragraph exit (cy+ch <
 * fmt.m_yQuery84 — the clip bottom above the line y); the paragraph
 * draw gate (cy < fmt.m_yQuery84 + cur->m_height100); **THE LINE
 * GATE ANOMALY: (cy < geom.height()) && (geom.y() < cy+ch)** — gate
 * 1 = (cy < m_x48) — NOT (cy < geom.y()+geom.h()) — LITERAL. THE
 * EXIT: selstart ← selend + flow->drawFloatingItems + setClipRegion +
 * **the background: paper().pixmap() (the machine's [[brush+0]+16] =
 * QBrushData.pixmap@16 — qbrush.h — the skeleton's paper().pixmap()
 * accessor ≡ — the machine's paper() tail-returns &QBrush (the
 * by-value/reference mismatch — the skeleton's by-value QBrush +
 * .pixmap() ≡) → drawTiledPixmap(0,0,vw,vh,pixmap,ox,oy) else
 * fillRect(0,0,vw,vh,paper())** + setClipping(FALSE). THE TEARDOWNS:
 * the automatic dtors (fmt/clip/fm — the machine's manual ~formatter/
 * ~QRegion/~QFontMetrics ≡). ---- */

void CTextEdit::drawContentsOffset(QPainter* p, int ox, int oy,
                                   int cx, int cy, int cw, int ch)
{
    /* THE ENTRY/SYNC (the 8dN block — flag120 bit 3 = the manual-
     * paper protection) */
    if (!(m_engine->m_flag120 & 8)) {
        if (!(m_engine->m_cg24 == m_engine->m_paper)) {
            m_engine->m_cg24 = colorGroup();
            m_engine->m_paper = m_engine->m_cg24;
        }
    }
    /* THE PREP — the CTextOptions @sp+96 (the paper = 0 deviation
     * documented above) */
    CTextOptions options;
    options.linkColor = m_engine->m_color48;
    options.linkUnderline = m_engine->m_flag56;
    options.offsetx = ox;
    options.offsety = oy;
    if (m_engine->m_flag120 & 1) {
        options.selstart = m_engine->m_anchorB96;
        options.selend = m_engine->m_anchorC108;
    }
    QRegion clip(cx-ox, cy-oy, cw, ch);   /* RegionType Rectangle = 0 */
    CRichTextFormatter fmt(*richText());
    CTextParagraph* par = richText()->getParBefore(cy);
    fmt.gotoParagraph(p, par);
    QFontMetrics fm = p->fontMetrics();   /* the dead construction — literal */
    (void)fm;
    /* THE PARAGRAPH LOOP (s0 = fmt.m_rt0 — the [sp+144] reload ≡) */
    CTextParagraph* s0 = fmt.m_rt0;
    while (s0) {
        if (cy + ch < fmt.m_yQuery84)     /* the exit gate ([sp+228]) */
            break;
        if (s0->m_flag104)
            fmt.updateLayout(p, cy + ch);
        fmt.gotoParagraph(p, s0);
        CTextParagraph* cur = fmt.m_rt0;  /* the 4ec98c reload */
        if (cy < fmt.m_yQuery84 + cur->m_height100) {
            /* THE LINE LOOP */
            for (;;) {
                fmt.makeLineLayout(p);
                QRect geom = fmt.lineGeometry();
                if (cy < geom.height() && geom.y() < cy + ch) {
                    /* gate 1 = (cy < geom.height()) — THE ANOMALY —
                     * LITERAL */
                    fmt.drawLine(p, ox, oy, cx, cy, cw, ch, clip,
                                 paperColorGroup(), options);
                }
                if (!fmt.gotoNextLine(p))
                    break;                /* → the next paragraph */
            }
        }
        s0 = s0->nextInDocument();
        if (!s0)
            break;
        if (cy + ch < fmt.m_yQuery84)     /* the second gate */
            break;
    }
    /* THE EXIT */
    options.selstart = options.selend;    /* the 4eca78 field copy */
    CTextFlow* flow = richText()->flow();
    flow->drawFloatingItems(p, ox, oy, cx, cy, cw, ch, clip,
                            paperColorGroup(), options);
    p->setClipRegion(clip);
    const QBrush brushVal = paper();      /* the machine's &QBrush tail
                                           * — the by-value ≡ */
    if (brushVal.pixmap())
        p->drawTiledPixmap(0, 0, visibleWidth(), visibleHeight(),
                           *brushVal.pixmap(), ox, oy);
    else
        p->fillRect(0, 0, visibleWidth(), visibleHeight(), brushVal);
    p->setClipping(FALSE);
    /* the teardowns: fmt/clip/fm — automatic (the machine's manual
     * ~CRichTextFormatter/~QRegion/~QFontMetrics ≡) */
}

/* ---- round 8dQ: CTextEdit::keyPressEvent — IMPLEMENTED (**the full
 * decode**) + copy() — the STUB (the 820 B decode pending).
 * Vendor keyPressEvent @0x4ebecc (564 B / 141 inst): key = [ev+16]
 * (the QKeyEvent **k@16 ushort** — the 8dQ layout: QEvent {vptr@0,
 * t@4, posted@8} + **txt@12 (QString), k@16, s@18, a@20**, the
 * bitfields/c — qevent.h QKeyEvent + the machine's lhu [ev+16] +
 * the lhu [ev+18] & 0x10 = **s & ControlButton** legs). THE DISPATCH
 * (the machine's branch order — behaviorally a switch, no overlaps):
 *   Key_Up (0x1013)      → scrollBy(0, -10)      (@0x4ebf98)
 *   key < 0x1014:
 *     Key_Home (0x1010)  → **setContentsPos(0, 0)** (@0x4ec04c —
 *                          **vtable slot 117 = QScrollView::
 *                          setContentsPos(int,int)** — the 0x643b54
 *                          reloc verified; the a2 = 0 via the 4ebf64
 *                          delay `move a2,zero`)
 *     key < 0x1011:
 *       'C' (67) + (s & ControlButton) → **copy()** (@0x4ebff4 — the
 *                          TAIL jr t9); 'C' WITHOUT Ctrl → the BARE
 *                          return (@0x4ebf48 — **no state clear**);
 *       other → the fallthrough
 *     Key_End (0x1011)   → **contentsHeight() DISCARDED** +
 *                          **setContentsPos(0, visibleHeight() -
 *                          visibleHeight()) ≡ (0,0)** (@0x4ec098-
 *                          4ec0dc — **THE DEAD SUBTRACTION — the
 *                          machine's s0 = v0 = visibleHeight then
 *                          subu a2,s0,v0 = 0 — the vendor bug** —
 *                          the contentsHeight result is lost @0x4ec0a8)
 *     Key_Left (0x1012)  → scrollBy(-10, 0)      (@0x4ebf8c — the
 *                          a1 = -10 via the 4ebf94 delay, a2 = 0 via
 *                          the 4ebf64 delay)
 *     other → the fallthrough
 *   Key_Prior (0x1016)   → scrollBy(0, -visibleHeight()) (@0x4ec010
 *                          — the negu a2,v0 @0x4ec03c — Page Up)
 *   key >= 0x1017:
 *     (the dead beq key,0 @0x4ebfbc — never taken)
 *     **Key_F16 (0x103F)** → **copy()** (@0x4ebfc4-4ebfd0 → 4ebff4 —
 *                          qnamespace.h:283 Key_F16 = 0x103f)
 *     other → the fallthrough
 *   Key_Right (0x1014)   → scrollBy(10, 0)       (@0x4ec0e0 — the
 *                          a1 = 10 li + the a2 = 0 delay)
 *   Key_Down (0x1015)    → scrollBy(0, 10)       (@0x4ec0f0)
 *   **Key_Next/PageDown (0x1017) — NOT HANDLED** (falls to the
 *   fallthrough — **the quirk**: the >= 0x1017 branch only checks
 *   0x103F)
 *   THE FALLTHROUGH (@0x4ebf38): **the raw [ev+20] &= ~0x100 write**
 *   (the lw/li -257/and/sw — the QKeyEvent state region — the
 *   accpt/ignore() intent vs the padding no-op — **layout-dependent**
 *   (gcc 4.1.2 may place the bitfields at @24) — the raw write is
 *   machine-byte-faithful; documented) + return. ---- */

void CTextEdit::keyPressEvent(QKeyEvent* ev)
{
    int key = ev->key();
    if (key == Qt::Key_Up) {
        scrollBy(0, -10);
        return;
    }
    if (key < 0x1014) {
        if (key == Qt::Key_Home) {
            setContentsPos(0, 0);
            return;
        }
        if (key < 0x1011) {
            if (key == 'C') {
                if (ev->state() & Qt::ControlButton)
                    copy();
                return;             /* the bare return — no state clear */
            }
        } else if (key == Qt::Key_End) {
            contentsHeight();       /* DISCARDED — literal (the vendor bug) */
            int vh = visibleHeight();
            setContentsPos(0, vh - vh);   /* ≡ (0,0) — the dead subtraction */
            return;
        } else if (key == Qt::Key_Left) {
            scrollBy(-10, 0);
            return;
        }
        /* key < 0x1010 (other than 'C') → the fallthrough */
    } else if (key == Qt::Key_Prior) {
        scrollBy(0, -visibleHeight());
        return;
    } else if (key >= 0x1017) {
        if (key == 0x103F) {        /* Key_F16 — qnamespace.h:283 */
            copy();
            return;
        }
        /* else → the fallthrough — **PageDown (0x1017) NOT handled** */
    } else if (key == Qt::Key_Right) {
        scrollBy(10, 0);
        return;
    } else if (key == Qt::Key_Down) {
        scrollBy(0, 10);
        return;
    } else {
        return;                     /* the unreachable middle keys */
    }
    /* THE FALLTHROUGH — the raw [ev+20] &= ~0x100 (machine-byte-
     * faithful — the accpt/ignore intent vs padding — documented) */
    *(int*)((char*)ev + 20) &= ~0x100;
}

/* ---- round 8dR: CTextEdit::selectedText + copy — IMPLEMENTED
 * (**the full decodes**). Vendor selectedText @0x4eb2d8 (const —
 * a0 = the SRET return buffer (s7), a1 = this (s2)):
 *   1. **the flag120&1 GATE** (@0x4eb310-324): selection inactive →
 *      return the empty QString (the static-empty copy ctor
 *      @0x4eb32c-340).
 *   2. it = CRichTextIterator(*richText()) @sp+112 (@0x4eb370-394) +
 *      **it.goTo(m_anchorB96)** (@0x4eb39c-3ac).
 *   3. **THE B==C SAME-ELEMENT SPECIAL CASE** (@0x4eb3b8-3c4 →
 *      @0x4eb840-88c): if (B.a == C.a && B.b == C.b) → **return
 *      it.text().mid(B.c, C.c - B.c)** — the direct substring
 *      (the SRET write @0x4eb88c) + the teardown.
 *   4. THE GENERAL WALK: result @sp+40 = the empty init (the
 *      shared-null data ref++ @0x4eb3cc-3f4 ≡ QString()) +
 *      **mid = it.text().mid(B.c)** (@0x4eb400-428 — from B.c =
 *      the currentoffset to the element end; the temp teardown) +
 *      acc = 0 (@0x4eb46c — the 80-cap accumulator). THE LOOP:
 *      while (it.position() < m_anchorC108) (@0x4eb474-4a0):
 *        - mid.len == 0 → the advance (@0x4eb4b8 → 4eb528)
 *        - **mid.len + acc >= 80 → THE CAP** (@0x4eb4bc-c4 →
 *          @0x4eb6c8): **wsm = it.m_fc8.m_rt0->m_item76->
 *          whiteSpaceMode()** — the CURRENT PARAGRAPH's style
 *          ([sp+120] = fc.m_rt0 = the paragraph — the 8dR
 *          re-read; whiteSpaceMode on paragraph->m_item76 —
 *          **WhiteSpaceNormal (0)** → result += '\n' + acc = 0
 *          (@0x4eb730-74c); else nothing (@0x4eb6e4-ec));
 *        - **THE 2-BYTE APPEND SCAN** (@0x4eb4cc-4dc → @0x4eb6f4-
 *          720 — EVERY append): v0 = mid.d->unicode + 1 — reads
 *          [v0] = **u0.high** and [v0+1] = **u1.low** (the
 *          QStringData layout: unicode@4 — qstring.h:337-352 —
 *          {ref@0, unicode@4, ascii@8, len@12, maxl/dirty@16}):
 *          if (u1.low == '\n'): u0.high != 0 → the append (acc
 *          unchanged); u0.high == 0 → **acc = 0** + the append —
 *          ALL paths append mid; the scan only resets the cap
 *          accumulator. **The len==1 over-read** (the machine
 *          reads unicode+2 unconditionally when len != 0 — the
 *          guard (len >= 2) = the intended semantics — the
 *          QChar::null precedent) + the DEAD len==0 leg (@0x4eb4e0
 *          — the [GOT 64743c] = &QChar::null unresolved slot —
 *          the latent bug — never taken (len != 0 guaranteed).
 *        - result += mid (@0x4eb500-510) + acc += mid.len
 *          (@0x4eb514-524).
 *      THE ADVANCE (@0x4eb528): posA = it.position().m_a (@sp+84) +
 *      **if (!it.right(FALSE)) → the exit** (@0x4eb540-554) +
 *      pos2 = it.position() (@sp+72) + **if (posA != pos2.m_a) —
 *      the PARAGRAPH CHANGE — result += '\n' (@0x4eb57c-588 —
 *      operator+=(char)) + acc = 0** (@0x4eb590) +
 *      **mid = it.text()** (@0x4eb594-5bc — the re-fetch via @sp+28
 *      + operator= + the old-temp teardown) + **THE C-REACHED
 *      CHECK** (@0x4eb604-664): pos3 = it.position(); if (pos3.m_a
 *      == C.m_a && pos3.m_b == C.m_b) → **mid = mid.left(C.m_c)**
 *      (the endpoint truncation @0x4eb650-464 — the machine's
 *      double position call — one suffices (position() is pure
 *      between the calls — documented)).
 *   5. THE EXIT (@0x4eb750): **return result** (the SRET copy
 *      @0x4eb750-75c) + the mid/result teardowns + **the iterator
 *      teardown** ([sp+232] QList vtable + **the [0x644d9c]
 *      CRASH-SLOT** (@0x4eb7f4) + QGListD2 + ~fc(@sp+120) — the
 *      8dK artifact — **the skeleton's AUTOMATIC dtor = the
 *      intended teardown**).
 * Vendor copy @0x4ebb98 (820 B): **selected = selectedText()**
 * (the SRET @sp+36) + **pattern = QString(QChar(0x00A0))** —
 * **NBSP** (@0x4ebbd4-4ebec — the li -96 / sb 25 / sb zero 24 /
 * the by-REFERENCE QChar passing — **gcc 4.1.2 emits the IDENTICAL
 * pattern** (verified: the qctest compile) + libqte's ctor
 * dereferences a1 (lbu 0(s1)/1(s1) — the by-ref convention —
 * consistent) + @sp+32) + **QRegExp rx(pattern, 1, 0)**
 * (@0x4ebc00-4e c10 — caseSensitive=1, unicode=0 — @sp+40) +
 * **replacement = QString(" ")** (@0x4ebc60-78 — str@5d0710 = ' ')
 * + **selected.replace(rx, replacement)** (@0x4ebc80-94 — the
 * NBSP→space conversion for the clipboard!) +
 * **QApplication::clipboard()->setText(selected)** (@0x4ebce4-
 * 4ebd08) + the rx/QString teardowns (automatic in the skeleton). ---- */

/* ---- round 8dT: CTextEdit::selectAll — IMPLEMENTED (**the full
 * decode — trivially small**: 95 inst, the 0x4ea794..0x4ea90c extent
 * — the 0x4ea9b0+ locals are a different function). Vendor:
 *   it = CRichTextIterator(*richText())        (@sp+24 — @0x4ea7bc-7e0)
 *   pos = it.position()                        (@sp+184 — @0x4ea7ec-7fc)
 *   **m_anchorB96 ← pos** ([96]/[100]/[104] ← a/b/c — @0x4ea800-818 —
 *      the COMPLETE B write — the doc START: the fresh iterator's
 *      ctor gotoParagraph(0, &doc) positions at the start)
 *   **while (it.right(FALSE)) { }**            (@0x4ea81c-834 — the
 *      doFormat=FALSE walk to the DOCUMENT END — the bnez loop)
 *   pos = it.position()                        (the FINAL position —
 *      @0x4ea838-844 — the same @sp+184 buffer)
 *   **m_anchorC108 ← pos** ([108]/[112]/[116] — @0x4ea848-860 — the
 *      COMPLETE C write — the doc END)
 *   **viewport()->update()**                   (@0x4ea864-888)
 *   **flag120 |= 1**                           (@0x4ea890-4ea8a4 —
 *      the selection-active bit — the same bit doSelection sets)
 *   THE TEARDOWN (@0x4ea8a8-4ea8ec): the [sp+144] (= it+120 = the
 *   stack member) QList vtable + **the [0x644d9c] CRASH-SLOT** +
 *   QGListD2 + ~fc(@sp+32 = it+8) — **the automatic dtor = the
 *   intended teardown** (the precedent).
 * **NOTE: anchor A UNTOUCHED** (the stale value survives — literal) —
 * after selectAll: B = start, C = end, A = stale → selectedText's
 * general walk runs B→C = the whole document ✓. ---- */

void CTextEdit::selectAll()
{
    CRichTextIterator it(*richText());
    m_engine->m_anchorB96 = it.position();   /* the doc START */
    while (it.right(FALSE)) { }              /* the walk to the END */
    m_engine->m_anchorC108 = it.position();  /* the doc END */
    viewport()->update();
    m_engine->m_flag120 |= 1;                /* the selection-active bit */
}

QString CTextEdit::selectedText() const
{
    if (!(m_engine->m_flag120 & 1))
        return QString();                     /* the inactive gate */
    CRichTextIterator it(*richText());
    it.goTo(m_engine->m_anchorB96);
    if (m_engine->m_anchorB96.m_a == m_engine->m_anchorC108.m_a
        && m_engine->m_anchorB96.m_b == m_engine->m_anchorC108.m_b) {
        /* the same-element special case — the direct substring */
        QString t = it.text();
        return t.mid(m_engine->m_anchorB96.m_c,
                     m_engine->m_anchorC108.m_c - m_engine->m_anchorB96.m_c);
    }
    QString result;                           /* the empty init */
    QString mid = it.text().mid(m_engine->m_anchorB96.m_c);
    int acc = 0;                              /* the 80-cap accumulator */
    for (;;) {
        if (!(it.position() < m_engine->m_anchorC108))
            break;                            /* the exit */
        if (mid.length() != 0) {
            if (mid.length() + acc >= 80) {
                /* THE CAP — the paragraph style's whiteSpaceMode */
                if (it.m_fc8.m_rt0->m_item76->whiteSpaceMode() == 0) {
                    result += '\n';
                    acc = 0;
                }
            }
            /* THE 2-BYTE APPEND SCAN (the u0.high / u1.low check —
             * the len>=2 guard = the intended semantics) */
            if (mid.length() >= 2) {
                ushort u0 = mid[0].unicode();
                ushort u1 = mid[1].unicode();
                if ((u0 >> 8) == 0 && (u1 & 0xff) == 10)
                    acc = 0;
            }
            result += mid;
            acc += mid.length();
        }
        /* THE ADVANCE */
        CQtTriple posA = it.position();
        if (!it.right(FALSE))
            break;                            /* the exit */
        CQtTriple pos2 = it.position();
        if (posA.m_a != pos2.m_a) {           /* the paragraph change */
            result += '\n';
            acc = 0;
        }
        mid = it.text();
        CQtTriple pos3 = it.position();
        if (pos3.m_a == m_engine->m_anchorC108.m_a
            && pos3.m_b == m_engine->m_anchorC108.m_b)
            mid = mid.left(m_engine->m_anchorC108.m_c);   /* the truncation */
    }
    return result;
}

void CTextEdit::copy()
{
    QString selected = selectedText();
    QString pattern = QString(QChar(0x00A0));  /* NBSP — the by-ref
                                                * QChar passing ≡ the
                                                * machine (gcc 4.1.2
                                                * verified) */
    QRegExp rx(pattern, TRUE, FALSE);          /* caseSensitive=1, unicode=0 */
    selected.replace(rx, QString(" "));        /* the NBSP→space */
    QApplication::clipboard()->setText(selected);
}

void CTextEdit::clearSelection()
{
    if (!(m_engine->m_flag120 & 1))
        return;                         /* the selection inactive */
    m_engine->m_flag120 &= ~1;          /* the selection-active bit off */
    CRichTextIterator it(*richText());
    it.goTo(m_engine->m_anchorC108);
    QRect g1 = it.lineGeometry();
    it.goTo(m_engine->m_anchorB96);
    QRect g2 = it.lineGeometry();
    if (g1.height() - g2.y() < visibleHeight()) {
        QRect g3 = it.lineGeometry();   /* it sits at anchor B */
        while (it.position() < m_engine->m_anchorC108) {
            if (!it.right(TRUE))
                break;
            g3 = g3.unite(it.lineGeometry());
        }
        updateContents(g3);
    } else {
        viewport()->update();
    }
    /* it's destructor: automatic (the vendor's [0x644d9c] teardown
     * artifact omitted — the intended ~QList/~fc semantics). */
}

void CTextEdit::viewportMouseReleaseEvent(QMouseEvent* ev)
{
    if (ev->button() != Qt::LeftButton)
        return;                         /* [ev+28] = b — the +28 layout */
    m_engine->m_timer64->stop();        /* the autoscroll stop */
    if (m_engine->m_flag120 & 4) {
        m_engine->m_flag120 &= ~4;      /* the press-suppressor consumed */
        return;                         /* — the selection PRESERVED */
    }
    clearSelection();                   /* the tail (jr t9) */
}

/* ---- round 8dK: CTextEdit::doSelection — **THE FULL STRUCTURAL
 * DECODE (investigation round — the implementation PENDING)**.
 * Vendor @0x4e97f8 (1852 B / 463 inst, _ZN9CTextEdit11doSelection
 * ERK6QPoint — the ONLY caller: doAutoScroll @0x4e9fec; no direct
 * calls). THE ALGORITHM (the machine, block by block):
 *
 *   1. PROLOGUE (@0x4e9830-4e9880): contentsX() — **result DISCARDED**
 *      (the vendor artifact — the second call); x = contentsY() +
 *      point.x(); y = contentsY() + point.y() — **THE FORMULA BUG**
 *      (BOTH use contentsY — the contentsX result is never used —
 *      transcribe-literal target for the future impl). The cache
 *      check: if (x == [eng+76] && y == [eng+80]) — **the m_cacheX76/
 *      m_cacheY80 pair (the 8dK identification)** — the same-point
 *      path (step 5).
 *   2. THE ITERATOR SETUP (@0x4e9884-4e98d8): it1 = CRichTextIterator
 *      (*richText()) — the STACK local @sp+184 (the 8dI layout:
 *      doc@184, fc@192, stack@304, dirty@328); it1.goTo(QPoint(x,y)
 *      @sp+24); **flag120 |= 1** (bit 0 — the selection-active flag —
 *      @0x4e98cc-d8).
 *   3. THE ANCHOR GATES (@0x4e98dc-4e9a24): pos = it1.position()
 *      (SRET @sp+104); **if (pos != m_anchorB96) { pos2 =
 *      position(); if (pos2 == m_anchorC108) → the teardown+edge-
 *      timer path (step 6); if (!(pos3 < m_anchorA84)) → 4e9d84;
 *      m_anchorB96 = pos3; m_anchorC108 = m_anchorA84 (the C ← A
 *      copy) → the walk section (step 4) } — the three CQtTriple
 *      anchors (the 8dK m_anchorA84/B96/C108 identification — the
 *      operator!=/< gates @0x4e98f8/4e9a10/4e9a48 with the a1 =
 *      engine+96/+108/+84 addiu legs). The 4e9d84 variant (pos >=
 *      A): **m_anchorB96 = m_anchorA84 (the rotation) + position()
 *      again → b 4e9aac (the walk section)**.
 *   4. THE WALK SECTION (@0x4e9aac-4e9ce0): it2 = CRichTextIterator
 *      (*richText()) — @sp+344 (fc@352, stack@464); **it2.goTo
 *      (&m_cacheX76) — the CACHED point as the QPoint** (@0x4e9ae4 —
 *      the anchor-point iterator); accum (QRect @sp+164) =
 *      it2.lineGeometry(); accum = accum.unite(it1.lineGeometry());
 *      **loop 1**: while (it1.position() < it2.position()) { if
 *      (!it1.right(FALSE)) break-to-check; accum = accum.
 *      unite(it1.lineGeometry()); } — **loop 2**: while (it2.
 *      position() < it1.position()) { if (!it2.right(FALSE)) → tail;
 *      accum = accum.unite(it2.lineGeometry()); } — **the bidirectional
 *      selection-span walk** (the two iterators converge; the united
 *      line geometries = the selection rect). THE TAIL:
 *      m_cacheY80 = y; m_cacheX76 = x (@0x4e9cec-f0); **repaintContents
 *      (accum, FALSE)** (@0x4e9cf8-4e9d04 — the a2 = zero delay).
 *   5. THE SAME-POINT PATH (@0x4e996c-4e99d4): if (point.y < 0 ||
 *      visibleHeight() < point.y) → **m_timer64->start(100)** (the
 *      autoscroll edge timer — @0x4e9994-4e99a4 — the a1 = 100 li +
 *      the a2 = zero delay); else → 4e9d64: **m_timer64->stop()**
 *      (@0x4e9d64-4e9d74) → the epilogue return.
 *   6. THE TEARDOWN BLOCKS (@0x4e9914-4e9960 + @0x4e9d0c-4e9d5c):
 *      ~it1/~it2 inlined — **[stack] = _ZTV5QListIN17CRichText
 *      Iterator4ItemEE+8 + the call [gp-slot 0x644d9c] + QGListD2 +
 *      ~CRichTextFormatter(&fc)** — [AUDIT 2026-12-18: SUPERSEDED —
 *      0x644d9c is a loader-bound global .got entry = QGList::clear(),
 *      i.e. the inlined ~QList<T>() { clear(); } — NO crash; our
 *      automatic ~QList does the same.] **THE (former) ANOMALY: the 0x644d9c slot
 *      = 0 in the file with NO .rel.dyn entry (verified: the raw
 *      .rel.dyn scan — 6040 entries — none at 0x644d9c/0x644da8) →
 *      the jalr jumps to 0 = CRASH — the same unresolved slot appears
 *      in QList<QObject>::D0 @0x460014 (D0 never runs — no heap
 *      QList<QObject> deletes — the dead-code escape) — **the vendor
 *      binary's own latent crash — NOT reproducible**; the walk path
 *      (step 4's tail) ALSO passes through both teardowns → the
 *      vendor's completed doSelection would crash → **the walk path
 *      is evidently never reached in the field** (doAutoScroll's
 *      garbage-this input — the 8dJ anomaly — makes the positions
 *      unpredictable; the anchor gates likely divert to step 5/6).
 *   7. THE s1-CLOBBER QUIRK: the edge-timer check (4e996c) uses s1 —
 *      point.y on the early-teardown paths, but **the it2 POINTER
 *      (sp+344) on the walk path** (s1 = it2 since @0x4e9ac0) →
 *      (visibleHeight < sp+344) always true → **the walk path always
 *      re-arms timer64->start(100)** (the register-reuse quirk —
 *      documented, NOT "fixed").
 *
 * **WHY THE STUB (the investigation-round decision)**: the crash slot
 * (not reproducible), the formula bug + the discarded contentsX
 * (literal-transcribe targets), the s1-clobber quirk, the two walk
 * variants + the three-anchor rotation (the exact A/B/C semantics
 * still fuzzy — the 4e9d84 rotation path's C handling unread in
 * full), and the DEAD-in-gate status (the only caller doAutoScroll
 * is timer-driven; the gate never fires timers) — per the project
 * doctrine ("comment-only investigation rounds acceptable when a
 * function is too tangled to implement safely"), the implementation
 * is DEFERRED. The 8dJ/8dK identifications (m_cacheX76/Y80 +
 * m_anchorA84/B96/C108 + flag120 bit 0) are the durable value. ---- */

/* ROUND 8dS — IMPLEMENTED (the 8dK decode realized). The deviations
 * per the precedent: (1) the formula bug LITERAL (x = contentsY() +
 * point.x() — the discarded contentsX() as a bare statement); (2) the
 * iterator teardowns = the AUTOMATIC destructors (the vendor's
 * [0x644d9c] crash-slot artifact — the 8dK finding — omitted; the
 * machine's teardown ORDER (it2 → it1 → edge) vs the skeleton's
 * (it2 dtor → edge → it1 dtor) — order-irrelevant: the destructors
 * touch no timer/flag state); (3) the s1-CLOBBER quirk LITERAL: the
 * walk path's edge check uses the it2 POINTER on the machine →
 * (visibleHeight < sp+344) always true → **the walk path ALWAYS
 * timer64->start(100)** — transcribed as the unconditional start
 * (deterministic machine behavior — NOT "fixed"; the early paths
 * (same-point + pos==B/C) use point.y per the machine); (4) the
 * machine's FOUR position() calls in the gates — position() is PURE
 * between them (no iterator mutation) → ONE call ≡ (documented);
 * (5) the 4e9d84 path's C.b: the machine writes C.a/C.c but NOT C.b
 * (the stale value survives — LITERAL member-wise writes). */
void CTextEdit::doSelection(const QPoint& point)
{
    contentsX();                   /* the result UNUSED — literal */
    int x = contentsY() + point.x();   /* THE FORMULA BUG — literal */
    int y = contentsY() + point.y();
    if (x == m_engine->m_cachePt76.x() && y == m_engine->m_cachePt76.y()) {
        /* the SAME-POINT path — the edge check with point.y */
        if (point.y() < 0 || visibleHeight() < point.y())
            m_engine->m_timer64->start(100);
        else
            m_engine->m_timer64->stop();
        return;
    }
    CRichTextIterator it1(*richText());
    it1.goTo(QPoint(x, y));
    m_engine->m_flag120 |= 1;      /* the selection-active bit */
    CQtTriple pos = it1.position();   /* the machine's 4 calls — pure — one */
    if (pos != m_engine->m_anchorB96 && pos != m_engine->m_anchorC108) {
        if (pos < m_engine->m_anchorA84) {
            m_engine->m_anchorB96 = pos;
            m_engine->m_anchorC108 = m_engine->m_anchorA84;
        } else {
            /* the 4e9d84 rotation: B ← A; C.a ← pos.a; C.c ← pos.c —
             * C.b STALE (the machine's literal member writes) */
            m_engine->m_anchorB96 = m_engine->m_anchorA84;
            CQtTriple pos2 = it1.position();
            m_engine->m_anchorC108.m_a = pos2.m_a;
            m_engine->m_anchorC108.m_c = pos2.m_c;
        }
        /* THE WALK SECTION */
        CRichTextIterator it2(*richText());
        it2.goTo(m_engine->m_cachePt76);   /* the OLD cache point */
        QRect accum = it2.lineGeometry();
        accum = accum.unite(it1.lineGeometry());
        for (;;) {   /* loop 1 — it1 advances toward it2 */
            if (!(it1.position() < it2.position()))
                break;                    /* → loop 2 */
            if (!it1.right(FALSE))
                break;                    /* → loop 2 (the 4e9c20 leg) */
            accum = accum.unite(it1.lineGeometry());
        }
        for (;;) {   /* loop 2 — it2 advances toward it1 */
            if (!(it2.position() < it1.position()))
                break;                    /* → the tail */
            if (!it2.right(FALSE))
                break;                    /* → the tail (4e9ce0) */
            accum = accum.unite(it2.lineGeometry());
        }
        /* THE TAIL */
        m_engine->m_cachePt76 = QPoint(x, y);   /* the cache store */
        repaintContents(accum, FALSE);
    } else {
        /* the pos==B/C teardown path — the automatic dtor (the
         * vendor's [0x644d9c] artifact omitted) + the edge check */
        if (point.y() < 0 || visibleHeight() < point.y())
            m_engine->m_timer64->start(100);
        else
            m_engine->m_timer64->stop();
    }
    /* the walk path's edge check — the s1-CLOBBER quirk: ALWAYS
     * start(100) on the machine (the it2 pointer vs visibleHeight) */
    m_engine->m_timer64->start(100);
}

#include "ctextedit.moc"
