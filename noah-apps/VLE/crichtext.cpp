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

bool CRichText::eat(const QString& source, int& pos, QChar c)
{
    /* vendor @0x4ef58c (124 B) — FULLY DECODED (round 8bg): the
     * STICKY-flag consume: if (![this+124]) → flag = 0, return 0
     * (the previous eat failed — the failure sticks across the
     * chain: the entry `lbu v0,124; beqz → 0x4ef5e0`). Else compare
     * source[pos] with c BYTEWISE (the high byte first @0x4ef5cc/
     * 0x4ef5d0, then the low @0x4ef5d4/0x4ef5d8 — QChar = ushort LE;
     * equivalent to the QChar ==): match → pos++ (@0x4ef5f4/f8),
     * flag = 1, return 1; mismatch → flag = 0, return 0 (@0x4ef5e0).
     * NO range check (the parse loop guards). The source buffer =
     * source.d->unicode ([d+4] — the QStringData {ref@0, unicode@4,
     * ascii@8, len@12}, qstring.h:343-351; 2 B/char — the `sll 1`)
     * or the [0x64743C] GOT slot when d == 0 (@0x4ef5ac — file 0,
     * loader-resolved — PENDING identification). The skeleton uses
     * at() (the uint conversion vs the vendor's signed index — the
     * OOB edge documented). */
    if (!m_flag124) {
        m_flag124 = 0;
        return false;
    }
    if (source.at(pos) == c) {
        pos++;
        m_flag124 = 1;
        return true;
    }
    m_flag124 = 0;
    return false;
}

bool CRichText::lookAhead(const QString& source, int& pos, QChar c)
{
    /* vendor @0x4ef608 (84 B) — FULLY DECODED (round 8bg): the
     * NON-consuming compare: source[pos] == c → 1 else 0 (the byte-
     * wise high/low compare @0x4ef638-0x4ef650 — the xor/sltiu
     * trick: (low ^ low) < 1 unsigned = equal; the high mismatch →
     * the delay-slot a3 = 0 → return 0). pos UNTOUCHED. No range
     * check, no sticky flag. */
    return source.at(pos) == c;
}

bool CRichText::hasPrefix(const QString& source, int pos, QChar c)
{
    /* vendor @0x4ef65c (96 B) — FULLY DECODED (round 8bg):
     * (pos < source.len — the SIGNED slt @0x4ef66c) && [this+124]
     * != 0 (@0x4ef678 — the sticky flag: 0 → return 0 WITHOUT
     * comparing) && source[pos] == c (the byte-wise compare
     * @0x4ef69c-0x4ef6b8). The && short-circuit order matches. */
    return pos < (int)source.length() && m_flag124
           && source.at(pos) == c;
}

bool CRichText::hasPrefix(const QString& source, int pos, const QString& s)
{
    /* vendor @0x4ef6bc (156 B) — FULLY DECODED (round 8bg):
     * (pos + s.len) < source.len — the UNSIGNED sltu @0x4ef6d8/dc
     * (QUIRK: the STRICT < — a prefix ending exactly at the source's
     * end is REJECTED) → out of range → 0; s.len <= 0 → 1 (@0x4ef6e8
     * blez → @0x4ef750 li v0,1); else the bytewise loop
     * (@0x4ef700-0x4ef744: the high bytes first, then the lows —
     * all match → 1 at i == s.len, mismatch → 0). NO sticky-flag
     * check (unlike the QChar variant). The QChar == is equivalent
     * to the byte compares. */
    if ((unsigned)(pos + (int)s.length()) >= (unsigned)source.length())
        return false;
    if (s.length() == 0)
        return true;
    for (uint i = 0; i < s.length(); i++)
        if (source.at(pos + (int)i) != s.at(i))
            return false;
    return true;
}

bool CRichText::eatSpace(const QString& source, int& pos, bool b)
{
    /* vendor @0x4f0c34 (344 B) — FULLY DECODED (round 8bg):
     * start = pos (the s4 save in the BEQZ's delay slot @0x4f0c80);
     * while (pos < len — the SIGNED slt @0x4f0c74/0x4f0cd0 — and
     * source[pos].isSpace() — QChar::isSpace() via the &source[pos]
     * pointer @0x4f0cec): if (b) pos++ (@0x4f0d08-0x4f0d24 — the
     * consume + the len re-check); else the NBSP path @0x4f0c8c:
     * beq source[pos].HIGH, s3 → 0x4f0d50 { bnez low → consume;
     * else stop (the undo @0x4f0d58) }; high != s3 → consume (the
     * fall-through @0x4f0cc0). **QUIRK: `li s3,160` @0x4f0c88 is
     * DEAD** (the `b 0x4f0cdc` @0x4f0c84 skips it and no branch
     * targets it) — so s3 = the CALLER'S STALE callee-saved register
     * and the compare is against garbage (a vendor bug); the
     * consume path dominates in practice. Return = (start < pos) —
     * "ate at least one" (the slt @0x4f0d2c/0x4f0d60/0x4f0d6c).
     * The skeleton consumes while isSpace (the dominant behavior);
     * the stale-register quirk is documented, not reproducible in
     * C++. */
    int start = pos;
    while (pos < (int)source.length() && source.at(pos).isSpace())
        pos++;
    return pos > start;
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