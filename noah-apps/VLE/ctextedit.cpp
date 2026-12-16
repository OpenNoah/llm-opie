/* CTextEdit — the rich-text display area (VLInstructor's +244 member).
 * The vendor map is in the header; the CRichText parser/formatter
 * cluster (createRichText/doSelection/drawContentsOffset/the virtual
 * setText/the two resize-timer connects) lands with the cluster
 * rounds. Round 8ax: the engine struct + the CTextEdit foundation
 * (C1/init/the engine field) + the well-understood accessors. */

#include "ctextedit.h"
#include <qmime.h>        /* QMimeSourceFactory — mimeSourceFactory */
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
    /* vendor @0x4e5efc (1640 B) — round 8ax PARTIAL: the raw
     * new(124) engine → [this+192] (@0x4e5f34-0x4e6000) + the field
     * init (the QString text/context = shared_null, the +24/+32
     * QColorGroups, the +40-52/+76-80 ints, the +84 color group from
     * [this+100], the -1 sentinels). The CRichTextEngine ctor
     * value-initializes the equivalent state (+4/+8 = 0 so the
     * richText() lazy check works — the vendor leaves them
     * uninitialized, a latent bug masked by the allocator). The
     * '<p></p>' + the two 'qt_resizetimer' QTimer connects
     * ('2timeout()'→'1doResize()'/'1doAutoScroll()') + the QColor
     * assigns are future rounds (they need the doResize/doAutoScroll
     * slots + the Q_OBJECT meta-object). */
    m_engine = new CRichTextEngine();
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