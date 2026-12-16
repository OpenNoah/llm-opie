/* CRichText cluster — skeleton bodies (rounds 8ba/8bf).
 * The vendor addresses/sizes are in crichtext.h; the real bodies land
 * with the cluster rounds (the parser, the formatter, the layout). */

#include "crichtext.h"

CTextCharFormat::CTextCharFormat(const QFont&, const QColor&)
{
    /* vendor @0x4f9f38 (732 B) — builds the char format from the
     * font + color (the key fields, the format caches...) —
     * SKELETON stub. APPROXIMATE. */
}

CTextCharFormat::~CTextCharFormat()
{
    /* vendor @0x4f9708 (712 B) — SKELETON stub. APPROXIMATE. */
}

CTextCharFormat::CTextCharFormat(const CTextCharFormat&)
{
    /* vendor @0x4fa4f0 (520 B) — SKELETON stub. APPROXIMATE. */
}

CTextParagraph::CTextParagraph(CTextParagraph*, CTextFormatCollection*,
                               const CTextCharFormat&,
                               const QStyleSheetItem* item)
{
    /* vendor @0x50a918 (1004 B) — the real base ctor: the vptr, the
     * dict4, the format registration (the collection's registerFormat
     * 560 B), the item@+76, the flow, ... — cluster round. The
     * skeleton stores the PROVEN item@+76 (the derived 6-arg ctor
     * copies +76 → +132 @0x51766c/0x517680 and drives the item
     * setters through +132). APPROXIMATE. */
    m_item76 = const_cast<QStyleSheetItem*>(item);
}

CTextParagraph::CTextParagraph(CTextParagraph*, CTextFormatCollection*,
                               const CTextCharFormat&,
                               const QStyleSheetItem*,
                               const QMap<QString, QString>&)
{
    /* vendor @0x50b370 (640 B) — the 5-arg variant (+ the QMap
     * attribute map → the +80 member) — used only by the dead 9-arg
     * CRichText ctor @0x515188 (no callers — documented not
     * reproduced). SKELETON stub. APPROXIMATE. */
}

/* The vendor's default item: new(4) QStyleSheetItem((QStyleSheet*)0,
 * QString("")) @0x5175ac-0x5175d8 — the sheet = NULL (the delay-slot
 * `move a1,zero` @0x5175d8), the name = '' (@0x5cf380 via the
 * QString(const char*) ctor). QStyleSheetItem = the 4-B handle
 * (new(4)). */
static QStyleSheetItem* crNewDefaultItem()
{
    return new QStyleSheetItem(0, QString(""));
}

CRichText::CRichText(const QString& source, const QFont& font,
                     const QString& context, int margin,
                     const QMimeSourceFactory* factory, const QStyleSheet* ss)
    : CTextParagraph(0, new CTextFormatCollection,
                     CTextCharFormat(font, QColor()),
                     crNewDefaultItem())
{
    /* vendor @0x5174e8 (1444 B) — FULLY DECODED (round 8bf) — the
     * call-flow-level implementation (the base ctor + init are the
     * documented skeleton stubs):
     *   coll = new(32) CTextFormatCollection (@0x517524/0x517550 —
     *     the init-list argument above);
     *   fmt = CTextCharFormat(font, QColor()) — the stack local @sp+52
     *     (@0x517568 — the init-list temporary; QColor() = {pix=0,
     *     rgbVal=RGB_INVALID=0x40000000} — qcolor.h:46/151-152 —
     *     matching the vendor's stores @0x517578/0x51757c). The
     *     vendor destroys it right after the base ctor (@0x517648);
     *     the C++ temporary's lifetime is compiler-defined —
     *     UNOBSERVABLE in the skeleton (empty ctor/dtor); the real
     *     implementation makes it explicit.
     *   item = new(4) QStyleSheetItem(NULL, "") — crNewDefaultItem();
     *   CTextParagraph(this, 0, coll, fmt, item) — the 4-arg base
     *     ctor (@0x5175e8 — the init list);
     *   [this+128] = context (the shared_null ref++ dance @0x517668-
     *     0x517690 = the natural QString assign); [this+132] = [this+76]
     *     (@0x51766c/0x517680);
     *   factory = factory ?: QMimeSourceFactory::defaultFactory()
     *     (@0x5178f0 — the beqz s4 leg); ss = ss ?: QStyleSheet::
     *     defaultSheet() (@0x5178c0 — the beqz s5 leg);
     *   [this+140] = factory; [this+136] = ss (@0x5176a8/0x5176ac);
     *   item->setDisplayMode(QStyleSheetItem::DisplayBlock)
     *     (@0x5176b4 — a1 = 0 via the delay slot @0x5176c0; the
     *     DisplayMode enum {DisplayBlock=0, DisplayInline,
     *     DisplayListItem, DisplayNone} — src/kernel/qstylesheet.h:
     *     68-72);
     *   item->setFontFamily(font.family()) (@0x5176e8 — the implicit
     *     QString(const char*) conversion, qstring.h:364; the
     *     temporary dtor @0x517724);
     *   setFontItalic(font.italic()) @0x517754; setFontUnderline
     *     (font.underline()) @0x517784; setFontWeight(font.weight())
     *     @0x5177b4; setFontSize(font.pointSize()) @0x5177e4;
     *   item->setLogicalFontSize(3) (@0x5177fc — the HARDWIRED 3,
     *     the `li a1,3` delay slot @0x517808);
     *   item->setMargin(QStyleSheetItem::MarginAll, margin)
     *     (@0x517814 — MarginAll = 4 (the `li a1,4` @0x517820 — the
     *     Margin enum {MarginLeft, MarginRight, MarginTop,
     *     MarginBottom, MarginAll, ...} src/kernel/qstylesheet.h:
     *     117-125); a2 = [sp+160] = the margin arg);
     *   [this+148] = 1 (the byte, @0x51782c `sb v0,148`);
     *   CRichText::init(source, &localInt@sp+40) (@0x517834 — the
     *     localInt = 0 @0x5176b0);
     *   [this+136] = 0; [this+140] = 0 (@0x517848/0x51784c — the
     *     ss/factory ZEROED after init — reproduced literally).
     * The dead teardown region @0x51790c-0x517a8c (~CTextParagraph +
     * the collection delete + the dtor family — unreachable in the
     * ctor: the fallback paths rejoin @0x5176a4/0x5176ac) is NOT
     * reproduced. The 9-arg ctor @0x515188 (the copy-variant with
     * the 5-arg base ctor + the QMap) has NO callers — dead,
     * documented not reproduced. */
    m_context128 = context;
    m_item132 = m_item76;
    /* the vendor stores the raw words (no const at machine level —
     * the ctor args are const (PK18QMimeSourceFactory/PK11QStyleSheet
     * in the mangling) while defaultFactory()/defaultSheet() return
     * non-const — the const_cast bridges the skeleton's typed fields) */
    m_factory140 = const_cast<QMimeSourceFactory*>(
        factory ? factory : QMimeSourceFactory::defaultFactory());
    m_ss136 = const_cast<QStyleSheet*>(ss ? ss : QStyleSheet::defaultSheet());
    m_item132->setDisplayMode(QStyleSheetItem::DisplayBlock);
    m_item132->setFontFamily(font.family());
    m_item132->setFontItalic(font.italic());
    m_item132->setFontUnderline(font.underline());
    m_item132->setFontWeight(font.weight());
    m_item132->setFontSize(font.pointSize());
    m_item132->setLogicalFontSize(3);
    m_item132->setMargin(QStyleSheetItem::MarginAll, margin);
    m_flag148 = 1;
    int state = 0;
    init(source, state);
    m_ss136 = 0;
    m_factory140 = 0;
}

CRichText::~CRichText()
{
    /* vendor @0x5031f4 (396 B) — the real teardown: pending. NOTE:
     * the [rt+4] QDict<CTextCharFormat> is NOT deleted here (setText
     * @0x4ed620-0x4ed69c deletes it separately after ~CRichText —
     * the dict is owned by the caller's teardown sequence). */
}

void CRichText::init(const QString&, int&)
{
    /* vendor @0x5148ec (2204 B) — the parser init (the source string
     * + the state int&) — the parse family's entry. Cluster-dependent
     * STUB (round 8bf — the parser rounds). APPROXIMATE. */
}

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