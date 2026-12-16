/* CRichText cluster — skeleton bodies (round 8ba).
 * The vendor addresses/sizes are in crichtext.h; the real bodies land
 * with the cluster rounds (the parser, the formatter, the layout). */

#include "crichtext.h"

void CTextParagraph::invalidateLayout()
{
    /* vendor @0x4ef954 (104 B) — invalidates the paragraph's layout
     * (the CRichTextFormatter machinery) — cluster-dependent stub. */
}

void CTextFlow::initialize(int width)
{
    /* vendor @0x4efff8 (84 B): [this+0] = width, [this+4] = 0,
     * [this+8] = 0 (@0x4f001c-0x4f0024), then two gp-slot calls
     * constructing sub-objects at +16 (@0x4f0028-0x4f002c, the
     * delay-slot a0 = this+16) and +48 (@0x4f0038-0x4f0044, the tail
     * jump) — the sub-object constructors are pending identification
     * (the skeleton does the three proven stores only — APPROXIMATE). */
    m_width0 = width;
    m_x4 = 0;
    m_x8 = 0;
}

CRichText::CRichText(const QString&, const QFont&, const QString&, int,
                     const QMimeSourceFactory*, const QStyleSheet*)
{
    /* vendor @0x5174e8 (1444 B) — the real ctor: initializes the
     * parser state, the attribute map (the 9-arg ctor @0x515188
     * presumably), the flow, the color formats... — cluster round.
     * SKELETON: the base zero-init (CTextParagraph's ctor) only —
     * APPROXIMATE. The m_attr80 member default-constructs to an
     * empty (allocated) QMapPrivate, like the vendor's fresh state. */
}

CRichText::~CRichText()
{
    /* vendor @0x5031f4 (396 B) — the real teardown: pending. NOTE:
     * the [rt+4] QDict<CTextCharFormat> is NOT deleted here (setText
     * @0x4ed620-0x4ed69c deletes it separately after ~CRichText —
     * the dict is owned by the caller's teardown sequence). */
}