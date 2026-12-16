/* CTextEdit — the rich-text display area (VLInstructor's +244 member).
 * The vendor map is in the header; the CRichText parser/formatter
 * cluster (createRichText/doSelection/drawContentsOffset/the virtual
 * setText/the two resize-timer connects) lands with the cluster
 * rounds. Round 8ax: the engine struct + the CTextEdit foundation
 * (C1/init/the engine field) + the well-understood accessors. */

#include "ctextedit.h"
#include <qmime.h>        /* QMimeSourceFactory — mimeSourceFactory */
#include <qtimer.h>       /* QTimer — the init() resize machinery */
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
    /* vendor ~CTextEdit @0x4e5b04 (1016 B) / @0x4e8180 (1036 B) —
     * the full teardown (the engine + the rich-text items) is a
     * future round; here the engine is deleted. */
    delete m_engine;
}

void CTextEdit::init()
{
    /* vendor @0x4e5efc (1640 B) — round 8ax: the raw new(124) engine
     * → [this+192] (@0x4e5f34-0x4e6000) + the field init (the QString
     * text/context = shared_null, the +24/+32 QColorGroups, the
     * +40-52/+76-80 ints, the +84 color group from [this+100], the
     * -1 sentinels). The CRichTextEngine ctor value-initializes the
     * equivalent state (+4/+8 = 0 so the richText() lazy check works
     * — the vendor leaves them uninitialized, a latent bug masked by
     * the allocator). Round 8az: the timer machinery (below). The
     * '<p></p>' + the QColor assigns are future rounds. */
    m_engine = new CRichTextEngine();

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
    /* vendor @0x4ec5c0 (308 B) — the 'qt_resizetimer' timeout slot;
     * the body drives the layout/CRichText machinery (cluster-
     * dependent). STUB until the cluster core round — APPROXIMATE. */
}

void CTextEdit::doAutoScroll()
{
    /* vendor @0x4e9f34 (252 B) — the autoscroll timeout slot;
     * cluster-dependent. STUB — APPROXIMATE. */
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

QBrush CTextEdit::paper() const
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

void CTextEdit::setText(const QString&)
{
    /* vendor @0x4e52e0 (36 B): the TAIL of the virtual
     * setText(text, QString::null) via vtable slot 135 — the virtual
     * setter @0x4ed5dc (1164 B) is a future round. */
}

void CTextEdit::setTextFormat(int)
{
    /* vendor @0x4e5374 (28 B): [engine+68] = fmt then the TAIL the
     * virtual setText(&text@+12, &context@+20) — future round. */
}

void CTextEdit::setPaper(const QBrush& b)
{
    /* vendor @0x4e5854 (204 B): engine+24.setBrush(Base=9, b)
     * (@0x4e588c — the role 9 = `li a1,9`) AND engine+32.setBrush
     * (Base=9, b) (@0x4e58a8) — BOTH color groups take the paper
     * brush (the +32 = paperColorGroup, mirroring paper()'s
     * .brush(Base)). The vendor's viewport leg (@0x4e58b0-0x4e5914:
     * viewport(); [vp+8] = [vp+0]; viewport()->update()) is the
     * same [vp+8] quirk family as setMimeSourceFactory — NOT
     * reproduced (the update() repaint is the only behavioural
     * effect; documented deviation). */
    m_engine->m_cg24.setBrush(QColorGroup::Base, b);
    m_engine->m_paper.setBrush(QColorGroup::Base, b);
}

void CTextEdit::setMimeSourceFactory(QMimeSourceFactory*)
{
    /* vendor @0x4e540c (68 B): [viewport+8] = f (THE +8 mismatch —
     * it writes viewport+8, mimeSourceFactory reads engine+8) +
     * viewport->update() — future round. */
}
#include "ctextedit.moc"
