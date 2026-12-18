/* CRichText cluster — skeleton bodies (rounds 8ba/8bf).
 * The vendor addresses/sizes are in crichtext.h; the real bodies land
 * with the cluster rounds (the parser, the formatter, the layout). */

#include "crichtext.h"
/* round 8dD — the draw-cluster includes: QColorGroup (cg.text()/
 * highlight()/highlightedText()) + QRegion (the copy/translate/
 * subtract) — QPainter/QWMatrix/PaintDeviceMetrics come via
 * crichtext.h's qpainter.h (8dg) chain */
#include <qpalette.h>
#include <qregion.h>
#include <qdrawutil.h>   /* round 8dF — qDrawPlainRect/qDrawShadePanel (the table draw border rendering) */

/* The vendor's word-break helper — a FREE function (the GLOBAL symbol
 * _Z11isBreakablePK5QCharb). Callers: CRichText::parsePlainText
 * (@0x4f835c) + CRichTextFormatter::makeLineLayout (TWO sites
 * @0x4ffd54/0x500078) — the line-wrap logic. Non-static here to match
 * the vendor's external linkage. */
bool isBreakable(const QChar* c, bool b)
{
    /* vendor @0x4f0e90 (216 B) — FULLY DECODED (round 8br):
     *
     * QChar layout (the QWS build — qglobal.h:333 `#ifdef QWS →
     * #define _WS_QWS_` → the qstring.h:190 `#if defined(_WS_QWS_)`
     * branch): {rw@0 = HIGH byte, cl@1 = LOW byte}, sizeof(QChar) = 2
     * (EMPIRICALLY verified this round: QChar(0x1234) → byte0=0x12,
     * byte1=0x34; QChar('A') → byte0=0x00, byte1=0x41;
     * unicode() = (rw<<8)|cl). The vendor reads the RAW bytes
     * (lbu 0(a0) = rw, lb 1(a0) = cl) — reproduced with the byte cast
     * (unsigned char may alias any object).
     *
     *   rw = byte 0 (HIGH):
     *   if (rw != 0):                     // non-Latin1 (U+0100+)
     *       if (rw < 17) return false;    //   @0x4f0edc sltiu 17 +
     *                                     //   @0x4f0ee0 bnez → return 0
     *       if ((rw - 46) & 0xff >= 205)  //   @0x4f0ee4-0x4f0eec —
     *           return false;             //   D >= 205 → @0x4f0f10
     *                                     //   `bne v1(rw!=0),v0(0)`
     *                                     //   ALWAYS branches → return 0
     *                                     //   (the @0x4f0f18/20 legs
     *                                     //   are DEAD)
     *       // now rw ∈ [46, 250]:
     *       if (b) return !c[1].isPunct();//   @0x4f0ef8 bnez → 0x4f0f40:
     *                                     //   isPunct(a0+2 bytes = c[1],
     *                                     //   the NEXT QChar), inverted
     *                                     //   (xori 1) & 0xff — the
     *                                     //   kinsoku-style "don't break
     *                                     //   before punctuation"
     *       return true;                  //   @0x4f0f04 li v0,1 (the
     *                                     //   @0x4f0ef4 li v0,17 delay
     *                                     //   slot is dead)
     *   // rw == 0: Latin1/ASCII (U+0000-00FF)
     *   cl = byte 1 (LOW):
     *   if (cl == 0) return false;        //   @0x4f0ec0 bnez fallthrough
     *                                     //   → @0x4f0ecc move v0,zero
     *                                     //   (the @0x4f0ec4 li v0,32 is
     *                                     //   dead — overwritten)
     *   return cl == 10;                  //   @0x4f0f2c xori 0xa + sltiu 1
     *                                     //   → only '\n'; the @0x4f0f28
     *                                     //   `beq a0(cl),v0(rw=0)` is
     *                                     //   dead (cl != 0 on this leg);
     *                                     //   the vendor's `lb` sign-
     *                                     //   extension is immaterial
     *                                     //   (sltiu is unsigned — cl==10
     *                                     //   is the only true)
     *
     * THE QUIRK (reproduced literally): for Latin1/ASCII characters
     * (rw == 0) ONLY '\n' is "breakable" HERE — the space/hyphen
     * word-break opportunities are handled by the CALLERS (the
     * line-wrap logic). For non-Latin1 (rw != 0, e.g. CJK) a char
     * whose HIGH byte is in [46,250] is breakable, and with b set the
     * NEXT character's punctuation (c[1].isPunct()) suppresses the
     * break. */
    const unsigned char* p = reinterpret_cast<const unsigned char*>(c);
    unsigned char rw = p[0];               /* byte 0 = HIGH (QWS: rw@0) */
    if (rw != 0) {
        if (rw < 17)
            return false;
        if ((unsigned char)(rw - 46) >= 205)
            return false;
        if (b)
            return !c[1].isPunct();
        return true;
    }
    unsigned char cl = p[1];               /* byte 1 = LOW  (QWS: cl@1) */
    if (cl == 0)
        return false;
    return cl == 10;                       /* '\n' */
}

CTextCharFormat::CTextCharFormat(const QFont& font, const QColor& color)
    : m_ref4(1),                       /* the vendor `li v1,1` + `sw v1,4(a0)`
                                        * @0x4f9f70/0x4f9f80 — refcount = 1 */
      m_font8(font),                   /* the QFont ctor @obj+8 (`addiu s4,a0,8`
                                        * @0x4f9f78 + @0x4f9f88-90) */
      m_color12(color),                /* the QColor ctor @obj+12 (`addiu a0,s1,12`
                                        * @0x4f9fac) */
      /* m_key20/m_str32/m_str36 default-construct (QString() → shared_null,
       * ref++) — matching the vendor's init (@0x4f9fc0-034). */
      m_field24(3),                    /* `li v1,3` + `sw v1,24(s1)` @0x4f9fe4 */
      m_pointSize28(font.pointSize()), /* QFont::pointSize() @0x4f9fe8-ff4 →
                                        * `sw v0,28(s1)` @0x4fa008 */
      m_backptr40(0),                  /* `sw zero,40(s1)` @0x4fa03c — UNREGISTERED */
      m_item44(0),                     /* `sw zero,44(s1)` @0x4fa048 — 8dg: the item ptr */
      m_flags48(1)                     /* the vendor `lw v1,48(s1); ori v1,v1,0x1;
                                        * sw v1,48(s1)` @0x4fa038-044 reads +48
                                        * (uninitialized on a fresh object — a
                                        * vendor quirk) ORs 1; the skeleton sets 1. */
{
    /* The vendor calls createKey() @0x4fa050 as the ctor's LAST call
     * (after ALL the fields — the flags48 |= 1 @0x4fa040-044 + the
     * item44 = 0 @0x4fa048 — then `move a0,s1` + the createKey jalr
     * @0x4fa050-058; the delay addiu s0,s1,36 = the epilogue's business)
     * — WIRED (round 8ds — the key now builds from the final field
     * values; the gate-unobservable: the key feeds the registerFormat
     * interning, which the gate never reaches with differing formats —
     * the 8cs "the key remains shared_null" note OBSOLETE). */
    createKey();
}

CTextCharFormat::~CTextCharFormat()
{
    /* D1 @0x4f99d0 (692 B), completed 2026-12-18: Qt's
     * QTextCharFormat::~QTextCharFormat — release the custom item
     * (QShared count at item+4 = m_flag4) and delete it when the count
     * reaches zero (vptr+4), clearing the pointer. The members then
     * auto-destruct. The dtor is VIRTUAL (round 8cs). */
    if (m_item44 && --m_item44->m_flag4 == 0) {
        delete m_item44;
        m_item44 = 0;
    }
}

void CTextCharFormat::createKey()
{
    /* vendor @0x4f938c (892 B, _ZN15CTextCharFormat9createKeyEv)
     * — round 8ds, IMPLEMENTED (the full decode — the 8cg investigation
     * comment in the header IS the decode; this attaches the
     * implementation). The key build: the IN-PLACE QTextStream over
     * **m_key20** (+20) — the ctor @0x4f93c4 (a1 = &m_key20, a2 =
     * **2** — the write-mode literal; the stream object @sp+28 with
     * the _ZTV12QTextOStream+8 vptr stored manually @0x4f93e4-0x4f93ec
     * + re-stored before the D2 @0x4f961c-624 — the skeleton's
     * QTextStream ctor/dtor handle the vptr automatically — the
     * same library, equivalent) — serializing:
     *
     *   << m_font8.pointSize()    (<<int @0x4f93f0-414)
     *   << "_"                    (<<char const* @0x4f9424-430 — the
     *                              str@5d079c literal)
     *   << m_font8.weight()       (@0x4f943c-460)
     *   << "_"                    (@0x4f946c-478)
     *   << m_font8.underline()    (@0x4f9484-4a8 — bool→int promotion
     *                              = the vendor's <<int)
     *   << m_font8.italic()       (@0x4f94b4-4d8 — NO '_' between!)
     *   << m_str32                (<<QString const& @0x4f94e4-4f0 —
     *                              a1 = this+32)
     *   << "_"                    (@0x4f94fc-508)
     *   << m_str36                (@0x4f9514-520 — a1 = this+36)
     *   << "_"                    (@0x4f952c-538)
     *   << the color pixel        (@0x4f953c-568: the rgbVal check
     *                              ([this+16] — QColor's SECOND word
     *                              — qcolor.h:146-147 {pix@0, rgbVal@4})
     *                              < 0 = the DIRTY bit → QColor::alloc()
     *                              @0x4f9664 (PUBLIC — qcolor.h:117 —
     *                              a0 = &m_color12 still live; the
     *                              RETURN = the new pixel → a1 via the
     *                              0x4f9568 delay move) ELSE << pix
     *                              ([this+12] — the 0x4f9554 reload).
     *                              **The sequence ≡ QColor::pixel()**
     *                              (qcolor.h:176 `(rgbVal &
     *                              RGB_DIRTY) == 0 ? pix : alloc()` —
     *                              the rgbVal < 0 check ≡ the dirty-bit
     *                              check (RGB_DIRTY = 0x80000000 = the
     *                              sign bit) → the skeleton uses the
     *                              public pixel())
     *   << m_font8.family()       (<<QString const& @0x4f9578-5a0 —
     *                              family() returns QString VIA SRET
     *                              (the local @sp+24), released inline
     *                              @0x4f95d0-618 (the inlined ~QString:
     *                              the refcount check + deleteSelf +
     *                              the shared_null compare @0x4f965c) —
     *                              the skeleton's temp dtor = equivalent)
     *   << "_"                    (@0x4f95ac-5b8)
     *   << (unsigned long)m_item44 (<<unsigned long @0x4f95c0-5cc —
     *                              the ITEM POINTER as the key's final
     *                              component — the 8cs "family"
     *                              component; **the makeTextFormat
     *                              @0x4fb91c createKey-on-item linkage**
     *                              — when the item attaches, the key
     *                              MUST include it).
     *
     * Then ~QTextStream (D2 @0x4f9620 — automatic). The EH leg
     * @0x4f9680-0x4f969c (the D2 + operator delete) — NOT reproduced.
     * The RETURN: UNUSED by both callers (registerFormat @0x4fa050 +
     * makeTextFormat @0x4fb924 — the epilogue sets no v0) — declared
     * void; the key LANDS IN m_key20 via the stream (the ctor's
     * write-mode target). */
    QTextStream stream(&m_key20, 2);
    stream << m_font8.pointSize();
    stream << "_";
    stream << m_font8.weight();
    stream << "_";
    stream << m_font8.underline();
    stream << m_font8.italic();
    stream << m_str32;
    stream << "_";
    stream << m_str36;
    stream << "_";
    stream << m_color12.pixel();
    stream << m_font8.family();
    stream << "_";
    stream << (unsigned long)m_item44;
}

/* ---- round 8dt — the makeTextFormat color-comparison helpers ---- */

typedef char mtfColorSizeChk[(sizeof(QColor) == 8) ? 1 : -1];

/* The vendor's raw QColor word reads ([c+12] = pix, [c+16] = rgbVal —
 * QColor = {uint pix@0, QRgb rgbVal@4} — qcolor.h:146-147). The
 * members are PROTECTED and NO public accessor reaches them raw:
 * rgb() = rgbVal | ~RGB_MASK (qcolor.h:163-164) FORCES bits 24-31
 * (destroying RGB_DIRECT/RGB_INVALID), pixel() ALLOCATES when dirty
 * (a colormap side effect the vendor's comparison never has). The
 * makeTextFormat tail (0x4fbc1c-4fbca8) compares the raw words, so
 * the skeleton reads them via memcpy (aliasing-safe under gcc 4.1
 * -O2 -fstrict-aliasing; the layout pinned by mtfColorSizeChk). */
static inline uint mtfColorWord(const QColor& c, int word)
{
    uint v;
    memcpy(&v, (const char*)&c + word * 4, 4);   /* 0 = pix, 1 = rgbVal */
    return v;
}

/* The vendor's INLINED QColor equality (0x4fbc1c-4fbca8) — a = the
 * sret color (the vendor's a0 = [s5+16] rgbVal / [s5+12] pix),
 * b = the source color (a1 = [this+16] / [this+12]). The branch
 * structure, LITERAL:
 *   bit30 (RGB_INVALID) differs                        → NOT equal
 *       (0x4fbc28-40: the (x>>30 ^1)&1 pair compare ≡
 *        the isValid()==c.isValid() part)
 *   else if ((ra|rb) & RGB_DIRECT) == 0:               (0x4fbc50 leg)
 *       the mask equality alone decides                (0x4fbc68)
 *   else: ra & RGB_DIRECT == 0                         → NOT equal
 *       (0x4fbc70 ANDs ((ra|rb)&DIRECT) with ra — the
 *        absorption (ra|rb)&DIRECT&ra = ra&DIRECT; 0x4fbc74)
 *       then the mask equality (0x4fbc88), then the
 *       pix equality (0x4fbca4) decide.
 * NOTE: the vendor's second disjunct tests **ra & RGB_DIRECT ONLY** —
 * the repo qcolor.h:182-189 operator== has (rgbVal & c.rgbVal &
 * RGB_DIRECT) — the vendor's build-time header was WEAKER here (an
 * a-side-DIRECT color with matching mask+pix compares EQUAL where
 * the repo header would say NOT equal). The repo header and the
 * vendor's compiled inline differ — reproduce the VENDOR literally,
 * not the repo header's operator==. */
static inline bool mtfColorEq(const QColor& a, const QColor& b)
{
    const uint RGB_INVALID = 0x40000000u;   /* qcolor.h:46 */
    const uint RGB_DIRECT  = 0x20000000u;   /* qcolor.h:47 */
    const uint RGB_MASK    = 0x00ffffffu;   /* qcolor.h:48 */
    uint ra = mtfColorWord(a, 1);
    uint rb = mtfColorWord(b, 1);
    if ((ra & RGB_INVALID) != (rb & RGB_INVALID))      /* 0x4fbc40 */
        return false;
    if ((ra | rb) & RGB_DIRECT) {                      /* 0x4fbc50 */
        if ((ra & RGB_DIRECT) == 0)                    /* 0x4fbc70-74 */
            return false;
        if ((ra & RGB_MASK) != (rb & RGB_MASK))        /* 0x4fbc88 */
            return false;
        return mtfColorWord(a, 0) == mtfColorWord(b, 0); /* 0x4fbca4 */
    }
    return (ra & RGB_MASK) == (rb & RGB_MASK);         /* 0x4fbc68 */
}

CTextCharFormat CTextCharFormat::makeTextFormat(const QStyleSheetItem* ssItem,
                         const QMap<QString,QString>& attr,
                         CTextCustomItem* it) const
{
    /* vendor @0x4fb578 (4968 B, 1242 inst) — round 8dt, IMPLEMENTED.
     * The FULL map (the 8dr/8ds investigation + this round's leg
     * trace of 0x4fbc00-0x4fc8e0):
     *
     * ENTRY: the copy ctor from *this @0x4fb5b4 (SRET — the return
     * object IS the sret buffer; a0 = the hidden return ptr = s5,
     * a1 = this, a2 = ssItem = s4, a3 = attr = s6, [old_sp+16] =
     * it = s8 via the 0x4fb5b8 lw). **[sret+44] = it UNCONDITIONAL**
     * (the 0x4fb5d4 beqz ssItem DELAY SLOT @0x4fb5d8 — the m_item44
     * writer, 8dr/§38cc).
     *
     * THE QMap DESCENT = QMapPrivate::find EXACTLY (qmap.h:388-406):
     * the vendor's manual walks (0x4fb690 etc.) compare lt(node->key,
     * search) → RIGHT else candidate+LEFT — the same `!(key(x) < k)`
     * descent; the not-found legs (candidate == header OR search <
     * candidate->key) ≡ find's `y == header || k < key(y)` → the
     * header. So: the first-search GATE ≡ contains(k) and the
     * found-leg VALUE read ([node+16]) ≡ the const operator[]'s
     * find(k).data() — the skeleton uses the library methods (the
     * same two descents; the vendor's found-leg re-searches are the
     * twice-call idiom on the opaque library calls).
     *
     * THE ssItem==0 PATH (0x4fb5d4 beqz → 0x4fb910): s2 = 0 → the
     * tail directly (no attribute processing).
     *
     * THE name()=="font" GATE (0x4fb5e0-0x4fb654): name() (SRET temp
     * @sp+72) + operator==(QString const&, char const*) @0x4fb5fc
     * (_ZeqRK7QStringPKc — qstring.h:755) vs str@5d07a0 'font'; the
     * temp released inline (the refcount/deleteSelf/shared_null idiom
     * = the skeleton's automatic dtor).
     *
     * THE "font" BRANCH (0x4fb658) — the three attrMap legs, each
     * gated on the first-search found:
     *   "color" (gate 0x4fb670-0x4fb6e8): found → the 0x4fc1a4 leg —
     *     the RE-SEARCH (0x4fc1c0) + setNamedColor(&sret->m_color12,
     *     [node+16]) @0x4fc248 (the node data DIRECT — no copy) +
     *     **m_flags48 &= -2** (0x4fc2a0-2b0 — the li v1,-2 =
     *     0xFFFFFFFE clears BIT 0 — NOT ~2 = 0xFFFFFFFD which would
     *     clear bit 1! — the delay-slot store executes on the leg);
     *     not-found → skip (the release legs 0x4fbd5c/0x4fbd64 set
     *     s0 = header → the 0x4fb738 bne falls through → "size").
     *   "size" (gate 0x4fb758-0x4fb7d0): found → the 0x4fbd8c leg —
     *     the RE-SEARCH + the value COPY (QString ctor @0x4fbe34) +
     *     n = value.toInt(0, 10) @0x4fbe8c + the FIRST-QChar check
     *     @0x4fbeb8-4fbef0: the raw QChar bytes ([data+4] = the
     *     unicode ptr; byte0 = rw, byte1 = cl — QChar {rw@0, cl@1},
     *     unicode() = (rw<<8)|cl — qstring.h:150): cl == 43 ('+')
     *     with rw == 0 → the ADD path (0x4fc604-0c: n += [s5+24]);
     *     cl == 45 ('-') with rw == 0 → the ADD path (0x4fc610
     *     beqz a0); else PLAIN — the HTML RELATIVE sizes ("+2"/"-1")
     *     against the CURRENT logical size [s5+24]. **The len==0 leg
     *     (0x4fbeb8) loads the GOT slot 0x64743C — statically 0 with
     *     NO relocation (a weak-undefined link artifact — the
     *     deref would fault; a latent vendor bug, the path
     *     unreachable while the parser stores non-empty sizes).**
     *     The skeleton guards with isEmpty() → the PLAIN path = the
     *     only sane reading. Then [s5+24] = n (0x4fbefc/0x4fc61c) +
     *     setPointSize(&font, [s5+28]) (0x4fbf00 — the reset to the
     *     BASE point size — redundant on the fresh copy but literal)
     *     + **styleSheet()->scaleFont(&font, [s5+24])** (0x4fbf18-3c
     *     — the vtable+64 call: the vendor libqte vtable RELOCS
     *     @0x532180: D1@0, D0@4, event@8, eventFilter@12,
     *     metaObject@16, className@20, setName@24, insertChild@28,
     *     removeChild@32, initMetaObject@36, timerEvent@40,
     *     childEvent@44, connectNotify@48, disconnectNotify@52,
     *     checkConnectArgs@56, tag@60, **scaleFont@64**, error@68 —
     *     the repo qobject.h:151-159 + qstylesheet.h:179-190 match
     *     EXACTLY, so the skeleton's public scaleFont() call lands
     *     on the same slot). scaleFont (vendor libqte @0x2e6874) =
     *     the table-driven logical-size scaling of font.pointSize().
     *   "face" (gate 0x4fb840-0x4fb8b8): found → the 0x4fc2b4 leg —
     *     the RE-SEARCH + the value COPY @0x4fc354 + **the comma
     *     truncation**: contains(QChar(','), cs=TRUE) @0x4fc3b8 →
     *     value = value.left(value.find(QChar(','), 0, TRUE))
     *     @0x4fc3e0-4fc428 (the char overloads @qstring.h:405/419
     *     ≡) + setFamily(&font, value) @0x4fc478. Not-found → the
     *     0x4fb908 bne falls through (s0 = s1 = header) → s2 = 0 →
     *     the tail.
     *
     * THE ELSE BRANCH (0x4fb964 — name != "font"): isAnchor()
     * @0x4fb964 → true → the 0x4fbf90 ANCHOR path: the "href" leg
     * (0x4fbfb0 descent) + the "name" leg (0x4fc098 — str@5cf684) —
     * **BOTH UNCONDITIONAL**: sret->m_str32 = attr["href"]
     * (0x4fc03c — s7 = s5+32), sret->m_str36 = attr["name"]
     * (0x4fc144 — s7 = s5+36) — the found → [node+16], the
     * not-found → [header+16] = the EMPTY QString (the const
     * operator[] ≡ — qmap.h:535-536 + Priv::find's header return
     * @qmap.h:403-405) — then **forceKey = true** (0x4fc1a0 li
     * s2,1 — m_str32/m_str36 ARE createKey components → the key
     * MUST rebuild) → falls into the shared property chain.
     * Non-anchor: s2 = 0 (0x4fb980) → the chain directly.
     *
     * THE SHARED PROPERTY CHAIN (0x4fb984 — both branches):
     *   fontWeight() != -1 → setWeight(fontWeight()) (0x4fb984-
     *     4fb9c8 — the twice-call idiom; -1 = AdditionalStyleValues::
     *     Undefined — qstylesheet.h:70)
     *   fontSize() != -1 → setPointSize(fontSize()) (0x4fb9d4-
     *     4fba14 — twice-call)
     *   else logicalFontSize() != -1 → [s5+24] = logicalFontSize()
     *     + setPointSize([s5+28]) + scaleFont (0x4fc550-4fc5c8 —
     *     the s0 = -1 from the 0x4fb9ec delay; the twice-call)
     *   else logicalFontSizeStep() != 0 → [s5+24] += step + the
     *     same pair (0x4fc640-4fc674 — the twice-call; step == 0 →
     *     the 0x4fc654 beqz → 0x4fba20 SKIP)
     *   fontFamily(): the len word [data+12] != 0 → setFamily
     *     (0x4fba20-4fbaac — the first call's temp @sp+32 released,
     *     the SECOND call @sp+28 feeds setFamily — the twice-call;
     *     isEmpty() ≡ the len read)
     *   color(): the temp @sp+88; [sp+92] & RGB_INVALID (0x40000000)
     *     == 0 (≡ the inline isValid — qcolor.h:157-160) → the
     *     SECOND color() (temp @sp+80) → QColor::operator=
     *     (&sret->m_color12) @0x4fbb24-48 (the twice-call)
     *   definesFontItalic() → setItalic(fontItalic()) (0x4fbb54-
     *     4fbb94 — twice-call)
     *   definesFontUnderline() → setUnderline(fontUnderline())
     *     (0x4fbba0-4fbbe4 — twice-call; false → the 0x4fbbb4 beqz
     *     → the tail)
     *
     * THE TAIL (0x4fb914/0x4fbbf4): it != 0 → createKey (0x4fb91c);
     * else the three independent checks → createKey: the QFont::
     * operator!= (&this->m_font8 vs &sret->m_font8 — 0x4fbbf8-0c,
     * _ZNK5QFontneERKS_), the forceKey flag (0x4fbc14), the color
     * inequality (the inline mtfColorEq — 0x4fbc1c-4fbca8). All
     * jump to the one createKey call; the epilogue returns v0 = s5
     * (0x4fb930-34). The font branch always reaches the tail with
     * s2 = 0; the anchor path with s2 = 1 (→ createKey whenever
     * it == 0 too).
     */
    CTextCharFormat r(*this);            /* the entry copy ctor @0x4fb5b4 */
    r.m_item44 = it;                     /* [sret+44] = it — UNCONDITIONAL (0x4fb5d8) */
    bool forceKey = false;               /* the vendor's s2 flag */
    if (ssItem != 0) {                   /* 0x4fb5d4 beqz */
        if (ssItem->name() == "font") {  /* 0x4fb5e0-0x4fb654 */
            if (attr.contains("color")) {        /* the gate descent 0x4fb670 */
                r.m_color12.setNamedColor(attr["color"]);  /* 0x4fc248 — the found leg */
                r.m_flags48 &= -2;               /* 0x4fc2a0 — clears BIT 0 (li -2 = 0xFFFFFFFE — NOT ~2!) */
            }
            if (attr.contains("size")) {         /* the gate descent 0x4fb758 */
                QString v = attr["size"];        /* the found-leg copy @0x4fbe34 */
                int n = v.toInt(0, 10);          /* 0x4fbe8c */
                /* the first-QChar '+'/'-' check (0x4fbeb8-4fbef0) —
                 * the HTML relative sizes; the vendor's len==0 leg
                 * derefs the zero GOT slot 0x64743C (latent bug) —
                 * the skeleton guards → PLAIN (see the header
                 * comment block) */
                if (!v.isEmpty() && (v[0] == '+' || v[0] == '-'))
                    n += r.m_field24;            /* 0x4fc604-0c — the ADD path */
                r.m_field24 = n;                 /* 0x4fbefc / 0x4fc61c */
                r.m_font8.setPointSize(r.m_pointSize28);  /* 0x4fbf00 — the base reset */
                ssItem->styleSheet()->scaleFont(r.m_font8, r.m_field24); /* 0x4fbf18 — vtable+64 */
            }
            if (attr.contains("face")) {         /* the gate descent 0x4fb840 */
                QString v = attr["face"];        /* the found-leg copy @0x4fc354 */
                if (v.contains(','))             /* 0x4fc3b8 — contains(QChar(','), TRUE) */
                    v = v.left(v.find(','));     /* 0x4fc3e0-4fc428 — left(find(',')) */
                r.m_font8.setFamily(v);          /* 0x4fc478 */
            }
        } else {
            if (ssItem->isAnchor()) {            /* 0x4fb964 */
                r.m_str32 = attr["href"];        /* 0x4fc03c — UNCONDITIONAL (str@5d07c0) */
                r.m_str36 = attr["name"];        /* 0x4fc144 — UNCONDITIONAL (str@5cf684) */
                forceKey = true;                 /* 0x4fc1a0 — the key components changed */
            }
            /* ---- the shared property chain @0x4fb984 ---- */
            if (ssItem->fontWeight() != -1)      /* 0x4fb984-9c */
                r.m_font8.setWeight(ssItem->fontWeight());   /* 0x4fb9a4-c8 */
            if (ssItem->fontSize() != -1)        /* 0x4fb9d4-e8 */
                r.m_font8.setPointSize(ssItem->fontSize());  /* 0x4fb9f0-a14 */
            else if (ssItem->logicalFontSize() != -1) {  /* 0x4fc550-64 */
                r.m_field24 = ssItem->logicalFontSize();  /* 0x4fc56c-84 */
                r.m_font8.setPointSize(r.m_pointSize28);  /* 0x4fc588 */
                ssItem->styleSheet()->scaleFont(r.m_font8, r.m_field24); /* 0x4fc5a0 */
            } else if (ssItem->logicalFontSizeStep() != 0) {  /* 0x4fc640-54 */
                r.m_field24 += ssItem->logicalFontSizeStep(); /* 0x4fc65c-74 */
                r.m_font8.setPointSize(r.m_pointSize28);      /* 0x4fc588 via 0x4fc670 */
                ssItem->styleSheet()->scaleFont(r.m_font8, r.m_field24);
            }
            /* (step == 0 → 0x4fba20 — the size block skipped) */
            if (!ssItem->fontFamily().isEmpty()) /* 0x4fba20-78 — the len word */
                r.m_font8.setFamily(ssItem->fontFamily());   /* 0x4fba84 */
            if (ssItem->color().isValid())       /* 0x4fbaf8-0x4fbb18 */
                r.m_color12 = ssItem->color();   /* 0x4fbb24-48 — QColor::operator= */
            if (ssItem->definesFontItalic())     /* 0x4fbb54 */
                r.m_font8.setItalic(ssItem->fontItalic());   /* 0x4fbb70 */
            if (ssItem->definesFontUnderline())  /* 0x4fbba0 */
                r.m_font8.setUnderline(ssItem->fontUnderline()); /* 0x4fbbbc */
        }
    }
    /* ---- the tail @0x4fb914/0x4fbbf4 ---- */
    if (it != 0)                                 /* 0x4fb914 beqz s8 */
        r.createKey();                           /* 0x4fb91c */
    else if (m_font8 != r.m_font8 || forceKey || !mtfColorEq(r.m_color12, m_color12))
        r.createKey();                           /* 0x4fbc0c / 0x4fbc14 / 0x4fbc40-4fbca4 */
    return r;
}

CTextCharFormat::CTextCharFormat(const CTextCharFormat& other)
    : m_ref4(1),                       /* the vendor `li v1,1` + `sw v1,4(a0)`
                                        * @0x4fa524/538 — a FRESH object's
                                        * refcount = 1 (NOT the source's) */
      m_font8(other.m_font8),          /* the QFont copy ctor @0x4fa520 */
      m_color12(other.m_color12),      /* the QColor copy ctor @0x4fa554 */
      m_key20(other.m_key20),          /* the QString copy ctors @0x4fa56c/594/
                                        * 5ac — shared (ref++) */
      m_field24(other.m_field24),      /* `sw v0,24(s0)` @0x4fa58c */
      m_pointSize28(other.m_pointSize28), /* `sw v1,28(s0)` @0x4fa590 */
      m_str32(other.m_str32),
      m_str36(other.m_str36),
      m_backptr40(0),                  /* `sw zero,40(s0)` @0x4fa5c4 — the copy
                                        * is UNREGISTERED (8cb/8cf) */
      m_item44(other.m_item44),        /* `sw a2,44(s0)` @0x4fa5c8 */
      m_flags48(other.m_flags48)       /* `sw v1,48(s0)` @0x4fa5e8 */
{
    /* 0x4fa5e4-0x4fa5f8 (added 2026-12-18 with the dtor's release):
     * Qt's `if (custom) custom->ref()` on the shared custom item */
    if (m_item44)
        m_item44->m_flag4++;
}

CTextParagraph::CTextParagraph(CTextParagraph* parent,
                               CTextFormatCollection* coll,
                               const CTextCharFormat& fmt,
                               const QStyleSheetItem* item)
    : m_fmt8(fmt), m_rich60(coll)
{
    /* vendor @0x50a918 (1004 B) — FULLY DECODED (round 8bn),
     * call-flow-level:
     *   [this+0] = parent (@0x50a95c — NO vptr: CTextParagraph is
     *   NOT polymorphic — no _ZTV14CTextParagraph exists, the +0
     *   slot is the parent arg);
     *   [this+4] = coll (@0x50a960 — the CTextFormatCollection* =
     *   the QDict<CTextCharFormat>* setText's teardown deletes);
     *   CTextCharFormat copy ctor → this+8 (@0x50a950-0x50a96c —
     *   the fmt member — OPAQUE in the skeleton (the vendor's
     *   CTextCharFormat size pending; the skeleton's empty type
     *   can't hold it — documented deviation: the copy is inert));
     *   CTextRichString(this+60, coll) (@0x50a978-0x50a984 — the
     *   m_rich60 member init-list entry; the vendor ctor @0x4efc64
     *   is the 20-B trivial coll store — the skeleton's inline
     *   equivalent);
     *   [this+76] = item (@0x50a988-0x50a990 — the 4th arg via the
     *   stack slot);
     *   the +80 map: the inline QMap default-ctor (@0x50a994-0x50aa28
     *   — new(12) QMapPrivate{count=1, node_count=0} + new(24)
     *   header node{leaf, data/key = shared_null refs} + [this+80]
     *   = sh @0x50aa18) — the m_attr80 member's AUTOMATIC
     *   construction is IDENTICAL (QMap() { sh = new QMapPrivate; });
     *   CTextParagraph::init() (@0x50aa2c — the field initializer —
     *   stub).
     * The EH cleanup region @0x50aaa4-0x50acd0 (the dtor cluster:
     * ~CTextRichString/~CTextCharFormat/deleteSelf/delete/QMap
     * Private::clear — unreachable in the normal flow: the only
     * entries are the makeSharedNull retries @0x50aa6c/0x50aa88
     * which rejoin @0x50aa04/0x50a9e8) NOT reproduced. */
    m_parent0 = parent;
    /* ROUND 8eA FIX: the coll store (the machine's [this+4] = coll
     * @0x50a960 — the 8bn map — the skeleton's `= 0` was an
     * approximation that would hand parse's children a NULL coll →
     * the rich-string insert's format registration would null-deref) */
    m_dict4 = coll;
    m_item76 = const_cast<QStyleSheetItem*>(item);
    init();
}

CTextParagraph::CTextParagraph(CTextParagraph* parent,
                               CTextFormatCollection* coll,
                               const CTextCharFormat& fmt,
                               const QStyleSheetItem* item,
                               const QMap<QString, QString>& attr)
    : m_fmt8(fmt), m_rich60(coll)
{
    /* vendor @0x50b370 (640 B) — the 5-arg variant (+ the QMap
     * attribute map → the +80 member — the map arg replaces the
     * default-ctor) used by the dead 9-arg CRichText ctor @0x515188
     * (no callers — documented not reproduced). SKELETON stub.
     * APPROXIMATE. */
    m_parent0 = parent;
    m_dict4 = coll;    /* the 8eA fix (the 4-arg's note) */
    /* ROUND 8eA FIX: the item + the attr map (the stub dropped BOTH —
     * parse's block branch creates subparagraphs through THIS ctor and
     * immediately reads subparagraph->m_item76->displayMode() — the
     * uninitialized +76 would crash; the 4-arg ctor's pattern: the
     * const_cast store) */
    m_item76 = const_cast<QStyleSheetItem*>(item);
    m_attr80 = attr;
    init();
}

/* The vendor's global paragraph counter — the .bss word @0x647EAC
 * (accessed via the [0x6446FC] data.rel.ro base slot + 32452 —
 * @0x50a2e8-0x50a300). */
static int s_paragraphId;

void CTextParagraph::init()
{
    /* vendor @0x50a2ac (1644 B) — decoded to the field-init + the
     * attribute PATTERNS (round 8bo; the full attribute
     * interpretation pending):
     *  - the global counter: v1 = s_paragraphId; [this+108] = v1;
     *    [this+104] = 1 (byte); s_paragraphId = v1+1
     *    (@0x50a2e8-0x50a300);
     *  - the zeroes: [this+88] = [this+92] = [this+84] = [this+96] =
     *    0 (@0x50a304-0x50a310 — the list pointers + +96); [this+100]
     *    = 0 (the height); [this+105] = 0 (byte @0x50a318);
     *    [this+112] = 0 (@0x50a50c — before the 'clear' leg);
     *  - the flow: [this+120] = 0 then IF (parent) [this+120] =
     *    parent->flow() — the FLOW INHERITANCE (@0x50a31c beqz skip
     *    — the zero in the delay slot @0x50a320; the CRichText root
     *    passes parent = 0);
     *  - [this+116] = -1 — the ALIGNMENT default (@0x50a344/0x50a350);
     *  - the attribute phase (round 8bs INVESTIGATION — the strings
     *    are now IDENTIFIED, the full dispatch is still PENDING):
     *    the string base = 0x5d0000 (= s6 = [gp-32736] = [0x644700];
     *    the SAME base eatCloseTag's format strings use). The six
     *    attribute/value strings:
     *        'align'  = base+2032 = 0x5d07f0
     *        'center' = base+2148 = 0x5d0864
     *        'clear'  = base+1788 = 0x5d06fc
     *        'both'   = base+1796 = 0x5d0704
     *        'left'   = base-12504 = 0x5ccf28   (a DIFFERENT, lower
     *        'right'  = base-12576 = 0x5ccee0    string pool)
     *    — so the 8bo "left/right/justify?" guess was HALF-right:
     *    'left'/'right' DO exist, 'justify' does NOT.
     *    'align' (@0x50a34c): the inlined QMap find (the operator<
     *    node walk @0x50a37c-0x50a3d4) → if found: value.lower()
     *    (@0x50a460) → operator==(QString, char const*) "center"
     *    (@0x50a48c-0x50a498) → **[this+116] = 36** (@0x50a4a8/
     *    0x50a4ac — 0x24); the NOT-center leg → @0x50a790.
     *    The value compares: 'right' @0x50a7a4 (→ the @0x50a7b4
     *    `li v0,2` + @0x50a7bc `sw v0,116` → +116 = 2, then b
     *    @0x50a4b0); 'left' @0x50a724 (→ the @0x50a738 `li v0,1` +
     *    @0x50a73c `sw v0,112` → **+112** = 1 — a DIFFERENT field!);
     *    'both' @0x50a828 (→ the @0x50a83c/0x50a868 `li v0,3`).
     *    The full dispatch is TANGLED (the branches interleave
     *    @0x50a71c/0x50a790/0x50a7d0/0x50a7f8/0x50a828 with the
     *    `li v0,1` beqz-delay-slot traps + the +112-vs-+116 field
     *    split) — a fragment reading is UNRELIABLE, so the exact
     *    value→field mapping (+116 ∈ {-1 default, 36 center, 2, 3};
     *    +112 ← 'left'?) stays PENDING a dedicated full trace.
     *    'clear' (@0x50a508/0x50a690): the find → ... pending (the
     *    +112 zero @0x50a50c precedes it).
     * The skeleton does the field init only (m_align116 = -1) — the
     * attribute phase lands with the dedicated trace. APPROXIMATE. */
    m_id108 = s_paragraphId++;
    m_flag104 = 1;
    m_firstChild84 = 0;               /* the tree links (8ci — +84/+88/+92
                                       * = firstChild/prevSibling/nextSibling;
                                       * the vendor zeroes the span) */
    m_prevSibling88 = 0;
    m_nextSibling92 = 0;
    m_origin96 = 0;                    /* +96 named 8dc (the Y origin) */
    m_height100 = 0;
    m_flag105 = 0;
    m_clear112 = 0;
    m_flow120 = 0;
    if (m_parent0)
        m_flow120 = m_parent0->flow();
    m_align116 = -1;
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

CRichText::CRichText(const QMap<QString, QString>& attr, const QString& source,
                     int& pos, const QStyleSheetItem* basestyle,
                     const CTextCharFormat& fmt, const QString& context,
                     int margin, const QMimeSourceFactory* factory,
                     const QStyleSheet* sheet)
    : CTextParagraph(0, new CTextFormatCollection(),
                     CTextCharFormat(fmt), new QStyleSheetItem(*basestyle), attr)
{
    /* vendor @0x515188 (772 B, 193 inst) — round 8dy, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :395-424 (QRichText's 9-arg ctor — transcribed verbatim; attr/
     * doc/pos/basestyle/fmt/context/margin/factory/sheet; valid →
     * m_flag124 (set by init), contxt → m_context128, base →
     * m_item132, sheet_ → m_ss136, factory_ → m_factory140,
     * keep_going → m_flag148). THE MACHINE MATCHES leg for leg:
     *   - the new(32) CTextFormatCollection @0x5151c4-0x515200;
     *   - the CTextCharFormat(fmt) COPY TEMP @sp+32 @0x515204-0x515218
     *     (the mem-init `QTextCharFormat(fmt)` — the D1 @0x51527c
     *     right after the base-ctor call ≡ the C++ temp lifetime);
     *   - **the new(4) QStyleSheetItem(*basestyle)** @0x515220-0x515248
     *     — the **4 bytes are CORRECT: QStyleSheetItem = the PIMPL
     *     handle {QStyleSheetItemData* d}** (qstylesheet.h — the
     *     class : public Qt, one private member; the copy ctor is
     *     PUBLIC @qstylesheet.h:58; the accessors delegate to d);
     *   - the 5-arg base ctor @0x51525c (the skeleton's STUB — the
     *     chain gate-dead via the cell-ctor stub);
     *   - the m_context128 null-init (the shared_null ref++ dance
     *     @0x51529c-0x5152ac — the skeleton's QString member default
     *     ctor = automatic) + **m_item132 = m_item76** (base =
     *     (QStyleSheetItem*)style — the source's cast is for the
     *     const style member; the skeleton's m_item76 is already
     *     non-const @0x5152b4) + m_context128 = context (the
     *     operator= @0x5152bc);
     *   - the factory_/sheet_ ternaries @0x5152d0-0x5152e0 (the
     *     null legs → the defaultFactory @0x5153a0 / defaultSheet
     *     @0x515384 calls — the const_cast bridges per the 6-arg
     *     ctor's pattern);
     *   - base->setDisplayMode(DisplayBlock = 0) @0x5152e4 +
     *     base->setMargin(MarginAll = 4, margin) @0x5152fc;
     *   - **m_flag148 = FALSE (keep_going)** @0x515310 (the sb zero —
     *     the BYTE store ≡ the char member; the 6-arg ctor sets
     *     TRUE @0x51782c — the init branches: FALSE → the single
     *     parse, TRUE → the recovery loop);
     *   - **init(source, pos) with the params flowing STRAIGHT in**
     *     @0x515314-0x515324 (the 8cy note: the 2nd/3rd params —
     *     NOT a local — unlike the 6-arg ctor's local state);
     *   - m_ss136 = 0 / m_factory140 = 0 @0x515330-34 (the tail —
     *     "clear references that are no longer needed").
     * The EH/unwind region @0x5153c4+ (the ~CTextParagraph D2 + the
     * deletes + the D1s — unreachable in the normal flow) NOT
     * reproduced. THE ONLY CALLER: the cell-ctor @0x51555c (the
     * new(156) — the chain gate-dead via the cell-ctor stub). */
    m_item132 = m_item76;           /* base = (QStyleSheetItem*)style */
    m_context128 = context;         /* contxt = context */

    // for access during parsing only
    m_factory140 = const_cast<QMimeSourceFactory*>(
        factory ? factory : QMimeSourceFactory::defaultFactory());
    // for access during parsing only
    m_ss136 = const_cast<QStyleSheet*>(
        sheet ? sheet : (QStyleSheet*)QStyleSheet::defaultSheet());

    m_item132->setDisplayMode(QStyleSheetItem::DisplayBlock);
    m_item132->setMargin(QStyleSheetItem::MarginAll, margin);

    m_flag148 = FALSE;              /* keep_going = FALSE */
    init(source, pos);

    // clear references that are no longer needed
    m_factory140 = 0;
    m_ss136 = 0;
}

CRichText::~CRichText()
{
    /* vendor @0x5031f4 (396 B) — FULLY DECODED (round 8bp):
     *   if ([this+76] item): ~QStyleSheetItem (D1 @0x503224) +
     *     operator delete (@0x50323c) — the item IS owned here;
     *   if ([this+120] flow): ~CTextFlow (D1 @0x503260) + operator
     *     delete (@0x503278) — the flow IS owned here (the root's
     *     flow — parse creates it; the children INHERIT the pointer
     *     (init @0x50a31c) but are not CRichTexts);
     *   the +128 context QString member dtor (@0x50328c-0x5032cc —
     *   the dead-path family; the skeleton's QString member destroys
     *   automatically);
     *   TAIL CTextParagraph::~CTextParagraph (D2 @0x5032d8 — the 944 B
     *   base chain: pending).
     * NOTE: the +4 collection is NOT deleted here — setText's teardown
     * deletes it separately (@0x4ed654-0x4ed698).
     * ROUND 8dX CONFIRMATION: the machine's [132] leg reads
     * m_item132 — **≡ m_item76 (the SAME pointer — m_item132 =
     * m_item76 in BOTH ctors)** — delete(m_item76) ≡ delete(m_item132)
     * ✓; the ownership PROVEN: the 6-arg's base arg = crNewDefaultItem()
     * (the NEW item) + the 9-arg's = new QStyleSheetItem(*basestyle)
     * → the owned new item in EVERY CRichText (the children's [132]
     * copies are BORROWED (m_rootItem144) — ~CTextParagraph does NOT
     * delete [132] (8bt) → no double-free ✓); the flow: the root's
     * parent0 = 0 → the @627 borrow skipped → the @860 new → owned ✓;
     * the [128] leg = the automatic QString dtor ≡ (the machine's
     * double-leg = the freed-memory-ref artifact); the D2 tail = the
     * automatic base dtor (the 8dW children loop) ✓. ---- */
    /* Qt's ~QRichText (qrichtext.cpp:456), 2026-12-18: the vendor
     * reads +132 (base), not +76 (the same pointer after the ctors);
     * then the +128 context and ~CTextParagraph run automatically */
    delete m_item132;
    delete m_flow120;
}

char CRichText::space_;   /* the vendor's static char @0x647ec0 (.bss) */

void CRichText::init(const QString& source, int& state)
{
    /* vendor @0x5148ec (2204 B) — FULLY DECODED (round 8bh),
     * call-flow-level (the parse family = the documented stubs):
     *  - flow == 0 → flow120 = new CTextFlow — the new(80) + CTextFlow()
     *    @0x514e0c-0x514e3c (sizeof(CTextFlow) = 80; the store in the
     *    `b 0x51493c` delay slot).
     *  - L = QString('') (@0x51493c-0x514954); item = m_ss136->item(L)
     *    — the CONST QStyleSheet::item overload (the stub index 2464
     *    @0x4e... 0x514960); m_rootItem144 = item (@0x514978); ~L.
     *  - flag124 = 1 (@0x5149c8 — the sticky eat flag INIT); space_ = 0
     *    (@0x5149cc — the static char zeroed every init).
     *  - if (!flag148): the single-pass path @0x514d9c: fmt = the copy
     *    of the +8 charFormat member; parse(this, this, m_item76, 0,
     *    fmt, source, state, WhiteSpaceNormal); ~fmt; [this+152] = 0
     *    (the `sw zero,152` delay slot @0x514e00); RETURN — DEAD in
     *    practice (the 6-arg ctor sets +148 = 1 @0x51782c before the
     *    init call @0x517834).
     *  - the LOOP path (flag148 != 0 — the normal case): fmt = the
     *    copy of +8 (the copy ctor @0x5149e4 from s8 = this+8);
     *    parse(this, m_item76, 0, fmt, source, state, wsm=0)
     *    (@0x514a1c — a0 = this (NO sret), a1 = par = this, a2 =
     *    item76, a3 = par2 = 0, [sp+16] = &fmt, [sp+20] = source,
     *    [sp+24] = state, [sp+28] = 0); ~fmt (@0x514a2c).
     *  - the tag dispatch @0x514ab0-0x514b04 — **ALIVE (round 8bk
     *    CORRECTION — the 8bh "byte-reversal quirk" was WRONG)**:
     *    the hasPrefix QChar args are stack-built as {byte@0=0,
     *    byte@1=60} (@0x514ab4-0x514abc, a3 = sp+43) and {0,47}
     *    (@0x514adc-0x514ae8, a3 = sp+41) — and **QChar = {rw@0,
     *    cl@1}** (TWO chars — qstring.h:217-247: QChar(char) {rw=0;
     *    cl=c}, QChar(ushort) {rw=rc>>8; cl=rc&0xff}) — so the
     *    bytes ARE QChar('<') = {0, 0x3C} / QChar('/') = {0, 0x2F}
     *    — CORRECT, no quirk. The dispatch: hasPrefix(source,
     *    state, QChar('<')) → if so: hasPrefix(source, state+1,
     *    QChar('/')) → if so parseCloseTag(source, state) (the
     *    QString sret @sp+52, ~ret); else { attrs = QMap() (the
     *    new(12)+new(24) = the default ctor); b = false (@sp+40);
     *    parseOpenTag(source, state, attrs, b) (the QString sret
     *    @sp+48); ~ret; ~attrs }. (The 8bh "dead dispatcher"
     *    conclusion RETRACTED — the parser loop is real.)
     *  - the exit: state++ (@0x514d14-0x514d1c — the `addiu s0,s0,1`
     *    + the [s3] store); if (state < len-1 — the SIGNED slt
     *    @0x514a64-0x514a74) → the loop restart (@0x5149e4 — the fmt
     *    re-copy + parse); else m_exit152 = 0 (@0x514a7c) + return. */
    if (!m_flow120)
        m_flow120 = new CTextFlow;
    {
        QString l("");
        m_rootItem144 = const_cast<const QStyleSheet*>(m_ss136)->item(l);
    }
    m_flag124 = 1;
    space_ = 0;
    if (!m_flag148) {
        /* the dead single-pass path */
        CTextCharFormat fmt = m_fmt8;   /* the 8eA real member */
        parse(this, m_item76, 0, fmt, source, state,
              QStyleSheetItem::WhiteSpaceNormal);
        m_exit152 = 0;
        return;
    }
    for (;;) {
        CTextCharFormat fmt = m_fmt8;   /* the 8eA real member */
        parse(this, m_item76, 0, fmt, source, state,
              QStyleSheetItem::WhiteSpaceNormal);
        /* the tag dispatch — ALIVE (the 8bk QChar correction:
         * QChar = {rw@0, cl@1} — the vendor's stack bytes {0,60}/
         * {0,47} ARE QChar('<')/QChar('/')) */
        if (hasPrefix(source, state, QChar('<'))) {
            if (hasPrefix(source, state + 1, QChar('/'))) {
                QString ret = parseCloseTag(source, state);
            } else {
                QMap<QString, QString> attrs;
                bool b = false;
                QString ret = parseOpenTag(source, state, attrs, b);
            }
        }
        state++;
        if (state < (int)(source.length() - 1))
            continue;   /* the signed slt — the (int) cast matches */
        m_exit152 = 0;
        return;
    }
}

bool CRichText::parse(CTextParagraph* par, const QStyleSheetItem* item,
                      CTextParagraph* par2, const CTextCharFormat& fmt,
                      const QString& source, int& state,
                      QStyleSheetItem::WhiteSpaceMode wsm)
{
    /* vendor @0x5108dc (16040 B, 4010 inst) — round 8eA, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :522-708 (QRichText::parse — the largest function in the
     * cluster; transcribed VERBATIM with the THREE MACROS EXPANDED —
     * the vendor qrichtext.cpp:480-505: ENSURE_ENDTOKEN / CLOSE_TAG /
     * PROVIDE_DUMMY). THE MEMBER MAPPING: valid → m_flag124,
     * current → par, curstyle → item, dummy → par2, doc → source,
     * pos → state, formats → m_dict4, nullstyle → m_rootItem144
     * (the QRichText member @+144 — qrichtext_p.h:664 — AFTER
     * factory_@+140, space_ static), style → m_item76, child →
     * m_firstChild84, next → m_nextSibling92, prev → m_prevSibling88,
     * text → m_rich60, format (the member) → m_fmt8 (the 8eA REAL
     * member — the m_opaque8 cast era OVER), attributes_ →
     * m_attr80, contxt → m_context128, factory_ → *m_factory140,
     * sheet_ → m_ss136, id → m_id108, qt_text_paragraph_id →
     * s_paragraphId (the 8bn file-static — the vendor's .bss @0x647EAC).
     *
     * THE MACHINE MATCHES (the call inventory of the 4010 inst):
     *   - the space_ static ×6 (the _ZN9CRichText6space_E accesses);
     *   - hasPrefix ×10, eatSpace ×8, eatCloseTag ×3 (the CLOSE_TAG
     *     ×2 + the block branch's inline sloppy copy);
     *   - the CTextParagraph 4-arg ctor ×6 (the PROVIDE_DUMMY ×3
     *     expansions + the table/block dummy + the text-branch dummy)
     *     + the 5-arg ctor ×1 (the subparagraph — the 8eA stub fix
     *     lands HERE: the item + attr stores);
     *   - **the parse RECURSION ×2** (the block + container branches)
     *     — **the RETURN IS TESTED: s0 = v0 @0x512a5c + the D1 +
     *     the beqz s0 @0x512a74** — parse RETURNS bool on the
     *     machine (the 8bh "void return" note applied ONLY to the
     *     outer init call sites — which ignore the result);
     *   - whiteSpaceMode ×4 (the 2 recursion ternaries × the
     *     twice-call idiom), isAnchor ×1, selfNesting ×1,
     *     allowedInContext ×1, the item CONST overload ×1
     *     (_ZNK11QStyleSheet4item — the call-site const-cast), ascii
     *     ×2 (the sprintf warning), name ×2, displayMode ×14
     *     (the ENSURE_ENDTOKEN expansions + the block branch),
     *     eq(QString,const char*) ×4 ("br"/"title"/"table" + the
     *     curstyle->name() compare), operator+=(QChar) ×1 (the
     *     title branch's title += source[state]), the CTextLineBreak
     *     ctor ×1, the CTextParagraph D1 ×1 (the DisplayNone
     *     delete), parsePlainText/parseCloseTag/parseOpenTag/
     *     parseTable ×1 each, makeTextFormat (the 8dt impl) + the
     *     **sheet_->tag vtable+60 call @0x510d5c** (the return cast
     *     to CTextCustomItem* — the vendor's app-local class rename
     *     makes the libqte QTextCustomItem* layout-compatible),
     *     the ownLine/placeInline vtable calls on custom, s_paragraphId
     *     (the table branch's reserved_id), the +80 attr write
     *     (attributes_), the +108 id write (dummy->id).
     *
     * THE TYPE BRIDGES (the skeleton's renames vs the Qt headers):
     *   - m_ss136 is NON-const (QStyleSheet*) but the machine binds
     *     the CONST item() overload → the call-site cast (the init's
     *     established pattern);
     *   - QStyleSheet::tag returns QTextCustomItem* (the incomplete
     *     Qt type) → the C-style cast to CTextCustomItem* (the
     *     pointer cast — layout-compatible per the vendor's rename);
     *   - subparagraph->format → subparagraph->m_fmt8 (the +8 fmt
     *     member — 8cf's layout; the 8eA real member);
     *   - makeTextFormat's 3rd arg: the header default (= 0, 8eA) —
     *     the 2-arg form in the table/block/container branches.
     *
     * THE MACROS (expanded inline — the vendor qrichtext.cpp:480-
     * 505): ENSURE_ENDTOKEN = the DisplayBlock/DisplayListItem
     * "\n" append to (dummy?dummy:current)->text; CLOSE_TAG = the
     * eatSpace + the recoverPos + the valid = (hasPrefix('<') &&
     * hasPrefix('/') && eatCloseTag) + the !valid → rewind + valid =
     * TRUE + return TRUE; PROVIDE_DUMMY = the child-tail dummy
     * creation + the sibling-chain append. The block branch's CLOSE_TAG
     * copy is the SLOPPY variant (recover = TRUE instead of return
     * TRUE — the source's own asymmetry). */
    if ( wsm != QStyleSheetItem::WhiteSpacePre && !space_ )
        space_ = !eatSpace(source, state);
    while ( m_flag124 && state < int(source.length()) ) {
        int beforePos = state;
        if (hasPrefix(source, state, QChar('<')) ){
            if (hasPrefix(source, state+1, QChar('/'))) {
                /* ENSURE_ENDTOKEN */
                if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                     || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                }
                if ( item->isAnchor() ) {
                    /* PROVIDE_DUMMY */
                    if ( par->m_firstChild84 && !par2 ) {
                        par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                        CTextParagraph* it = par->m_firstChild84;
                        while ( it->m_nextSibling92 )
                            it = it->m_nextSibling92;
                        it->m_nextSibling92 = par2;
                        par2->m_prevSibling88 = it;
                    }
                    (par2?par2:par)->m_rich60.append( "", fmt );
                }
                return true;
            }
            QMap<QString, QString> attr;
            bool b = false;
            QString tagname = parseOpenTag(source, state, attr, b);

            const QStyleSheetItem* nstyle =
                ((const QStyleSheet*)m_ss136)->item(tagname);
            if ( nstyle && !nstyle->selfNesting() && ( tagname == item->name() ) ) {
                state = beforePos;
                /* ENSURE_ENDTOKEN */
                if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                     || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                }
                return false;
            }
            if ( nstyle && !nstyle->allowedInContext( item ) ) {
                QString msg;
                msg.sprintf( "QText Warning: Document not valid ( '%s' not allowed in '%s' #%d)",
                         tagname.ascii(), par->m_item76->name().ascii(), state);
                m_ss136->error( msg );
                state = beforePos;
                /* ENSURE_ENDTOKEN */
                if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                     || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                }
                return false;
            }
            if ( !nstyle ) {
                if ( b )
                    continue;
                nstyle = m_rootItem144;
            }

            CTextCustomItem* custom = (CTextCustomItem*)m_ss136->tag( tagname, attr, m_context128, *m_factory140, b );
            if ( custom || tagname == "br") {
                /* PROVIDE_DUMMY */
                if ( par->m_firstChild84 && !par2 ) {
                    par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                    CTextParagraph* it = par->m_firstChild84;
                    while ( it->m_nextSibling92 )
                        it = it->m_nextSibling92;
                    it->m_nextSibling92 = par2;
                    par2->m_prevSibling88 = it;
                }
                if ( !custom && !attr.isEmpty() )
                    custom = new CTextLineBreak( attr );
                if ( custom ) {
                    (par2?par2:par)->m_rich60.append( "", fmt.makeTextFormat( nstyle, attr, custom ) );
                    if ( custom->ownLine() && custom->placeInline() ) {
                        (par2?par2:par)->m_rich60.append( "\n", fmt );
                        if ( wsm != QStyleSheetItem::WhiteSpacePre )
                            eatSpace(source, state);
                        space_ = false;
                    }
                } else { // br
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                    if ( wsm != QStyleSheetItem::WhiteSpacePre )
                        eatSpace(source, state);
                    space_ = false;
                }
            }
            else if ( tagname == "title" ) {
                QString title;
                while ( state < (int)source.length() ) {
                    if ( hasPrefix( source, state, QChar('<') ) &&
                         hasPrefix( source, state+1, QChar('/') ) &&
                         parseCloseTag( source, state ) == "title" )
                        break;
                    title += source[ state ];
                    ++state;
                }
                attr.replace( "title", title );
                m_attr80 = attr;
            }
            else if ( tagname == "table" ) {
                /* PROVIDE_DUMMY */
                if ( par->m_firstChild84 && !par2 ) {
                    par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                    CTextParagraph* it = par->m_firstChild84;
                    while ( it->m_nextSibling92 )
                        it = it->m_nextSibling92;
                    it->m_nextSibling92 = par2;
                    par2->m_prevSibling88 = it;
                }
                int reserved_id = s_paragraphId++;
                CTextCharFormat nfmt( fmt.makeTextFormat( nstyle, attr ) );
                custom = parseTable( attr, nfmt, source, state );
                (par2?par2:par)->m_rich60.append( "", fmt.makeTextFormat( nstyle, attr, custom ) );
                (par2?par2:par)->m_rich60.append( "\n", fmt );
                if ( custom->placeInline() ) {
                    // inline tables need to be at the end of a paragraph for proper selection handling
                    if ( !par->m_rich60.isEmpty() ){
                        par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                        par2->m_id108 = reserved_id;
                        par2->m_rich60 = par->m_rich60;
                        par->m_rich60.clear();
                        par->m_firstChild84 = par2;
                    }
                    par2 = 0;
                }
                /* CLOSE_TAG */
                (void) eatSpace(source, state);
                int recoverPos = state;
                m_flag124 = (hasPrefix(source, state, QChar('<'))
                         && hasPrefix(source, state+1, QChar('/'))
                         && eatCloseTag(source, state, tagname) );
                if (!m_flag124) {
                    state = recoverPos;
                    m_flag124 = true;
                    return true;
                }
                (void) eatSpace( source, state );
                space_ = false;
            }
            else if (nstyle->displayMode() == QStyleSheetItem::DisplayBlock
                || nstyle->displayMode() == QStyleSheetItem::DisplayListItem
                || nstyle->displayMode() == QStyleSheetItem::DisplayNone
                ) {

                if ( !par->m_rich60.isEmpty() ){
                    par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                    par2->m_rich60 = par->m_rich60;
                    par2->m_rich60.append( "\n", fmt );
                    par->m_rich60.clear();
                    par->m_firstChild84 = par2;
                }

                CTextParagraph* subparagraph = new CTextParagraph( par, m_dict4, fmt.makeTextFormat(nstyle,attr), nstyle, attr );

                if ( par == this && !par->m_firstChild84 && m_rich60.isEmpty() )
                    m_attr80 = attr; // propagate attributes

                bool recover = false;
                space_ = false;
                if (parse( subparagraph, nstyle, 0, subparagraph->m_fmt8, source, state,
                           nstyle->whiteSpaceMode() != QStyleSheetItem::WhiteSpaceNormal?
                           nstyle->whiteSpaceMode() : wsm) ) {
                    (void) eatSpace(source, state);
                    int recoverPos = state;
                    m_flag124 = (hasPrefix(source, state, QChar('<'))
                             && hasPrefix(source, state+1, QChar('/'))
                             && eatCloseTag(source, state, tagname) );
                    // sloppy mode, warning was done in eatCloseTag
                    if (!m_flag124) {
                        state = recoverPos;
                        m_flag124 = true;
                        recover = true;
                    }
                }
                if ( subparagraph->m_item76->displayMode() == QStyleSheetItem::DisplayNone ) {
                    // delete invisible paragraphs
                    delete subparagraph;
                } else {
                    // connect visible paragraphs
                    if ( !par->m_firstChild84 )
                        par->m_firstChild84 = subparagraph;
                    else {
                        CTextParagraph* it = par->m_firstChild84;
                        while ( it->m_nextSibling92 )
                            it = it->m_nextSibling92;
                        it->m_nextSibling92 = subparagraph;
                        subparagraph->m_prevSibling88 = it;
                    }
                    par2 = 0;
                }

                if ( recover ) {
                    /* ENSURE_ENDTOKEN */
                    if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                         || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                        (par2?par2:par)->m_rich60.append( "\n", fmt );
                    }
                    return true; // sloppy, we could return false to abort
                }
                (void) eatSpace(source, state);
                space_ = false;
            }
            else { // containers and empty tags
                if ( parse( par, nstyle, par2, fmt.makeTextFormat(nstyle, attr), source, state,
                            nstyle->whiteSpaceMode() != QStyleSheetItem::WhiteSpaceNormal?
                            nstyle->whiteSpaceMode() : wsm) ) {
                    /* CLOSE_TAG */
                    (void) eatSpace(source, state);
                    int recoverPos = state;
                    m_flag124 = (hasPrefix(source, state, QChar('<'))
                             && hasPrefix(source, state+1, QChar('/'))
                             && eatCloseTag(source, state, tagname) );
                    if (!m_flag124) {
                        state = recoverPos;
                        m_flag124 = true;
                        return true;
                    }
                    if ( par->m_firstChild84 && par->lastChild()->m_item76 == m_rootItem144 )
                        par2 = par->lastChild();
                    else
                        par2 = 0;
                    if ( wsm != QStyleSheetItem::WhiteSpacePre && !space_ )
                        space_ = !eatSpace( source, state ); // start of line, eat space
                }
            }
        }
        else { // plain text
            if ( par->m_firstChild84 && !par2 ) {
                par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                CTextParagraph* it = par->m_firstChild84;
                while ( it->m_nextSibling92 )
                    it = it->m_nextSibling92;
                it->m_nextSibling92 = par2;
                par2->m_prevSibling88 = it;
            }
            QString word = parsePlainText( source, state, wsm, true );
            if (m_flag124){
                (par2?par2:par)->m_rich60.append( word, fmt );
                space_ = word[(int)word.length()-1] != ' ';
            }
        }
    }
    /* ENSURE_ENDTOKEN */
    if ( item->displayMode() == QStyleSheetItem::DisplayBlock
         || item->displayMode() == QStyleSheetItem::DisplayListItem ){
        (par2?par2:par)->m_rich60.append( "\n", fmt );
    }
    return true;
}

QString CRichText::parseOpenTag(const QString& source, int& pos,
                                QMap<QString, QString>& attrs, bool& b)
{
    /* vendor @0x50757c (5168 B, 1288 inst) — round 8dw, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :1218-1290 (QRichText::parseOpenTag — the machine matches the
     * source at every spot-checked leg: the entry's *b = 0 @0x5075e8 +
     * pos = pos+1 @0x5075e4 + the hasPrefix(doc, pos+1, '!') @0x5075cc
     * (the QChar temp {0,33} @sp+48/49); the "--" QString temp @sp+56 +
     * the hasPrefix#2(doc, pos+2, "--") @0x50762c (str@5d085c); the
     * '=' branch: the pos++ @0x5078e4 + **eatSpace(doc, pos, FALSE)**
     * @0x5078e8 (the a3 = zero delay slot @0x5078fc ≡ the source's
     * 2-arg call → the includeNbsp = FALSE default — qrichtext_p.h's
     * `bool eatSpace(const QString&, int&, bool includeNbsp = FALSE)`)
     * + parseWord(doc, pos, TRUE, FALSE) for the value @0x507914 (the
     * stack args [sp+16] = 1 / [sp+20] = 0 @0x507904-0c); the statics:
     * **s_true @0x647ED8 = fromLatin1("true")** (the guard pair
     * @0x508314-0x50838c + the atexit thunk) + **term @0x647EDC =
     * fromLatin1("/>")** (the pair @0x508390-0x508408 — str@5d0714) —
     * the two function-local statics (the source's `static QString
     * term` + `static QString s_true` — declared mid-function after the
     * tag parseWord); the "-->" fromLatin1 @0x508208 (the comment
     * branch's NON-static `QString pref`); the attr.insert INLINED
     * (the QMapPrivateBase::rebalance @0x507f60 + the operator< ×3 +
     * the new(12) node blocks @0x5079bc/0x5079ec/0x507a60 + the
     * insertSingle surgery — the skeleton's attr.insert() = the
     * library call — same behavior); the terminator eats: the
     * eat('/') @0x507d7c + eat('>') @0x507da8 (the emptyTag path) /
     * the eat('>') @0x5081d0 (the normal path); the error-recovery
     * lookAhead('>') scan @0x5084a8 (NO valid check — the source's own).
     *
     * **THE MEMBER MAPPING (the source → the skeleton)**: valid =
     * **m_flag124** (the sticky flag — CORroborated by the eatCloseTag
     * source @qrichtext.cpp:1305-1320 matching the 8bq implementation
     * leg for leg: the warn1/warn2 "QText Warning: Document not valid"
     * messages + the `valid = valid && tag == open` ≡ the skeleton's
     * if/else) + sheet_ = m_ss136. **space_ = the STATIC bool member**
     * (qrichtext_p.h: `static bool space_` — the init's `space_ = FALSE`
     * @0x5149cc writes the byte via got[0x644F90] = **0x647EC0 = the
     * SAME ADDRESS as parseWord's term-static __cxa_guard** (the 8du
     * discovery) — THE ALIASING: the vendor's `space_ = FALSE` (init +
     * parse's `space_ = !eatSpace(...)`) resets parseWord's term guard
     * → the next parseWord re-initializes its term static (the leak +
     * atexit accumulation — the 8du quirk, now EXPLAINED: it is not
     * init-only — EVERY space_ = 0 write re-arms the guard; the
     * skeleton's separate function-local statics do not alias (the
     * documented deviation — the term VALUE stays "/>" either way,
     * unobservable)). The skeleton's `static char space_` = the vendor's
     * `static bool space_` (the byte ops ✓).
     *
     * THE TRANSCRIPTION (the source verbatim, the skeleton's names:
     * doc→source, attr→attrs, emptyTag→b, valid→m_flag124): */
    b = FALSE;
    pos++;
    if ( hasPrefix(source, pos, '!') ) {
        if ( hasPrefix( source, pos+1, "--")) {
            pos += 3;
            // eat comments
            QString pref = QString::fromLatin1("-->");
            while ( m_flag124 && !hasPrefix(source, pos, pref )
                        && pos < int(source.length()) )
                pos++;
            if ( m_flag124 && hasPrefix(source, pos, pref ) ) {
                pos += 3;
                eatSpace(source, pos, TRUE);
            }
            else
                m_flag124 = FALSE;
            b = TRUE;
            return QString::null;
        }
        else {
            // eat strange internal tags
            while ( m_flag124 && !hasPrefix(source, pos, QChar('>')) && pos < int(source.length()) )
                pos++;
            if ( m_flag124 && hasPrefix(source, pos, QChar('>')) ) {
                pos++;
                eatSpace(source, pos, TRUE);
            }
            else
                m_flag124 = FALSE;
            return QString::null;
        }
    }

    QString tag = parseWord(source, pos, TRUE, TRUE);
    eatSpace(source, pos, TRUE);
    static QString term = QString::fromLatin1("/>");
    static QString s_true = QString::fromLatin1("true");

    while (m_flag124 && !lookAhead(source, pos, '>')
            && ! (b = hasPrefix(source, pos, term) ))
    {
        QString key = parseWord(source, pos, TRUE, TRUE);
        eatSpace(source, pos, TRUE);
        if ( key.isEmpty()) {
            // error recovery
            while ( pos < int(source.length()) && !lookAhead(source, pos, '>'))
                pos++;
            break;
        }
        QString value;
        if (hasPrefix(source, pos, QChar('=')) ){
            pos++;
            eatSpace(source, pos);
            value = parseWord(source, pos, TRUE, FALSE);
        }
        else
            value = s_true;
        attrs.insert(key, value );
        eatSpace(source, pos, TRUE);
    }

    if (b) {
        eat(source, pos, '/');
        eat(source, pos, '>');
    }
    else
        eat(source, pos, '>');

    return tag;
}

/* ---- round 8dx — the parseTable support (the vendor qrichtext.cpp:
 * 711-719 — the static helper; the machine INLINES it into parseTable
 * as the QGList first/next walk @0x50fbe4/0x50fc58 + the raw cell word
 * reads ([cell+36] row, [cell+40] column, [cell+44] rowspan, [cell+48]
 * colspan — the 8dx accessor map) ---- */

static bool qt_is_cell_in_use( QList<CTextTableCell>& cells, int row, int col )
{
    for ( CTextTableCell* c = cells.first(); c; c = cells.next() ) {
        if ( row >= c->row() && row < c->row() + c->rowspan()
             && col >= c->column() && col < c->column() + c->colspan() )
            return TRUE;
    }
    return FALSE;
}

CTextCustomItem* CRichText::parseTable(const QMap<QString, QString>& attr,
                                       const CTextCharFormat& fmt,
                                       const QString& source, int& pos)
{
    /* vendor @0x50f31c (5568 B, 1392 inst) — round 8dx, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :721-793 (QRichText::parseTable — transcribed verbatim; doc →
     * source, valid → m_flag124, contxt → m_context128, factory_ →
     * m_factory140, sheet_ → m_ss136). THE MACHINE MATCHES at every
     * spot-checked leg:
     *   - the table = new CTextTable(attr) @0x50f358 (the new — the
     *     8cy sizeof-100 map);
     *   - tablebgcolor = attr["bgcolor"] (the const operator[] descent
     *     @0x50f414/0x50f45c + the copy ctor @0x50f484);
     *   - the multicells QList<CTextTableCell> (the QGList() @0x50f4e0
     *     — the Qt2 type-erased QList : QGList (qlist.h:46 — the
     *     template type only casts first()/next() to type* — the
     *     source's QList<QTextTableCell> holds POINTERS: the
     *     append(cell) takes the const type* ✓ the skeleton compiles
     *     the source verbatim);
     *   - (void) eatSpace(doc, pos) @0x50f520 with **a3 = ZERO**
     *     @0x50f534 (the includeNbsp = FALSE default — the 8dw
     *     declaration default);
     *   - the loop: the hasPrefix '<' @0x50f56c / the '/' @0x50f72c /
     *     the parseCloseTag @0x50f758 / the "table" compare (str@
     *     5d0894) @0x50f7e0-7ec → **pos = beforePos + return table**;
     *     the parseOpenTag @0x50f8c0 / the "tr" (str@5d089c) @0x50f944
     *     / the "td" (str@5d08a0) @0x50fbbc / the "th" (str@5d08a4)
     *     @0x510028;
     *   - the qt_is_cell_in_use INLINED: the QGList::first @0x50fbe4 +
     *     the next @0x50fc58 + the raw reads [cell+36] row / [cell+44]
     *     rowspan / [cell+40] column / [cell+48] colspan @0x50fbfc-
     *     0x50fc50 (the 8dx accessor map ≡);
     *   - sheet_->item(tagname) @0x50fc8c — **the CONST overload
     *     (_ZNK11QStyleSheet4itemERK7QString)** — the skeleton's
     *     m_ss136 is NON-const (QStyleSheet*) → the call-site cast to
     *     bind the const overload (the two overloads are behaviorally
     *     identical — qstylesheet.cpp:1140-1152: the name.isNull() →
     *     0 guard + the styles[name] lookup — but the machine's symbol
     *     is the const one);
     *   - the fmt.makeTextFormat(s, attr2, 0) @0x50fedc (the 8dt
     *     implementation — the sret local + the CTextCharFormat D1
     *     @0x50ff68 after the cell-ctor call);
     *   - **the new(68) + the cell-ctor call @0x50ff04-0x50ff48** (the
     *     11-arg mangled ctor — the header's 2091 "li a0,68" note —
     *     the STUB (the chain gate-dead via parse()));
     *   - the colspan<2/rowspan append check (the [cell+48] slti @
     *     0x50ff78-84) + the QGList::append @0x50ff8c + the **col +=
     *     cell->colspan()-1** @0x50ffa0-ffb8 (the [sp+212] col +
     *     [cell+48] - 1);
     *   - the valid byte-load (the lbu [this+124] @0x50f540 — the
     *     sticky-flag loop guard).
     * The DEPENDENCY STUBS: the CTextTable 1-arg ctor (the 8cy
     * field-init — the attr parse pending) + the cell-ctor STUB (the
     * m_rich28 = 0 — the vendor's new(156) + the CRichText 9-arg ctor
     * @0x515188 pending — the parse-family round). The eatSpace
     * includeNbsp=FALSE corner (the NBSP stop — the source's own
     * condition vs the skeleton's consume-while-isSpace + the machine's
     * stale-s3 quirk — the 8bg documented deviation). */
    CTextTable* table = new CTextTable( attr );
    int row = -1;
    int col = -1;

    QString rowbgcolor;
    QString rowalign;
    QString tablebgcolor = attr["bgcolor"];

    QList<CTextTableCell> multicells;

    QString tagname;
    (void) eatSpace(source, pos);
    while ( m_flag124 && pos < int(source.length()) ) {
        int beforePos = pos;
        if (hasPrefix(source, pos, QChar('<')) ){
            if (hasPrefix(source, pos+1, QChar('/'))) {
                tagname = parseCloseTag( source, pos );
                if ( tagname == "table" ) {
                    pos = beforePos;
                    return table;
                }
            } else {
                QMap<QString, QString> attr2;
                bool b = FALSE;
                tagname = parseOpenTag( source, pos, attr2, b );
                if ( tagname == "tr" ) {
                    rowbgcolor = attr2["bgcolor"];
                    rowalign = attr2["align"];
                    row++;
                    col = -1;
                }
                else if ( tagname == "td" || tagname == "th" ) {
                    col++;
                    while ( qt_is_cell_in_use( multicells, row, col ) ) {
                        col++;
                    }

                    if ( row >= 0 && col >= 0 ) {
                        const QStyleSheetItem* s =
                            ((const QStyleSheet*)m_ss136)->item(tagname);
                        if ( !attr2.contains("bgcolor") ) {
                            if (!rowbgcolor.isEmpty() )
                                attr2["bgcolor"] = rowbgcolor;
                            else if (!tablebgcolor.isEmpty() )
                                attr2["bgcolor"] = tablebgcolor;
                        }
                        if ( !attr2.contains("align") ) {
                            if (!rowalign.isEmpty() )
                                attr2["align"] = rowalign;
                        }
                        CTextTableCell* cell  = new CTextTableCell( table, row, col,
                              attr2, s,
                              fmt.makeTextFormat( s, attr2, 0 ),
                              m_context128, *m_factory140, m_ss136, source, pos );
                        if ( cell->colspan() > 1 || cell->rowspan() > 1 )
                            multicells.append( cell );
                        col += cell->colspan()-1;
                    }
                }
            }

        } else {
            ++pos;
        }
    }
    return table;
}

QString CRichText::parseCloseTag(const QString& source, int& pos)
{
    /* vendor @0x4f8e3c (292 B) — FULLY DECODED (round 8bk):
     * *pos += 2 (skip "</" — @0x4f8e64-0x4f8e74);
     * QString ret = parseWord(source, pos, true, true) — the sret
     *   PASS-THROUGH (@0x4f8e8c — a0 = own sret, a1 = this, a2 =
     *   source, a3 = pos, [sp+16] = [sp+20] = 1; the result lands
     *   directly in parseCloseTag's return slot);
     * eatSpace(source, pos, true) (@0x4f8ea4 — a3 = 1 via the delay
     *   slot @0x4f8eb0);
     * eat(source, pos, QChar('>')) (@0x4f8ebc — the stack QChar
     *   {rw=0@32, cl=62@33} = QChar(0x003E) = '>' — the QChar
     *   {rw@0, cl@1} layout — the 8bk correction; the 8bh
     *   "byte-reversed" reading was WRONG);
     * return the parseWord result (v0 = s3 = sret @0x4f8edc).
     * The EH pad @0x4f8f00+ ([0x644E18] = _Unwind_Resume — 8bh). */
    pos += 2;
    QString ret = parseWord(source, pos, true, true);
    eatSpace(source, pos, true);
    eat(source, pos, QChar('>'));
    return ret;
}

int CRichText::eatCloseTag(const QString& source, int& pos,
                           const QString& name)
{
    /* vendor @0x4f8f60 (980 B) — FULLY DECODED (round 8bq),
     * call-flow-level:
     *   [sp+32] = parseCloseTag(source, pos) — consumes "</name>" and
     *     ADVANCES pos (@0x4f8fb0 — a0 = the sret local, a1 = this,
     *     a2 = source, a3 = pos);
     *   if (m_flag124 == 0):            (@0x4f8fc0 `bnez v0,0x4f91bc`
     *     — the "no close expected" state)
     *       m_ss136->error(sprintf(
     *         "QText Warning: Document not valid ( '%s' not closing #%d)",
     *         name.ascii(), pos));      (@0x4f8ff0-0x4f903c — the warn
     *         QString is built at [sp+36] (init'd to shared_null.d +
     *         ref++ @0x4f8fe4-0x4fec), error() via QStyleSheet's
     *         vtable slot 17 = error(QString const&) (the libqte
     *         reloc @0x52d9d4); the vendor does NOT null-check
     *         m_ss136 — see the LATENT-NULL note below);
     *       m_flag124 = 1;              (@0x4f9058 — control flow:
     *         the reload @0x4f9088 + bnez reaches the compare)
     *   the compare (@0x4f91bc — operator==(parsed, name), the
     *   _ZeqRK7QStringS1_ stub) — ALWAYS runs (both legs converge):
     *     if (parsed == name):  m_flag124 = 1;   (@0x4f920c)
     *     else:                 m_flag124 = 0;   (@0x4f91dc)
     *           m_ss136->error(sprintf(
     *             "QText Warning: Document not valid ( '%s' not closed
     *              before '%s' #%d)",
     *             name.ascii(), parsed.ascii(), pos));
     *                                    (@0x4f90a8-0x4f9128 — *pos is
     *         the 3rd vararg via the stack slot [sp+16] @0x4f90f0);
     *   return m_flag124;                (@0x4f9194 v0 = s0 = the
     *     reload [this+124] @0x4f9150) — 1 = matched, 0 = mismatch
     *     (the caller's beqz v0 path).
     * The net: return == (parsed == name); warn1 fires iff the
     * INITIAL m_flag124 == 0; warn2 fires iff parsed != name (so both
     * can fire). The QString refcount dance (the shared_null.data
     * ref++ @0x4f8fe8 / the deleteSelf tails) is the vendor compiler's
     * lowering of the sprintf temporaries — the skeleton's real
     * QString manages its own refs. The EH pads NOT reproduced.
     *
     * LATENT-NULL (vendor quirk, reproduced literally): the 6-arg
     * ctor ZEROES m_ss136/m_factory140 after init() (the vendor
     * @0x517848-0x51784c `sw zero,136/140(s1)`; the skeleton's
     * 6-arg ctor lines 216-217 match) — so m_ss136 is NULL once the
     * object is built, and this error() path would null-deref IF
     * reached. It is NOT reached in the skeleton: eatCloseTag is only
     * called from parse(), which is still a stub. In the vendor the
     * path is the malformed-HTML recovery (likely never hit on valid
     * input, or m_ss136 is re-established before parse — unresolved).
     * Reproduced literally (no guard) per the vendor-quirk policy. */
    QString parsed = parseCloseTag(source, pos);
    if (m_flag124 == 0) {
        QString warn;
        warn.sprintf(
            "QText Warning: Document not valid ( '%s' not closing #%d)",
            name.ascii(), pos);
        m_ss136->error(warn);
        m_flag124 = 1;
    }
    if (parsed == name) {
        m_flag124 = 1;
    } else {
        m_flag124 = 0;
        QString warn;
        warn.sprintf(
            "QText Warning: Document not valid ( '%s' not closed "
            "before '%s' #%d)",
            name.ascii(), parsed.ascii(), pos);
        m_ss136->error(warn);
    }
    return m_flag124;
}

QString CRichText::parseWord(const QString& source, int& pos, bool b1, bool b2)
{
    /* vendor @0x4f87dc (1632 B, 408 inst) — round 8du, IMPLEMENTED.
     * The word/tag-name/quoted-value parser. The FULL decode:
     *
     * ENTRY: sret = the null QString (the shared_null ref++ dance
     * @0x4f8814-0x4f8850 — the makeSharedNull leg @0x4f8d34 when
     * shared_null.data == 0 = the Qt2 lazy-null idiom — the
     * skeleton's QString default ctor handles it automatically).
     *
     * THE QUOTE PATH (0x4f8854-0x4f8874 → 0x4f8b34): the FIRST char
     * read is UNGUARDED (the raw d->unicode[pos] — the d==0 leg
     * @0x4f884c loads the &QChar::null GOT slot 0x64743C which is
     * statically 0 with NO relocation (the undefined-weak link
     * artifact — the 8dt/§38ce resolution: qstring.h:502
     * `d ? d->unicode : &QChar::null`) — the deref would fault; the
     * path is dead while the sources are valid). cl == 34 ('"') &&
     * rw == 0 (the byte-split compare; rw != 0 → the normal path) →
     *   pos++ (skip the opening quote — 0x4f8b3c-0x4f8b40);
     *   while (pos < len): source[pos] == '"' (cl==34 && rw==0 —
     *     0x4f8b58-0x4f8b6c → 0x4f8ca0) → break; else ret += c,
     *     pos++;
     *   eat(source, pos, QChar('"')) (0x4f8bd4-0x4f8bf0 — the REAL
     *     eat call via lw t9 — consumes the closing quote with the
     *     sticky-flag semantics);
     *   → the TAIL directly (0x4f8bfc b 0x4f8a18 — **the b2 lower
     *     is SKIPPED on the quote path!**).
     *
     * THE FUNCTION-LOCAL STATIC (0x4f887c-0x4f888c → 0x4f8c04):
     * `lb v0,32480(0x640000)` = the byte @0x647EC0 — the skeleton's
     * **space_ IS the __cxa_guard object** of a function-local
     * `static QString = QString::fromLatin1("/>")` @0x647EC8 (the
     * 8bh "space_" identification CORRECTED: the guard @0x647EC0 +
     * the static @0x647EC8 — the init path @0x4f8c04-0x4f8d20 =
     * __cxa_guard_acquire + fromLatin1("/>") (str@5d0714) +
     * __cxa_guard_release + the atexit destructor registration
     * (the 0x4f9354 thunk via the [gp-32684] slot)). **CRichText::
     * init @0x5149cc ZEROES the guard** (`sb zero,0(v1)` — v1 =
     * [gp-30544] = got[0x644F90] = 0x647EC0 — statically resolved)
     * → the static RE-initializes on every init() (the old QString
     * leaks + another atexit entry — the vendor quirk; UNOBSERVABLE
     * — the value stays "/>"). The skeleton's function-local static
     * carries its own compiler guard — the init() reset of space_
     * cannot reach it (documented deviation; the skeleton's init
     * still zeroes space_ = the vendor's memory op mirror).
     * The static's USE: the hasPrefix#2 gate below (0x4f88d8-0x4f88
     * f4 — hasPrefix(source, pos, "/>")). The guard check hoists
     * BEFORE the loop in the vendor (even an empty word initializes
     * the static) — the skeleton's use-site guard skips that (the
     * init is side-effect-free beyond the value — unobservable).
     *
     * THE NORMAL PATH LOOP (0x4f8894 len-check → 0x4f88a8 head):
     * while (pos < len):
     *   b1: source[pos] == '>' (cl==62 && rw==0 — 0x4f88bc-0x4f88
     *     d0) → break; hasPrefix(source, pos, "/>") (0x4f88d8 —
     *     the STRICT-< quirk version — a "/>" ending exactly at the
     *     end is REJECTED) → break;   [the XHTML empty-element tag]
     *   source[pos] == '<' (0x4f891c-0x4f8928 → 0x4f8a74: rw==0 →
     *     break; rw!=0 → the '=' check) → break;
     *   source[pos] == '=' (0x4f8938-0x4f894c → 0x4f8aa0) → break;
     *   source[pos].isSpace() (the QChar::isSpace stub call
     *     0x4f895c-0x4f8974) → break;
     *   source[pos] == '&' (0x4f899c-0x4f89ac → 0x4f8abc: rw!=0 →
     *     the append) → **ret += parseHTMLSpecialChar(source, pos)**
     *     (the sret buffer @sp+26 — 0x4f8ac4-0x4f8af0; parseHTML-
     *     SpecialChar ADVANCES pos) → the len re-check → loop
     *     (0x4f8b04 b 0x4f8894 — **no pos++ here**);
     *   else: ret += source[pos] (the QChar temp @sp+24 — the
     *     operator+=(QChar) 0x4f89d8-0x4f89e0), pos++, loop.
     * After the loop: **b2 → ret = ret.lower()** (0x4f8a10 bnez s6
     * → 0x4f8c30: the lower() SRET temp @sp+32 + the operator= +
     * the temp release).
     *
     * THE TAIL (0x4f8a18-0x4f8a40 — BOTH paths converge): the
     * STICKY-FLAG update — **m_flag124 = m_flag124 && (pos <= len)**
     * with the BYTE ops (the lbu @0x4f8a18 / the sb @0x4f8a40 —
     * only the low byte; the int m_flag124 only ever holds 0/1 →
     * equivalent; the flag==0 leg stores 0 via the 0x4f8a24 delay).
     * The flag feeds eat/hasPrefix#1 (the sticky chain). Return
     * v0 = s3 (0x4f8a48).
     *
     * The d==0 fallbacks (0x4f8b24/0x4f8a84/0x4f8ab0/0x4f8b0c/
     * 0x4f8b18/0x4f8ca8) all load the zero &QChar::null slot →
     * the latent-fault family (the §38ce resolution) — the skeleton
     * uses at()/length() (the OOB edges documented at eat). The EH
     * pads @0x4f8d5c+ NOT reproduced. */
    static QString stopMarker = QString::fromLatin1("/>");
        /* the function-local static — the vendor's guard@0x647EC0 +
         * static@0x647EC8 (see the comment block above) */
    QString ret;                      /* the null init (sret @0x4f883c) */
    if (source.at(pos) == '"') {      /* the quote path — the vendor's
                                       * raw read is unguarded; at()
                                       * → QChar::null on OOB (the
                                       * documented deviation) */
        pos++;                        /* 0x4f8b3c — skip the opening quote */
        while (pos < (int)source.length()) {
            QChar c = source.at(pos);
            if (c == '"')             /* 0x4f8b58-0x4f8b6c → 0x4f8ca0 */
                break;
            ret += c;                 /* 0x4f8b84 — operator+=(QChar) */
            pos++;
        }
        eat(source, pos, QChar('"')); /* 0x4f8bd4 — the closing quote */
        /* → the tail (the b2 lower SKIPPED — 0x4f8bfc) */
    } else {
        while (pos < (int)source.length()) {
            QChar c = source.at(pos);
            if (b1) {
                if (c == '>')         /* 0x4f88bc-0x4f88d0 */
                    break;
                if (hasPrefix(source, pos, stopMarker))
                    break;            /* 0x4f88d8 — the "/>" gate */
            }
            if (c == '<')             /* 0x4f891c-0x4f8928 */
                break;
            if (c == '=')             /* 0x4f8938-0x4f894c */
                break;
            if (c.isSpace())          /* 0x4f895c-0x4f8974 */
                break;
            if (c == '&') {           /* 0x4f899c-0x4f89ac */
                ret += parseHTMLSpecialChar(source, pos);
                continue;             /* 0x4f8b04 — NO pos++ (the callee
                                       * advances pos) */
            }
            ret += c;                 /* 0x4f89d8 */
            pos++;
        }
        if (b2)
            ret = ret.lower();        /* 0x4f8c30 — the temp + operator= */
    }
    /* the tail @0x4f8a18 — the sticky-flag update (the byte-op quirk) */
    m_flag124 = m_flag124 && (pos <= (int)source.length());
    return ret;
}

/* ---- round 8dv — the HTML entity table (the 8bu "container tangle"
 * RESOLVED via the SOURCE: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
 * :812-824 (html_map + qt_cleanup_html_map + map_insert) + 826-1091
 * (htmlMap — the 258-entry table transcribed VERBATIM from the vendor
 * source lines 831-1088: AElig 0x00c6 → zwnj 0x200c). MACHINE-VERIFIED:
 * the insert blocks @0x4f3a50+ match the source order exactly (the
 * `li v0,IMM` = the cl byte — the DECIMAL immediates (the 8dt lesson:
 * 43 = '+', not 'C') + the `sb` rw (0, or 3 for the Greek entries via
 * the hoisted `li s2,3`) ≡ QChar(hex); the name strings @0x5cffc8+ in
 * insertion order). The outlined map_insert @0x4f3208 (453 inst) = the
 * QCString(str) ctor + the QMap::insert DETACH (the ref>=2 copy dance —
 * DEAD for the static map: its ref stays 1) + the tree insert. ---- */

static QMap<QCString, QChar> *html_map = 0;   /* the vendor @0x647EEC (.bss) */

static void qt_cleanup_html_map()
{
    delete html_map;
    html_map = 0;
}

/* "Avoid bloat from excessive inlining." — the vendor comment
 * @qrichtext.cpp:819. */
static void map_insert(QMap<QCString, QChar>* map, const char* str, const QChar& ch)
{
    map->insert(str,ch);
}

QMap<QCString, QChar> *htmlMap();   /* the vendor: _Z7htmlMapv — global T
 * @0x4f391c; the ONLY two callers in the VLE binary = the 0x4f653c /
 * 0x4f671c slot loads = parseHTMLSpecialChar's two htmlMap() calls (the
 * source's find + end) — file-local usage in the skeleton (the same TU) */

// static ####################   (the vendor comment — kept)
QMap<QCString, QChar> *htmlMap()
{
    if ( !html_map ){
        html_map = new QMap<QCString, QChar>;
        qAddPostRoutine( qt_cleanup_html_map );

        map_insert( html_map,  "AElig", 0x00c6 );
        map_insert( html_map,  "Aacute", 0x00c1 );
        map_insert( html_map,  "Acirc", 0x00c2 );
        map_insert( html_map,  "Agrave", 0x00c0 );
        map_insert( html_map,  "Alpha", 0x0391 );
        map_insert( html_map,  "AMP", 38 );
        map_insert( html_map,  "Aring", 0x00c5 );
        map_insert( html_map,  "Atilde", 0x00c3 );
        map_insert( html_map,  "Auml", 0x00c4 );
        map_insert( html_map,  "Beta", 0x0392 );
        map_insert( html_map,  "Ccedil", 0x00c7 );
        map_insert( html_map,  "Chi", 0x03a7 );
        map_insert( html_map,  "Dagger", 0x2021 );
        map_insert( html_map,  "Delta", 0x0394 );
        map_insert( html_map,  "ETH", 0x00d0 );
        map_insert( html_map,  "Eacute", 0x00c9 );
        map_insert( html_map,  "Ecirc", 0x00ca );
        map_insert( html_map,  "Egrave", 0x00c8 );
        map_insert( html_map,  "Epsilon", 0x0395 );
        map_insert( html_map,  "Eta", 0x0397 );
        map_insert( html_map,  "Euml", 0x00cb );
        map_insert( html_map,  "Gamma", 0x0393 );
        map_insert( html_map,  "GT", 62 );
        map_insert( html_map,  "Iacute", 0x00cd );
        map_insert( html_map,  "Icirc", 0x00ce );
        map_insert( html_map,  "Igrave", 0x00cc );
        map_insert( html_map,  "Iota", 0x0399 );
        map_insert( html_map,  "Iuml", 0x00cf );
        map_insert( html_map,  "Kappa", 0x039a );
        map_insert( html_map,  "Lambda", 0x039b );
        map_insert( html_map,  "LT", 60 );
        map_insert( html_map,  "Mu", 0x039c );
        map_insert( html_map,  "Ntilde", 0x00d1 );
        map_insert( html_map,  "Nu", 0x039d );
        map_insert( html_map,  "OElig", 0x0152 );
        map_insert( html_map,  "Oacute", 0x00d3 );
        map_insert( html_map,  "Ocirc", 0x00d4 );
        map_insert( html_map,  "Ograve", 0x00d2 );
        map_insert( html_map,  "Omega", 0x03a9 );
        map_insert( html_map,  "Omicron", 0x039f );
        map_insert( html_map,  "Oslash", 0x00d8 );
        map_insert( html_map,  "Otilde", 0x00d5 );
        map_insert( html_map,  "Ouml", 0x00d6 );
        map_insert( html_map,  "Phi", 0x03a6 );
        map_insert( html_map,  "Pi", 0x03a0 );
        map_insert( html_map,  "Prime", 0x2033 );
        map_insert( html_map,  "Psi", 0x03a8 );
        map_insert( html_map,  "QUOT", 34 );
        map_insert( html_map,  "Rho", 0x03a1 );
        map_insert( html_map,  "Scaron", 0x0160 );
        map_insert( html_map,  "Sigma", 0x03a3 );
        map_insert( html_map,  "THORN", 0x00de );
        map_insert( html_map,  "Tau", 0x03a4 );
        map_insert( html_map,  "Theta", 0x0398 );
        map_insert( html_map,  "Uacute", 0x00da );
        map_insert( html_map,  "Ucirc", 0x00db );
        map_insert( html_map,  "Ugrave", 0x00d9 );
        map_insert( html_map,  "Upsilon", 0x03a5 );
        map_insert( html_map,  "Uuml", 0x00dc );
        map_insert( html_map,  "Xi", 0x039e );
        map_insert( html_map,  "Yacute", 0x00dd );
        map_insert( html_map,  "Yuml", 0x0178 );
        map_insert( html_map,  "Zeta", 0x0396 );
        map_insert( html_map,  "aacute", 0x00e1 );
        map_insert( html_map,  "acirc", 0x00e2 );
        map_insert( html_map,  "acute", 0x00b4 );
        map_insert( html_map,  "aelig", 0x00e6 );
        map_insert( html_map,  "agrave", 0x00e0 );
        map_insert( html_map,  "alefsym", 0x2135 );
        map_insert( html_map,  "alpha", 0x03b1 );
        map_insert( html_map,  "amp", 38 );
        map_insert( html_map,  "and", 0x22a5 );
        map_insert( html_map,  "ang", 0x2220 );
        map_insert( html_map,  "apos", 0x0027 );
        map_insert( html_map,  "aring", 0x00e5 );
        map_insert( html_map,  "asymp", 0x2248 );
        map_insert( html_map,  "atilde", 0x00e3 );
        map_insert( html_map,  "auml", 0x00e4 );
        map_insert( html_map,  "bdquo", 0x201e );
        map_insert( html_map,  "beta", 0x03b2 );
        map_insert( html_map,  "brvbar", 0x00a6 );
        map_insert( html_map,  "bull", 0x2022 );
        map_insert( html_map,  "cap", 0x2229 );
        map_insert( html_map,  "ccedil", 0x00e7 );
        map_insert( html_map,  "cedil", 0x00b8 );
        map_insert( html_map,  "cent", 0x00a2 );
        map_insert( html_map,  "chi", 0x03c7 );
        map_insert( html_map,  "circ", 0x02c6 );
        map_insert( html_map,  "clubs", 0x2663 );
        map_insert( html_map,  "cong", 0x2245 );
        map_insert( html_map,  "copy", 0x00a9 );
        map_insert( html_map,  "crarr", 0x21b5 );
        map_insert( html_map,  "cup", 0x222a );
        map_insert( html_map,  "curren", 0x00a4 );
        map_insert( html_map,  "dArr", 0x21d3 );
        map_insert( html_map,  "dagger", 0x2020 );
        map_insert( html_map,  "darr", 0x2193 );
        map_insert( html_map,  "deg", 0x00b0 );
        map_insert( html_map,  "delta", 0x03b4 );
        map_insert( html_map,  "diams", 0x2666 );
        map_insert( html_map,  "divide", 0x00f7 );
        map_insert( html_map,  "eacute", 0x00e9 );
        map_insert( html_map,  "ecirc", 0x00ea );
        map_insert( html_map,  "egrave", 0x00e8 );
        map_insert( html_map,  "empty", 0x2205 );
        map_insert( html_map,  "emsp", 0x2003 );
        map_insert( html_map,  "ensp", 0x2002 );
        map_insert( html_map,  "epsilon", 0x03b5 );
        map_insert( html_map,  "equiv", 0x2261 );
        map_insert( html_map,  "eta", 0x03b7 );
        map_insert( html_map,  "eth", 0x00f0 );
        map_insert( html_map,  "euml", 0x00eb );
        map_insert( html_map,  "euro", 0x20ac );
        map_insert( html_map,  "exist", 0x2203 );
        map_insert( html_map,  "fnof", 0x0192 );
        map_insert( html_map,  "forall", 0x2200 );
        map_insert( html_map,  "frac12", 0x00bd );
        map_insert( html_map,  "frac14", 0x00bc );
        map_insert( html_map,  "frac34", 0x00be );
        map_insert( html_map,  "frasl", 0x2044 );
        map_insert( html_map,  "gamma", 0x03b3 );
        map_insert( html_map,  "ge", 0x2265 );
        map_insert( html_map,  "gt", 62 );
        map_insert( html_map,  "hArr", 0x21d4 );
        map_insert( html_map,  "harr", 0x2194 );
        map_insert( html_map,  "hearts", 0x2665 );
        map_insert( html_map,  "hellip", 0x2026 );
        map_insert( html_map,  "iacute", 0x00ed );
        map_insert( html_map,  "icirc", 0x00ee );
        map_insert( html_map,  "iexcl", 0x00a1 );
        map_insert( html_map,  "igrave", 0x00ec );
        map_insert( html_map,  "image", 0x2111 );
        map_insert( html_map,  "infin", 0x221e );
        map_insert( html_map,  "int", 0x222b );
        map_insert( html_map,  "iota", 0x03b9 );
        map_insert( html_map,  "iquest", 0x00bf );
        map_insert( html_map,  "isin", 0x2208 );
        map_insert( html_map,  "iuml", 0x00ef );
        map_insert( html_map,  "kappa", 0x03ba );
        map_insert( html_map,  "lArr", 0x21d0 );
        map_insert( html_map,  "lambda", 0x03bb );
        map_insert( html_map,  "lang", 0x2329 );
        map_insert( html_map,  "laquo", 0x00ab );
        map_insert( html_map,  "larr", 0x2190 );
        map_insert( html_map,  "lceil", 0x2308 );
        map_insert( html_map,  "ldquo", 0x201c );
        map_insert( html_map,  "le", 0x2264 );
        map_insert( html_map,  "lfloor", 0x230a );
        map_insert( html_map,  "lowast", 0x2217 );
        map_insert( html_map,  "loz", 0x25ca );
        map_insert( html_map,  "lrm", 0x200e );
        map_insert( html_map,  "lsaquo", 0x2039 );
        map_insert( html_map,  "lsquo", 0x2018 );
        map_insert( html_map,  "lt", 60 );
        map_insert( html_map,  "macr", 0x00af );
        map_insert( html_map,  "mdash", 0x2014 );
        map_insert( html_map,  "micro", 0x00b5 );
        map_insert( html_map,  "middot", 0x00b7 );
        map_insert( html_map,  "minus", 0x2212 );
        map_insert( html_map,  "mu", 0x03bc );
        map_insert( html_map,  "nabla", 0x2207 );
        map_insert( html_map,  "nbsp", 0x00a0 );
        map_insert( html_map,  "ndash", 0x2013 );
        map_insert( html_map,  "ne", 0x2260 );
        map_insert( html_map,  "ni", 0x220b );
        map_insert( html_map,  "not", 0x00ac );
        map_insert( html_map,  "notin", 0x2209 );
        map_insert( html_map,  "nsub", 0x2284 );
        map_insert( html_map,  "ntilde", 0x00f1 );
        map_insert( html_map,  "nu", 0x03bd );
        map_insert( html_map,  "oacute", 0x00f3 );
        map_insert( html_map,  "ocirc", 0x00f4 );
        map_insert( html_map,  "oelig", 0x0153 );
        map_insert( html_map,  "ograve", 0x00f2 );
        map_insert( html_map,  "oline", 0x203e );
        map_insert( html_map,  "omega", 0x03c9 );
        map_insert( html_map,  "omicron", 0x03bf );
        map_insert( html_map,  "oplus", 0x2295 );
        map_insert( html_map,  "or", 0x22a6 );
        map_insert( html_map,  "ordf", 0x00aa );
        map_insert( html_map,  "ordm", 0x00ba );
        map_insert( html_map,  "oslash", 0x00f8 );
        map_insert( html_map,  "otilde", 0x00f5 );
        map_insert( html_map,  "otimes", 0x2297 );
        map_insert( html_map,  "ouml", 0x00f6 );
        map_insert( html_map,  "para", 0x00b6 );
        map_insert( html_map,  "part", 0x2202 );
        map_insert( html_map,  "percnt", 0x0025 );
        map_insert( html_map,  "permil", 0x2030 );
        map_insert( html_map,  "perp", 0x22a5 );
        map_insert( html_map,  "phi", 0x03c6 );
        map_insert( html_map,  "pi", 0x03c0 );
        map_insert( html_map,  "piv", 0x03d6 );
        map_insert( html_map,  "plusmn", 0x00b1 );
        map_insert( html_map,  "pound", 0x00a3 );
        map_insert( html_map,  "prime", 0x2032 );
        map_insert( html_map,  "prod", 0x220f );
        map_insert( html_map,  "prop", 0x221d );
        map_insert( html_map,  "psi", 0x03c8 );
        map_insert( html_map,  "quot", 34 );
        map_insert( html_map,  "rArr", 0x21d2 );
        map_insert( html_map,  "radic", 0x221a );
        map_insert( html_map,  "rang", 0x232a );
        map_insert( html_map,  "raquo", 0x00bb );
        map_insert( html_map,  "rarr", 0x2192 );
        map_insert( html_map,  "rceil", 0x2309 );
        map_insert( html_map,  "rdquo", 0x201d );
        map_insert( html_map,  "real", 0x211c );
        map_insert( html_map,  "reg", 0x00ae );
        map_insert( html_map,  "rfloor", 0x230b );
        map_insert( html_map,  "rho", 0x03c1 );
        map_insert( html_map,  "rlm", 0x200f );
        map_insert( html_map,  "rsaquo", 0x203a );
        map_insert( html_map,  "rsquo", 0x2019 );
        map_insert( html_map,  "sbquo", 0x201a );
        map_insert( html_map,  "scaron", 0x0161 );
        map_insert( html_map,  "sdot", 0x22c5 );
        map_insert( html_map,  "sect", 0x00a7 );
        map_insert( html_map,  "shy", 0x00ad );
        map_insert( html_map,  "sigma", 0x03c3 );
        map_insert( html_map,  "sigmaf", 0x03c2 );
        map_insert( html_map,  "sim", 0x223c );
        map_insert( html_map,  "spades", 0x2660 );
        map_insert( html_map,  "sub", 0x2282 );
        map_insert( html_map,  "sube", 0x2286 );
        map_insert( html_map,  "sum", 0x2211 );
        map_insert( html_map,  "sup1", 0x00b9 );
        map_insert( html_map,  "sup2", 0x00b2 );
        map_insert( html_map,  "sup3", 0x00b3 );
        map_insert( html_map,  "sup", 0x2283 );
        map_insert( html_map,  "supe", 0x2287 );
        map_insert( html_map,  "szlig", 0x00df );
        map_insert( html_map,  "tau", 0x03c4 );
        map_insert( html_map,  "there4", 0x2234 );
        map_insert( html_map,  "theta", 0x03b8 );
        map_insert( html_map,  "thetasym", 0x03d1 );
        map_insert( html_map,  "thinsp", 0x2009 );
        map_insert( html_map,  "thorn", 0x00fe );
        map_insert( html_map,  "tilde", 0x02dc );
        map_insert( html_map,  "times", 0x00d7 );
        map_insert( html_map,  "trade", 0x2122 );
        map_insert( html_map,  "uArr", 0x21d1 );
        map_insert( html_map,  "uacute", 0x00fa );
        map_insert( html_map,  "uarr", 0x2191 );
        map_insert( html_map,  "ucirc", 0x00fb );
        map_insert( html_map,  "ugrave", 0x00f9 );
        map_insert( html_map,  "uml", 0x00a8 );
        map_insert( html_map,  "upsih", 0x03d2 );
        map_insert( html_map,  "upsilon", 0x03c5 );
        map_insert( html_map,  "uuml", 0x00fc );
        map_insert( html_map,  "weierp", 0x2118 );
        map_insert( html_map,  "xi", 0x03be );
        map_insert( html_map,  "yacute", 0x00fd );
        map_insert( html_map,  "yen", 0x00a5 );
        map_insert( html_map,  "yuml", 0x00ff );
        map_insert( html_map,  "zeta", 0x03b6 );
        map_insert( html_map,  "zwj", 0x200d );
        map_insert( html_map,  "zwnj", 0x200c );
    }
    return html_map;
}

QChar CRichText::parseHTMLSpecialChar(const QString& doc, int& pos)
{
    /* vendor @0x4f6334 (1952 B, 488 inst) — round 8dv, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :1093-1124 (QRichText::parseHTMLSpecialChar — the VLE's CRichText
     * build compiles this code; the machine matches the source line for
     * line — the 8bu "container tangle" was the QMap internals, now
     * resolved via the source + the htmlMap table above). THE VERBATIM
     * TRANSCRIPTION + the per-leg machine verification:
     *
     *   QCString s;                  the name builder @sp+32 (the
     *                                QCString = {QCString vptr@0,
     *                                QGArray shd@4} — the shd read
     *                                @sp+36 = the QGArray shd pointer)
     *   pos++;                       0x4f639c — skip the '&' (s3 =
     *                                recoverpos = pos+1)
     *   int recoverpos = pos;        (s3)
     *   while (pos < len && doc.unicode()[pos] != ';' &&
     *          !doc.unicode()[pos].isSpace() &&
     *          pos < recoverpos + 6)   — the FOUR conditions in the
     *          source order = the machine's: the len slt @0x4f63a8
     *          (entry) / the ';' cl==59 check @0x4f63d8 / the isSpace
     *          stub call @0x4f63f8 / the window `pos < recoverpos + 6`
     *          @0x4f6408-0x4f6418 (the s3+6 vs [s2] slt — **the 6-char
     *          name window**); the append `s += doc.unicode()[pos]`
     *          = QCString::operator+=(char) @0x4f6450 (the _ZN8QCString
     *          pLEc stub) via the QChar→char conversion = **latin1() =
     *          `rw ? 0 : cl`** (qstring.h:149) — the machine's rw!=0 →
     *          append '\0' @0x4f643c-0x4f645c / rw==0 → append cl
     *          @0x4f68e8 legs ≡ **the NUL-append quirk for non-ASCII —
     *          automatic via the source form**; the unicode() reads are
     *          the RAW pointer arithmetic (doc.unicode() = `d ? d->unicode
     *          : &QChar::null` — qstring.h:502 — the d==0 legs load the
     *          zero &QChar::null GOT slot 0x64743C = the §38ce latent-
     *          fault family; and the exit check @0x4f6488 re-reads
     *          source[pos] UNGUARDED — the pos==len OOB read is the
     *          source's own (transcribed literally))
     *   if (doc.unicode()[pos] != ';' && !isSpace) { pos = recoverpos;
     *          return '&'; }         0x4f6488-0x4f64a8/0x4f6884 — the
     *                                fail path: [s2] = s3 (pos =
     *                                recoverpos — the 0x4f688c store) +
     *                                sret = '&' (the {0,38} bytes)
     *   pos++;                       0x4f64f0 — consume the terminator
     *                                (';' or the space — the space is
     *                                CONSUMED)
     *   if (s.length() > 1 && s[0] == '#')   — s.length() = the INLINE
     *                                qstrlen(data()) (qcstring.h:280-281)
     *                                ≡ the machine's strlen call
     *                                @0x4f64f4 (the vendor's qcstring.h
     *                                also #defines strlen→qstrlen — the
     *                                QT_GENUINE_STR diff — semantically
     *                                identical for the non-null data);
     *                                s[0] = QArray<char>::operator[](0)
     *                                (vendor qarray.h:96 — the repo
     *                                header is IDENTICAL) → QGArray::at(0)
     *                                → the CHECK_RANGE len==0 →
     *                                msg_index(0) leg @0x4f6514-0x4f651c
     *                                — **DEAD** (strlen >= 2 implies
     *                                len >= 2; the skeleton build has no
     *                                CHECK_RANGE — the same reachable
     *                                behavior); the data[0] == '#' (35)
     *                                check @0x4f6524-0x4f6534
     *       int num = s.mid(1).toInt();   0x4f699c — the QCString::mid(1,
     *                                -1) SRET temp @sp+24 + toInt(0)
     *       if (num == 151) return '-';   0x4f69f0-0x4f6a24 — **the
     *                                "### hack for designer manual"**:
     *                                151 = em-dash (0x97 in cp1252!) —
     *                                num==151 → sret = '-' (the {0,45})
     *       return num;              0x4f69fc-0x4f6a10 — sret = {rw =
     *                                num>>8, cl = num} ≡ QChar((uint)num)
     *                                (the int→QChar conversion — the
     *                                vendor header resolved it; the
     *                                skeleton transcribes `return num;`
     *                                — gcc 4.1.2 accepts it, verified)
     *   QMap<QCString,QChar>::Iterator it = htmlMap()->find(s);
     *   if (it != htmlMap()->end()) return *it;
     *                                — **THE TWO htmlMap() CALLS** = the
     *                                machine's 0x4f653c (find) +
     *                                0x4f671c (end); the non-const
     *                                Iterator find()/end() → the DETACH
     *                                (the ref>=2 copy dance @0x4f654c-
     *                                0x4f6660/0x4f672c-0x4f6840 — DEAD
     *                                for the static map: its ref stays 1
     *                                → the bnez @0x4f6560/0x4f6740 always
     *                                skips the dance); the find descent
     *                                @0x4f6688-0x4f6718 = the QMap
     *                                lower_bound (the strcmp(key,name)
     *                                < 0 → RIGHT @0x4f691c else candidate
     *                                + LEFT — the same !(key(x) < k)
     *                                descent as makeTextFormat's); the
     *                                end() comparison = `beq s5, header#2`
     *                                @0x4f6848 (s5 = the find candidate
     *                                or the header — with ref==1 both
     *                                htmlMap() calls return the SAME map
     *                                → the comparison is correct); the
     *                                found leg @0x4f6850-0x4f6864 = sret
     *                                = the node data (the QChar @node+
     *                                16/17 — the {data@16, key@20} node
     *                                layout, 8dr)
     *   pos = recoverpos; return '&';  — the not-found fail path (the
     *                                machine's fall-through @0x4f6884)
     *
     * The 8du stub warnings OBSOLETE: the pos advance + the '&' return
     * now live — the parseWord/parsePlainText '&' paths terminate. */
    QCString s;
    pos++;
    int recoverpos = pos;
    while ( pos < int(doc.length()) && (doc.unicode())[pos] != ';' &&
            !(doc.unicode())[pos].isSpace() && pos < recoverpos + 6) {
        s += (doc.unicode())[pos];
        pos++;
    }
    if ((doc.unicode())[pos] != ';' && !(doc.unicode())[pos].isSpace()) {
        pos = recoverpos;
        return '&';
    }
    pos++;

    if ( s.length() > 1 && s[0] == '#') {
        int num = s.mid(1).toInt();
        if ( num == 151 ) // ### hack for designer manual
            return '-';
        return num;
    }

    QMap<QCString, QChar>::Iterator it = htmlMap()->find(s);
    if ( it != htmlMap()->end() ) {
        return *it;
    }

    pos = recoverpos;
    return '&';
}

QString CRichText::parsePlainText(const QString& source, int& pos,
                                  QStyleSheetItem::WhiteSpaceMode wsm, bool b)
{
    /* vendor @0x4f82a4 (1336 B, 334 inst) — round 8du, IMPLEMENTED.
     * The plain-text scanner. The FULL decode:
     *
     * ENTRY: sret = the null QString (the shared_null dance
     * @0x4f82dc-0x4f8310 — the makeSharedNull leg @0x4f8760).
     *
     * LOOP (0x4f8314 head): while (pos < len):
     *   c = source[pos] (the raw read — the d==0 legs load the zero
     *     &QChar::null slot — the latent-fault family).
     *   **c == '<'** (cl==60 && rw==0 — 0x4f8340-0x4f834c →
     *     0x4f85e4: bnez a2(rw) → the NON-pure '<' falls into the
     *     isBreakable path): **STOP** — the sticky-flag update
     *     m_flag124 = m_flag124 && (pos <= len) (0x4f85ec-0x4f8600 —
     *     the flag==0 leg stores 0; the flag!=0 leg computes
     *     (len < pos)^1 = (pos <= len) via the a1 = len delay) →
     *     RETURN (0x4f84b4 epilogue).
     *   **isBreakable(&source[pos], pos < len - 1)** (the global
     *     0x4f835c-0x4f8364 — _Z11isBreakablePK5QCharb; the brk
     *     arg = the SIGNED slt @0x4f8354-0x4f8358):
     *     - FALSE → the '&' path (0x4f84f0):
     *         c == '&' (cl==38 && rw==0 — 0x4f850c-0x4f8518 →
     *         0x4f859c: bnez v0(rw) → the append) →
     *         **ret += parseHTMLSpecialChar(source, pos)** (the sret
     *         buffer @sp+26 — 0x4f85a0-0x4f85d0; advances pos) →
     *         the loop head (0x4f85dc — NO b check);
     *         else → ret += c (0x4f8520-0x4f8550), pos++, the len
     *         re-check → loop or tail (0x4f8554-0x4f8574 — **no b
     *         check on this path either!**).
     *     - TRUE:
     *         **c is the pure NBSP** (cl==160 && rw==0 — 0x4f8390-
     *         0x4f83a4 → 0x4f864c: beqz v0(rw) → **0x4f84f8 = the
     *         '&' path** — the NBSP appends as a plain char; the
     *         rw!=0 leg → 0x4f8650: wsm==1 → 0x4f865c, else the
     *         isSpace check):
     *         **wsm == WhiteSpacePre (1)** (0x4f83ac-0x4f83b0 →
     *         0x4f865c): **c == ' ' (cl==32 && rw==0 — 0x4f8670-
     *         0x4f867c → 0x4f86c0: bnez v0(rw) → the append) →
     *         ret += QChar(0, 0xA0) — the NBSP temp @{sp+34/35}
     *         (the li v0,-96 = the cl byte 0xA0!)** — Pre: every
     *         space becomes an NBSP (no collapsing); else →
     *         ret += c (0x4f8684-0x4f86b8). Both → 0x4f84a0.
     *         **c.isSpace()** (0x4f83c4-0x4f83d8 — the stub call):
     *         → **the whitespace-run collapse** (0x4f83e0):
     *           if (pos + 1 < len) {  (0x4f83ec-0x4f83f4 — else →
     *             the append directly)
     *             while (true) {      (0x4f8420/0x4f8404)
     *               nx = source[pos+1];
     *               if (!nx.isSpace()) break;        (0x4f8420-0x4f8440)
     *               if (nx is the pure NBSP) break;  (0x4f8444-0x4f847c —
     *                 the cl==160/rw checks — the run STOPS BEFORE
     *                 an NBSP)
     *               pos++;                           (0x4f8404 — the
     *                 [s0] = a3 = a2+1 store)
     *               if (pos + 1 >= len) break;       (0x4f8408-0x4f8418 —
     *                 the a2+2 < len check)
     *             }
     *           }
     *           **append the separator**: wsm == WhiteSpaceNoWrap
     *           (2) → ret += QChar(0, 0xA0) — the NBSP temp
     *           @{sp+30/31} (0x4f8718 — NoWrap: the NBSP separator
     *           prevents the line break); else → ret += ' '
     *           (0x4f8490 — the operator+=(char) a1 = 32)
     *           (0x4f8488 beq s5,v0(2)).
     *         else (not a space) → **ret += c** (0x4f8604-0x4f8644
     *           — the QChar temp @{sp+28/29}).
     *         **0x4f84a0 (the shared exit)**: pos++ (the a3 = pos+1
     *         + the delay-slot store — BOTH the b legs get it) →
     *         **b != 0 → RETURN; b == 0 → the loop head** (0x4f84ac
     *         beqz s4 → 0x4f8318). **b gates ONLY these isBreakable-
     *         true append paths** (the '&' path + the !isBreakable
     *         append loop WITHOUT b — the vendor's asymmetry).
     *
     * THE TAIL (0x4f857c — pos >= len): the same sticky-flag update
     * m_flag124 = m_flag124 && (pos <= len) (the lbu/sb byte ops —
     * the flag==0 leg stores 0; the flag!=0 leg: (len < pos)^1) →
     * the epilogue (0x4f84b4 — return v0 = s3).
     *
     * The WhiteSpaceMode enum (qstylesheet.h:113): Normal=0,
     * Pre=1, NoWrap=2 — the vendor's raw s5 compares (1/2) ≡ the
     * enum names. The d==0 slot legs (0x4f86e8/0x4f86f4/0x4f8700/
     * 0x4f870c/0x4f873c/0x4f8748/0x4f8754) = the latent-fault
     * family (§38ce). The EH pads @0x4f877c+ NOT reproduced. */
    QString ret;                      /* the null init (sret @0x4f8308) */
    while (pos < (int)source.length()) {
        QChar c = source.at(pos);
        if (c == '<') {               /* the pure '<' → STOP (0x4f85e4) */
            m_flag124 = m_flag124 && (pos <= (int)source.length());
            return ret;
        }
        bool brk = isBreakable(&c, pos < (int)source.length() - 1);
        if (brk && c != QChar(0xA0)) {
            /* the isBreakable-true family (the pure NBSP → the '&'
             * path — 0x4f864c/rw==0 → 0x4f84f8) */
            if (wsm == QStyleSheetItem::WhiteSpacePre) {
                /* 0x4f865c — Pre: ' ' → NBSP, else c */
                if (c == ' ')
                    ret += QChar(0xA0);   /* 0x4f86c4 — the {0,0xA0} temp */
                else
                    ret += c;             /* 0x4f8684 */
                pos++;                    /* 0x4f84a0-0x4f84b0 */
                if (b)
                    return ret;
                continue;
            }
            if (c.isSpace()) {
                /* the run collapse (0x4f83e0) */
                if (pos + 1 < (int)source.length()) {
                    while (true) {
                        QChar nx = source.at(pos + 1);
                        if (!nx.isSpace() || nx == QChar(0xA0))
                            break;        /* 0x4f8420/0x4f8444-0x4f847c */
                        pos++;            /* 0x4f8404 */
                        if (pos + 1 >= (int)source.length())
                            break;        /* 0x4f8408-0x4f8418 */
                    }
                }
                if (wsm == QStyleSheetItem::WhiteSpaceNoWrap)
                    ret += QChar(0xA0);   /* 0x4f8718 — the NBSP separator */
                else
                    ret += ' ';           /* 0x4f8490 — operator+=(char) */
                pos++;                    /* 0x4f84a0 */
                if (b)
                    return ret;
                continue;
            }
            ret += c;                     /* 0x4f8604 */
            pos++;
            if (b)
                return ret;
            continue;
        }
        /* the '&' path (0x4f84f0) — !isBreakable || the pure NBSP */
        if (c == '&') {
            ret += parseHTMLSpecialChar(source, pos);
            continue;                     /* 0x4f85dc — no b check */
        }
        ret += c;                         /* 0x4f8520 */
        pos++;                            /* 0x4f8564 — no b check */
    }
    /* the tail @0x4f857c — the sticky-flag update (the byte-op quirk) */
    m_flag124 = m_flag124 && (pos <= (int)source.length());
    return ret;
}

CRichTextFormatter::CRichTextFormatter(CRichText& rt)
{
    /* vendor @0x4efd24 (132 B) — FULLY DECODED (round 8bv):
     *   [this+0]  = &rt   (@0x4efd34 `sw a1,0(a0)`)
     *   [this+80] = &rt   (@0x4efd3c — the SECOND rt store)
     *   $f0 = 0.0   (@0x4efd38 lwc1 [0x5CD3B0]) → [this+96] = [this+104]
     *   $f1 = 1.875 (@0x4efd40 lwc1 [0x5CD3B4]) → [this+100] = [this+108]
     *   [this+12] = -1    (@0x4efd44 li v0,-1 + @0x4efd50)
     *   zeroes +8, +16..+72, +84, +88 (@0x4efd54-0x4efd98).
     * The vendor leaves +4/+76/+92 UNINITIALIZED (the latent bug —
     * masked by the allocator); the skeleton ZEROES them via the pad
     * arrays (the defensive deviation, documented in the header).
     * The float consts read from the rodata base 0x5d0000 (= the
     * [gp-32736] slot = s6) - 11344/-11340 = 0x5CD3B0/0x5CD3B4.
     * ROUND 8db CORRECTION: the four swc1 stores are the BIT-COPY of
     * **two DOUBLE 1.0 values** ([f+96..103] + [f+104..111]) — the
     * adjustHorizontalMargins double math reads them (lwc1+lwc1+mul.d);
     * the model is now `double m_scale96`/`double m_x104` = 1.0. */
    m_rt0 = &rt;
    m_rt80 = &rt;
    m_flow4 = 0;                         /* +4 gap — defensive zero
                                          * (the vendor leaves +4
                                          * UNINITIALIZED) */
    m_x8 = 0;                         /* +8 zeroed (@0x4efd6c) @EM@
                                       * gotoLineStart reads it into
                                       * m_x16 (8de) */
    m_x12 = -1;
    m_x16 = 0;                           /* +16 zeroed (@0x4efd7c) */
    m_x20 = 0;                         /* +20 zeroed (@0x4efd78) */
    m_ascent24 = 0;                    /* +24 zeroed (8dg: the ascent) */
    m_descent28 = 0;                   /* +28 zeroed (8dg: the descent) */
    m_x32 = 0;                         /* +32 zeroed (@0x4efd68... the
                                        * 8de split) */
    m_x36 = 0;                         /* +36 zeroed */
    m_x40 = 0;                /* +40 zeroed (@0x4efd64) */
    m_x44 = 0;                         /* +44 zeroed (@0x4efd60) */
    m_x48 = 0;                         /* +48 zeroed (@0x4efd5c) */
    m_x52 = 0;                         /* +52 zero */
    m_x56 = 0;                         /* +56 zeroed @EM@ gotoLineStart
                                        * reads it (8de) */
    m_leftMargin60 = 0;                  /* +60 zeroed (@0x4efd84) */
    m_rightMargin64 = 0;                 /* +64 zeroed (@0x4efd80) */
    m_leftBase68 = 0;                    /* +68 zeroed (@0x4efd8c) */
    m_rightBase72 = 0;                   /* +72 zeroed (@0x4efd88) */
    m_leftIndent76 = 0;                  /* +76 gap — defensive zero
                                          * (the vendor leaves +76
                                          * UNINITIALIZED) */
    m_yQuery84 = 0;                      /* +84 zeroed (@0x4efd68) */
    m_format88 = 0;                    /* +88 zeroed (@0x4efd98) (8dg:
                                          * the current format) */
    m_align92 = 0;                   /* +92 zeroed defensively (8dh:
                                          * the align-cascade writer) */
    m_scale96 = 1.0;                     /* the DOUBLE 1.0 — the 8db
                                          * correction: the vendor's four
                                          * FLOAT stores (0.0f/1.875f pairs
                                          * @0x4efd48-4c/0x4efd9c-a4) are
                                          * the bit-copy of two double 1.0
                                          * values */
    m_x104 = 1.0;
}

CRichTextFormatter::~CRichTextFormatter()
{
}

int CRichTextFormatter::adjustHorizontalMargins(CTextCustomItem::Clear clear)
{
    /* vendor @0x4f0520 (812 B, _ZN18CRichTextFormatter
     * 23adjustHorizontalMarginsEN15CTextCustomItem5ClearE) — round
     * 8db, IMPLEMENTED (the full 8cx decode + the 8db member remodel).
     * The margin fixpoint for the floating items:
     *
     *  PHASE 1 (@0x4f055c-0x4f05c8): extra = (int)(m_scale96 * 4.0)
     *    (the mul.d + the 0x51eb851f-family cvt.w.d @0x4f0570-0x4f05a0);
     *    L = flow—adjustLMargin(m_yQuery84, m_leftBase68, extra)
     *    (@0x4f0574-b4: a0 = [f+4], a1 = [f+84] @0x4f0580, a2 = [f+68]
     *    @0x4f05ac); m_leftMargin60 = L (@0x4f05c4).
     *  CLEAR → {1,3} (@0x4f05cc-d4: the == 1 / == 3 beq pair): if
     *    (m_leftBase68 >= L) → Phase L directly (@0x4f069c beqz
     *    @0x4f05dc with the s1 = 0 reset); else the **L FIXPOINT**
     *    (s1 = 0 @0x4f06a0; LOOP_L2 @0x4f06bc): step = (m_scale96 >
     *    1.0) ? (int)m_scale96 : 1 (the c.lt.d $f22(1.0),$f0 + the
     *    bc1f/li v0,1 delay @0x4f06cc-0x4f0704); s1 += step
     *    (@0x4f070c); L = adjustLMargin(m_yQuery84 + s1, m_leftBase68,
     *    (int)(m_scale96*4.0)) (@0x4f0708-48); m_leftMargin60 = L
     *    (@0x4f0758); loop while (m_leftBase68 < L) (@0x4f075c-60).
     *    When stable: b @0x4f05e0 — Phase L WITHOUT the s1 reset
     *    (the fixpoint s1 carries into the R pass).
     *  PHASE L (@0x4f05dc/0x4f05e0): the s1 = 0 reset ONLY on the
     *    non-fixpoint entries; then m_leftMargin60 += m_leftIndent76
     *    (@0x4f05f0-0x4f0600 computed, stored @0x4f063c — BEFORE
     *    the R call); m_rightMargin64 = flow—adjustRMargin(s1 +
     *    m_yQuery84, m_rightBase72, extra) (@0x4f0604-48 + the delay
     *    store @0x4f065c).
     *  CLEAR → {2,3} (@0x4f064c-58: (clear-2) < 2 unsigned): if
     *    (m_rightBase72 >= R) → return; else the **R FIXPOINT**
     *    (LOOP_R2 @0x4f0798): the same step pattern (the 1.0 pair in
     *    $f20/$f21 reloaded @0x4f078c-94, the 4.0 in $f22 via the
     *    mov.d @0x4f0780); s1 += step; m_rightMargin64 =
     *    adjustRMargin(s1 + m_yQuery84, m_rightBase72, extra); loop
     *    while (m_rightBase72 < result) (@0x4f0838-3c).
     *  RETURN s1 (@0x4f0668) — the accumulated fixpoint offset (the
     *    callers: gotoParagraph @0x4faeac / makeLineLayout
     *    @0x4ffe5c/0x5002ac).
     *
     * The C++ double math == the vendor's FPU path: (int)(scale * 4.0)
     * = mul.d + cvt.w.d (truncate); (scale > 1.0) = c.lt.d; (int)scale
     * = cvt.w.d + mfc1. With m_scale96 = 1.0 (the ctor default): extra
     * = 4 and the step = 1 — the fixpoint walks the y query down in
     * 1-px steps while the margin keeps growing. */
    CTextFlow* flow = m_flow4;
    int s1 = 0;
    int L = flow->adjustLMargin(m_yQuery84, m_leftBase68,
                                (int)(m_scale96 * 4.0));
    m_leftMargin60 = L;
    if (clear == CTextCustomItem::ClearLeft ||
        clear == CTextCustomItem::ClearBoth) {
        if (m_leftBase68 < L) {
            for (;;) {                          /* LOOP_L2 */
                int step = (m_scale96 > 1.0) ? (int)m_scale96 : 1;
                s1 += step;
                L = flow->adjustLMargin(m_yQuery84 + s1, m_leftBase68,
                                        (int)(m_scale96 * 4.0));
                m_leftMargin60 = L;
                if (m_leftBase68 >= L)
                    break;
            }
            goto phaseL;      /* stable → 0x4f05e0 (no s1 reset) */
        }
        s1 = 0;               /* @0x4f05dc via 0x4f069c (no-op here) */
    }
phaseL:
    m_leftMargin60 += m_leftIndent76;           /* @0x4f05f0-63c (BEFORE
                                                 * the R call) */
    m_rightMargin64 = flow->adjustRMargin(s1 + m_yQuery84, m_rightBase72,
                                          (int)(m_scale96 * 4.0));
    if ((unsigned)(clear - CTextCustomItem::ClearNone - 2) < 2u) {
        if (m_rightBase72 < m_rightMargin64) {
            for (;;) {                          /* LOOP_R2 */
                int step = (m_scale96 > 1.0) ? (int)m_scale96 : 1;
                s1 += step;
                m_rightMargin64 = flow->adjustRMargin(s1 + m_yQuery84,
                                                      m_rightBase72,
                                                      (int)(m_scale96 * 4.0));
                if (m_rightBase72 >= m_rightMargin64)
                    break;
            }
        }
    }
    return s1;
}

bool CRichTextFormatter::pastEndOfLine() const
{
    /* vendor @0x4efdf0 (16 B, const) — round 8bw: return [this+12] <
     * [this+16] (the m_x12 position vs the m_x16 end-of-line
     * threshold). */
    return m_x12 < m_x16;
}

bool CRichTextFormatter::atEnd() const
{
    /* vendor @0x4efdb8 (28 B, const) — round 8bw: return [rt+68]-2 <
     * [this+16]. [rt+68] = the rich-string LENGTH: rt = m_rt0
     * (CRichText), m_rich60 spans CRichText +60..75 so +68 =
     * m_rich60+8 = m_len8 (CTextRichString+8 — setLength's
     * `sw a1,8(a0)` @0x4f76c4, PROVEN 8bw; m_rich60 is public). */
    return m_rt0->m_rich60.m_len8 - 2 < m_x16;
}

bool CRichTextFormatter::pastEnd() const
{
    /* vendor @0x4efdd4 (28 B, const) — round 8bw: return [rt+68]-1 <
     * [this+16] = (the rich-string length - 1 vs the m_x16 threshold). */
    return m_rt0->m_rich60.m_len8 - 1 < m_x16;
}

void CRichTextFormatter::initParagraph(QPainter* p, CTextParagraph* par)
{
    /* vendor @0x4fb218 (76 B) — round 8bv DECODED, round 8dg
     * IMPLEMENTED (the gotoParagraph tail exists as a stub now). The
     * sequence:
     *   par→>m_origin96 = m_yQuery84;   (@0x4fb224-0x4f002c: v0 =
     *     [f+84]; [a2+96] = v0)
     *   if (par→>m_firstChild84 != 0):  (@0x4fb230 beqz → tail)
     *     par→>m_height100 = 0;         (@0x4fb234)
     *     the FIRST-CHILD-chain propagation (@0x4fb238-0x4f024c):
     *       v0 = [prev+96]; a2 = child; [child+96] = v0;
     *       v1 = [child+84]; loop while v1
     *     (each chain node's origin = the previous node's — all
     *     equal par→>m_origin96; the chain = the firstChild links
     *     ONLY, not the full tree)
     *   TAIL gotoParagraph(p, par)        (@0x4fb254 — the
     *     -19728(gp) slot; a0 = this, a1 = p, a2 = par as-is). */
    par->m_origin96 = m_yQuery84;
    if (par->m_firstChild84 != 0) {
        par->m_height100 = 0;
        CTextParagraph* prev = par;
        CTextParagraph* child = par->m_firstChild84;
        while (child != 0) {
            child->m_origin96 = prev->m_origin96;
            prev = child;
            child = child->m_firstChild84;
        }
    }
    gotoParagraph(p, par);
}

/* ---- round 8dC — the draw-cluster support: the CQtTriple operators
 * + CTextOptions::erase/inSelection (the vendor qrichtext.cpp:1378-
 * 1408 + 125-143; the machine: _ZgeRK9CQtTripleS1_ @0x4ef838 +
 * _ZltRK9CQtTripleS1_ @0x4ef7ec + inSelection @0x4ef884) ---- */

bool operator!=( const CQtTriple &t1, const CQtTriple &t2 )
{
    /* the vendor qrichtext.cpp:1384-1386 — the machine @0x4ef7a4
     * (72 B — the 8de map) */
    return (t1.m_a != t2.m_a) || (t1.m_b != t2.m_b) || (t1.m_c != t2.m_c);
}

bool operator<( const CQtTriple &t1, const CQtTriple &t2 )
{
    /* the vendor qrichtext.cpp:1387-1396 — lexicographic a→b→c —
     * the machine @0x4ef7ec (76 B) */
    if ( t1.m_a != t2.m_a )
        return t1.m_a < t2.m_a;
    else if ( t1.m_b != t2.m_b )
        return t1.m_b < t2.m_b;
    else if ( t1.m_c != t2.m_c )
        return t1.m_c < t2.m_c;
    return false;
}

bool operator>=( const CQtTriple &t1, const CQtTriple &t2 )
{
    /* the vendor qrichtext.cpp:1398-1408 — lexicographic a→b→c —
     * the machine @0x4ef838 (76 B) */
    if ( t1.m_a != t2.m_a )
        return t1.m_a > t2.m_a;
    else if ( t1.m_b != t2.m_b )
        return t1.m_b > t2.m_b;
    else if ( t1.m_c != t2.m_c )
        return t1.m_c > t2.m_c;
    return true;
}

void CTextOptions::erase( QPainter* p, const QRect& r ) const
{
    /* vendor @qrichtext.cpp:125-137 — IMPLEMENTED (8dC). The source:
     *   if ( !paper ) return;
     *   if ( p->device()->devType() == QInternal::Printer ) return;
     *   if ( paper->pixmap() )
     *       p->drawTiledPixmap( r, *paper->pixmap(),
     *                           QPoint(r.x()+offsetx, r.y()+offsety) );
     *   else
     *       p->fillRect(r, *paper );
     * The devType() == Printer check: QInternal::Printer = 0x03 (the
     * src qnamespace.h:626 PaintDeviceFlags enum — NOT in the public
     * include tree) → the 8dp/8dq/8dB devFlags byte-cast idiom
     * ((devBytes[8] | devBytes[9]<<8) & 0xf) == 3. QBrush::pixmap() =
     * the public inline (qbrush.h:63 — the data->pixmap word — 0 for
     * non-pixmap brushes). drawTiledPixmap(QRect, QPixmap, QPoint) =
     * qpainter.h:215; fillRect(QRect, QBrush) ✓. */
    if ( !paper )
        return;
    QPaintDevice* dev = p->device();
    const unsigned char* devBytes = (const unsigned char*)dev;
    if (((devBytes[8] | (devBytes[9] << 8)) & 0xf) == 3)
        return;
    if ( paper->pixmap() )
        p->drawTiledPixmap( r, *paper->pixmap(),
                            QPoint(r.x()+offsetx, r.y()+offsety) );
    else
        p->fillRect(r, *paper );
}

bool CTextOptions::inSelection( const CQtTriple& pos ) const
{
    /* vendor @0x4ef884 (_ZNK12CTextOptions11inSelectionERK9CQtTriple)
     * — IMPLEMENTED (8dC — the source qrichtext.cpp:139-143: t =
     * selstart; t.c = 0; return (pos >= t) && (pos < selend)). THE
     * MACHINE: the stack-build of t ([this+24] a, [this+28] b, the
     * `sw zero,32(sp)` delay = c := 0 — the selstart COPY + the c
     * zeroing) + the operator>= call (a0 = pos, a1 = &t — the
     * _ZgeRK9CQtTripleS1_ slot @0x4ef8ac) + the beqz v0 short-circuit
     * (the v1 = 0 delay @0x4ef8e4) + the operator< call (a0 = pos,
     * a1 = this+36 = &selend — the _ZltRK9CQtTripleS1_ slot
     * @0x4ef8d8) ≡ the source. The selstart/selend default-init:
     * {-1,-1,-1} (the vendor's QtTriple() member ctor — qrichtext_p.h
     * :80 — the 8dC struct extension) — NOT garbage (the earlier
     * header note corrected). */
    CQtTriple t = selstart; t.m_c = 0;
    return (pos >= t )  && (pos < selend);
}

void CRichText::draw(QPainter* p, int x, int y,
                     int ox, int oy, int cx, int cy, int cw, int ch,
                     QRegion& backgroundRegion, const QColorGroup& cg,
                     const CTextOptions& to)
{
    /* vendor @0x50e2d0 (584 B, 146 inst) — round 8dC, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src qrichtext.cpp:1321-1340
     * (QRichText::draw — transcribed verbatim; contxt... the member
     * map: paragraph → m_rt0 (the formatter's current-paragraph
     * member @+0 — 8dh). THE MACHINE MATCHES call-for-call: the
     * CRichTextFormatter ctor @0x50e310 + gotoParagraph @0x50e358 +
     * makeLineLayout @0x50e390 + lineGeometry @0x50e3a8 (const) +
     * the geom.bottom()+y > cy && geom.top()+y < cy+ch clip test +
     * drawLine @0x50e41c (ox-x, oy-y, cx-x, cy-y, cw, ch, region, cg,
     * to) + gotoNextLine @0x50e374 (the do-while) + nextInDocument
     * @0x50e440 (const — the b walk) + flow() @0x50e45c (const —
     * _ZNK14CTextParagraph4flowEv) + drawFloatingItems @0x50e4bc
     * (the floating-item tail — the 8dk implementation). The drawLine
     * callee = the 8dC STUB (the 8dD round). */
    CRichTextFormatter tc( *this );
    CTextParagraph* b = this;
    while ( b ) {
        tc.gotoParagraph( p, b );
        do {
            tc.makeLineLayout( p );
            QRect geom( tc.lineGeometry() );
            if ( geom.bottom()+y > cy && geom.top()+y < cy+ch )
                tc.drawLine( p, ox-x, oy-y, cx-x, cy-y, cw, ch, backgroundRegion, cg, to );
        }
        while ( tc.gotoNextLine( p ) );
        b = tc.m_rt0->nextInDocument();
    }
    flow()->drawFloatingItems( p, ox-x, oy-y, cx-x, cy-y, cw, ch, backgroundRegion, cg, to );
}

CTextCharFormat* CRichTextFormatter::format() const
{
    /* the vendor qrichtext_p.h:748-751 — INLINE: `return
     * paragraph->text.formatAt( current );` — NOT formatinuse (the
     * 8dD discovery) — round 8dD, IMPLEMENTED (paragraph → m_rt0,
     * text → m_rich60, current → m_x16). */
    return m_rt0->m_rich60.formatAt(m_x16);
}

void CRichTextFormatter::drawLine(QPainter* p, int ox, int oy,
                                  int cx, int cy, int cw, int ch,
                                  QRegion& backgroundRegion,
                                  const QColorGroup& cg, const CTextOptions& to)
{
    /* vendor @0x50c93c (6548 B, 1637 inst) — round 8dD, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src qrichtext.cpp:2120-2312
     * (QRichTextFormatter::drawLine — transcribed verbatim; the
     * inactive #ifdef blocks (QT_KEYPAD_MODE / _WS_X11_ / _WS_WIN32_)
     * KEPT with the skeleton names — never active). THE MEMBER MAP
     * (the formatter + the custom-item + the RichString — all 8dD):
     * paragraph → m_rt0, first → m_x8, last → m_x12, current → m_x16,
     * currentx → m_x20, width → m_x40, widthUsed → m_x44, height →
     * m_x48, base → m_x52, lmargin → m_leftMargin60, rmargin →
     * m_rightMargin64, y() → m_yQuery84 (8dD), format() →
     * m_rich60.formatAt(m_x16) (8dD), position() ✓ (8de),
     * gotoLineStart/gotoNextItem ✓ (8dk/8dj), pastEndOfLine ✓ (8bw),
     * items[current].width → m_rich60.widthAt(m_x16) (the 30-bit
     * signed bitfield — 8ch's shift math), charAt/haveSameFormat →
     * 8dD, the char-format accessors (anchorHref/useLinkColor/
     * font/color/customItem) → 8dD, **the custom-item members:
     * xpos → m_x8, ypos → m_y12, width → m_w16, height → m_h20**
     * (the 8cy map — **m_flag4@+4 = the QShared count** — the
     * machine's table-ctor `li v0,1; sw v0,4(a0)` @0x4fcf74 ≡ the
     * source's QShared() {count = 1} — the 8cy "MEANING IS PENDING"
     * RESOLVED; the layout {vptr@0, count@4, xpos@8, ypos@12,
     * width@16, height@20} — the machine's table-ctor stores +8=0/
     * +12=0/+16=-1/+20=0 ≡ xpos(0)/ypos(0)/width(-1)/height(0) +
     * count=1 — qrichtext_p.h:172-174). THE MACHINE SPOT-CHECKS:
     * gotoLineStart @0x50c978 + pastEndOfLine @0x50c998 + the
     * [f+16] current read @0x50c9ec + the QStyleSheetItem::displayMode
     * ×3 + **margin(Margin) @0x50cb50** (the label-margin walk) +
     * the QPaintDeviceMetrics ctor + the **metric(6) = depth** call
     * (@0x50ccec — `lw t9,24(v0)` = the device vtable metric slot +
     * the li a1,6 — the PdmDepth=6 family — 8dp's DpiX=7/DpiY=8
     * CORROBORATED) + the slti <2 (depth > 1) + setPen(QColor) +
     * the QColor copy ctor @0x50cdf0 (a1 = fmt+12 = color_ ✓) +
     * gotoNextItem @0x50ce70. The isPrint devType check: the 8dp
     * devFlags byte-cast idiom (== 3 = QInternal::Printer). */
    gotoLineStart( p );
    if ( pastEndOfLine() )
        return;

    int gx = 0;
    int gy = y();
    int realWidth = QMAX( m_x40, m_x44 );
    QRect r(gx-ox+m_leftMargin60, gy-oy, realWidth-m_leftMargin60-m_rightMargin64, m_x48);
    bool clipMode = format()->customItem() && format()->customItem()->noErase();

    /* the isPrint devType: devType() == QInternal::Printer (0x03) —
     * the 8dp devFlags byte-cast idiom (QInternal NOT in the public
     * include tree) */
    bool isPrint;
    {
        QPaintDevice* devP = p->device();
        const unsigned char* devBytesP = (const unsigned char*)devP;
        isPrint = ((devBytesP[8] | (devBytesP[9] << 8)) & 0xf) == 3;
    }

    if (!clipMode )
        to.erase( p, r );

    if ( m_x8 == 0 ) {   /* first == 0 */
        //#### TODO cache existence of label
        CTextParagraph* it = m_rt0;   /* paragraph */
        int m = 0;
        while ( it &&
                ( it->m_item76->displayMode() == QStyleSheetItem::DisplayListItem
                  || it->m_prevSibling88 == 0 ) ) {
            int itm = it->labelMargin();
            m += itm;
            drawLabel( p, it, gx+m_leftMargin60-m, gy, itm, m_x48, ox, oy, backgroundRegion, cg, to );
            m += it->margin( QStyleSheetItem::MarginLeft );
            if ( it->m_item76->displayMode() == QStyleSheetItem::DisplayListItem && it->m_prevSibling88 )
                it = 0;
            else
                it = it->m_parent0;
        }
    }

    QString c;
    QString printString;
    int printX = 0;
    int printY = 0;
    CTextCharFormat *fmt  = 0;
    bool forceHighLight = false;
    while ( m_x16 <= m_x12 && ( fmt = format() ) ) {   /* current <= last */
#ifdef QT_KEYPAD_MODE
        forceHighLight = false;   /* the skeleton never defines it */
#endif
	if ( !fmt->anchorHref().isEmpty() && fmt->useLinkColor() ) {
	    if ( QPaintDeviceMetrics(p->device()).depth() > 1 || isPrint )
                p->setPen( to.linkColor );
            else
                p->setPen( cg.text() );
#ifdef QT_KEYPAD_MODE
	    if ( m_rt80->selectedAnchorStartPos() ... )   /* the CTextEdit
	                                                * selection API —
	                                                * pending */
	        forceHighLight = true;
#endif
            if ( to.linkUnderline ) {
                QFont f = fmt->font();
                f.setUnderline( true );
                p->setFont( f );
            }
        } else {
            if ( fmt->color().isValid() && ( QPaintDeviceMetrics(p->device()).depth() > 1 ||
                isPrint ) )
                p->setPen( fmt->color() );
            else
                p->setPen( cg.text() );
        }
        bool selected = !clipMode && to.inSelection( position() );
        QRect highlight;
        bool only_partially_highlighted = false;
        CTextCustomItem* custom = fmt->customItem();
        if ( selected || forceHighLight ) {
            CQtTriple pos = position();
            int offsetx = 0;
            int w = m_rt0->m_rich60.widthAt( m_x16 );
            if ( to.selstart.m_c && to.selstart.m_a == pos.m_a && to.selstart.m_b == pos.m_b ) {
                QFontMetrics fm( p->fontMetrics() );
                c = m_rt0->m_rich60.charAt( m_x16 );
                offsetx = fm.width( c.left( to.selstart.m_c ) );
                only_partially_highlighted = true;
            }
            if ( to.selend.m_c && to.selend.m_a == pos.m_a && to.selend.m_b == pos.m_b ) {
                QFontMetrics fm( p->fontMetrics() );
                c = m_rt0->m_rich60.charAt( m_x16 );
                w -= fm.width( c.mid( to.selend.m_c ) );
                only_partially_highlighted = true;
            }
	    if ( custom && custom->placeInline() ) {
		if ( custom->m_w16 < 0 )
		    custom->realize( p );
		w = custom->m_w16;
	    }
            highlight.setRect( gx-ox+m_x20+offsetx, gy-oy+1, w- offsetx, m_x48 );
            p->fillRect( highlight, cg.highlight() );
            if ( !only_partially_highlighted )
                p->setPen( cg.highlightedText() );
        }

        if ( custom ) {
            int h = custom->m_h20;
            if ( custom->placeInline() ) {
                custom->m_x8 = gx + m_x20;
                custom->m_y12 = gy + m_x52 - h;
                custom->draw(p, custom->m_x8, custom->m_y12, ox, oy,
                             cx, cy, cw, ch, backgroundRegion, cg, to );
            }
        } else {
            c = m_rt0->m_rich60.charAt( m_x16 );
            int l = c.length();
            while ( l>0 && ( c[l-1]=='\n' || c[l-1]=='\r' ) )
                --l;

#ifdef _WS_X11_
            //### workaround for broken courier fonts on X11
            for ( int i2 = 0; i2 < l; i2++ ) {
                if ( c[i2] == QChar(0x00a0U) )
                    c[i2] = ' ';
            }
#endif
#ifdef _WS_WIN32_
            //### workaround for black squares
            for ( int i = 0; i < l; i++ ) {
                if ( c[i] == '\n' || c[i] == '\r' )
                    c[i] = ' ';
            }
#endif
            if ( l ) {
                if ( isPrint ) {
                    if ( printString.isEmpty() ) {
                        printString = c;
                        printX = gx + m_x20 - ox;
                        printY = gy-oy+m_x52;
                    }  else {
                        printString += c.left(l);
                    }
                } else {
                    p->drawText(gx+m_x20-ox, gy-oy+m_x52, c, l );
                }
            }
            if ( only_partially_highlighted ) {
		QRegion rg = highlight;
#ifndef QT_NO_TRANSFORMATIONS
		QWMatrix wm = p->worldMatrix();
		rg.translate( int(wm.dx()), int(wm.dy()) );
#endif
                p->setClipRegion( rg );
                p->setPen( cg.highlightedText() );
                if ( l )
                    p->drawText(gx+m_x20-ox, gy-oy+m_x52, c, l );
                p->setClipping( false );
            }

        }
        if ( selected )
            p->setPen( ( isPrint || QPaintDeviceMetrics(p->device()).depth() > 1) ? fmt->color() : cg.text() );

        if ( isPrint && !printString.isEmpty() && !m_rt0->m_rich60.haveSameFormat( m_x16, m_x16 + 1) ) {
            p->drawText( printX, printY, printString );
            printString = QString::null;
        }
        gotoNextItem( p );
        gy = y();
    }
    if ( isPrint && !printString.isEmpty() ) {
        p->drawText( printX, printY, printString );
        printString = QString::null;
    }

    if (clipMode && !isPrint ) {
	QRegion rg = backgroundRegion;
#ifndef QT_NO_TRANSFORMATIONS
	QWMatrix wm = p->worldMatrix();
	rg.translate( int(wm.dx()), int(wm.dy()) );
#endif
        p->setClipRegion( rg );
        to.erase( p, r);
        p->setClipping( false );
    }
    backgroundRegion = backgroundRegion.subtract(r);
}

QStyleSheetItem::ListStyle CTextParagraph::listStyle()
{
    /* vendor @0x50b8e4 (1852 B) — round 8dE, IMPLEMENTED. THE SOURCE:
     * qrichtext.cpp:1563-1587 — transcribed verbatim. THE MACHINE:
     * the 'type' QString temp (str@5cfaec) @0x50b930 + **the QMap::
     * operator[] on the TEMPORARY map** (_ZN4QMapI7QStringS0_EixERKS0_
     * @0x50b94c — a0 = sp+28 — the non-const operator[] = the
     * detach + insert-if-missing ON THE TEMPORARY (the attributes()
     * by-value return absorbs it — the real m_attr80 untouched) +
     * the QString::operator! (qstring.h:512/668) gate + the latin1()/
     * QCString compare chain + the style->listStyle() fallbacks ×2. */
    QString s =  attributes()["type"];

    if ( !s )
        return m_item76->listStyle();   /* style */
    else {
        QCString sl = s.latin1();
        if ( sl == "1" )
            return QStyleSheetItem::ListDecimal;
        else if ( sl == "a" )
            return QStyleSheetItem::ListLowerAlpha;
        else if ( sl == "A" )
            return QStyleSheetItem::ListUpperAlpha;
        sl = sl.lower();
        if ( sl == "square" )
            return QStyleSheetItem::ListSquare;
        else if ( sl == "disc" )
                return QStyleSheetItem::ListDisc;
        else if ( sl == "circle" )
            return QStyleSheetItem::ListCircle;
    }
    return m_item76->listStyle();   /* style */
}

int CTextParagraph::numberOfSubParagraph(CTextParagraph* subparagraph, bool onlyListItems)
{
    /* vendor @0x50b5f0 (756 B) — round 8dE, IMPLEMENTED. THE SOURCE:
     * qrichtext.cpp:1589-1602 — transcribed (child → m_firstChild84,
     * next → m_nextSibling92, attributes_ → m_attr80, style →
     * m_item76). */
    CTextParagraph* it = m_firstChild84;   /* child */
    int i = 1;
    if ( m_attr80.contains( "start" ) )   /* attributes_ */
        i = m_attr80["start"].toInt();

    while ( it && it != subparagraph ) {
        if ( !onlyListItems || it->m_item76->displayMode() == QStyleSheetItem::DisplayListItem )
            ++i;
        it = it->m_nextSibling92;   /* next */
    }
    return i;
}

void CRichTextFormatter::drawLabel(QPainter* p, CTextParagraph* par, int x, int y,
                                   int w, int h, int ox, int oy,
                                   QRegion& backgroundRegion,
                                   const QColorGroup& cg, const CTextOptions& to)
{
    /* vendor @0x50c020 (2332 B) — round 8dE, IMPLEMENTED. THE SOURCE:
     * qrichtext.cpp:2044-2118 (QRichTextFormatter::drawLabel — the
     * list-item label renderer — transcribed verbatim; par → par,
     * the member map: parent → m_parent0, style → m_item76, format
     * → m_fmt8 (8dD's font() accessor), **xscale → m_scale96** (the
     * +96 double — the 8db "double 1.0" identification — the vendor's
     * `size > 12 * xscale` cap is DOUBLE math ✓), **base → m_x52**
     * (the +52 line-ascent+leading/2 — 8ck), listStyle() +
     * numberOfSubParagraph() → the 8dE paragraph methods, the
     * ListStyle enum (qstylesheet.h:130-137: ListDisc=0/ListCircle/
     * ListSquare/ListDecimal/ListLowerAlpha/ListUpperAlpha), to.erase
     * → 8dC, cg.brush(QColorGroup::Foreground) → qpalette.h (8dD's
     * include). The source's switch fallthrough (the LowerAlpha n<27
     * leg FALLS INTO UpperAlpha — the vendor's own bug/quirk when
     * n >= 27 — transcribed literally) + the labelMargin walk's
     * drawLabel call from drawLine (8dD). */
    if ( !par->m_parent0 )   /* parent */
        return;
    if ( par->m_item76->displayMode() != QStyleSheetItem::DisplayListItem )
        return;

    QRect r (x - ox, y-oy, w, h ); ///#### label width?
    to.erase( p, r );
    backgroundRegion = backgroundRegion.subtract( r );
    QStyleSheetItem::ListStyle s = par->m_parent0->listStyle();

    QFont font = p->font();
    p->setFont( par->m_parent0->m_fmt8.font() );
    QFontMetrics fm( p->fontMetrics() );
    int size = fm.lineSpacing() / 3;
    if ( size > 12 * m_scale96 )
        size = int(12 * m_scale96);

    switch ( s ) {
    case QStyleSheetItem::ListDecimal:
    case QStyleSheetItem::ListLowerAlpha:
    case QStyleSheetItem::ListUpperAlpha:
        {
            int n = par->m_parent0->numberOfSubParagraph( par, true );
            QString l;
            switch ( s ) {
            case QStyleSheetItem::ListLowerAlpha:
                if ( n < 27 ) {
                    l = QChar( ('a' + (char) (n-1)));
                    break;
                }
            case QStyleSheetItem::ListUpperAlpha:
                if ( n < 27 ) {
                    l = QChar( ('A' + (char) (n-1)));
                    break;
                }
                break;
            default:  //QStyleSheetItem::ListDecimal:
                l.setNum( n );
                break;
            }
            l += QString::fromLatin1(". ");
            p->drawText( r.right() - fm.width( l ), r.top() + m_x52, l );
        }
        break;
    case QStyleSheetItem::ListSquare:
        {
            QRect er( r.right() - size * 2, r.top() + fm.height() / 2 - size / 2, size, size );
            p->fillRect( er , cg.brush( QColorGroup::Foreground ) );
        }
        break;
    case QStyleSheetItem::ListCircle:
        {
            QRect er( r.right()-size*2, r.top() + fm.height() / 2 - size / 2, size, size);
            p->drawEllipse( er );
        }
        break;
    case QStyleSheetItem::ListDisc:
    default:
        {
            p->setBrush( cg.brush( QColorGroup::Foreground ));
            QRect er( r.right()-size*2, r.top() + fm.height() / 2 - size / 2, size, size);
            p->drawEllipse( er );
            p->setBrush( Qt::NoBrush );
        }
        break;
    }

    p->setFont( font );
}

void CRichText::doLayout(QPainter* p, int width)
{
    /* vendor @0x500598 (256 B) — FULLY DECODED (round 8bl),
     * call-flow-level (the formatter = the documented stubs):
     *   CRichTextFormatter fmt — the STACK local @sp+24, ctor
     *   (CRichText&) (@0x5005c4-0x5005d8 — a0 = the local, a1 = this);
     *   invalidateLayout() (@0x5005e8 — CTextParagraph::invalidate
     *   Layout(this));
     *   flow()->initialize(width) (@0x500600-0x500624 — flow() =
     *   [this+120]; initialize(flow, width) — a1 = s2 = the width
     *   via the delay slot);
     *   fmt.initParagraph(p, this) (@0x500634 — a2 = s0 = this via
     *   the delay slot @0x500640);
     *   fmt.updateLayout(p, **-1**) (@0x500650 — a1 = s3 = the
     *   painter, a2 = -1 via the `li a2,-1` delay slot @0x50065c —
     *   NOT the width!);
     *   void return (no v0 setup — the epilogue @0x500660-0x500678).
     * The +100 height write (heightForWidth's return field) happens
     * inside the formatter's updateLayout/initParagraph — PENDING the
     * formatter round. */
    CRichTextFormatter fmt(*this);
    invalidateLayout();
    m_flow120->initialize(width);
    fmt.initParagraph(p, this);
    fmt.updateLayout(p, -1);
}

bool CRichText::eat(const QString& source, int& pos, QChar c)
{
    /* vendor @0x4ef58c (124 B) — FULLY DECODED (round 8bg; the
     * 8bk QChar correction): the STICKY-flag consume: if (![this+124])
     * → flag = 0, return 0 (the previous eat failed — the failure
     * sticks across the chain: the entry `lbu v0,124; beqz →
     * 0x4ef5e0`). Else compare source[pos] with c BYTEWISE — **QChar
     * = {rw@0, cl@1}** (qstring.h:217-247 — the high byte rw FIRST in
     * memory): the callee compares byte@1 (= cl, the LOW byte) first
     * @0x4ef5cc/0x4ef5d0, then byte@0 (= rw) @0x4ef5d4/0x4ef5d8 —
     * consistent with the QString buffer's {rw, cl} QChar pairs —
     * equivalent to the QChar ==: match → pos++ (@0x4ef5f4/f8),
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
    /* vendor @0x4ef608 (84 B) — FULLY DECODED (round 8bg; the 8bk
     * QChar correction): the NON-consuming compare: source[pos] == c
     * → 1 else 0 (the byte-wise compare @0x4ef638-0x4ef650 — **QChar
     * = {rw@0, cl@1}**: byte@1 (= cl, the LOW byte) compared FIRST
     * with the bne (mismatch → the delay-slot a3 = 0 → return 0),
     * then byte@0 (= rw) via the xor/sltiu trick — (rw ^ rw) < 1
     * unsigned = equal). pos UNTOUCHED. No range check, no sticky
     * flag. */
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
    /* vendor @0x4ef6bc (156 B) — FULLY DECODED (round 8bg; the 8bk
     * QChar correction): (pos + s.len) < source.len — the UNSIGNED
     * sltu @0x4ef6d8/dc (QUIRK: the STRICT < — a prefix ending
     * exactly at the source's end is REJECTED) → out of range → 0;
     * s.len <= 0 → 1 (@0x4ef6e8 blez → @0x4ef750 li v0,1); else the
     * bytewise loop (@0x4ef700-0x4ef744 — **QChar = {rw@0, cl@1}**:
     * byte@1 (= cl, the LOW byte) compared first @0x4ef734/0x4ef740,
     * then byte@0 (= rw) @0x4ef700 — all match → 1 at i == s.len,
     * mismatch → 0). NO sticky-flag check (unlike the QChar
     * variant). The QChar == is equivalent to the byte compares. */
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
    /* vendor @0x4f0c34 (344 B) — FULLY DECODED (round 8bg; the 8bk
     * QChar correction): start = pos (the s4 save in the BEQZ's
     * delay slot @0x4f0c80); while (pos < len — the SIGNED slt
     * @0x4f0c74/0x4f0cd0 — and source[pos].isSpace() — QChar::isSpace
     * via the &source[pos] pointer @0x4f0cec): if (b) pos++
     * (@0x4f0d08-0x4f0d24 — the consume + the len re-check); else
     * the NBSP path @0x4f0c8c: beq source[pos].BYTE@1 (= cl, the
     * LOW byte — QChar {rw@0, cl@1}), s3 → 0x4f0d50 { bnez BYTE@0
     * (= rw) → consume; else stop (the undo @0x4f0d58) }; cl != s3 →
     * consume (the fall-through @0x4f0cc0). **QUIRK: `li s3,160`
     * @0x4f0c88 is DEAD** (the `b 0x4f0cdc` @0x4f0c84 skips it; no
     * branch targets it — raw-disasm-verified) — so s3 = the CALLER'S
     * STALE callee-saved register. The INTENT is clear though: 160 =
     * 0xA0 = NBSP's cl — the b==0 path would stop eating at a pure
     * NBSP (cl == 0xA0 && rw == 0) — "eat spaces but not NBSP"
     * (b = "also eat NBSP"). parseCloseTag calls with b=1 — the
     * stale-register path is likely dead in practice. Return =
     * (start < pos) — "ate at least one" (the slt @0x4f0d2c/
     * 0x4f0d60/0x4f0d6c). The skeleton consumes while isSpace (the
     * dominant behavior for both b values); the stale-register
     * quirk is documented, not reproducible in C++. */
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

CTextParagraph* CTextParagraph::lastChild() const
{
    /* vendor @0x4efbf0 (84 B, const) — round 8ca (the control flow) +
     * 8ci (the tree model: +84 = firstChild, +92 = nextSibling, +0 =
     * parent) — IMPLEMENTED. The deepest last descendant: a0 =
     * firstChild; if none → this; else walk the +92 (nextSibling)
     * chain to the LAST sibling (@0x4efc1c-24 — the loop; the delay-
     * slot `b 4efc3c` @0x4efc10 serves the a0 == 0 fall-through →
     * return this) and TAIL-recurse lastChild(a0) (@0x4efc2c-34, the
     * -29036(gp) slot = lastChild itself). */
    CTextParagraph* a0 = m_firstChild84;
    if (a0 == 0)
        return (CTextParagraph*)this;
    while (a0->m_nextSibling92 != 0)
        a0 = a0->m_nextSibling92;
    return a0->lastChild();
}

CTextParagraph* CTextParagraph::nextInDocument() const
{
    /* vendor @0x4ef9bc (96 B, const) — round 8ca + 8ci — IMPLEMENTED.
     * The inorder SUCCESSOR: v0 = nextSibling (@0x4ef9c8); if present
     * → descend the +84 (firstChild) chain to the LEFTMOST descendant
     * (@0x4ef9e4) and return it; else if (parent) TAIL
     * nextInDocument(parent) (@0x4efa0c, the -28228(gp) slot); else 0
     * (@0x4ef9f4). */
    CTextParagraph* v0 = m_nextSibling92;
    if (v0 != 0) {
        while (v0->m_firstChild84 != 0)
            v0 = v0->m_firstChild84;
        return v0;
    }
    if (m_parent0 != 0)
        return m_parent0->nextInDocument();
    return 0;
}

CTextParagraph* CTextParagraph::prevInDocument() const
{
    /* vendor @0x4efa1c (128 B, const) — round 8ca + 8ci — IMPLEMENTED.
     * The inorder PREDECESSOR: v0 = prevSibling (@0x4efa28); if none →
     * the parent path: if (parent) TAIL prevInDocument(parent)
     * (@0x4efa84-8c, the -23264(gp) slot) else return v0 (0)
     * (@0x4efa94). Else (v0 = prevSibling): v1 = [v0+84] (its
     * firstChild); if none → return v0 (@0x4efa40 → 0x4efa94); else
     * the RIGHTMOST-descendant loop (@0x4efa48-64): v0 = v1; while
     * ([v0+92]) v0 = [v0+92] (walk to the last sibling); if ([v0+84])
     * v0 = [v0+84] (descend) and repeat; return v0. */
    CTextParagraph* v0 = m_prevSibling88;
    if (v0 == 0) {
        if (m_parent0 != 0)
            return m_parent0->prevInDocument();
        return 0;
    }
    CTextParagraph* v1 = v0->m_firstChild84;
    if (v1 == 0)
        return v0;
    v0 = v1;
    for (;;) {
        while (v0->m_nextSibling92 != 0)
            v0 = v0->m_nextSibling92;
        if (v0->m_firstChild84 == 0)
            break;
        v0 = v0->m_firstChild84;
    }
    return v0;
}

int CTextParagraph::alignment() const
{
    /* vendor @0x5184fc (636 B, const) — round 8ck, IMPLEMENTED. The
     * effective alignment:
     *
     * - m_align116 != -1 → return it (@0x51851c-24 `lw s1,116(a0)` +
     *   `li v0,-1` + `beq s1,v0,518544`; the != -1 path returns v0 =
     *   s1 @0x51852c).
     * - else a = m_item76->alignment() (@0x518544-4c — [this+76] the
     *   QStyleSheetItem); if (a != -1) TAIL return a (@0x518558 beq →
     *   the fall-through @0x518560-78 tail-calls item->alignment()
     *   again — the SAME value).
     * - else climb the +0 parent chain (@0x51857c `lw s0,0(s0)`): per
     *   ancestor — if (p->m_align116 != -1) return it (@0x51858c-94);
     *   a = p->m_item76->alignment(); if (a != -1) return a
     *   (@0x51859c-7b0 → 0x518560 tail); else p = p->parent. The
     *   vendor UNROLLS 10 levels (the 10 QStyleSheetItem::alignment()
     *   call sites @0x518544-0x518740, 60 B apart) + TAIL-self-recurses
     *   alignment(parent) (@0x51875c-70 — a0 = [s0+0]; the -29348(gp)
     *   slot = alignment itself) for deeper chains; the null-parent
     *   exits return -1 (@0x518584/0x518764 → 0x51852c, v0 = s1 = -1).
     *
     * The skeleton: the while-loop equivalent (the unrolling + the
     * tail recursion are codegen, not semantics). QStyleSheetItem::
     * alignment() returns int (qstylesheet.h:78). */
    if (m_align116 != -1)
        return m_align116;
    int a = m_item76->alignment();
    if (a != -1)
        return a;
    const CTextParagraph* p = m_parent0;
    while (p != 0) {
        if (p->m_align116 != -1)
            return p->m_align116;
        a = p->m_item76->alignment();
        if (a != -1)
            return a;
        p = p->m_parent0;
    }
    return -1;
}

int CTextParagraph::labelMargin() const
{
    /* vendor @0x4f7ff8 (508 B, const) — round 8cl, IMPLEMENTED. The
     * LIST-LABEL margin:
     *
     * - if (m_item76->displayMode() != DisplayListItem) return 0
     *   (@0x4f801c-0x4f8044 — the QStyleSheetItem::displayMode() call
     *   + `li v1,2` + `beq v0,v1,4f8060`; the DisplayMode enum
     *   qstylesheet.h:68-73: DisplayBlock=0, DisplayInline=1,
     *   DisplayListItem=2, DisplayNone=3 — the label margin applies
     *   ONLY to list items).
     * - else: the placeholder label **"123. "** (str@5d070c — the list
     *   numbering example) measured in the paragraph FORMAT's font:
     *   - tmp = QFont(fmt.font) (@0x4f8060-68 — the a1 = this+16 =
     *     the fmt member @+8's font @+8 — 8cf; the stack tmp @sp+28);
     *   - fm = QFontMetrics(tmp) (@0x4f8078-84 — the stack @sp+32);
     *   - ~tmp font (@0x4f8090-98 — QFontMetrics copied it);
     *   - return fm.width(QString::fromLatin1("123. ", -1))
     *     (@0x4f80a4-0xd0 — qfontmetrics.h:71 `int width(const
     *     QString&, int len = -1) const`);
     * - the QString temp release (@0x4f80e0-0x4f811c — the inlined
     *   ~QString idiom) + ~QFontMetrics (@0x4f8124-0x4f8130); return
     *   the width (@0x4f8134 move v0,s0). The exception landing pad
     *   @0x4f815c+ = the EH cleanup machinery (not modeled).
     *
     * The skeleton's fmt member (m_opaque8[52]) is OPAQUE/unconstructed
     * (the ctor stub ignores the fmt arg) — the font read is the RAW
     * this+16, mirroring the vendor's memory model (the vendor
     * copy-constructs the CTextCharFormat at +8 in the real ctor). */
    if (m_item76->displayMode() != QStyleSheetItem::DisplayListItem)
        return 0;
    const QFont& f = *(const QFont*)((char*)this + 16);
    QFontMetrics fm(f);
    return fm.width(QString::fromLatin1("123. ", -1));
}

int CTextParagraph::totalLabelMargin() const
{
    /* vendor @0x519688 (528 B, const) — round 8cm, IMPLEMENTED.
     * **labelMargin(this) + the sum of labelMargin over the WHOLE +0
     * parent chain** (the list label indent accumulated over all
     * nesting levels — labelMargin returns 0 for non-list items, so
     * this sums the list label margins across the nesting):
     *
     * - the vendor UNROLLS 8 parent levels (@0x5196c8-0x519740: s2 =
     *   [this+0] = P1, s3 = P2, s4 = P3, s6 = P4, s7 = P5, s5 = P6,
     *   s1 = P7, s0 = P8 — the register names are shuffled but the
     *   chain is P1..P8); each null level → a distinct exit
     *   (@0x5196d0-0x519740 beqz → 0x519878-0x519894) that jumps into
     *   the accumulation with s0 = 0 (`move s0,zero`).
     * - the DEEP path (all 8 exist): if ([s0+0] = P9 != 0) →
     *   **TAIL-recursion totalLabelMargin(P9)** (@0x519758-6c — handles
     *   chains longer than 8; the delay-slot `move s8,zero` @0x519754
     *   inits s8 on BOTH the null-P9 and the recursive paths — no
     *   uninitialized read); then s0 = s8 + labelMargin(s0 = P8)
     *   (@0x519770-84).
     * - the accumulation (@0x519788-0x519838): s0 += labelMargin(P7),
     *   labelMargin(P6), labelMargin(P5), labelMargin(P4),
     *   labelMargin(P3), labelMargin(P2), labelMargin(P1), then
     *   labelMargin(this) (@0x519830-34 — a0 = 64(sp) = this); return
     *   s0 + labelMargin(this) (@0x519840 addu v0,s0,v0).
     *
     * So totalLabelMargin(this) = labelMargin(this) + Σ labelMargin(Pi)
     * over all ancestors Pi — the skeleton's while-loop is equivalent
     * (the unrolling + the tail recursion are codegen for the long
     * chains). */
    int total = 0;
    const CTextParagraph* p = this;
    while (p != 0) {
        total += p->labelMargin();
        p = p->m_parent0;
    }
    return total;
}

int CTextParagraph::totalMargin(QStyleSheetItem::Margin m) const
{
    /* vendor @0x518bc4 (940 B, const) — round 8co, IMPLEMENTED.
     * **the sum of item->margin(m) over this + the WHOLE +0 parent
     * chain** (the Margin-parameterized totalLabelMargin):
     *
     * - the vendor UNROLLS 8 parent levels (@0x518c04-0x518c84: s3 =
     *   P1 ... s1 = P8) + TAIL-recurses totalMargin([P8+0] = P9, m)
     *   for deeper chains (@0x518c94-0x518ca8 — the result seeds the
     *   24(sp) accumulator).
     * - the per-level accumulation (@0x518cac-0x518ea8): margin =
     *   p->m_item76->margin(m); if (margin != -1) accumulator +=
     *   margin — the **-1 (UNSET) margins are SKIPPED** (the `li v1,-1`
     *   + `beq v0,v1` skip @0x518cbc-7cc4 etc.; NO null check on
     *   m_item76 — the vendor derefs [p+76] verbatim).
     * - the accumulation order P8→P7→...→P1, then **this LAST**
     *   (@0x518eac-0x518ef0 — the 72(sp) reload; margin(this) added if
     *   set); the null exits (@0x518f28-0x518f6c) jump into the next
     *   shallower level's accumulation with the accumulator = 0
     *   (`sw zero,24(sp)`); return the accumulator (@0x518ef4).
     *
     * So totalMargin(m) = Σ item->margin(m) (if != -1) over this + all
     * ancestors — the skeleton's while-loop is equivalent (the sum is
     * commutative; the unrolling + the recursion are codegen). */
    int total = 0;
    const CTextParagraph* p = this;
    while (p != 0) {
        int mg = p->m_item76->margin(m);
        if (mg != -1)
            total += mg;
        p = p->m_parent0;
    }
    return total;
}

int CTextParagraph::bottomMargin() const
{
    /* vendor @0x4edfbc (1100 B, const, _ZNK14CTextParagraph12bottomMarginEv)
     * — round 8dd, IMPLEMENTED (the full trace COMPLETES 8cn's stub).
     * The source-level semantics (the vendor's 18-level UNROLLED
     * parent-chain walk + the TAIL-self-recursion bottomMargin([s0+0])
     * @0x4ee3ec are the COMPILER's unroll of the loop below — the
     * register shuffling (s1/s5/s4 + the cross-adds) verified
     * equivalent level-by-level; the recursion at the unroll
     * exhaustion re-enters the SAME semantics at the next ancestor,
     * so the whole == the loop):
     *
     *   s1 = own margin(MarginBottom=3), -1 (UNSET) → 0;
     *   if (own has a nextSibling) return s1;   (the non-last child:
     *       own margin alone @0x4ee030-0x4ee070)
     *   for each ancestor up the +0 parent chain:
     *       s2 = ancestor's margin(MarginBottom=3), -1 → 0;
     *       if (the ancestor has a nextSibling):
     *           s1 += s2; return s1;            (the accumulate-and-
     *               stop @0x4ee0dc-0x4ee0e0: the addu in the return
     *               branch's delay slot)
     *       else: skip the ancestor's margin, climb (@0x4ee0e4-0x4ee0ec
     *           — the LAST-child skip: its margin does NOT count and
     *           the walk continues)
     *   return s1 (the chain exhausted).
     *
     * The 8cn HYPOTHESIS ("a last child's bottom margin escapes to
     * the parent; a non-last child's stays") REFINED: the walk STOPS
     * at the first ancestor WITH a nextSibling (adding its margin);
     * last-child ancestors contribute NOTHING (skip + climb). The
     * twice-call margin() idiom per level (the -1 check call + the
     * value call — @0x4ee01c/0x4ee094 etc.) = the compiler's lack of
     * CSE on the opaque external call; margin() is const/pure → the
     * single call below is equivalent.
     *
     * The callers: gotoNextLine @0x4f2814 (the own-paragraph leg via
     * the parent) + @0x4f27d8 (the next->parent leg — round 8dc) +
     * the margin-collapse family. */
    int s1 = m_item76->margin(QStyleSheetItem::MarginBottom);
    if (s1 == -1)
        s1 = 0;
    if (m_nextSibling92 != 0)
        return s1;
    const CTextParagraph* n = m_parent0;
    while (n != 0) {
        int s2 = n->m_item76->margin(QStyleSheetItem::MarginBottom);
        if (s2 == -1)
            s2 = 0;
        if (n->m_nextSibling92 != 0) {
            s1 += s2;
            return s1;
        }
        n = n->m_parent0;
    }
    return s1;
}

int CTextParagraph::topMargin() const
{
    /* vendor @0x518778 (1100 B, const, _ZNK14CTextParagraph9topMarginEv)
     * — round 8dd, IMPLEMENTED (the bottomMargin MIRROR — CONFIRMED:
     * the same 18 margin() call sites, ALL `li a1,2` (MarginTop=2),
     * the same nextSibling branching, the same accumulate-and-stop /
     * last-child-skip pattern, and the TAIL-self-recursion
     * topMargin([s0+0]) @0x518ba8). The semantics == bottomMargin()
     * with MarginTop. The caller: gotoNextLine @0x4f27d8 (the next's
     * parent leg — round 8dc). */
    int s1 = m_item76->margin(QStyleSheetItem::MarginTop);
    if (s1 == -1)
        s1 = 0;
    if (m_nextSibling92 != 0)
        return s1;
    const CTextParagraph* n = m_parent0;
    while (n != 0) {
        int s2 = n->m_item76->margin(QStyleSheetItem::MarginTop);
        if (s2 == -1)
            s2 = 0;
        if (n->m_nextSibling92 != 0) {
            s1 += s2;
            return s1;
        }
        n = n->m_parent0;
    }
    return s1;
}

/* ---- round 8dW: the OUT-OF-LINE ctor/dtor/flow moves (the symbol
 * matches: the vendor exports _ZN15CTextRichStringC1EP21CTextFormat
 * Collection + D1, _ZN9CTextFlowC1Ev + D1, _ZNK14CTextParagraph4flow
 * Ev + _ZN14CTextParagraphD1Ev as T — the skeleton's inline forms
 * emitted none (or weak) — the source structure: qrichtext.cpp
 * :1720/1728 (rich-string), :2730 (flow), qrichtext_p.h:323 (flow()
 * decl). **~CTextParagraph: THE CHILD LOOP** (the machine's D1 leg 1
 * — the recursive tree teardown — the 8bt "no children" note obsolete
 * (parse implemented — the children heap @994+ — the DisplayNone
 * deletes @1157 happen BEFORE the linking → no double-free —
 * verified). The ~CRichText flow/+132 legs: PENDING (the ownership
 * ambiguity — @627 borrow vs @866 new). ---- */

CTextRichString::CTextRichString(CTextFormatCollection* coll)
{ m_array0 = 0; m_cap4 = 0; m_len8 = 0; m_coll = coll; }

CTextRichString::~CTextRichString() { clear(); }

CTextFlow::CTextFlow() { m_width0 = 0; m_x4 = 0; m_x8 = 0; m_x12 = 0; }

CTextFlow::~CTextFlow() {}

CTextFlow* CTextParagraph::flow() const { return m_flow120; }

CTextParagraph::~CTextParagraph()
{
    /* the machine's D1 leg 1 (@0x502ac0-502b08): the child teardown
     * loop — the recursive tree deletion (the source qrichtext.cpp
     * :1656-1662: while (child) { tmp = child; child = child->next;
     * delete tmp; } — the machine: s0 = [this+84]; loop { v0 =
     * [s0+92]; [this+84] = v0; ~D1(s0); operator delete(s0) }).
     * Legs 2/3/5 (m_attr80/m_rich60/m_context128) = the automatic
     * member dtors; leg 4 (fmt+8 — opaque) — the documented gap. */
    while (m_firstChild84) {
        CTextParagraph* tmp = m_firstChild84;
        m_firstChild84 = tmp->m_nextSibling92;
        delete tmp;
    }
}

void CTextFlow::initialize(int width)
{
    /* vendor @0x4efff8 (84 B): [this+0] = width, [this+4] = 0,
     * [this+8] = 0 (@0x4f001c-0x4f0024), then **QGList::clear()**
     * (libqte 0x1371EC — runtime-GOT-probe-resolved, 8bm) on both
     * lists (+16 @0x4f0028, +48 @0x4f0038 — the tail jump) —
     * "re-init = width + clear both custom-item lists" (the 8ba
     * "constructing sub-objects" reading was WRONG). */
    m_width0 = width;
    m_x4 = 0;
    m_x8 = 0;
    m_items16.clear();
    m_items48.clear();
}

/* ---- round 8cx: CTextCustomItem — the REAL abstract base (the 8cp/
 * 8cq investigation rounds' "vptr-only" reading CORRECTED: the base's
 * OWN realize/resize write [this+16], so the base DECLARES the
 * geometry quad x@+8/y@+12/w@+16/h@+20 — POD, no dtor teardown) +
 * the CTextFlow floating-item family (adjustLMargin/adjustRMargin/
 * registerFloatingItem/drawFloatingItems). The vtable slot order
 * (D1/D0/draw-pure/realize/placement/breakLine/clearBehind/noErase/
 * expandsHorizontally/ownLine/resize/isTable) == the declaration
 * order → the compiler's vtable matches _ZTV15CTextCustomItem
 * @0x63cd78 slot-for-slot. ---- */

/* ~CTextCustomItem is inline in the class (vendor D1 @0x5181f4 (32 B):
 * the vptr reset only; D0 @0x5181d4; no D2 — the derived dtors inline
 * it). */

void CTextCustomItem::realize(QPainter*)
{
    /* vendor @0x518030 (8 B): `jr ra` + the DELAY SLOT `sw zero,16
     * (a0)` — m_w16 = 0 (the (re-)realize resets the width; the 8cp
     * "empty default" reading MISSED the delay slot). */
    m_w16 = 0;
}

int CTextCustomItem::placement() const
{
    /* vendor @0x518038 (8 B): `jr ra; move v0,zero` — return 0. The
     * DERIVED overrides: CTextTable [this+96] @0x518118, CTextImage
     * [this+44] @0x5180fc; placement 2 = RIGHT (the makeLineLayout
     * caller @0x4fff04-1c tests == 2 for the registerFloatingItem
     * bool). */
    return 0;
}

int CTextCustomItem::breakLine() const
{
    /* vendor @0x518040 (56 B): the vtable +36 slot call = ownLine()
     * (`lw v0,0(a0); lw t9,36(v0); jalr t9` @0x51804c-5c) — a VIRTUAL
     * delegate. CTextLineBreak overrides → 1 @0x5180e0. */
    return ownLine();
}

int CTextCustomItem::clearBehind() const
{
    /* vendor @0x518078 (8 B): `jr ra; move v0,zero` — return 0.
     * CTextLineBreak overrides → its +24 field @0x5180e8 (`lw v0,
     * 24(a0)`) — a Clear value. */
    return 0;
}

int CTextCustomItem::noErase() const
{
    /* vendor @0x518080 (8 B): return 0. CTextTable overrides → 1
     * @0x518108. */
    return 0;
}

int CTextCustomItem::expandsHorizontally() const
{
    /* vendor @0x518088 (8 B): return 0. CTextTable → 1 @0x518110;
     * CTextHorizontalLine → 1 @0x5180d8. */
    return 0;
}

int CTextCustomItem::ownLine() const
{
    /* vendor @0x518090 (56 B): the vtable +32 slot call =
     * expandsHorizontally() (`lw t9,32(v0); jalr t9` @0x51809c-ac) —
     * a VIRTUAL delegate (the 8cq "ownLine→expandsHorizontally"
     * reading CONFIRMED with the slot arithmetic: +36/4 = 9 = ownLine
     * from the vptr, +32/4 = 8 = expandsHorizontally). */
    return expandsHorizontally();
}

void CTextCustomItem::resize(QPainter*, int w)
{
    /* vendor @0x5180c8 (8 B): `jr ra` + the DELAY SLOT `sw a2,16(a0)`
     * — m_w16 = w (the 8cp "EMPTY" reading MISSED the delay slot).
     * CTextTable overrides @0x4f15cc (608 B). */
    m_w16 = w;
}

int CTextCustomItem::isTable() const
{
    /* vendor @0x5180d0 (8 B): `jr ra; move v0,zero` — return 0.
     * CTextTable overrides → 1 @0x518124. */
    return 0;
}

void CTextFlow::adjustFlow(int& y, int limit, int diff, bool b)
{
    /* vendor @0x4efef8 (172 B, _ZN9CTextFlow10adjustFlowERiiib =
     * (int&, int, int, bool)) — round 8dc, IMPLEMENTED (the full
     * decode — the earlier "div-zero trap SKIP" decision CORRECTED:
     * the `break 0x7` @0x4eff3c is DEAD — `blez a2` @0x4eff24 (the
     * m_x12 <= 0 → tail-skip guard) makes the div+break unreachable).
     * The sequence:
     *   t1 = diff            (the entry delay-slot move @0x4f000c —
     *                        unconditional);
     *   if (m_x4 < limit) m_x4 = limit;   (@0x4eff00-0x4f0010);
     *   if (!b) → tail (@0x4eff14 beqz v1 → @0x4eff74: a3 = y reload);
     *   if (m_x12 <= 0) → tail (@0x4eff24 blez);
     *   a3 = y;              (@0x4eff2c);
     *   rem = y % m_x12;     (the div+mfhi @0x4eff38-40 — the signed
     *                        remainder == the C++ %);
     *   if (rem < 3):        (@0x4eff44-48 slti+bnez; the subu v0,a3,t0
     *                        @0x4eff4c runs in BOTH paths — delay)
     *       y = (y - rem) + 2;          (@0x4eff98 + the sw a3,0(a1)
     *                                    delay store @0x4effa0);
     *   else if (m_x12 - 2 < t1 + rem): (@0x4eff50-5c: the addu v0,t1,t0
     *       + the slt — the condition is (m_x12 - 2) < (t1 + rem))
     *       y = (m_x12 - rem) + (y + 2); (@0x4eff60-68 + the sw delay
     *                                    store @0x4f0070);
     *   tail (@0x4f0078-8c): if (m_x8 < t1 + a3) m_x8 = t1 + a3
     *     (a3 = the final y — the possibly-snapped value, or the
     *     reload on the tail paths).
     * The caller gotoNextLine @0x4f2588 (the margin-collapse path):
     * adjustFlow(yQuery84, m_x44, s3, TRUE) — yQuery84 = the int&
     * (the &([f+84]) a1 @0x4f259c), m_x44 = the a2 ([f+44] @0x4f2590),
     * s3 = the a3 (the margin difference), TRUE = the stack bool
     * (16(sp) @0x4f2598). */
    int t1 = diff;
    if (m_x4 < limit)
        m_x4 = limit;
    int a3 = y;
    if (b && m_x12 > 0) {
        int rem = a3 % m_x12;
        if (rem < 3) {
            a3 = (a3 - rem) + 2;
        } else if (m_x12 - 2 < t1 + rem) {
            a3 = (m_x12 - rem) + (a3 + 2);
        }
        y = a3;
    }
    if (m_x8 < t1 + a3)
        m_x8 = t1 + a3;
}
int CTextFlow::adjustLMargin(int y, int margin, int extra)
{
    /* vendor @0x4f0448 (216 B, _ZN9CTextFlow13adjustLMarginEiii) —
     * round 8cx, IMPLEMENTED. The left-margin walk over **m_items16**
     * (s1 = a0+16 @0x4f0474; the QGList::first() -20568(gp) @0x4f0470
     * + next() -25348(gp) @0x4f04a0 — the UNTYPED stubs; the typed
     * QList<T> wrappers are identical casts, qlist.h:88-91):
     *   gate (@0x4f049c-0c4): v1 = [item+12]; if (y < v1) skip;
     *     v0 = v1 + [item+20]; if (!(y < v0)) skip — the item's
     *     VERTICAL span [m_y12, m_y12+m_h20) must contain y;
     *   accumulate (@0x4f04c8-0e8): v1 = [item+8] + [item+16] + extra
     *     (x + w + extra — the item's RIGHT edge + the gap); if
     *     (margin < v1) margin = v1 — the widest wins;
     *   return margin (@0x4f0500 — s0).
     * The caller adjustHorizontalMargins @0x4f0574/0x4f0714 passes
     * (flow=[f+4], y=[f+84]+s1, margin=[f+68], extra=(int)((double)
     * [f+96]*4.0) — the rodata double 4.0 @0x5CFF70). */
    for (CTextCustomItem* item = m_items16.first(); item != 0;
         item = m_items16.next()) {
        if (y < item->m_y12)
            continue;
        if (y >= item->m_y12 + item->m_h20)
            continue;
        int v = item->m_x8 + item->m_w16 + extra;
        if (margin < v)
            margin = v;
    }
    return margin;
}

int CTextFlow::adjustRMargin(int y, int margin, int extra)
{
    /* vendor @0x4f0364 (228 B, _ZN9CTextFlow13adjustRMarginEiii) —
     * round 8cx, IMPLEMENTED. The MIRROR over **m_items48** (s1 =
     * a0+48 @0x4f0394; first() @0x4f0390 / next() @0x4f03c4):
     *   gate (@0x4f03c0-3e4): the SAME y-span test on [item+12]/
     *     [item+20];
     *   accumulate (@0x4f03ec-40c): v1 = [this+0] - [item+8] - extra
     *     (m_width0 - x - extra — a right-placed item runs to the
     *     page edge, so only its LEFT edge + the gap matter); if
     *     (margin < v1) margin = v1.
     * The callers adjustHorizontalMargins @0x4f0604/0x4f07f0 +
     * gotoNextLine @0x4f2630/0x4f2720. */
    for (CTextCustomItem* item = m_items48.first(); item != 0;
         item = m_items48.next()) {
        if (y < item->m_y12)
            continue;
        if (y >= item->m_y12 + item->m_h20)
            continue;
        int v = m_width0 - item->m_x8 - extra;
        if (margin < v)
            margin = v;
    }
    return margin;
}

void CTextFlow::registerFloatingItem(CTextCustomItem* item, bool right)
{
    /* vendor @0x4f0b8c (168 B, _ZN9CTextFlow20registerFloatingItem
     * EP15CTextCustomItemb) — round 8cx, IMPLEMENTED. The
     * registration with the placement route + the dedupe:
     *   `and a2,a2,0xff` @0x4f0bb4 (the bool ABI hygiene);
     *   right (!= 0): contains(m_items48, item) (@0x4f0bcc — the
     *     -22896(gp) stub) → if found, return (@0x4f0be0 beqz→
     *     @0x4f0c1c is the NOT-found TAIL append); else TAIL
     *     append(m_items48, item) (@0x4f0c2c `jr t9`);
     *   left (== 0, @0x4f0c00): the same on **m_items16** (contains
     *     then the TAIL append @0x4f0c1c-30).
     * The SOLE caller makeLineLayout @0x4fff10 passes
     * (item->placement() == 2) — the vtable +16 placement call
     * @0x4ffef8 + `xori v0,v0,2` @0x4fff04 + `sltiu a2,v0,1`
     * @0x4fff1c — placement 2 = RIGHT → m_items48. */
    QList<CTextCustomItem>& list = right ? m_items48 : m_items16;
    if (!list.contains(item))
        list.append(item);
}

void CTextFlow::drawFloatingItems(QPainter* p, int i2, int i3, int i4,
                                  int i5, int i6, int i7, QRegion& r,
                                  QColorGroup const& cg,
                                  CTextOptions const& opts)
{
    /* vendor @0x4f01bc (424 B, _ZN9CTextFlow17drawFloatingItems
     * EP8QPainteriiiiiiR7QRegionRK11QColorGroupRK12CTextOptions) —
     * round 8cx, IMPLEMENTED. TWO passes — m_items16 (s0 = a0+16
     * @0x4f01fc; first() @0x4f01f8) THEN m_items48 (s0 = this+48
     * @0x4f02b0; first() @0x4f02ac) — the SAME body (@0x4f0240-02a4
     * and @0x4f02cc-0330, duplicated by the compiler):
     *   per item: the vtable +8 slot = **draw** (@0x4f0274 `lw t9,
     *     8(v0)` where v0 = [item+0] — slot 2 from the vptr: D1/+0,
     *     D0/+4, draw/+8 ✓); called as draw(p, [item+8], [item+12],
     *     i2, i3, i4, i5, i6, i7, r, cg, opts) — the item's OWN x/y
     *     (@0x4f0248-4c `lw a2,8(a0); lw a3,12(a0)`) become draw's
     *     first two ints; the six forwarded ints via the outgoing
     *     stack 16..36(sp) = v1/s8/s7/s6/s5/s4 (@0x4f0250-68); the
     *     three refs via 40/44/48(sp) = s3/s2/s1 (@0x4f026c-70).
     *   the next() stub (-25348(gp)) loops while non-null
     *     (@0x4f02a0/0x4f032c).
     * The callers: CRichText::draw @0x50e4bc + CTextEdit::
     * drawContentsOffset @0x4ecafc. */
    CTextCustomItem* item;
    for (item = m_items16.first(); item != 0; item = m_items16.next())
        item->draw(p, item->m_x8, item->m_y12, i2, i3, i4, i5, i6, i7,
                   r, cg, opts);
    for (item = m_items48.first(); item != 0; item = m_items48.next())
        item->draw(p, item->m_x8, item->m_y12, i2, i3, i4, i5, i6, i7,
                   r, cg, opts);
}

/* ---- round 8cc: CTextFormatCollection::unregisterFormat (declared) +
 * CTextRichString::clear IMPLEMENTED. The shared_null alias is declared
 * in crichtext.h (extern + __asm__ label — libqte exports the storage;
 * no definition needed here — a redefinition would shadow it). ---- */

CTextFormatCollection::CTextFormatCollection()
    : m_dict(199, TRUE)
{
    m_current28 = 0;   /* `sw zero,28(s0)` @0x4f19a8 */
}

void CTextFormatCollection::unregisterFormat(const CTextCharFormat& format)
{
    /* vendor @0x4f182c (320 B) — round 8cw, IMPLEMENTED (the 8cf/
     * 38bt decode). The mirror of registerFormat — the [[format+32]
     * +12] gate (= m_str32.length(), qstring.h:671 — the SAME gate
     * as registerFormat's path 3, @0x4fa75c) selects the path:
     *
     *  PATH A (+32 NON-EMPTY — NOT dict-managed, @0x4f1864):
     *    f = const_cast(&format) (the vendor decrements + deletes
     *    THROUGH the const&); if (--f->m_ref4 != 0) return (the vendor
     *    stores ref-1 in the delay slot @0x4f1878, then branches
     *    @0x4f1874); if (m_current28 == f) m_current28 = 0 (@0x4f195c
     *    -60); delete f (the TAIL vtable[1] = D0 @0x4f188c-ac — the
     *    deleting dtor: ~CTextCharFormat + operator delete).
     *
     *  PATH B (+32 EMPTY — dict-managed, @0x4f18b0):
     *    entry = (format.m_backptr40 == this) ? const_cast(&format)
     *    (@0x4f1954-58) : find(format.m_key20) (look_string mode 0
     *    @0x4f18bc-cc);
     *    if (entry == 0) return (@0x4f18d4);
     *    if (--entry->m_ref4 != 0) return (@0x4f18dc-ec);
     *    if (m_current28 == entry) m_current28 = 0 (@0x4f1964-68);
     *    remove(format.m_key20) (QGDict::remove_string @0x4f1900-10);
     *    delete entry (the TAIL vtable[1] = D0 @0x4f1914-38).
     *
     * The [format+32] MEANING (what makes +32 non-empty — makeText
     * Format for style-derived formats?) is still pending, but the gate
     * CHECK (m_str32.length() != 0) is all the impl needs. The path
     * selection is CONSISTENT with registerFormat: path 3 (+32 non-
     * empty) returns a heap copy (backptr 0) → unregister path A
     * deletes it; path 5 (+32 empty) inserts a heap copy (backptr this)
     * → unregister path B finds+removes+deletes it. clear() calls
     * this per active element. */
    if (format.m_str32.length() != 0) {                /* PATH A */
        CTextCharFormat* f = const_cast<CTextCharFormat*>(&format);
        if (--f->m_ref4 != 0)
            return;
        if (m_current28 == f)
            m_current28 = 0;
        delete f;                                      /* D0 */
    } else {                                           /* PATH B */
        CTextCharFormat* entry;
        if (format.m_backptr40 == this)
            entry = const_cast<CTextCharFormat*>(&format);
        else
            entry = m_dict.find(format.m_key20);
        if (entry == 0)
            return;
        if (--entry->m_ref4 != 0)
            return;
        if (m_current28 == entry)
            m_current28 = 0;
        m_dict.remove(format.m_key20);                        /* remove_string */
        delete entry;                                  /* D0 */
    }
}

void CTextRichString::clear()
{
    /* vendor @0x4f7bb0 (296 B) — round 8cc, IMPLEMENTED. Two release
     * phases + the free; the ~CTextRichString @0x4f7fc0 tail-calls it.
     *
     * Phase 1 (@0x4f7bd0-4f7c10): for i in [0, m_len8): m_coll->
     * unregisterFormat(*element[i].m_format8) — the vendor passes
     * [elem+8] VERBATIM (no null check) and reloads m_len8 each
     * iteration (@0x4f7c04). Skipped entirely when m_len8 <= 0
     * (`blez` @0x4f7bd8).
     *
     * Phase 2 (@0x4f7c18-4f7c94): ONLY if m_array0 != 0 (`beqz`
     * @0x4f7c20) — the WHOLE CAPACITY (cap = the 4-B header
     * [m_array0-4], `lw v0,-4(a1)` @0x4f7c28), BACKWARDS: the inlined
     * ~QString release (qstring.h:651-658) of each element's text —
     * deref; if the data == QString::shared_null → shared_null = 0
     * (@0x4f7c68-70/0x4f7cd0-7cd4); QStringData::deleteSelf. The
     * vendor steps s0 down 16 B at a time and re-checks `s0 == m_array0`
     * (@0x4f7c40/0x4f7c90 — the delay-slot +-16 pair balances the
     * loop). NOTE: elements [m_len8, cap) get their texts released
     * too — their FORMATS are NOT unregistered (the invariant: the
     * truncated slots keep no registered format).
     *
     * Phase 3 (@0x4f7c9c-4f7cb8): operator delete[](m_array0 - 4) —
     * the alloc WITH the capacity header (the grow stores v1 = alloc+4
     * — `addiu v1,v0,4` @0x4f7724 + `sw s3,-4(v1)` @0x4f7734 + the
     * `sw v0,0(...)` @0x4f7928 storing alloc+4); then m_cap4 = 0,
     * m_array0 = 0, m_len8 = 0 — m_coll (+12) KEPT (not owned).
     *
     * The same release idiom repeats in setLength's SHRINK path
     * @0x4f78ac-0x4f7930 (the truncated elements' texts). */
    for (int i = 0; i < m_len8; i++) {
        CTextRichStringElement* e =
            (CTextRichStringElement*)((char*)m_array0 + i*16);
        m_coll->unregisterFormat(*e->m_format8);
    }
    if (m_array0 != 0) {
        char* end = (char*)m_array0 + ((unsigned*)m_array0)[-1]*16;
        char* p = end;
        for (;;) {
            if (p == (char*)m_array0)
                break;
            p -= 16;
            QStringData* d = ((CTextRichStringElement*)p)->m_text12;
            if (d->deref()) {
                if (d == nk2_qte_shared_null)
                    nk2_qte_shared_null = 0;
                d->deleteSelf();
            }
        }
        operator delete[](p - 4);   /* p == m_array0 here — the alloc base */
    }
    m_cap4 = 0;
    m_array0 = 0;
    m_len8 = 0;
}

void CTextRichString::setLength(int length)
{
    /* vendor @0x4f7674 (896 B) — round 8cd, IMPLEMENTED. The header
     * comment carries the full decode; the load-bearing quirks:
     *
     * - newCap = max(length*2, 40) — the `slti v0,s3,40` → `li s3,40`
     *   detour @0x4f7704-708/0x4f7934-7938.
     * - m_cap4 = newCap @0x4f7718 — stored BEFORE the operator new[]
     *   (an exception would leave the object inconsistent — the vendor
     *   does it; reproduced).
     * - the INIT loop runs newCap-1 times (s1 = newCap-2 down to -1,
     *   terminator s4 = -2 — `li s4,-2` @0x4f7764 in the branch delay
     *   slot): the LAST element (newCap-1) is left UNINITIALIZED. Benign
     *   (the vendor never reads/writes it — the copy loop covers
     *   i < oldLen <= newCap-1; clear/shrink walk the header capacity).
     * - the init's flags mask: (garbage | 0x3fffffff) & 0xbfffffff —
     *   the result is 0x3fffffff or 0xbfffffff per the garbage's bit 31
     *   (a fresh allocation is NOT zeroed — operator new[]).
     * - the COPY loop's flags merge is TWO-STAGE and the FIRST store
     *   (@0x4f7834) is DEAD — overwritten by the second (@0x4f784c);
     *   the final = (old & 0x40000000) | (old & 0x3fffffff). Reproduced
     *   literally (both stores).
     * - the +8 format copy is VERBATIM (no registerFormat refcount —
     *   the collection owns the formats; 8by/8bz).
     * - the +12 text copy = QString::operator= (_ZN7QStringaSERKS_
     *   @0x4f7854) — replaces the init's shared_null (releasing it).
     * - the makeSharedNull fallback (shared_null == 0 @0x4f778c; the
     *   vendor RELOADS shared_null every iteration) is reached via a
     *   default-constructed QString: qstring.h:645 — the ctor does
     *   makeSharedNull (shared_null = new QStringData, count=1 —
     *   qstring.cpp:12164) + d->ref() (count=2); the temp's ~QString
     *   derefs (count=1, no delete); then the explicit ref() below
     *   nets count=2 — EXACTLY the vendor's fallback (@0x4f77b4-7d0:
     *   makeSharedNull + ref++).
     * - the OLD-array release walks the WHOLE old capacity (the header
     *   [old m_array0-4]) — the same inlined-~QString idiom as clear()
     *   — then operator delete[](old m_array0 - 4). This release lives
     *   in the GROW path only; the early exit (cap >= length) just
     *   sets m_len8 (the truncation release is insert()'s shift side,
     *   8by).
     * - the end: m_len8 = length (@0x4f7920 — the 76(sp) reload);
     *   m_array0 = the new alloc+4 (@0x4f7928). */
    if (m_cap4 >= length) {
        m_len8 = length;
        return;
    }
    int newCap = length*2;
    if (newCap < 40)
        newCap = 40;
    m_cap4 = newCap;                       /* @0x4f7718 — before the alloc */
    char* a = (char*)operator new[]((unsigned)(newCap*16 + 4));  /* _Znaj */
    ((unsigned*)a)[0] = (unsigned)newCap;  /* the capacity header @alloc+0 */
    char* newElem = a + 4;                 /* the elements (m_array0 = a+4) */

    /* INIT loop — newCap-1 iterations (elements 0..newCap-2; the last
     * element stays uninitialized — the vendor quirk). */
    for (int i = 0; i < newCap - 1; i++) {
        CTextRichStringElement* e = (CTextRichStringElement*)newElem;
        int f = e->m_ref4;
        e->m_ref4 = (f | 0x3fffffff) & (int)0xbfffffffu;   /* @0x4f7790-798 */
        e->m_format8 = 0;                                  /* @0x4f77a0 */
        QStringData* sn = nk2_qte_shared_null;             /* @0x4f778c */
        if (sn == 0) {
            QString tmp;               /* the makeSharedNull fallback —
                                        * qstring.h:645 / qstring.cpp:12164 */
            sn = nk2_qte_shared_null;
        }
        e->m_text12 = sn;
        sn->ref();                     /* @0x4f7770-77c/0x4f77c0-7d0 */
        newElem += 16;
    }

    /* COPY loop — i < the OLD m_len8 (read @0x4f77dc BEFORE the update;
     * the vendor restarts s0 at alloc+4 — 24(sp) @0x4f77f0). */
    int oldLen = m_len8;
    char* oldArray = (char*)m_array0;
    char* dst = a + 4;
    for (int i = 0; i < oldLen; i++) {
        CTextRichStringElement* ne = (CTextRichStringElement*)dst;
        CTextRichStringElement* oe = (CTextRichStringElement*)(oldArray + i*16);
        ne->m_x0 = oe->m_x0;                       /* @0x4f7810-818 */
        int nf = ne->m_ref4;
        int of = oe->m_ref4;
        ne->m_ref4 = (nf & (int)0xc0000000u)
                   | ((int)(((unsigned)of << 2) >> 2) & 0x3fffffff);
                                                   /* @0x4f7820-834 — DEAD
                                                   * first store (the
                                                   * vendor's two-stage
                                                   * merge) */
        ne->m_ref4 = (of & (int)0x40000000u) | (of & 0x3fffffff);
                                                   /* @0x4f783c-84c — the
                                                   * FINAL value */
        ne->m_format8 = oe->m_format8;             /* @0x4f7850-858 —
                                                    * verbatim */
        *(QString*)(dst + 12) = *(QString*)(oldArray + i*16 + 12);
                                                   /* @0x4f785c-864 —
                                                   * QString::operator= */
        dst += 16;
    }

    /* OLD-array release — the whole old capacity, backwards (the
     * inlined-~QString idiom — clear() phase 2) + the free. */
    if (oldArray != 0) {
        char* oldEnd = oldArray + ((unsigned*)oldArray)[-1]*16;
        char* p = oldEnd;
        for (;;) {
            if (p == oldArray)
                break;
            p -= 16;
            QStringData* d = ((CTextRichStringElement*)p)->m_text12;
            if (d->deref()) {
                if (d == nk2_qte_shared_null)
                    nk2_qte_shared_null = 0;
                d->deleteSelf();
            }
        }
        operator delete[](p - 4);
    }

    m_len8 = length;                   /* @0x4f7920 */
    m_array0 = (int)(a + 4);           /* @0x4f7928 — the new alloc+4 */
}


CTextRichString& CTextRichString::operator=(const CTextRichString& src)
{
    /* vendor @0x4f7cd8 (744 B, _ZN15CTextRichStringaSERKS_) — round
     * 8ce, IMPLEMENTED. The header comment carries the decode; the
     * load-bearing facts:
     *
     * - clear() FIRST (@0x4f7d14 — the arg saved at 76(sp) @0x4f7d18).
     * - m_coll = src.m_coll (@0x4f7d2c-7d34) — the collection ptr is
     *   COPIED (shared, not owned — the old collection is never
     *   released; consistent with the "not owned" model, 8bw/8cc).
     * - m_len8 = src.m_len8 (@0x4f7d38); m_array0/m_cap4 = 0 re-stored
     *   (@0x4f7d3c-7d44 — redundant after clear, reproduced).
     * - src.m_len8 == 0 → return this (@0x4f7d40 bnez → epilogue).
     * - GROW: alloc = operator new[](src.m_len8*16 + 4)
     *   (@0x4f7d7c-7d88) — EXACTLY src.m_len8 elements — NO *2, NO
     *   min-40 (the setLength grow's max(length*2, 40) does NOT apply
     *   here); header [alloc+0] = src.m_len8 (@0x4f7d98).
     * - INIT loop — IDENTICAL to setLength's (newCap-1 iterations; the
     *   LAST element uninitialized; the flags mask; +8 = 0; +12 =
     *   shared_null ref++; the makeSharedNull fallback @0x4f7e08-4f7e3c
     *   — the vendor calls makeSharedNull DIRECTLY here; the skeleton
     *   uses the same default-QString trick as setLength).
     * - COPY loop (i < m_len8 = src.m_len8, reloaded @0x4f7efc): +0
     *   copied (@0x4f7e80-7e88); +4 = the TWO-STAGE flags merge — the
     *   first store (@0x4f7ea8) is DEAD (the second @0x4f7eb0-7ebc:
     *   AND 0xbfffffff + OR the old bit 30 — final = (new &
     *   0x80000000) | (old & 0x7fffffff); the setLength grow's final
     *   = old & 0x7fffffff — it has NO new-bit-31 term: another
     *   divergence); +8 = the old format VERBATIM (@0x4f7ec0-7ec8);
     *   +12 via QString::operator= (@0x4f7ec4-7ed4 — a1 = the
     *   SOURCE SLOT address).
     * - **the per-element format refcount++** (@0x4f7ee4-7ef8:
     *   a0 = [dstElem+8]; [a0+4] += 1) — the setLength grow copy has
     *   NO such increment (PROVEN divergence — reproduced).
     * - **the SRC-array release walk (@0x4f7f18-0x4f7f94) is
     *   UNREACHABLE DEAD CODE** — no branch targets it (the copy loop
     *   exits via `b` @0x4f7f10 → the epilogue @0x4f7d4c; the init
     *   loop's exit → 0x4f7e40). The src array's texts are NEVER
     *   released (a vendor leak — reproduced literally: no release).
     * - return this (@0x4f7f0c move v0,s4 → @0x4f7d48). */
    clear();
    m_coll = src.m_coll;
    m_len8 = src.m_len8;
    m_array0 = 0;
    m_cap4 = 0;
    if (m_len8 == 0)
        return *this;
    int newCap = m_len8;                 /* EXACTLY — no *2, no min-40 */
    char* a = (char*)operator new[]((unsigned)(newCap*16 + 4));  /* _Znaj */
    ((unsigned*)a)[0] = (unsigned)newCap;  /* the capacity header */
    char* newElem = a + 4;

    /* INIT loop — newCap-1 iterations (the vendor quirk: the last
     * element stays uninitialized). */
    for (int i = 0; i < newCap - 1; i++) {
        CTextRichStringElement* e = (CTextRichStringElement*)newElem;
        int f = e->m_ref4;
        e->m_ref4 = (f | 0x3fffffff) & (int)0xbfffffffu;
        e->m_format8 = 0;
        QStringData* sn = nk2_qte_shared_null;
        if (sn == 0) {
            QString tmp;               /* the makeSharedNull fallback */
            sn = nk2_qte_shared_null;
        }
        e->m_text12 = sn;
        sn->ref();
        newElem += 16;
    }

    /* COPY loop — i < m_len8 (= src.m_len8; reloaded each iteration —
     * @0x4f7efc). */
    char* dst = a + 4;
    for (int i = 0; i < m_len8; i++) {
        CTextRichStringElement* ne = (CTextRichStringElement*)dst;
        CTextRichStringElement* oe =
            (CTextRichStringElement*)((char*)src.m_array0 + i*16);
        ne->m_x0 = oe->m_x0;                       /* @0x4f7e80-7e88 */
        int nf = ne->m_ref4;
        int of = oe->m_ref4;
        int f1 = (nf & (int)0xc0000000u)
               | ((int)(((unsigned)of << 2) >> 2) & 0x3fffffff);
        ne->m_ref4 = f1;                           /* @0x4f7ea8 — DEAD
                                                    * first store */
        ne->m_ref4 = (f1 & (int)0xbfffffffu) | (of & (int)0x40000000u);
                                                   /* @0x4f7eb0-7ebc —
                                                   * the FINAL value */
        ne->m_format8 = oe->m_format8;             /* @0x4f7ec0-7ec8 */
        *(QString*)(dst + 12) = *(QString*)((char*)oe + 12);
                                                   /* @0x4f7ec4-7ed4 —
                                                   * QString::operator=
                                                   * (a1 = the SOURCE
                                                   * SLOT address —
                                                   * a1+12 @0x4f7ecc) */
        ((int*)ne->m_format8)[1]++;                /* @0x4f7ee4-7ef8 —
                                                    * the format
                                                    * [fmt+4] REFCOUNT++
                                                    * (raw word — the
                                                    * skeleton's
                                                    * CTextCharFormat is
                                                    * opaque; the
                                                    * setLength grow has
                                                    * NO such increment —
                                                    * the proven
                                                    * divergence) */
        dst += 16;
    }

    /* NO src-array release — the vendor's release walk @0x4f7f18 is
     * unreachable dead code (the leak is reproduced literally). */
    return *this;
}


CTextCharFormat* CTextFormatCollection::registerFormat(const CTextCharFormat& format)
{
    /* vendor @0x4fa6f8 (560 B, 126 inst) — round 8cv, IMPLEMENTED
     * (the 8cu/38bt decode). The format INTERN — the 5 paths:
     *
     *  1. **backptr early** (@0x4fa720-28 → @0x4fa854): if
     *     (format.m_backptr40 == this) — the format is ALREADY
     *     registered in this collection → m_current28 = format;
     *     format.m_ref4++ (the vendor increments THROUGH the const&
     *     — the const_cast reproduces it); return format.
     *  2. **cache key match** (@0x4fa730-54 → @0x4fa81c): if
     *     (m_current28 != 0 AND m_current28->m_key20 == format.m_key20,
     *     operator== @0x4fa740) → m_current28->m_ref4++; return
     *     m_current28 (the cache fast-path).
     *  3. **+32 NON-EMPTY** (@0x4fa75c-76: the gate [[format+32]+12] =
     *     m_str32.length() != 0 — QString::length() = d->len,
     *     qstring.h:671) → @0x4fa770: new(52) CTextCharFormat(format)
     *     (the copy ctor); m_current28 = new; return new. **NOT
     *     dict-managed** (no look_string/insert; the copy's backptr
     *     stays 0).
     *  4. **+32 EMPTY, dict HIT** (@0x4fa7c8: find(format.m_key20) =
     *     look_string mode 0) → if found: m_current28 = entry;
     *     entry->m_ref4++; return entry.
     *  5. **+32 EMPTY, dict MISS** (@0x4fa888) → new(52)
     *     CTextCharFormat(format); **new->m_backptr40 = this**
     *     (@0x4fa8c0); insert(new->m_key20, new) (look_string mode 1
     *     @0x4fa8bc-cc); m_current28 = new; return new.
     *
     * The [[format+32]+12] GATE (path 3 vs 4/5) is the SAME as
     * unregisterFormat's (@0x4f1850) — +32 non-empty → NOT
     * dict-managed (cached in m_current28, copy-on-register,
     * direct-D0-on-unregister); +32 empty → dict-managed. The gate's
     * MEANING (what makes +32 non-empty) is still pending.
     *
     * The QDict find/insert (qdict.h:59-68): find(k) → look_string
     * (k,0,0) mode 0; insert(k,d) → look_string(k,d,1) mode 1.
     * insert() calls this (the element+8 handle = the return). */
    if (format.m_backptr40 == this) {                  /* path 1 */
        CTextCharFormat* f = const_cast<CTextCharFormat*>(&format);
        m_current28 = f;                               /* @0x4fa858 */
        f->m_ref4++;                                   /* @0x4fa854-860 */
        return f;                                      /* @0x4fa864 */
    }
    if (m_current28 != 0 && m_current28->m_key20 == format.m_key20) {
        m_current28->m_ref4++;                         /* path 2 @0x4fa81c */
        return m_current28;
    }
    if (format.m_str32.length() != 0) {                /* path 3 — the gate */
        CTextCharFormat* newF = new CTextCharFormat(format);  /* @0x4fa774 */
        m_current28 = newF;                            /* @0x4fa7a4 */
        return newF;                                   /* @0x4fa7a8 */
    }
    CTextCharFormat* entry = m_dict.find(format.m_key20);     /* path 4 @0x4fa7c8 */
    if (entry != 0) {
        m_current28 = entry;                           /* @0x4fa7ec */
        entry->m_ref4++;                               /* @0x4fa7e8-7f4 */
        return entry;                                  /* @0x4fa7f8 */
    }
    /* path 5 — dict miss → insert (@0x4fa888) */
    CTextCharFormat* newF = new CTextCharFormat(format);
    newF->m_backptr40 = this;                          /* @0x4fa8c0 */
    m_dict.insert(newF->m_key20, newF);                       /* @0x4fa8bc-cc mode 1 */
    m_current28 = newF;                                /* @0x4fa8e0 */
    return newF;                                       /* @0x4fa7a8 */
}

void CTextRichString::insert(int position, const QString& text,
                             const CTextCharFormat& format)
{
    /* vendor @0x4fa928 (436 B) — round 8ch, IMPLEMENTED. The header
     * comment carries the decode; the load-bearing facts:
     *
     * - registerFormat FIRST (@0x4fa968-78 — a0 = m_coll, a1 = the
     *   format arg a3; the handle → s7) — BEFORE the setLength.
     * - if (position >= m_len8): setLength(position+1) (@0x4fa988
     *   `slt` + the delay-slot `addiu a1,a1,1` = m_len8+1 for the
     *   OTHER path; @0x4fa998-0x4fa9a4 setLength(position+1)).
     * - else: setLength(m_len8+1) (@0x4faa1c-28 — a1 = the delay-slot
     *   m_len8+1) + the SHIFT loop (@0x4faa2c-0x4faad4): elements
     *   [position..len-2] move UP to [position+1..len-1] — dst starts
     *   at m_array0 + (len-1)*16, src = dst-16; the +0 word copy
     *   (@0x4faa68-70); the TWO-STAGE flags merge (the first store
     *   @0x4faa90 DEAD — final = (dst & 0x80000000) | (src &
     *   0x7fffffff), @0x4faa74-7aa4); the +8 format VERBATIM (NO
     *   refcount++ — @0x4faaa8-7ab0 — unlike operator='s copy @0x4f7ee4!);
     *   the +12 text via QString::operator= (@0x4faaac-7ac0 — a1 =
     *   src+12 = dst-4). The loop guard `position < s1` pre-checked
     *   @0x4faa38 (skip when position >= len-1) + re-checked after
     *   s1-- @0x4faac4.
     * - element[position] setup (@0x4fa9ac-0x4fa9e8 — BOTH paths
     *   merge here): +12 text = text (operator= @0x4fa9b8-7c4 —
     *   releases the old); +4 |= 0x3fffffff (@0x4fa9d4-7e4 — OR ONLY,
     *   no mask — vs setLength's init (|0x3fffffff)&0xbfffffff);
     *   +8 = handle (@0x4fa9e8). +0 (m_x0) UNTOUCHED. Returns void. */
    CTextCharFormat* handle = m_coll->registerFormat(format);
    if (position >= m_len8) {
        setLength(position + 1);
    } else {
        setLength(m_len8 + 1);
        int s1 = m_len8 - 1;
        if (position < s1) {
            char* dst = (char*)m_array0 + (m_len8 - 1)*16;
            for (;;) {
                char* src = dst - 16;
                ((int*)dst)[0] = ((int*)src)[0];       /* +0 copy */
                int nf = ((int*)dst)[1];
                int of = ((int*)src)[1];
                int f1 = (nf & (int)0xc0000000u)
                       | ((int)(((unsigned)of << 2) >> 2) & 0x3fffffff);
                ((int*)dst)[1] = f1;                   /* DEAD store #1 */
                ((int*)dst)[1] = (f1 & (int)0xbfffffffu)
                               | (of & (int)0x40000000u);  /* FINAL */
                ((CTextRichStringElement*)dst)->m_format8 =
                    ((CTextRichStringElement*)src)->m_format8;  /* verbatim */
                *(QString*)(dst + 12) = *(QString*)(src + 12);  /* operator= */
                s1--;
                if (!(position < s1))
                    break;
                dst -= 16;
            }
        }
    }
    CTextRichStringElement* e =
        (CTextRichStringElement*)((char*)m_array0 + position*16);
    *(QString*)((char*)e + 12) = text;         /* releases the old text */
    e->m_ref4 = e->m_ref4 | 0x3fffffff;        /* OR ONLY */
    e->m_format8 = handle;
}

/* ---- round 8cy: the table cluster — CTextTableCell (the QLayoutItem
 * subclass, 68 B) + CTextTable (the CTextCustomItem subclass, 100 B).
 * The full decode + the vtable/ownership proofs are in the header's
 * 8cy block comment. ---- */

CTextTableCell::CTextTableCell(CTextTable* table, int row, int col,
                               const QMap<QString, QString>& attr,
                               const QStyleSheetItem* ssItem,
                               const CTextCharFormat& fmt1,
                               const QString& context,
                               const QMimeSourceFactory& factory,
                               const QStyleSheet* ss,
                               const QString& source2,
                               int& state)
    : m_rect8(), m_table24(table), m_rich28(0), m_brush32(0),
      m_row36(row), m_col40(col), m_rowSpan44(1), m_colSpan48(1),
      m_pct52(0), m_w56(32767), m_w60(0), m_flag64(0)
{
    /* vendor @0x51548c (3756 B, 941 inst) — round 8dz, IMPLEMENTED.
     * **THE SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :3005-3053 (QTextTableCell's ctor — transcribed verbatim; the
     * member map: parent→m_table24, richtext→m_rich28, background→
     * m_brush32, row_→m_row36, col_→m_col40, rowspan_→m_rowSpan44,
     * colspan_→m_colSpan48, stretch_→m_pct52, maxw→m_w56, minw→
     * m_w60, hasFixedWidth→m_flag64, geom→m_rect8 (the QRect()
     * default {0,0,-1,-1} — qrect.h:53 ≡ the machine's +8..+20 stores
     * + the align=0 at +4 (the QLayoutItem member — qabstractlayout.h:
     * 91-92/117 — the machine's `sw zero,4(s4)` @0x5154dc ≡ the
     * skeleton's base-ctor default; **sizeof == 68 == the machine's
     * new(68) @0x515ff04-08 from parseTable**)). THE MACHINE MATCHES
     * the source leg for leg:
     *   - maxw = QWIDGETSIZE_MAX (**32767** — qwidget.h:882 — the
     *     `li v0,32767` @0x5154d8 + the [s4+56] store @0x5154f4);
     *     minw = 0; parent/row_/col_/stretch_ (the init list ≡ the
     *     machine's @0x5154e0-515504);
     *   - **richtext = new CRichText(attr, source2, state, ssItem,
     *     fmt1, context, table->m_margin72, &factory, ss)** — the
     *     new(156) @0x515508-14 + the 9-arg ctor @0x51555c-64 (8dy)
     *     — **the margin arg = [table+72] = cellpadding** @0x51553c
     *     (the source's parent->cellpadding — the QTextTable member
     *     map @qrichtext.cpp:96-118: layout/cells/painter/cachewidth/
     *     fixwidth/**cellpadding@+72** / cellspacing/border/outerborder/
     *     stretch/innerborder/place ≡ the skeleton's m_grid24/m_cells28/
     *     m_painter60/m_x64/m_x68/**m_margin72** / m_cellspacing76/
     *     m_border80/m_x84/m_x88/m_x92/m_placement96);
     *   - rowspan_/colspan_ = 1 (the init list ≡ the machine's
     *     @0x515580-84) + the **colspan/rowspan attr overwrites**
     *     (the contains gates + the operator[] descents + the toInt
     *     — 'colspan' str@5d08a8 @0x515588-0x51570c, 'rowspan'
     *     str@5d08b0 @0x515774-0x5158f8);
     *   - background = 0 (the init list ≡ @0x515960) + the **bgcolor
     *     leg**: contains → QColor(attr["bgcolor"]) (the QString ctor
     *     @0x515aec) → new QBrush(QColor, SolidPattern default)
     *     (@0x515b04/0x515b24 — qbrush.h:53);
     *   - hasFixedWidth = FALSE (the init list ≡ @0x515b88 — the BYTE
     *     store sb ≡ the char member) + the **width leg**: contains →
     *     s = attr["width"] (the copy ctor @0x515d1c) → w =
     *     s.toInt(&b) (@0x515d78 — the bool temp @sp+48) → b: **maxw
     *     = minw = w + hasFixedWidth = TRUE** (@0x515da0-515dac —
     *     [s4+60]/[s4+64]=1/[s4+56]); !b: **s = s.stripWhiteSpace()**
     *     (@0x515f44) → **s.length() > 1 && s[len-1] == '%'** (the
     *     sltiu <2 @0x515fc4) → **stretch_ = s.left(len-1).toInt()**
     *     (@0x51600c leftEj + the toInt);
     *   - **parent->addCell(this)** @0x515df4-0x515e00 (the 8cy
     *     implementation — QGList::append + QGridLayout::addMultiCell
     *     (..., align=0) — the machine's direct stub call @0x4f0188).
     * The mangled name matches the vendor (_ZN14CTextTableCellC1E
     * P10CTextTableiiRK4QMapI7QStringS3_EPK15QStyleSheetItemRK15
     * CTextCharFormatRKS3_RK18QMimeSourceFactoryPK11QStyleSheetSE_Ri —
     * verified in the 8dx parseTable call site). */
    m_rich28 = new CRichText( attr, source2, state, ssItem,
                              fmt1, context, table->m_margin72, &factory, ss );
    if ( attr.contains("colspan") )
        m_colSpan48 = attr["colspan"].toInt();
    if ( attr.contains("rowspan") )
        m_rowSpan44 = attr["rowspan"].toInt();

    if ( attr.contains("bgcolor") ) {
        m_brush32 = new QBrush(QColor( attr["bgcolor"] ));
    }

    if ( attr.contains("width") ) {
        bool b;
        QString s( attr["width"] );
        int w = s.toInt( &b );
        if ( b ) {
            m_w56 = w;
            m_w60 = m_w56;
            m_flag64 = 1;
        } else {
            s = s.stripWhiteSpace();
            if ( s.length() > 1 && s[ (int)s.length()-1 ] == '%' )
                m_pct52 = s.left( s.length()-1).toInt();
        }
    }

    table->addCell( this );
}

CTextTableCell::~CTextTableCell()
{
    /* vendor D1 @0x503504 (368 B) — IMPLEMENTED. The sequence:
     *   1. the vptr = _ZTV14CTextTableCell+8 (@0x503528-3c — automatic);
     *   2. s0 = [cell+32] (the brush); if (s0): ~QBrush (D1 @0x503540)
     *      + operator delete (@0x503558);
     *   3. [cell+32] = 0 (@0x503578, the beqz delay slot — both paths);
     *      s0 = [cell+28] (the rich); if (s0): s1 = [cr+4] (the DICT — loaded BEFORE
     *      ~CRichText @0x503580); ~CRichText D1 (@0x503584 — the
     *      -24692(gp) slot) + operator delete (@0x503594); if (s1):
     *      the vptr → _ZTV5QDictI15CTextCharFormatE+8 (@0x5035b0-bc) +
     *      QGDict::clear (@0x5035b4-c4) + QGDict::D2 (@0x5035d0-dc) +
     *      operator delete (@0x5035e8-f4) — == `delete s1` since
     *      QGDict::~QGDict clears first (qgdict.cpp:260-262);
     *   4. the TAIL QLayoutItem::D2 (@0x503600-1c) — automatic (the
     *      base dtor).
     * The [cr+4] dict ownership: NEITHER ~CRichText NOR ~CTextParagraph
     * owns it (the skeleton's 8bp note family) — the CELL does. */
    /* Qt 2.3's ~QTextTableCell (qrichtext.cpp:3052), matched
     * 2026-12-18: the brush pointer is cleared on both paths (the
     * 0x503578 delay slot) and the rich-text pointer is NOT cleared. */
    delete m_brush32;
    m_brush32 = 0;
    CTextFormatCollection* formats = m_rich28 ? m_rich28->m_dict4 : 0;
    delete m_rich28;
    delete formats;
}

QSize CTextTableCell::sizeHint() const
{
    /* vendor @0x4f11d4 (116 B, const) — IMPLEMENTED. The vtable +12
     * call = **minimumSize()** (@0x4f11f0 `lw t9,12(v0)` where v0 =
     * [this+0] — slot 3 from the vptr... i.e. the virtual minimumSize);
     * a temp QSize at sp+24 receives it (@0x4f11fc a0 = sp+24); then
     * w = max(m_w56, min.w) (@0x4f1210-1c `slt v1,s0,a0` + the swap);
     * h = (min.h < 0) ? 0 : min.h (@0x4f120c `bltz v0` + the `move
     * v0,zero` delay @0x4f1244); the stores [s1+4] = h / [s1+0] = w
     * (@0x4f1220-24). The C++ virtual dispatch == the vendor's vtable
     * call. */
    QSize minSize = minimumSize();
    int w = m_w56;
    if (minSize.width() < w)
        w = minSize.width();
    int h = minSize.height();
    if (h < 0)
        h = 0;
    return QSize(w, h);
}

QSize CTextTableCell::minimumSize() const
{
    /* vendor @0x4f1148 (140 B, const) — IMPLEMENTED. The percent path:
     * a2 = [this+52]; if (a2 != 0): v1 = **[table+16]** (the TABLE's
     * quad w — `lw v1,16(v0)` @0x4f1160 where v0 = [this+24]); a0 =
     * **[table+76]** (the cellspacing — @0x4f1164); the product/100
     * via the 0x51eb851f magic-div sequence (@0x4f1168-98 — the
     * mult+mflo/mfhi+sra+subu 64-bit division family); computed =
     * (pct * tableW) / 100 - cellspacing; w = min(computed, [this+60])
     * (@0x4f119c-cc — `slt v1,v0,a1; bnez` → the computed store, else
     * the a1 = width60 store via the `move v0,a1` delay @0x4f11d0);
     * the PLAIN path (pct == 0, @0x4f11b8): w = [this+60]. h = 0
     * ALWAYS (the `sw zero,4(a0)` @0x4f11bc/11b4). */
    int w;
    if (m_pct52 != 0) {
        int computed = (m_pct52 * m_table24->m_w16) / 100
                       - m_table24->m_cellspacing76;
        w = (computed < m_w60) ? computed : m_w60;
    } else {
        w = m_w60;
    }
    return QSize(w, 0);
}

QSize CTextTableCell::maximumSize() const
{
    /* vendor @0x4f1248 (20 B, const) — IMPLEMENTED: `li v1,32767` +
     * the two stores ([sret+4] in the delay @0x4f1250, [sret+0]
     * @0x4f1258) — QSize(32767, 32767). */
    return QSize(32767, 32767);
}

QSizePolicy::ExpandData CTextTableCell::expanding() const
{
    /* vendor @0x4effa4 (8 B, const): `jr ra; li v0,3` — **3 =
     * QSizePolicy::BothDirections** (qsizepolicy.h:58-61:
     * BothDirections = Horizontal|Vertical = 1|2). */
    return QSizePolicy::BothDirections;
}

void CTextTableCell::setGeometry(const QRect& r)
{
    /* vendor @0x500a0c (200 B) — IMPLEMENTED. The sequence:
     *   width = [r+8] - [r+0] + 1 (r.x2 - r.x1 + 1 — the raw member
     *   reads @0x500a34-44 + the `addiu s1,v0,1` @0x500a58);
     *   s3 = [this+28] (the rich); flow = rich->flow() (the
     *   _ZNK14CTextParagraph4flowEv slot @0x500a40 — CRichText
     *   INHERITS flow() (the skeleton: CRichText : CTextParagraph));
     *   if (flow->m_width0 != width): painter() ([table+60] — the
     *   _ZNK14CTextTableCell7painterEv slot @0x500a68) + rich-
     *   >doLayout(painter, width) (the _ZN9CRichText8doLayoutEP8QPainter
     *   i slot @0x500a84 — the skeleton's 8bl call-flow impl);
     *   THEN the quad store (@0x500a98-af4): +8 = [r+0] (x1), +12 =
     *   [r+4] (y1), +16 = [r+8] (x2), +20 = [r+12] (y2) — the raw
     *   member copy == `m_rect8 = r`. */
    int width = r.right() - r.left() + 1;
    CRichText* cr = m_rich28;
    CTextFlow* flow = cr->flow();
    if (flow->m_width0 != width)
        cr->doLayout(painter(), width);
    m_rect8 = r;
}

QRect CTextTableCell::geometry() const
{
    /* vendor @0x4effb4 (40 B, const): the raw 4-word copy — [sret+0..
     * 12] = [this+8..20] (@0x4effb8-d8 — t0/v1/a2/a3) — the cell's
     * quad IS the QRect at +8 (the member order x1/y1/x2/y2 matches
     * qrect.h:128-133) → == returning m_rect8. */
    return m_rect8;
}

bool CTextTableCell::isEmpty() const
{
    /* vendor @0x4effac (8 B, const): `jr ra; move v0,zero` — false.
     * The vendor NEVER reports a cell empty. */
    return false;
}

bool CTextTableCell::hasHeightForWidth() const
{
    /* vendor @0x4effdc (8 B, const): `jr ra; li v0,1` — true. */
    return true;
}

int CTextTableCell::heightForWidth(int w) const
{
    /* vendor @0x500954 (184 B, const) — IMPLEMENTED. The sequence:
     *   s1 = [this+60]; if (s1 < w) s1 = w (@0x500978-8c — wMax =
     *   max(m_w60, w));
     *   s0 = [this+28] (the rich); flow = rich->flow() (@0x50097c/
     *   0x500994 — the inherited flow());
     *   if (flow->m_width0 ([flow+0] @0x50099c) != wMax): painter()
     *   (@0x5009a8) + rich->doLayout(painter, wMax) (@0x5009c4 — the
     *   a2 = s1 @0x5009d0);
     *   return **flow->m_x8** (@0x5009ec `lw v0,8(v0)` — the flow's
     *   laid-out HEIGHT field after doLayout — the 8ba/8bm +8 member;
     *   the `beq v1,s1,5009dc` @0x5009ac skips doLayout when the
     *   width already matches). */
    int wMax = (m_w60 < w) ? w : m_w60;
    CRichText* cr = m_rich28;
    CTextFlow* flow = cr->flow();
    if (flow->m_width0 != wMax)
        cr->doLayout(painter(), wMax);
    return flow->m_x8;
}

QPainter* CTextTableCell::painter() const
{
    /* vendor @0x4effe4 (20 B, const, NON-virtual — not a vtable slot):
     * `lw v1,24(a0)` (the table back-ptr) + `lw v0,60(v1)` — return
     * [table+60] = m_table24->m_painter60 (the table's current painter
     * — set during the draw pass). */
    return m_table24->m_painter60;
}

void CTextTableCell::realize()
{
    /* vendor @0x500698 (216 B, NON-virtual) — round 8do, IMPLEMENTED
     * (the full decode). The cell's width realization — the caller:
     * CTextTable::realize @0x500908 (the direct non-virtual call).
     *
     * ENTRY (@0x5006b8): **if (m_flag64 != 0) → RETURN** (the numeric
     * 'width' parsed — the computed widths must NOT overwrite it;
     * the lbu + bnez). Else:
     * - **m_rich28→>doLayout(painter(), 32767)** (@0x5006c8-0x5006e8
     *   — the UNCONSTRAINED pass; 32767 = the "no width" sentinel —
     *   the m_w56 default).
     * - **m_w56 = m_rich28→>flow()→>m_x4 + 6** (@0x5006f0-0x500714 —
     *   the natural width from the unconstrained layout (the flow's
     *   m_x4 = the width tracker) + the 6 constant (the cell
     *   margin/padding — the source-level meaning PENDING); the
     *   [cell+56] store).
     * - **m_rich28→>doLayout(painter(), 0)** (@0x500724-0x500734 —
     *   the SECOND pass, width 0 — the minimal/natural-width query).
     * - **m_w60 = m_rich28→>flow()→>m_x4** (@0x50073c-0x500758 — the
     *   flow() re-called (the twice-call idiom) AFTER the second
     *   layout; the [cell+60] store). The semantics: m_w56 = the
     *   PREFERRED width (sizeHint's max base), m_w60 = the MINIMUM
     *   width (minimumSize's cap) — the 8cy member map confirmed.
     *
     * The painter() re-call @0x500710 (the twice-call idiom — the
     * skeleton re-calls per doLayout site). The flow() re-call after
     * the second layout (the pointer = [cr+120] — doLayout doesn't
     * re-point it; the m_x4 re-read is the point). */
    if (m_flag64 != 0)
        return;
    CRichText* cr = m_rich28;
    cr->doLayout(painter(), 32767);
    CTextFlow* flow = cr->flow();
    m_w56 = flow->m_x4 + 6;
    cr->doLayout(painter(), 0);
    flow = cr->flow();
    m_w60 = flow->m_x4;
}

void CTextTableCell::draw(int x, int y, int ox, int oy, int cx, int cy,
                          int cw, int ch,
                          QRegion& backgroundRegion, const QColorGroup& cg,
                          const CTextOptions& to)
{
    /* vendor @0x50e518 (1192 B, NON-virtual — NOT a vtable slot) —
     * round 8dF, IMPLEMENTED. **THE SOURCE FOUND**: qrichtext.cpp
     * :3133-3158 (QTextTableCell::draw — the QPainter-LESS form: the
     * painter comes from painter() = [table+60] (the 8cy mapping —
     * IMPLEMENTED: m_table24->m_painter60)). The member map:
     * richtext -> m_rich28 (the 8dz cell-ctor's owned CRichText),
     * geom -> m_rect8, background -> m_brush32. THE SOURCE:
     *   if ( richtext->flow()->width != geom.width() )
     *       richtext->doLayout(painter(), geom.width());
     *   QTextOptions o(to);              **the OPTIONS COPY** (the
     *                                    implicit memberwise copy —
     *                                    the vendor's QTextOptions has
     *                                    NO explicit copy ctor)
     *   if ( background ) o.paper = background;   **the bgcolor
     *                                    override on the COPY** (the
     *                                    8dB m_brush32 — the cell's
     *                                    'bgcolor' brush)
     *   QRect r(x-ox+geom.x(), y-oy+geom.y(), geom.width(), geom.height());
     *   richtext->draw(painter(), x+geom.x(), y+geom.y(), ox, oy, cx,
     *                  cy, cw, ch, backgroundRegion, cg, o);   **the
     *                  8dC CRichText::draw recursion into the cell's
     *                  rich text**
     *   if ( devType != Printer ) { the region copy + the worldMatrix
     *                  translate + setClipRegion + o.erase(painter(), r) }
     *   backgroundRegion = backgroundRegion.subtract(r);
     * The flow()->width = m_rich28->flow()->m_width0 (the CTextFlow
     * +0 member). doLayout = the 8bl call-flow implementation. The
     * devType != Printer check: the 8dp byte-cast idiom (!= 3). */
    if ( m_rich28->flow()->m_width0 != m_rect8.width() )
        m_rich28->doLayout(painter(), m_rect8.width());

    CTextOptions o(to);
    if ( m_brush32 )
        o.paper = m_brush32;

    QRect r(x-ox+m_rect8.x(), y-oy+m_rect8.y(), m_rect8.width(), m_rect8.height());
    m_rich28->draw(painter(), x+m_rect8.x(), y+m_rect8.y(), ox, oy, cx, cy, cw, ch, backgroundRegion, cg, o );

    QPaintDevice* devC = painter()->device();
    const unsigned char* devBytesC = (const unsigned char*)devC;
    if (((devBytesC[8] | (devBytesC[9] << 8)) & 0xf) != 3) {
        QRegion rg = backgroundRegion;
#ifndef QT_NO_TRANSFORMATIONS
        QWMatrix wm = painter()->worldMatrix();
        rg.translate( int(wm.dx()), int(wm.dy()) );
#endif
        painter()->setClipRegion( rg );
        o.erase( painter(), r );
    }
    backgroundRegion = backgroundRegion.subtract( r );
}

CTextTable::CTextTable(const QMap<QString, QString>& attr)
    : m_grid24(0), m_painter60(0), m_x64(0), m_x68(0), m_margin72(1),
      m_cellspacing76(2), m_border80(0), m_x84(0), m_x88(0), m_x92(1),
      m_placement96(0)
{
    /* vendor @0x4fcf38 (4848 B) — round 8dB, IMPLEMENTED (**THE
     * SOURCE FOUND**: vendor-src/qt-2.3.10/src/kernel/qrichtext.cpp
     * :2812-2857 (QTextTable's ctor — transcribed verbatim; the
     * member map: cellspacing→m_cellspacing76, cellpadding→
     * **m_margin72** (the 8dz +72 identification CONFIRMED), border→
     * m_border80, innerborder→**m_x92** (default 1), outerborder→
     * **m_x84** (= the ADJUSTED cellspacing + border — the 8cy
     * "[76]+[80] on the border path" CONFIRMED + it is UNCONDITIONAL
     * in the source), layout→m_grid24, fixwidth→**m_x68**, stretch→
     * **m_x88**, place→m_placement96 (PlaceInline=0 / PlaceLeft=1
     * ("left") / PlaceRight=2 ("right") — **the 8cy "1 = LEFT??"
     * question RESOLVED**), cachewidth→**m_x64** (the LAST store = 0;
     * the 8cy "+64 = 0 (the align==1 path)" note SUPERSEDED — it is
     * cachewidth, set last)). THE MACHINE (the 8cy map): 'cellspacing'
     * scan @0x4fcfe4 → toInt → +76 @0x4fd174; 'border' x3 (the 'true'
     * → 1 @0x4fdae4 / toInt → +80 @0x4fdeb0); 'align' x2 (→ +96 = 1
     * @0x4fd87c / 2 @0x4fdc64); 'width' x2 (the toInt + the '%'
     * stretch path — the +68/+88 stores); 'cellpadding' x2 (→ +72);
     * the grid: new(84) @0x4fd4cc-d8 + QGridLayout(1, 1, **[this+76]**,
     * 0) @0x4fd4ec-4fc — **the 3rd arg reads the ADJUSTED +76** (the
     * border-path += 2 @0x4fd4b4-c0 lands BEFORE the grid ctor ≡ the
     * source order); the machine REORDERS the attribute parses through
     * the sp+40..88 locals (the stores land at the same points —
     * behaviorally identical; the source order transcribed). The base/
     * custom-item inits (the 8cy machine-proven stores): m_flag4 = 1
     * @0x4fcf74-78, m_x8 = 0, m_y12 = 0, m_w16 = -1 (the "auto width"
     * sentinel @0x4fcf80-88), m_h20 = 0; the cells list: the skeleton's
     * member ctor automatic (the machine's QGList ctor + the
     * _ZTV5QListI14CTextTableCellE+8 vptr store @0x4fcfa8-fb/0x4fcfc0-d0
     * ≡). The m_x84 defensive zero: the machine writes +84 ONLY on the
     * border path (8cy) — the source's UNCONDITIONAL store covers it
     * (the border==0 case: the source gives 0 — the machine's garbage
     * — the skeleton's 0 = the defensive choice, documented). */
    m_flag4 = 1;
    m_x8 = 0;
    m_y12 = 0;
    m_w16 = -1;
    m_h20 = 0;

    /* ---- the source transcription (qrichtext.cpp:2817-2856) ---- */
    m_cellspacing76 = 2;
    if ( attr.contains("cellspacing") )
        m_cellspacing76 = attr["cellspacing"].toInt();
    m_margin72 = 1;
    if ( attr.contains("cellpadding") )
        m_margin72 = attr["cellpadding"].toInt();
    m_border80 = 0;
    m_x92 = 1;
    if ( attr.contains("border" ) ) {
        QString s( attr["border"] );
        if ( s == "true" )
            m_border80 = 1;
        else
            m_border80 = attr["border"].toInt();
    }

    if ( m_border80 )
        m_cellspacing76 += 2;
    m_x84 = m_cellspacing76 + m_border80;
    m_grid24 = new QGridLayout( 1, 1, m_cellspacing76 );

    m_x68 = 0;
    m_x88 = 0;
    if ( attr.contains("width") ) {
        bool b;
        QString s( attr["width"] );
        int w = s.toInt( &b );
        if ( b ) {
            m_x68 = w;
        } else {
            s = s.stripWhiteSpace();
            if ( s.length() > 1 && s[ (int)s.length()-1 ] == '%' )
                m_x88 = s.left( s.length()-1).toInt();
        }
    }

    m_placement96 = 0;
    if ( attr["align"] == "left" )
        m_placement96 = 1;
    else if ( attr["align"] == "right" )
        m_placement96 = 2;
    m_x64 = 0;
}

CTextTable::~CTextTable()
{
    /* vendor D1 @0x4f2b10 (340 B) — the sequence:
     *   1. the vptr = _ZTV10CTextTable+8 (@0x4f2b34-48 — automatic);
     *   2. a0 = [this+24] (the grid); if (a0): the **virtual D0** call
     *      (the vtable+4 slot @0x4f2b4c-5c — the deleting dtor) ==
     *      `delete m_grid24` (the COMPLETE type via qlayout.h — the
     *      incomplete-type delete would skip the dtor);
     *   3. the +28 list teardown (@0x4f2b6c-a4: the vptr →
     *      _ZTV5QListI14CTextTableCellE+8 + the loader-filled slot
     *      (gp 0x644d9c) + QGList::D2 — == ~QList() { clear(); } +
     *      ~QGList — the member's automatic destruction; the list
     *      OWNS the cells via the del_item gate —
     *      QList<CTextTableCell>::deleteItem @0x518164);
     *   4. the base vptr reset (@0x4f2bac-b8 — automatic).
     * D0 @0x4f29bc (340 B) = the deleting variant (the same + the
     * operator delete tail). */
    if (m_grid24 != 0)
        delete m_grid24;
}

void CTextTable::addCell(CTextTableCell* cell)
{
    /* vendor @0x4f0130 (140 B) — IMPLEMENTED (round 8cy). The
     * sequence: QGList::append(&m_cells28, cell) (@0x4f0150-60 — the
     * a0 = this+28 list, the untyped stub -25588(gp); the typed
     * QList<T>::append == the same cast, qlist.h:60); then the grid
     * registration (@0x4f0164-9c): a0 = [this+24] (the grid); the
     * args from the CELL: a2 = [c+36] (row), a3 = [c+36]+[c+44]-1
     * (toRow — the `addu a3,a2,a3` @0x4f0180 + the `addiu a3,a3,-1`
     * delay @0x4f01a0), 16(sp) = [c+40] (col), 20(sp) = [c+40]+[c+48]
     * -1 (toCol — @0x4f0164-68/78/84/8c), 24(sp) = **0** (align);
     * QGridLayout::addMultiCell(QLayoutItem*, fromRow, toRow, fromCol,
     * toCol, align) (qlayout.h:87-88 — the mangled ...EP11QLayoutItem
     * iiiii = the 5-int form). The cell ctor SELF-CALLS this
     * (@0x515df4/0x516ca0). */
    m_cells28.append(cell);
    m_grid24->addMultiCell(cell,
                           cell->m_row36,
                           cell->m_row36 + cell->m_rowSpan44 - 1,
                           cell->m_col40,
                           cell->m_col40 + cell->m_colSpan48 - 1,
                           0);
}

void CTextTable::adjustCells(int top, int delta)
{
    /* vendor @0x4f084c (428 B, _ZN10CTextTable11adjustCellsEii)
     * — round 8dn, IMPLEMENTED (the full decode). The vertical-break
     * cell adjust — the caller: verticalBreak @0x4f0afc (the
     * adjustCells(rect.top(), the adjustFlow delta)). NON-virtual
     * (the mangled name carries no return type; the epilogue sets no
     * v0 — void; the callers unread).
     *
     * THE CELL LOOP (the QGListIterator over m_cells28 @0x4f0884 —
     * the protected-ctor caveat, the same as verticalBreak; the
     * skeleton uses the QList first()/next() — the identical
     * processing order; the vendor advances BEFORE the processing).
     * Per cell:
     * - **rect = cell→>geometry()** (@0x4f08dc-0x4f08f0 — the vtable
     *   +28 = the QLayoutItem slot 7 — the sret {x1,y1,x2,y2} at
     *   sp+32).
     * - **rect.top() >= top** (@0x4f08fc slt + the 0x4f0900 beqz →
     *   0x4f0998): **rect.moveBy(0, delta)** (@0x4f0998-0x4f09a4 —
     *   a1 = 0, a2 = delta — the in-place member fn, qrect.h:96) +
     *   **cell→>setGeometry(rect)** (@0x4f09b0-0x4f09bc — the vtable
     *   +24) + s2 = 1 (the changed flag — set via the 0x4f093c bnez
     *   DELAY SLOT — every changed cell sets it, mid-loop included).
     * - else **rect.bottom() >= top** (@0x4f0910 slt + the 0x4f0914
     *   bnez → the loop head — SKIP): **rect.y2 = delta + rect.y2**
     *   (@0x4f0918-0x4f0920 — the direct [sret+12] write — the
     *   skeleton's setBottom(delta + bottom()): the vendor Qt's
     *   setBottom = `y2 = (QCOORD)pos` qrect.h:209) + setGeometry +
     *   s2 = 1.
     * - else (the cell ENTIRELY above the line — bottom < top): the
     *   skip, s2 untouched.
     *
     * POST-LOOP (@0x4f0944): **if (s2): [table+20] += delta**
     * (@0x4f094c-0x4f0958 — **m_h20 absorbs the delta** — the table's
     * height grows by the grid-snap amount). The teardown: the
     * QGListIterator D2 @0x4f095c — automatic; the EH region
     * @0x4f09c8-0x4f09f0 NOT reproduced.
     *
     * NOTE: the two branches are behaviorally IDENTICAL (moveBy(0,
     * delta) = y2 += delta — the top unchanged); the vendor uses the
     * different source forms for the cells entirely BELOW the line
     * (the moveBy) vs STRADDLING it (the direct y2 write). */
    bool changed = false;
    CTextTableCell* cell;
    for (cell = m_cells28.first(); cell != 0; cell = m_cells28.next()) {
        QRect rect = cell->geometry();
        if (rect.top() >= top) {
            rect.moveBy(0, delta);
            cell->setGeometry(rect);
            changed = true;
        } else if (rect.bottom() >= top) {
            rect.setBottom(delta + rect.bottom());
            cell->setGeometry(rect);
            changed = true;
        }
    }
    if (changed)
        m_h20 += delta;
}

int CTextTable::verticalBreak(int y, CTextFlow* flow)
{
    /* vendor @0x4f09f8 (404 B, _ZN10CTextTable13verticalBreakEiP9CTextFlow)
     * — round 8dm, IMPLEMENTED (the full decode). The table's
     * line-break handling against a flow — the callers: makeLineLayout's
     * table branch (@0x500208: item→>verticalBreak(m_yQuery84, m_flow4))
     * + the floating-item walk (@0x4fff78: item→>verticalBreak(item→>
     * m_y12, m_flow4)) — the return UNUSED at both.
     *
     * ENTRY (@0x4f0a2c): v0 = flow→>m_x12 (the adjustFlow GRID —
     * CTextFlow+12); **blez → RETURN** (@0x4f0a38 — no grid, no
     * break). The vendor's return value = GARBAGE (the blez path
     * returns the grid value; the normal path the QGListIterator-D2
     * result — the callers ignore it; the skeleton returns 0 — the
     * int type UNVERIFIED but the callers discard).
     *
     * THE CELL LOOP: the vendor's QGListIterator over m_cells28
     * (@0x4f0a40 — a1 = &m_cells28; NOTE: QGListIterator's ctor is
     * PROTECTED in qglist.h:216 — the vendor's build evidently had it
     * accessible; the skeleton uses the QList first()/next() pattern
     * (drawFloatingItems' — the identical processing order: the
     * vendor captures node→>data BEFORE the advance, the skeleton's
     * first()/next() AFTER — equivalent as long as the body doesn't
     * restructure the list; adjustCells = the width redistribution).
     * s5 = 1 (the loop-constant — hoisted to the 0x4f0a5c delay slot;
     * the adjustFlow 5th arg). Per cell:
     * - **rect = cell→>geometry()** (@0x4f0a80-0x4f0a94 — the vtable
     *   +28 = the QLayoutItem slot 7 (qabstractlayout.h:100) =
     *   geometry() const — the sret {x1,y1,x2,y2}; only **rect.top()**
     *   (= y1, [sret+4]) is used).
     * - **cf = cell→>m_rich28→>flow()** (@0x4f0a98/0x4f0aa8 —
     *   CTextParagraph::flow() @0x4efc44 = `lw v0,120(a0); jr ra` —
     *   VALID: CRichText IS-A CTextParagraph (the skeleton's class!)
     *   → m_flow120. NOTE: the skeleton's cell ctor is a STUB
     *   (m_rich28 = 0 — the vendor's new(156) + the 9-arg ctor NOT
     *   constructed) → the call would NULL-deref on a skeleton-built
     *   cell — the path is reachable only via the statically-dead
     *   makeLineLayout; reproduced literally, no guard (the vendor
     *   has none).
     * - **sum = y + m_x84 + rect.top()** (@0x4f0aa4-0x4f0ab4 — the
     *   local [sp+32]; m_x84 = the table's border-path value).
     * - **flow→>adjustFlow(sum, m_w16, m_cellspacing76*2 + cf→>m_x8,
     *   true)** (@0x4f0ac8-0x4f0ae0 — the 5th arg (bool) on the
     *   stack @16(sp) = s5 = 1; cf→>m_x8 = [cf+8]; sum UPDATES IN
     *   PLACE (the int& y)).
     * - **adjustCells(rect.top(), sum_after − sum_pre)** (@0x4f0ae4-
     *   0x4f0b08 — the vendor's a1 = ((y + m_x84 + y1) − m_x84) − y =
     *   y1 (the redundant double-subtraction — the result reproduced);
     *   a2 = the adjustFlow delta).
     *
     * TEARDOWN: the QGListIterator D2 (@0x4f0b20) — automatic in the
     * skeleton (the scope exit). The EH region @0x4f0b5c-0x4f0b90
     * (the D2 leg + operator delete) — NOT reproduced. */
    if (flow->m_x12 <= 0)
        return 0;
    CTextTableCell* cell;
    for (cell = m_cells28.first(); cell != 0; cell = m_cells28.next()) {
        QRect rect = cell->geometry();
        CTextFlow* cf = cell->m_rich28->flow();
        int sum = y + m_x84 + rect.top();
        int sumPre = sum;
        flow->adjustFlow(sum, m_w16, m_cellspacing76 * 2 + cf->m_x8,
                         true);
        adjustCells(rect.top(), sum - sumPre);
    }
    return 0;
}

void CTextTable::draw(QPainter* p, int x, int y,
                      int ox, int oy, int cx, int cy, int cw, int ch,
                      QRegion& backgroundRegion, const QColorGroup& cg,
                      const CTextOptions& to)
{
    /* vendor @0x50e9c0 (2396 B) — round 8dF, IMPLEMENTED. **THE
     * SOURCE FOUND**: qrichtext.cpp:2919-2964 (QTextTable::draw —
     * transcribed verbatim; the member map: painter → m_painter60
     * (the FIRST store — painter = p), cells → m_cells28, outerborder
     * → m_x84, cellspacing → m_cellspacing76, border → m_border80,
     * innerborder → m_x92 (all the 8dB identifications), width →
     * m_w16, height → m_h20). The structure: the cell walk (the
     * QGList first/next — the drawFloatingItems convention) with the
     * Y-clip gate (y+outerborder+top-cellspacing < cy+ch && ...
     * +2*cellspacing+bottom >= cy) → cell->draw (the 8dF QPainter-
     * LESS form) + the per-cell border rect (the geometry ± innerborder
     * + 2*innerborder) with the **Printer → qDrawPlainRect(p, r,
     * cg.text(), innerborder)** / **else the 4 fillRect strips
     * (cg.button()) + qDrawShadePanel(p, r, cg, TRUE, innerborder)**
     * (the s = QMAX(cellspacing-2*innerborder, 0) gap strips); the
     * table-outer border block (the same dual path with border +
     * **qDrawShadePanel(p, r, cg, FALSE, border)** — sunken=FALSE
     * here vs TRUE per-cell) + **backgroundRegion.subtract(r)**.
     * The qDraw helpers: qdrawutil.h (the include added — qDrawPlain
     * Rect(QPainter*, const QRect&, const QColor&, int) + qDrawShade
     * Panel(QPainter*, const QRect&, const QColorGroup&, bool, int)).
     * The devType: the 8dp byte-cast idiom (== 3). */
    m_painter60 = p;
    for (CTextTableCell* cell = m_cells28.first(); cell; cell = m_cells28.next() ) {
	if ( y + m_x84 + cell->m_rect8.top() - m_cellspacing76 < cy+ch
	     && y + m_x84 + 2*m_cellspacing76 + cell->m_rect8.bottom() >= cy ) {
	    cell->draw( x+m_x84, y+m_x84, ox, oy, cx, cy, cw, ch, backgroundRegion, cg, to );
	    if ( m_border80 ) {
		QRect r( x+m_x84+cell->m_rect8.x()-m_x92-ox,
			 y+m_x84+cell->m_rect8.y()-m_x92-oy,
			 cell->m_rect8.width()+2*m_x92,
			 cell->m_rect8.height()+2*m_x92);
		QPaintDevice* devT = p->device();
		const unsigned char* devBytesT = (const unsigned char*)devT;
		if (((devBytesT[8] | (devBytesT[9] << 8)) & 0xf) == 3) {
		    qDrawPlainRect( p, r, cg.text(), m_x92 );
		} else {
		    int s = QMAX( m_cellspacing76-2*m_x92, 0);
		    if ( s ) {
			p->fillRect( r.left()-s, r.top(), s+1, r.height(), cg.button() );
			p->fillRect( r.right(), r.top(), s+1, r.height(), cg.button() );
			p->fillRect( r.left()-s, r.top()-s, r.width()+2*s, s, cg.button() );
			p->fillRect( r.left()-s, r.bottom(), r.width()+2*s, s, cg.button() );
		    }
		    qDrawShadePanel( p, r, cg, true, m_x92 );
		}
	    }
	}
    }
    if ( m_border80 ) {
	QRect r ( x-ox, y-oy, m_w16, m_h20 );
	QPaintDevice* devT2 = p->device();
	const unsigned char* devBytesT2 = (const unsigned char*)devT2;
	if (((devBytesT2[8] | (devBytesT2[9] << 8)) & 0xf) == 3) {
	    qDrawPlainRect( p, QRect(r.x()+1, r.y()+1, r.width()-2, r.height()-2), cg.text(), m_border80 );
	} else {
	    int s = m_border80+QMAX( m_cellspacing76-2*m_x92, 0);
	    if ( s ) {
		p->fillRect( r.left(), r.top(), s, r.height(), cg.button() );
		p->fillRect( r.right()-s, r.top(), s, r.height(), cg.button() );
		p->fillRect( r.left(), r.top(), r.width(), s, cg.button() );
		p->fillRect( r.left(), r.bottom()-s, r.width(), s, cg.button() );
	    }
	    qDrawShadePanel( p, r, cg, false, m_border80 );
	}
	backgroundRegion = backgroundRegion.subtract( r );
    }
}

void CTextTable::realize(QPainter* p)
{
    /* vendor @0x500770 (484 B, _ZN10CTextTable7realizeEP8QPainter)
     * — round 8dn, IMPLEMENTED (the full decode MINUS the DPI-scale
     * block — NOT reproduced, the same cluster dependency as
     * gotoParagraph 8dh).
     *
     * ENTRY (@0x500790): **if (p == 0) → the cell loop directly**
     * (@0x500794 beqz → 0x5008e8). Else:
     * - **[table+60] = p** (@0x500798 — **the m_painter60 WRITER** —
     *   the 8cy "vendor-uninitialized" RESOLVED: realize stores the
     *   painter; the cells' painter() = [table+60] reads it back).
     * - **THE DPI-SCALE BLOCK** (@0x50079c-0x5008e4 — IMPLEMENTED
     *   round 8dB (the source qrichtext.cpp:3266-3274);
     *   the SAME family as CTextImage::realize @0x4f0f68 + gotoParagraph
     *   8dh): device = [p+4]; **if ((lhu[device+8] & 0xf) != 3)**:
     *   QPaintDeviceMetrics(device); the device's vtable+24 slot
     *   called with a1 = **7** (the H-DPI metric) → mtc1/cvt.d.w →
     *   the **0x4EF550 helper** (= the div.d by the rodata 96.0
     *   @0x5CFF68 — the SAME helper as 8dh; reached via the
     *   gp-slot[644730] = 0x4f0000 then the addiu −0xAB0) → scale =
     *   metric(7)/96.0; then the FOUR round-to-nearest double
     *   multiplies (@0x500804-0x5008cc — the cfc1/ctc1 rounding
     *   dance + cvt.w.d): **[76] = (int)(scale * [76])** (the
     *   cellspacing), **[80] = (int)(scale * [80])** (the border),
     *   **[92] = (int)(scale * [92])** (the +92 field — the table
     *   ctor's attribute mapping PENDING), **[84] = (int)(scale *
     *   [84])** (m_x84). NOTE: only ONE metric call (the 7 H-DPI —
     *   NO 8/V call here — unlike gotoParagraph's 7+8 pair). The
     *   skeleton's fields stay UNSCALED (the device-type path is
     *   gate-unreachable).
     *
     * THE CELL LOOP (@0x5008e8 — the QGList::first/next over
     * m_cells28 — NOT an iterator this time): **cell→>realize()**
     * (@0x500908 — _ZN14CTextTableCell7realizeEv — the NON-virtual
     * direct call, a0 = cell; the cell's realize @0x500698 = the
     * skeleton STUB).
     *
     * THE TAIL (@0x50093c — BOTH paths merge): **[table+16] = 0** —
     * **m_w16 = 0** (the table's width ZEROED after the cells'
     * realize — the 8cy stub comment's "overrides the base's m_w16 =
     * 0 with the table's cell-width accumulation" CORRECTED: realize
     * zeroes m_w16; the accumulation would be the cells'-realize's
     * business — PENDING). Return: void. */
    if (p != 0) {
        m_painter60 = p;
        /* ROUND 8dB — the DPI-scale block @0x50079c-0x5008e4 now
         * IMPLEMENTED (**THE SOURCE FOUND**: qrichtext.cpp:3266-3274:
         * `if ( p && p->device()->devType() != QInternal::Printer )` →
         * the QPaintDeviceMetrics + scale_factor(logicalDpiX()) (the
         * v/96 helper @qrichtext.cpp:119-122 ≡ the 0x4EF550 div.d
         * helper, 8dp) scaling **cellspacing/border/innerborder/
         * outerborder** (the four int members — m_cellspacing76/
         * m_border80/m_x92/m_x84)). **The direction: != Printer (3)
         * → SCALE** — the table's == 3-EXCLUDED check vs the image/
         * hline == 3 check (the 8dp/8dq "inconsistency" — the SOURCE
         * CONFIRMS the table's != direction; QInternal::Printer = 0x03
         * — qnamespace.h (src): the PaintDeviceFlags enum {Widget=1,
         * Pixmap=2, Printer=3, ...}). The devType() read: the 8dp/8dq
         * devFlags byte-cast idiom ((devBytes[8] | devBytes[9]<<8) &
         * 0xf) — devFlags@+8 (the QWS QPaintDevice layout; QInternal
         * is NOT in the public include tree — the raw read stays).
         * logicalDpiX = the metric(7) call (the PdmDpiX=7 family,
         * 8dp). */
        QPaintDevice* dev = p->device();
        const unsigned char* devBytes = (const unsigned char*)dev;
        if (((devBytes[8] | (devBytes[9] << 8)) & 0xf) != 3) {
            QPaintDeviceMetrics metrics(dev);
            double xscale = (double)metrics.logicalDpiX() / 96.0;
            m_cellspacing76 = (int)(m_cellspacing76 * xscale);
            m_border80 = (int)(m_border80 * xscale);
            m_x92 = (int)(m_x92 * xscale);      /* innerborder */
            m_x84 = (int)(m_x84 * xscale);      /* outerborder */
        }
    }
    CTextTableCell* cell;
    for (cell = m_cells28.first(); cell != 0; cell = m_cells28.next())
        cell->realize();
    m_w16 = 0;
}

void CTextTable::resize(QPainter* p, int nwidth)
{
    /* vendor @0x4f15cc (608 B) — round 8dF, IMPLEMENTED. **THE
     * SOURCE FOUND**: qrichtext.cpp:2966-2996 (QTextTable::resize —
     * transcribed verbatim; the member map: cachewidth → m_x64 (the
     * 8dB identification — the GATE), stretch → m_x88 (the 8dB %
     * path), width → m_w16, outerborder → m_x84, layout → m_grid24,
     * fixwidth → m_x68 (the 8dB width-b path), height → m_h20). The
     * "play it again, Sam" double-pass (the vendor comment — the
     * second invalidate/minimumSize pass fixes the stretches) +
     * layout->heightForWidth/setGeometry/geometry. */
    if ( nwidth == m_x64 )   /* cachewidth */
        return;
    m_x64 = nwidth;
    m_painter60 = p;   /* painter */

    if ( m_x88 )   /* stretch */
        nwidth = nwidth * m_x88 / 100;

    m_w16 = nwidth + 2*m_x84;   /* width */
    m_grid24->invalidate();   /* layout */
    int shw = m_grid24->sizeHint().width() + 2*m_x84;
    int mw = m_grid24->minimumSize().width() + 2*m_x84;
    if ( m_x88 )
        m_w16 = QMAX( mw, nwidth );
    else
        m_w16 = QMAX( mw, QMIN( nwidth, shw ) );

    if ( m_x68 )   /* fixwidth */
        m_w16 = m_x68;

    // play it again, Sam, to fix the stretches
    m_grid24->invalidate();
    mw = m_grid24->minimumSize().width() + 2*m_x84;
    m_w16 = QMAX( m_w16, mw );

    int h = m_grid24->heightForWidth( m_w16-2*m_x84 );
    m_grid24->setGeometry( QRect(0, 0, m_w16-2*m_x84, h) );
    m_h20 = m_grid24->geometry().height()+2*m_x84;   /* height */
}

/* ---- the image cache (qrichtext.cpp:144-151): the vendor's file
 * static is the .bss word 0x647ef0 (no symbol), read by ~CTextImage
 * and the inlined image ctors. QPixmapInt is the vendor's name (the
 * QMapPrivate<QString, QPixmapInt> instantiations). */
struct QPixmapInt
{
    QPixmapInt() : ref( 0 ) {}
    QPixmap pm;
    int     ref;
};

static QMap<QString, QPixmapInt> *pixmap_map = 0;

/* D1 @0x5089ac (3064 B) — Qt's ~QTextImage (qrichtext.cpp:238). */
CTextImage::~CTextImage()
{
    if ( pixmap_map && pixmap_map->contains( m_src52 ) ) {
        QPixmapInt& pmi = pixmap_map->operator[](m_src52);
        pmi.ref--;
        if ( !pmi.ref ) {
            pixmap_map->remove( m_src52 );
            if ( pixmap_map->isEmpty() ) {
                delete pixmap_map;
                pixmap_map = 0;
            }
        }
    }
}

/* ---- round 8cz: CTextImage — the draw/realize stubs (the field map +
 * the ctor/D1 proofs are in the header's 8cz block). ---- */

void CTextImage::draw(QPainter* p, int x, int y, int ox, int oy,
                      int, int, int, int,
                      QRegion& backgroundRegion, const QColorGroup& cg,
                      const CTextOptions&)
{
    /* vendor @0x4f1ac0 (1216 B) — round 8dG, IMPLEMENTED. **THE
     * SOURCE FOUND**: qrichtext.cpp:263-297 (QTextImage::draw —
     * transcribed verbatim; the source's four UNNAMED trailing ints
     * (cx..ch UNUSED) + the commented-out `to` param kept). The
     * member map: **pm → m_pixmap28** (the +28 embedded QPixmap —
     * 16 B), **width/height → m_w16/m_h20** (the base members — the
     * source's width = m_w16 ✓ the 8cy map), **reg → (QRegion*)
     * m_entry24** (the +24 member — **NOW IDENTIFIED: the vendor's
     * `QRegion* reg`** (qrichtext_p.h:402) — **ALWAYS 0 in the
     * source** (the ctor's `reg = 0` — the only write; the `if (reg)`
     * leg is DEAD in the source but transcribed literally — the
     * machine reads the same word)). THE STRUCTURE:
     *   if ( pm.isNull() ) { p->fillRect(x-ox, y-oy, width, height,
     *                  cg.dark()); return; }   **the null-pixmap
     *                  placeholder (cg.dark())**
     *   if ( devType == Printer ) {              **the == 3 direction
     *       saveWorldMatrix();                    (image family: the
     *       metrics(logicalDpiY());               printer-only path —
     *       translate(x-ox, y-oy);                the 8dp realize's
     *       scale(scale_factor(logicalDpiY()),    == 3 ✓)**
     *               scale_factor(logicalDpiY())); **THE Y×2 QUIRK —
     *       drawPixmap(0, 0, pm);                 the source scales
     *       restoreWorldMatrix();                 BOTH axes by the
     *       return;                              logicalDpiY (NOT X
     *   }                                        for the width — the
     *                                            vendor's own bug,
     *   QRect r(x-ox, y-oy, pm.width(), pm.height());  transcribed
     *   backgroundRegion.subtract(r);            literally)
     *   if ( reg ) { the region copy + translate + unite }
     *   p->drawPixmap(x-ox, y-oy, pm);
     * scale_factor = v/96 (qrichtext.cpp:119-122 — the 8dp helper).
     * The 8cz "reads NO field >= +40" note SUPERSEDED: draw reads
     * m_entry24 (+24, the reg word) + m_pixmap28 (+28) + m_w16/m_h20.
     * The devType: the 8dp byte-cast idiom (== 3). */
    if ( m_pixmap28.isNull() ) {
        p->fillRect( x-ox , y-oy, m_w16, m_h20,  cg.dark() );
        return;
    }

    QPaintDevice* devI = p->device();
    const unsigned char* devBytesI = (const unsigned char*)devI;
    if (((devBytesI[8] | (devBytesI[9] << 8)) & 0xf) == 3) {
#ifndef QT_NO_TRANSFORMATIONS
        p->saveWorldMatrix();
        QPaintDeviceMetrics metrics(p->device());
        p->translate( x-ox, y-oy );
        p->scale( (double)metrics.logicalDpiY() / 96.0,
                  (double)metrics.logicalDpiY() / 96.0 );
        p->drawPixmap( 0, 0, m_pixmap28 );
        p->restoreWorldMatrix();
#else
        p->drawPixmap( x-ox, y-oy, m_pixmap28 );
#endif
        return;
    }

    QRect r( x-ox, y-oy, m_pixmap28.width(), m_pixmap28.height() );
    backgroundRegion = backgroundRegion.subtract( r );

    QRegion* reg = (QRegion*)m_entry24;
    if ( reg ){
        QRegion tmp( *reg );
        tmp.translate( x-ox, y-oy );
        backgroundRegion = backgroundRegion.unite( tmp );
    }
    p->drawPixmap( x-ox , y-oy, m_pixmap28 );
}

void CTextImage::realize(QPainter* p)
{
    /* vendor @0x4f0f68 (360 B, _ZN10CTextImage7realizeEP8QPainter)
     * — round 8dp, IMPLEMENTED (the full decode — completing the 8cz
     * partial; THE DPI-FAMILY DEPENDENCIES RESOLVED this round: the
     * Pdm enum = PdmWidth 1 ... PdmDpiX 7 / PdmDpiY 8 (qpaintdevice-
     * metrics.h:52-60 — the vendor's a1 = 7/8 = the H/V DPI metrics
     * CONFIRMED); **QPainter is NOT polymorphic** (no virtuals — the
     * two "virtual" hits in qpainter.h are comments) → the layout
     * {flags@0, **pdev@4**, ...} → the vendor's [p+4] device read =
     * **pdev** = the PUBLIC QPainter::device() (qpainter.h:69/383);
     * the vendor's raw vtable+24 calls = **metric()** — the QWS
     * vtable D1/D0/scanLine/bytesPerLine/graphicsContext/cmd/metric
     * puts metric @+24 ✓ — and QPaintDeviceMetrics::logicalDpiX()/
     * logicalDpiY() = pdev->metric(PdmDpiX/Y) — the PUBLIC API
     * (metric() itself is PROTECTED, qpaintdevice.h:187/205 — the
     * metrics class is the friend); the 0x4EF550 helper = the plain
     * /96.0 double division (the rodata 96.0 @0x5CFF68 — 8dh).
     *
     * ENTRY (@0x4f0f90): **m_w16 = m_w48** (@0x4f0f90-9c — the width
     * restore from the +48 copy — the UNCONDITIONAL store: it is the
     * 0x4f0f98 beqz's DELAY SLOT — it executes even on the p == 0
     * return!). **if (p == 0) → RETURN** (@0x4f0f98 → 0x4f0fc0 the
     * epilogue — the $f20/$f21 FP restore — automatic).
     *
     * THE DPI BLOCK (@0x4f0fa0-0x4f10b0): device = p→>device() (the
     * vendor's [p+4] = pdev — PROVEN above); **if ((lhu[device+8] &
     * 0xf) == 3)** — the vendor's device check: the [dev+8] halfword
     * — the QWS QPaintDevice layout {vptr@0, HANDLE hd@4, **ushort
     * devFlags@8**, ushort painters@10} → the +8 field = **devFlags**
     * (the 8cz "Depth1??" enum guess REPLACED — it is NOT a depth
     * enum; the == 3 SEMANTICS PENDING — devFlags is PROTECTED +
     * friend-restricted → the byte-cast read (the isBreakable raw-
     * byte idiom — char access always legal; the two byte loads =
     * the LE lhu)). Inside the branch:
     * - **QPaintDeviceMetrics metrics(device)** (@0x4f0fa4/0x4f0fdc
     *   — the ctor call is INSIDE the == 3 branch — the t9 loaded
     *   pre-branch @0x4fa4, the jalr @0x4fdc).
     * - **scaleH = metric(7)/96.0** (@0x4f0fe4-0x4f101c — a0 =
     *   [metrics+0] = pdev; the device vtable+24 = metric, a1 = 7 =
     *   PdmDpiX; mtc1/cvt.d.w; the 0x4EF550 helper via the
     *   gp-slot[644730] = 0x4f0000 then the addiu −0xAB0 = the div.d
     *   by 96.0).
     * - **m_w16 = (int)(scaleH * m_w16)** (@0x4f1024 mul.d + the
     *   0x4f1054 cvt.w.d + the 0x4f1064 swc1 [img+16] — the
     *   round-to-nearest conversion idiom — the cfc1/ctc1 flag dance;
     *   the SAME toolchain + flags emit the same sequence for the
     *   (int) cast — the 8dn NOTE).
     * - **scaleV = metric(8)/96.0** (@0x4f1028-0x4f107c — the vtable
     *   reloaded, a1 = 8 = PdmDpiY — the SECOND metric call: the
     *   image uses BOTH 7+8 — **unlike CTextTable::realize's single
     *   7** — the vendor inconsistency).
     * - **m_h20 = (int)(scaleV * m_h20)** (@0x4f1080 mul.d + the
     *   0x4f10a4 cvt.w.d + the 0x4f10b0 swc1 [img+20]).
     *
     * NOTE: the image's check is **== 3 → scale** — the SAME direction
     * as gotoParagraph (8dh) but the **OPPOSITE of CTextTable::realize
     * (8dn: != 3 → scale)** — the vendor inconsistency, reproduced
     * literally. The 8cz stub's "the vendor's layout never runs in
     * the skeleton: parse is a stub" note STANDS (the image items
     * need the parse family — the reproduction is fidelity-only, the
     * gate-unreachable). */
    m_w16 = m_w48;
    if (p == 0)
        return;
    QPaintDevice* dev = p->device();
    const unsigned char* devBytes = (const unsigned char*)dev;
    if (((devBytes[8] | (devBytes[9] << 8)) & 0xf) == 3) {
        QPaintDeviceMetrics metrics(dev);
        double scaleH = (double)metrics.logicalDpiX() / 96.0;
        m_w16 = (int)(scaleH * m_w16);
        double scaleV = (double)metrics.logicalDpiY() / 96.0;
        m_h20 = (int)(scaleV * m_h20);
    }
}

/* ---- round 8da: CTextHorizontalLine — the draw/realize stubs (the
 * h = 8 thickness default + the field proofs are in the header's 8da
 * block). CTextLineBreak is fully inline (the empty draw + the
 * breakLine/clearBehind overrides + the ctor stub below). ---- */

CTextLineBreak::CTextLineBreak(const QMap<QString, QString>& attr)
    : m_clear24(0)
{
    /* vendor @0x4f6dbc (1116 B) — round 8dG, IMPLEMENTED. **THE
     * SOURCE FOUND**: qrichtext.cpp:335-347 (QTextLineBreak's ctor —
     * transcribed verbatim; clr → m_clear24 — the 8da mapping
     * CONFIRMED: 'left' → 1, 'right' → 2, 'both'/'all' → 3, no match
     * → 0 = ClearNone ≡ the machine's @0x4f7070/0x4f7110/0x4f7148/
     * 0x4f7174 stores). The Clear enum: CTextCustomItem::Clear
     * (ClearNone=0/ClearLeft/ClearRight/ClearBoth — the skeleton's
     * 8cx enum). attr["clear"].lower() — the const operator[] + the
     * QString::lower. The base inits (the machine's inlined
     * CTextCustomItem ctor — the 8da-proven stores): +4 = 1 (the
     * QShared count), +16 = -1 (width), +8/+12/+20 = 0 (xpos/ypos/
     * height). */
    m_flag4 = 1;
    m_x8 = 0;
    m_y12 = 0;
    m_w16 = -1;
    m_h20 = 0;

    m_clear24 = 0;   /* clr = ClearNone */
    if ( attr.contains("clear") ) {
        QString s = attr["clear"].lower();
        if ( s  == "left" )
            m_clear24 = 1;   /* ClearLeft */
        else if ( s == "right" )
            m_clear24 = 2;   /* ClearRight */
        else if ( s == "both" || s == "all")
            m_clear24 = 3;   /* ClearBoth */
    }
}

void CTextHorizontalLine::draw(QPainter* p, int x, int y,
                               int ox, int oy, int, int, int, int,
                               QRegion&, const QColorGroup& cg,
                               const CTextOptions& to)
{
    /* vendor @0x4f125c (632 B) — round 8dG, IMPLEMENTED. **THE
     * SOURCE FOUND**: qrichtext.cpp:318-334 (QTextHorizontalLine::
     * draw — transcribed verbatim; the source's own commented-out
     * first param line + the four unnamed ints kept). The member
     * map: width → m_w16, height → m_h20 (the +20 thickness — the
     * 8cy default 8... hmm — the source's CTOR: height = 8 (the
     * 8da "default 8" ✓ — the skeleton's hline ctor). THE STRUCTURE:
     *   QRect r(x-ox, y-oy, width, height);
     *   to.erase(p, r);                          **the 8dC erase**
     *   if (devType == Printer) {                 **the == 3 direction
     *       QPen oldPen = p->pen();               (the hline family:
     *       p->setPen(QPen(cg.text(), height/8));  realize DURING
     *       p->drawLine(r.left()-1, y-oy+height/2,   printer only —
     *                    r.right()+1, y-oy+height/2);  the 8dq realize
     *       p->setPen(oldPen);                    scales ONLY for the
     *   } else {                                 printer — the source
     *       qDrawShadeLine(p, r.left()-1, y-oy+height/2,   confirms the
     *                    r.right()+1, y-oy+height/2, cg,  8dq == 3
     *                    TRUE, height/8);         direction)**
     *   }
     * qDrawShadeLine(QPainter*, int, int, int, int, const QColorGroup&,
     * bool sunken = TRUE, int lineWidth = 1, int midLineWidth = 0) —
     * qdrawutil.h:53-55 ✓ (the include: 8dF). */
    QRect r( x-ox, y-oy, m_w16, m_h20);
    to.erase( p, r );
    QPaintDevice* devH = p->device();
    const unsigned char* devBytesH = (const unsigned char*)devH;
    if (((devBytesH[8] | (devBytesH[9] << 8)) & 0xf) == 3) {
        QPen oldPen = p->pen();
        p->setPen( QPen( cg.text(), m_h20/8 ) );
        p->drawLine( r.left()-1, y-oy+m_h20/2, r.right()+1, y-oy+m_h20/2 );
        p->setPen( oldPen );
    } else {
        qDrawShadeLine( p, r.left()-1, y-oy+m_h20/2, r.right()+1, y-oy+m_h20/2, cg, true, m_h20/8 );
    }
}

void CTextHorizontalLine::realize(QPainter* p)
{
    /* vendor @0x4f19cc (244 B, _ZN18CTextHorizontalLine7realizeEP8QPainter)
     * — round 8dq, IMPLEMENTED (the full decode — THE DPI-FAMILY
     * FOURTH member, reproduced with the 8dp technique).
     *
     * ENTRY (@0x4f19f0): **if (p == 0) → RETURN** (the beqz → the
     * epilogue). The device = [p+4] = pdev (QPainter NOT polymorphic
     * — 8dp: {flags@0, pdev@4, ...}); **if ((lhu[dev+8] & 0xf) ==
     * 3)** — the devFlags check (the QWS layout {vptr@0, HANDLE hd@4,
     * ushort devFlags@8, ...} — the == 3 → scale direction =
     * CTextImage::realize / gotoParagraph's, the OPPOSITE of
     * CTextTable::realize's): QPaintDeviceMetrics metrics(dev)
     * (@0x4f19fc/0x4f1a30 — the ctor INSIDE the branch); **scaleV =
     * metric(8)/96.0** (@0x4f1a38-0x4f1a70 — the vtable+24 = metric,
     * a1 = 8 = PdmDpiY — **the V-DPI metric ONLY** (no 7 call —
     * unlike the image's 7+8 pair); the 0x4EF550 helper via the
     * gp-slot[644730] = 0x4f0000 then the addiu −0xAB0 = the /96.0);
     * **m_h20 = (int)(scaleV * m_h20)** (@0x4f1a74 mul.d + the
     * 0x4f1a98 cvt.w.d round-to-nearest idiom + the 0x4f1aa4 swc1
     * [this+20] — **the line thickness scales with the V-DPI** —
     * the thickness is a vertical dimension, makes sense).
     *
     * The semantics: m_h20 = the 8 thickness (the 8da's ONLY
     * class-specific data) — the DPI scaling adjusts the drawn
     * thickness on the DPI-3 devices. The 8da "never runs in the
     * skeleton" note STANDS (the hline items need the parse family —
     * fidelity-only, gate-unreachable). */
    if (p == 0)
        return;
    QPaintDevice* dev = p->device();
    const unsigned char* devBytes = (const unsigned char*)dev;
    if (((devBytes[8] | (devBytes[9] << 8)) & 0xf) == 3) {
        QPaintDeviceMetrics metrics(dev);
        double scaleV = (double)metrics.logicalDpiY() / 96.0;
        m_h20 = (int)(scaleV * m_h20);
    }
}

int CRichTextFormatter::gotoNextLine(QPainter* painter)
{
    /* vendor @0x4f2464 (972 B, _ZN18CRichTextFormatter12gotoNextLine
     * EP8QPainter) — round 8dc, IMPLEMENTED (the full decode). The
     * line advance — TWO paths on atEnd():
     *
     *  COMMON: s1 = m_x12 (pos @0x4f2494); m_x16 = pos (@0x4f249c —
     *    BEFORE atEnd reads [f+16]!); s2 = painter (@0x4f24a8 delay).
     *
     *  atEnd TRUE (@0x4f24b4 fall-through @EM@ the margin-collapse
     *  path — returns 0):
     *   - m_x16 = pos+1 (@0x4f24d4); the yQuery update: [f+84] =
     *     m_x48 + [f+84] + 1 (@0x4f24b8-0x4f24d8);
     *   - s3 = the own item's bottom margin: rt->m_item76->margin
     *     (MarginBottom=3) @0x4f24cc-0x4f2508 — the -1 UNSET → 0; the
     *     vendor calls margin() TWICE (the first = the -1 check, the
     *     second = the value — reproduced literally);
     *   - if (!rt->m_nextSibling92): s3 += rt->m_parent0->bottomMargin()
     *     (@0x4f2804-0x4f282c — the 8cn margin-collapsing family; the
     *     parent null-check @0x4f280c);
     *   - next = rt->nextInDocument() (@0x4f251c); if (next):
     *     s2 = next->m_item76->margin(MarginTop=2) (-1 → 0; the
     *     twice-call @0x4f2538-0x4f256c); if (!next->m_prevSibling88):
     *     s2 += next->m_parent0->topMargin() (@0x4f27c8-0x4f27e8);
     *   - s3 = s3 - s2 (the COLLAPSE @0x4f2580/0x4f27f4);
     *   - if (s3 > 0) (@0x4f2584 blez → skip): m_flow4->adjustFlow
     *     (m_yQuery84, m_x44, s3, TRUE) (@0x4f2588-0x4f25a4 — the int&
     *     yQuery) THEN m_yQuery84 += s3 (the reload @0x4f25a8 + add
     *     @0x4f25b0 + store @0x4f25b4);
     *   - the L/R pair: L = adjustLMargin(m_yQuery84, m_leftBase68,
     *     (int)(m_scale96*4.0)) (@0x4f25b8-0x4f2610 — the dead
     *     [flow+0] load @0x4f25d4); m_x40 = L (@0x4f2614);
     *     v0 = L + m_leftIndent76 (@0x4f2618-0x4f262c); R =
     *     adjustRMargin(m_yQuery84, m_rightBase72, extra2)
     *     (@0x4f2630-0x4f266c); m_leftMargin60 = v0 (the DELAY-slot
     *     store @0x4f2670 — BEFORE the R callee runs); m_rightMargin64
     *     = R (@0x4f267c);
     *   - rt->m_height100 = m_yQuery84 - rt->m_origin96 (@0x4f2680-
     *     0x4f2690); rt->m_flag104 = 0 (the byte, the delay @0x4f2698);
     *   - return 0 (the a1 = 0 @0x4f2688 delay).
     *
     *  atEnd FALSE (@0x4f269c @EM@ the plain advance — returns 1):
     *   - the yQuery update (the same formula @0x4f26b0-0x4f26c8);
     *   - the L/R pair (the same stores @0x4f26f8-0x4f2784 — no
     *     adjustFlow, no margin walk, no [rt+100]/[rt+104]);
     *   - m_x20 = m_leftMargin60 (@0x4f2770/0x4f277c — the [f+60]
     *     reload AFTER the delay store); m_x16 = m_x16 + 1 (@0x4f276c/
     *     0x4f2774/0x4f2788); m_x48 = 0 (@0x4f278c);
     *   - updateCharFormat(painter) (@0x4f2790 — the stub);
     *   - return 1 (the li a1,1 @0x4f279c + the epilogue move v0,a1).
     *
     * ROUND 8dd UPDATE: the bottomMargin/topMargin legs are now REAL
     * (the 8cn completion — the full 1100-B traces implemented: the
     * own/next parent-chain walks with the accumulate-and-stop +
     * last-child-skip semantics) — the collapse arithmetic is
     * FULLY real. */
    int pos = m_x12;
    m_x16 = pos;
    if (atEnd()) {
        m_x16 = pos + 1;
        m_yQuery84 = m_x48 + m_yQuery84 + 1;
        CTextParagraph* rt = m_rt0;   /* 8dh: m_rt0 is a CTextParagraph*
                                       * (gotoNextLine touches only
                                       * paragraph members) */
        int s3;
        int m = rt->m_item76->margin(QStyleSheetItem::MarginBottom);
        if (m == -1)
            s3 = 0;
        else
            s3 = rt->m_item76->margin(QStyleSheetItem::MarginBottom);
        if (rt->m_nextSibling92 == 0) {
            CTextParagraph* par = rt->m_parent0;
            if (par != 0)
                s3 += par->bottomMargin();
        }
        CTextParagraph* next = rt->nextInDocument();
        int s2 = 0;
        if (next != 0) {
            int m2 = next->m_item76->margin(QStyleSheetItem::MarginTop);
            if (m2 == -1)
                s2 = 0;
            else
                s2 = next->m_item76->margin(QStyleSheetItem::MarginTop);
            if (next->m_prevSibling88 == 0) {
                CTextParagraph* npar = next->m_parent0;
                if (npar != 0)
                    s2 += npar->topMargin();
            }
        }
        s3 = s3 - s2;
        if (s3 > 0) {
            m_flow4->adjustFlow(m_yQuery84, m_x44, s3, true);
            m_yQuery84 = m_yQuery84 + s3;
        }
        int L = m_flow4->adjustLMargin(m_yQuery84, m_leftBase68,
                                       (int)(m_scale96 * 4.0));
        m_x40 = L;
        int v0 = L + m_leftIndent76;
        m_leftMargin60 = v0;              /* the delay-slot store — BEFORE
                                           * the R callee */
        int R = m_flow4->adjustRMargin(m_yQuery84, m_rightBase72,
                                       (int)(m_scale96 * 4.0));
        m_rightMargin64 = R;
        rt->m_height100 = m_yQuery84 - rt->m_origin96;
        rt->m_flag104 = 0;
        return 0;
    }
    /* the plain advance (atEnd FALSE) */
    m_yQuery84 = m_x48 + m_yQuery84 + 1;
    int L = m_flow4->adjustLMargin(m_yQuery84, m_leftBase68,
                                   (int)(m_scale96 * 4.0));
    m_x40 = L;
    int v0 = L + m_leftIndent76;
    m_leftMargin60 = v0;                  /* the delay-slot store */
    int R = m_flow4->adjustRMargin(m_yQuery84, m_rightBase72,
                                   (int)(m_scale96 * 4.0));
    m_rightMargin64 = R;
    m_x20 = m_leftMargin60;
    m_x16 = m_x16 + 1;
    m_x48 = 0;
    updateCharFormat(painter);
    return 1;
}

void CRichTextFormatter::updateCharFormat(QPainter* p)
{
    /* vendor @0x4f1f80 (828 B) — round 8dc DECLARED, round 8dg
     * IMPLEMENTED (the full decode). The sequence:
     *   if (pastEnd()) return;               (@0x4f1fb4-0x4f00c8)
     *   format = elem[m_x16].m_format8;      (@0x4f1ff8-0x4f000c: the
     *     rich array + x16*16, s4 = [elem+8]; the SAME element access
     *     as atEndOfLine/8de)
     *   QFont font(format→>m_font8);      (the local copy @0x4f2010-
     *     20: the QFont ctor @+8 = the format's font member)
     *   QFontMetrics metrics(font);          (@0x4f202c-38: the local
     *     metrics ctor from the copy)
     *   ~QFont(font);                        (@0x4f2044-50)
     *   if (p != 0):                         (@0x4f2058 beqz)
     *     QFont font2(format→>m_font8);   (@0x4f2060-70)
     *     p→>setFont(font2);              (@0x4f207c)
     *     ~QFont(font2);                     (@0x4f2094-0x4f20a0)
     *     metrics = p→>fontMetrics();     (@0x4f20ac-0x4f00d0: the
     *       painter's metrics OVERWRITE the local (the sret sp+36 →
     *       the operator= → the ~QFontMetrics sp+36 @0x4f20dc))
     *   m_ascent24 = metrics.ascent();       (@0x4f20f4-0x4f0108:
     *     [f+24] = the ascent)
     *   m_descent28 = metrics.descent();     (@0x4f210c-0x4f0128:
     *     [f+28] = the descent)
     *   item = format→>m_item44;          (@0x4f211c: [s4+44] —
     *     the 8dg field44 CORRECTION)
     *   if (item != 0):                      (@0x4f2124 beqz)
     *     if (item→>m_w16 < 0):           (@0x4f212c-0x4f0134: the
     *       bltz → 0x4f2210)
     *       item→>realize(p);             (the vtable +12 slot —
     *         the unrealized (w = −1 "auto") → realize; the
     *         `b 0x4f213c` @0x4f2228 rejoins the [f+40] check)
     *     if (m_x40 >= 0 &&         (@0x4f213c-0x4f0168: the
     *          item→>expandsHorizontally())   bltz skip + the vtable
     *                                          +32 slot + the bnez):
     *       item→>resize(p, (m_x40 − m_leftMargin60
     *                − m_rightMargin64) − metrics.width(' '));
     *                                         (@0x4f21bc-0x4f0204: the
     *       v0 = [f+60], v1 = [f+40]−[f+60], s1 = v1−[f+64],
     *       a2 = s1−width(' ') — the space-width subtraction; the
     *       vtable +40 resize slot via [vptr+40] @0x4f21d4; the
     *       `b 0x4f2170` rejoin)
     *     if (item→>placement() == 0)     (@0x4f2170-0x4f018c: the
     *                                          vtable +16 slot; the
     *       m_ascent24 = item→>m_h20;       bnez → skip)
     *                                         (@0x4f2194-0x4f019c:
     *       the ascent = the item's HEIGHT)
     *   m_format88 = format;                 (@0x4f21a4: [f+88] = the
     *                                          current format —
     *     stored BETWEEN the ~QFontMetrics calls @0x4f21a0-0x4f01a8)
     *   return.
     * The EH cleanup region @0x4f2230-0x4f22b8 (the QFont/QFontMetrics
     * destructor legs + the operator delete) — unreachable in the
     * normal flow, NOT reproduced. The QChar ' ' local (the bytes
     * {0,32} @0x4f21d0-0x4f21dc → the width(' ') arg @0x4f21f0):
     * the skeleton uses the C++ char→QChar conversion (equivalent).
     * The callers: gotoLineStart's tail @0x4f22e8 / gotoNextLine's
     * plain path @0x4f2790. */
    if (pastEnd())
        return;
    const CTextRichStringElement* e =
        (const CTextRichStringElement*)((char*)m_rt0->m_rich60.m_array0 +
                                        m_x16 * 16);
    CTextCharFormat* format = e->m_format8;
    QFont font(format->m_font8);
    QFontMetrics metrics(font);
    if (p != 0) {
        QFont font2(format->m_font8);
        p->setFont(font2);
        metrics = p->fontMetrics();
    }
    m_ascent24 = metrics.ascent();
    m_descent28 = metrics.descent();
    CTextCustomItem* item = format->m_item44;
    if (item != 0) {
        if (item->m_w16 < 0)
            item->realize(p);
        if (m_x40 >= 0 && item->expandsHorizontally())
            item->resize(p, (m_x40 - m_leftMargin60
                             - m_rightMargin64) - metrics.width(' '));
        if (item->placement() == 0)
            m_ascent24 = item->m_h20;
    }
    m_format88 = format;
}

/* ---- round 8de: the formatter's small trio — gotoLineStart /
 * lineGeometry / position (the CQtTriple return). ---- */

void CRichTextFormatter::gotoLineStart(QPainter* p)
{
    /* vendor @0x4f22bc (52 B, _ZN18CRichTextFormatter13gotoLineStart
     * EP8QPainter) — round 8de, IMPLEMENTED. The sequence:
     *   v1 = [f+60] + [f+56]  (@0x4f22c8-0x4f22d4: m_leftMargin60 +
     *     m_x56); [f+20] = v1 (@0x4f22dc: m_x20 = the line-start X);
     *   [f+16] = [f+8]        (@0x4f22d0/0x4f22e0: m_x16 = m_x8 —
     *     the 8bw "gotoLineStart sets it from +8" note CONFIRMED);
     *   [f+36] = 0 (@0x4f22e4); [f+32] = 0 (the delay @0x4f22ec);
     *   TAIL updateCharFormat(painter) (@0x4f22e8 `jr t9` — a0 =
     *     this, a1 = the painter from entry).
     * The callers: rightOneItem @0x500b68 / left @0x500e54/0x5010b8 /
     * update @0x501654 / goTo @0x502180 / drawLine @0x50c978. */
    m_x20 = m_leftMargin60 + m_x56;
    m_x16 = m_x8;
    m_x36 = 0;
    m_x32 = 0;
    updateCharFormat(p);
}

QRect CRichTextFormatter::lineGeometry() const
{
    /* vendor @0x4efe00 (72 B, const) — round 8de, IMPLEMENTED. The
     * QRect sret (a0) = this (a1): x1 = 0 (@0x4f003c `sw zero,0(a3)`);
     * y1 = m_yQuery84 (@0x4efe20/0x4f0044 [f+84]); x2 = max
     * (m_x40, m_x44) − 1 (@0x4efe00-0x4f0018: the slt/
     * max swap + the −1 @0x4efe24); y2 = m_yQuery84 + m_x48 − 1
     * (@0x4efe1c-0x4f002c: [f+84]+[f+48]−1). The C++ setCoords
     * writes the same four members (the vendor's Qt QRect = {x1,y1,
     * x2,y2} — qrect.h:128-133).
     * The callers: CTextEdit::drawContentsOffset @0x4eca38 /
     * CRichTextIterator::lineGeometry @0x5017e4/0x501840 / goTo
     * @0x50211c / CRichTextIterator::goTo(QPoint) @0x502384 /
     * CRichText::draw @0x50e3a8. */
    QRect r;
    int x2 = m_x40;
    if (x2 < m_x44)
        x2 = m_x44;
    r.setCoords(0, m_yQuery84, x2 - 1, m_yQuery84 + m_x48 - 1);
    return r;
}

CQtTriple CRichTextFormatter::position() const
{
    /* vendor @0x4efe48 (36 B, const) — round 8de, IMPLEMENTED. The
     * 12-B CQtTriple sret: m_a = [[this+0]->m_id108 (@0x4efe48-0x4f0050:
     * v0 = [f+0] = the CRichText*, v1 = [rt+108] = the paragraph ID
     * — the global .bss counter family, 8cr/8cs); m_b = m_x16
     * (@0x4f004c [f+16]); m_c = m_x32 (@0x4f0054 [f+32]). The callers:
     * CRichTextIterator::position @0x4efea8/0x4efed0 / drawLine
     * @0x50d260/0x50d298. */
    CQtTriple t;
    t.m_a = m_rt0->m_id108;
    t.m_b = m_x16;
    t.m_c = m_x32;
    return t;
}

/* ---- round 8df: the formatter's mover family — atEndOfLine /
 * update / updateLayout / rightOneItem / lazyRightOneItem (the decls
 * + the caller maps are in the header's 8df blocks) + the callee
 * stubs (gotoParagraph/makeLineLayout/gotoNextItem/right). ---- */

bool CRichTextFormatter::atEndOfLine() const
{
    /* vendor @0x501f48 (260 B, const) — round 8df, IMPLEMENTED. The
     * sequence:
     *   if (m_x12 < m_x16) return true;      (@0x501f70-0x4f0078: the
     *     slt + the bnez with the li s0,1 delay)
     *   if (m_x16 != m_x12) return false;    (@0x501f7c beq + the
     *     move s0,zero delay @0x501f80)
     *   ELSE (m_x16 == m_x12) the ELEMENT check (@0x501fac):
     *     the vendor copies rich.m_array0[m_x16].m_text12 — the
     *     QString copy ctor (@0x51fc0: a1 = array + x16*16 + 12) —
     *     then releases it (the inlined ~QString @0x51fd0-0x50230:
     *     len = [d+12], ref-- [d+0], the shared_null invalidate +
     *     deleteSelf when ref hits 0) — a NET NO-OP on the data
     *     (ref++/ref%; the deleteSelf leg unreachable — shared_null's
     *     self-ref keeps ref > 0; the qstring.h:651-658 idiom family).
     *     The observable effect: return !(m_x32 <S (int)len - 1)
     *     (@0x501fd8-0x4f0028: the SIGNED slt — len = 0 → (int)len-1
     *     = -1 → the comparison false → TRUE returned). The skeleton
     *     reads len directly (the documented no-op equivalence). */
    if (m_x12 < m_x16)
        return true;
    if (m_x16 != m_x12)
        return false;
    const CTextRichStringElement* e =
        (const CTextRichStringElement*)((char*)m_rt0->m_rich60.m_array0 +
                                        m_x16 * 16);
    int lenM1 = (int)e->m_text12->len - 1;
    return !(m_x32 < lenM1);
}

void CRichTextFormatter::update(QPainter* p)
{
    /* vendor @0x5015f0 (256 B) — round 8df, IMPLEMENTED. The
     * re-layout driver:
     *   s2 = m_x16 / s3 = m_x32 captured FIRST (@0x501624/0x501628 —
     *     BEFORE the calls below move them);
     *   gotoParagraph(p, m_rt0) (@0x501618-0x4f0030: a2 = [f+0]);
     *   makeLineLayout(p) (@0x50163c);
     *   gotoLineStart(p) (@0x501654);
     *   while (m_x16 < s2): if (!rightOneItem(p)) break
     *     (@0x501684-0x4f0098: the condition reload + the call + the
     *     beqz exit);
     *   while (m_x32 < s3): right(p) (@0x50169c-0x5006d0).
     * HAZARD (documented in the header): the right() STUB is a no-op
     * → the second loop SPINS if update() is invoked with m_x32 < s3.
     * update is unreachable in the skeleton (the layout path is
     * statically dead in the gate — 8dc's real gotoNextLine already
     * proves it). */
    int s2 = m_x16;
    int s3 = m_x32;
    gotoParagraph(p, m_rt0);
    makeLineLayout(p);
    gotoLineStart(p);
    while (m_x16 < s2) {
        if (!rightOneItem(p))
            break;
    }
    while (m_x32 < s3)
        right(p);
}

bool CRichTextFormatter::updateLayout(QPainter* p, int ymax)
{
    /* ROUND 8dJ — RETURN TYPE FIXED: void ' ' **bool** (the source
     * qrichtext.cpp:2695-2699 `return b == 0` + the machine's
     * `sltiu v0,s0,1` @0x50056c). The three exits: par==0 after
     * gotoParagraph ' ' TRUE (b == 0 — the doc end); the ymax gate
     * ' ' FALSE (par != 0 — more paragraphs remain — doResize
     * re-arms the timer on it); next==0 ' ' TRUE. */
    /* vendor @0x500454 (324 B) — round 8df, IMPLEMENTED (the 8bl
     * doLayout driver target; the STUB replaced). The sequence:
     *   s0 = m_rt0 ([f+0]); gotoParagraph(p, s0) (@0x500480-0x4f0094);
     *   if (s0 == 0) return (@0x50049c beqz);
     *   LOOP (@0x5004a4):
     *     if (width >= 0 && width < m_yQuery84) return
     *       (@0x5004a4-0x4f00b8: the bltz skip + the slt/bnez);
     *     if (s0->m_flag104) {           (@0x5004c0-0x4f00c8 lbu 104)
     *       the LAYOUT loop (@0x500530):
     *         makeLineLayout(p);
     *         if (gotoNextLine(p)) repeat;   (@0x500548-0x4f005c bnez)
     *         else fall to the walk;
     *     } else {
     *       m_yQuery84 = s0->m_origin96 + s0->m_height100
     *         (@0x5004d0-0x4f00e0: [f+84] = [s0+96] + [s0+100] @EM@
     *         **the +100 height-write family** — the 8bl note
     *         resolved: yQuery RESET from the paragraph's
     *         origin+height);
     *     }
     *     next = s0->nextInDocument() (@0x5004e4-0x4f00f0);
     *     if (next == 0) return (@0x5004f8 beqz);
     *     s0 = next;
     *     if (s0->m_flag104) initParagraph(p, s0)   (@0x500510-20:
     *       a0 = s1, a1 = s2 @0x500518, a2 = s0 delay);
     *     else gotoParagraph(p, s0)  (@0x50058c cold: t9 + the
     *       a0 = s1 delay @0x500594 + b @0x500518);
     *     → loop (@0x500528 b 0x5004a4).
     * The dead `sltiu v0,s0,1` artifacts (@0x5004a0/0x5004bc/
     * 0x50056c) NOT reproduced. The skeleton's m_flow4 (+4) = 0
     * (defensive) — the vendor leaves it UNINITIALIZED (the latent
     * bug); the layout path never runs in the gate. */
    CTextParagraph* par = m_rt0;
    gotoParagraph(p, par);
    if (par == 0)
        return true;   /* b == 0 — the doc end (the 8dJ return) */
    for (;;) {
        if (ymax >= 0 && ymax < m_yQuery84)
            return false;   /* the ymax gate — more remains (8dJ) */
        if (par->m_flag104) {
            for (;;) {
                makeLineLayout(p);
                if (gotoNextLine(p))
                    continue;
                break;
            }
        } else {
            m_yQuery84 = par->m_origin96 + par->m_height100;
        }
        CTextParagraph* next = par->nextInDocument();
        if (next == 0)
            return true;   /* b == 0 (the 8dJ return) */
        par = next;
        if (par->m_flag104)
            initParagraph(p, par);
        else
            gotoParagraph(p, par);
    }
}

bool CRichTextFormatter::rightOneItem(QPainter* p)
{
    /* vendor @0x500ad4 (336 B) — round 8df, IMPLEMENTED. The
     * sequence:
     *   if (atEnd()) {                    (@0x500af8-0x4f00b14)
     *     next = m_rt0->nextInDocument() (@0x500bc0-0x4f00bc4: a0 =
     *       [s0+0]);
     *     if (next == 0) return false;   (@0x500bd4 beqz + the
     *       move v0,zero delay @0x500bd8);
     *     if (next->m_flag104)           (@0x500bdc lbu 104)
     *       updateLayout(p, -1);         (@0x500be0-0x500c20: the
     *         `li a2,-1` delay @0x500bf0 + the cold jump @0x500c1c);
     *     gotoParagraph(p, next);        (@0x500bf4-0x4f00c08);
     *     makeLineLayout(p); gotoLineStart(p);   (@0x500c08 b
     *       @0x500b48 → the shared tail);
     *     return true;                   (@0x500b7c li v0,1);
     *   }
     *   if (m_x16 < m_x12) {             (@0x500b1c-0x4f00b34: the
     *     gotoNextLine(p); return true;  slt + the bnez @0x500b98
     *     (the shared epilogue).        }
     *   gotoNextItem(p);                 (@0x500b3c-0x4f00b40);
     *   makeLineLayout(p); gotoLineStart(p);
     *   return true. */
    if (atEnd()) {
        CTextParagraph* next = m_rt0->nextInDocument();
        if (next == 0)
            return false;
        if (next->m_flag104)
            updateLayout(p, -1);
        gotoParagraph(p, next);
        makeLineLayout(p);
        gotoLineStart(p);
        return true;
    }
    if (m_x16 < m_x12) {
        gotoNextLine(p);
        return true;
    }
    gotoNextItem(p);
    makeLineLayout(p);
    gotoLineStart(p);
    return true;
}

bool CRichTextFormatter::lazyRightOneItem()
{
    /* vendor @0x4fb13c (220 B) — round 8df, IMPLEMENTED. ROUND 8dI:
     * the signature FIXED — the param REMOVED (the source: qrichtext_p
     * .h:461 `bool lazyRightOneItem();` + the machine _ZN18CRichText
     * Formatter16lazyRightOneItem**Ev** — the 8df (QPainter*) form was
     * a mangled-name MISMATCH; the body never used p). The
     * sequence:
     *   if (atEnd()) {                   (@0x4fb158-0x4f00180)
     *     next = m_rt0->nextInDocument(); (@0x4fb188-0x4f00190)
     *     if (next == 0) return false;   (@0x4fb1ac beqz + the
     *       move v1,zero delay @0x4fb1b0);
     *     gotoParagraph(NULL, next);     (@0x4fb1a0-0x4f001b4: a1 =
     *       ZERO @0x4fb1a8 @EM@ the LAZY variant passes a NULL
     *       painter @EM@ the p arg is UNUSED);
     *     return true;                   (@0x4fb1c0 li v1,1);
     *   }
     *   if (pastEnd()) return true;      (@0x4fb1d8-0x4f001e8: the
     *     jalr pastEnd + the bnez with the li v1,1 delay);
     *   m_x32 = 0;                       (@0x4fb1f0);
     *   m_x16 = m_x16 + 1;               (@0x4fb1ec-0x4f00f8);
     *   m_x36 = 0;                       (@0x4fb1fc);
     *   return true. */
    if (atEnd()) {
        CTextParagraph* next = m_rt0->nextInDocument();
        if (next == 0)
            return false;
        gotoParagraph(0, next);
        return true;
    }
    if (pastEnd())
        return true;
    m_x32 = 0;
    m_x16 = m_x16 + 1;
    m_x36 = 0;
    return true;
}

void CRichTextFormatter::makeLineLayout(QPainter* p)
{
    /* vendor @0x4ff8f4 (2912 B, _ZN18CRichTextFormatter14makeLineLayout
     * EP8QPainter) — round 8dl, IMPLEMENTED (the full decode: the 8bs/
     * 8bt investigations + this round's three flagged-point resolutions
     * — the align==36 operand, the s8 (m_x20) state, the [sp+132]
     * lifecycle). The line-layout engine — the formatter's biggest
     * function. THE CALLERS: update @0x50163c / updateLayout
     * @0x500530 / rightOneItem @0x500b50/0x500c08-path. The layout
     * path is STATICALLY DEAD in the gate (8dc) — the gate output is
     * unaffected either way.
     *
     * ENTRY (@0x4ff930): **m_x8 = m_x16** (the line-start copy — the
     * UNCONDITIONAL store @0x4ff938, even on the pastEnd return);
     * pastEnd() → return (@0x4ff94c — the false branch continues; the
     * true branch = the dead sll + the epilogue). The initial font =
     * **elem[0]**'s format font (@0x4ff984-0x4ff9a0: [m_rt0+60] =
     * m_rich60.m_array0 → [array0+8] = elem[0].m_format8 → +8 =
     * &format→>m_font8; elem[0] = the array head — presumably the
     * default-format sentinel; pastEnd being false guarantees len >= 2
     * so elem[0] exists; the vendor dereferences WITHOUT a null guard
     * — reproduced). metrics = QFontMetrics(font0); if (p): p->
     * setFont(font0) + metrics = p->fontMetrics() (@0x4ff9f4-0x4ffa88
     * — the operator= from the painter's metrics; the vendor's font2
     * copy @0x4ff9f8-0x4ffa3c = the same source — equivalent).
     * leading1 = metrics.leading() ([sp+128]); **m_x44 = 0**
     * (@0x4ffaac); the LOCAL QList<CTextCustomItem> @sp+88 (QGList()
     * + the _ZTV5QListI15CTextCustomItemE+8 vptr store @0x4ffab4-
     * 0x4ffafc); s4/s5/s6 = 0 (the descent/ascent/asc+desc
     * accumulators); [sp+120] = 0 (the CLEAR slot); [sp+124] = 0
     * (the TABLE flag); **[sp+132] = 1** (the BREAK-PENDING flag —
     * @0x4ffaf0); [sp+136/140/144] = 0 (the saved s4/s5/s6);
     * **[sp+148] = x16** (the entry); **m_x12 = x16** (@0x4ff9ac);
     * **s8 = m_x20** (@0x4ff9b0 — the register model, see below);
     * s3 = x16 (the PREV-idx reference).
     *
     * THE MAIN LOOP (@0x4ffb00):
     * - pastEnd() → the EXIT (@0x4ffdb0).
     * - THE FORMAT-CHANGE DETECTION (@0x4ffb1c): fmtCur =
     *   elem[x16].m_format8 vs fmtPrev = elem[s3].m_format8 — s3 =
     *   the REFERENCE idx (updated ONLY on a change @0x4ffbc0 — the
     *   fixed-reference idiom: while the format is unchanged the
     *   comparison stays against the last-CHANGED element). If
     *   different: p != 0 → **p->setFont(fmtCur→>m_font8) ONLY**
     *   (@0x4ffb48-0x4ffb90) — **the leading is NOT updated** (the
     *   vendor quirk: leading2 = the UNCHANGED entry metrics' leading()
     *   @0x4ffb98 + the conditional leading1 = leading() re-read
     *   @0x50013c — BOTH the entry value → a no-op; the painter path
     *   never refreshes the layout metrics); p == 0 → the metrics
     *   rebuild (@0x500158: metrics = QFontMetrics(fmtCur→>m_font8)
     *   via the operator=) + leading1 = max(leading1, leading()).
     *   s3 = x16.
     * - **the QChar local RESET to 0/0** (@0x4ffbcc — the raw byte
     *   stores = QChar(); the per-iteration reset BEFORE the item
     *   load).
     * - item = elem[x16].m_format8→>m_item44:
     *   - item != 0: **placement() != 0 → items.append(item)**
     *     (@0x500124 — the floating collection; the QGList::append of
     *     the BORROWED item). Else **x16 == x8 && isTable()**
     *     (@0x5001e4): **item→>verticalBreak(m_yQuery84, m_flow4)**
     *     (the CTextTable method — a1 = [f+84], a2 = [f+4]) +
     *     **m_ascent24 = item→>m_h20** (@0x50022c — the table height
     *     becomes the line ascent) + **[sp+124] = 1** (the table
     *     flag).
     *   - **ownLine()** (@0x4ffc30 — reached from ALL item paths):
     *     true → placement() != 0 → the accumulate (s0 = 0,
     *     @0x500028); placement() == 0: **m_x8 < m_x16** →
     *     **QChar = '\n' + breakPending = 1 → THE LINE CHECK
     *     DIRECTLY** (@0x50023c — NO accumulate/gotoNextItem: the
     *     item is NOT consumed); m_x8 >= m_x16 → **s0 = 1** (@0x500048
     *     — the accumulate runs, then the FORCED break).
     *   - item == 0 (the PLAIN TEXT @0x5000c8): d = elem→>m_text12;
     *     **if (d->len != 0): QChar = d→>unicode[len−1]** (@0x5001d8/
     *     0x5000f8 — the LAST char, the two lbu + two sbu = the QChar
     *     copy; the sltu-guarded 0x5000ec block = the DEAD defensive
     *     (len−1 <u len always true for len >= 1)); no null guard on
     *     d (the vendor dereferences — shared_null's len = 0 → the
     *     skip).
     *   - THE ACCUMULATE (@0x4ffc54 — the shared cascade): asc =
     *     m_ascent24, desc = m_descent28 (fresh reads); **if
     *     (maxAscDesc < asc+desc) maxAscDesc = asc+desc; if (maxAsc <
     *     asc) { maxAsc = asc; if (maxDesc < desc) maxDesc = desc; }**
     *     (@0x4ffc58-0x4f008c — the delay-slot slt chain: the maxDesc
     *     update is gated on the maxAsc update TOO — the vendor
     *     quirk: maxDesc is NOT a true max, it tracks the descent of
     *     the max-ascent element only).
     *   - **gotoNextItem(p)** (@0x4ffc90).
     *   - THE BREAK — iff (s0 != 0 [the forced path] || item != 0 &&
     *     item→>breakLine()) (@0x4ffca4/0x4ffcbc): **QChar = '\n';
     *     m_x16 += 1; [sp+120] = item→>clearBehind()** (@0x4ffcd8 —
     *     the vtable+24 = clearBehind → **the CLEAR level** fed to
     *     adjustHorizontalMargins at the exit; the 8bs slot-6
     *     confusion resolved — the 8cx map holds). The plain-text
     *     path (item == 0) never breaks here (0x4ffca4 s0 = 0 →
     *     0x4ffcac beqz s1).
     * - THE LINE CHECK (@0x4ffd0c): **full ⟺ (m_x40 −
     *   m_rightMargin64) < m_x20** (@0x4ffd18-0x4ffd20: the slt +
     *   beqz → 0x500050 = NOT full).
     *   - NOT FULL (@0x500050): breakPending → SAVE; else
     *     isBreakable(&c, 0) (@0x4ffd54) → SAVE (@0x500114); else
     *     c == '\n' → SAVE (0x50010c → rw == 0 → 0x500114); else
     *     endCheck (0x4ffd80).
     *   - FULL (@0x4ffd28): breakPending → SAVE; else **c != '\n' →
     *     THE EXIT (@0x4ffdb8 — the line is full with no pending
     *     break)**; else isBreakable → SAVE; else c == '\n' → SAVE;
     *     else endCheck (unreachable — the '\n' check already passed).
     *   - endCheck (@0x4ffd80): **x16 == m_rich60.m_len8 → SAVE**
     *     (@0x500230 — reachability NOTE: inside the loop x16 <=
     *     len8−2 (pastEnd cuts at len8−1) → the equality looks
     *     UNREACHABLE via the normal advance — reproduced literally
     *     anyway); else breakPending = 0 (@0x4ffd98 — a NO-OP: every
     *     path here has breakPending == 0).
     *   - THE SAVE (@0x50006c — the unified block): **x16p1 = x16 −
     *     1; s8 = m_x20 (the RELOAD — gotoNextItem advanced it!); if
     *     (isBreakable(&c, 0)) breakPending = 0;** savedS4/S5/S6 =
     *     s4/s5/s6. (The vendor's 0x500114 path calls isBreakable
     *     TWICE — the 0x4ffd54 routing call + the 0x500078 block
     *     call — the redundant duplicate (same pure args) collapses
     *     to the single semantic call; the first call's result only
     *     ROUTES, the save block's decides the flag.)
     *   - lineEndCheck (@0x4ffd9c): **c != '\n' → LOOP; else → the
     *     EXIT** (@0x4ffdb0).
     *
     * THE EXIT REGION (@0x4ffdb8 — a1 = m_x40/s0 = m_rightMargin64
     * live from the line check or RELOADED @0x4ffdb0 — both INVARIANT
     * during the loop: gotoNextItem writes only x16/x20/x32/x36):
     * - **halfLead = (leading1 + (leading1>>31)) >> 1** (the
     *   arithmetic floor-halving); **a2 = savedAsc + halfLead**;
     *   **total = (savedDesc + halfLead) + (a2 + 1)**; if
     *   (savedAscDesc < total): **m_x12 = x16p1**, x48 = total, else
     *   x48 = savedAscDesc; **m_x48 = x48** (the line height =
     *   max(savedAscDesc, total)); **m_x52 = a2** (the +52 member —
     *   the m_op52 retype).
     * - **the align branches** (@0x4ffdf8): m_align92 == 2 →
     *   **m_x56 = (m_x40 − m_rightMargin64) − s8** (@0x5002c8);
     *   == 36 → **m_x56 = halved((m_x40 − m_rightMargin64) − s8)**
     *   (@0x5002d8 — FLAGGED POINT 1 RESOLVED: the v1 operand = the
     *   0x4ffe18 DELAY-SLOT subu (a1−s0 = avail); the align-36 line
     *   width = half the remaining space); else m_x56 = 0 (the
     *   0x4ffe0c delay store — executes before the branch,
     *   overwritten by the align paths).
     * - **the rewind** (@0x4ffe1c): if (m_x44 < s8 + m_rightMargin64):
     *   **m_x16 = x16p1; m_x44 = s8 + m_rightMargin64**; if (m_x40 <
     *   m_x44): m_x56 = 0. (**THE CURSOR REWIND**: m_x16 returns to
     *   the last save's x16−1 — the layout ends at the last snapshot
     *   point; the s8-state question resolved: s8 = m_x20, loaded at
     *   the entry + RELOADED at every save — the exit reads the last
     *   save's value.)
     * - **the adjustHorizontalMargins block** (@0x4ffe4c): if
     *   (clearLevel != 0): lmPre/rmPre/x48Pre saved; r =
     *   adjustHorizontalMargins(clearLevel); **if (r >= x48Pre):
     *   m_x48 = adjustHorizontalMargins(clearLevel) AGAIN** (@0x5002a8
     *   — the second call, the result STORED — the vendor quirk);
     *   then **[f+60]/[f+64] RESTORED to lmPre/rmPre** (@0x4ffe8c/
     *   0x4ffe90 — BOTH paths: the MARGIN ROLLBACK — the
     *   adjustHorizontalMargins' m_leftMargin60/m_rightMargin64 writes
     *   are UNDONE; only the m_x48 update survives). The 0x4ffe88
     *   [f+48] store = an IDENTITY (m_x48 unchanged by the call —
     *   the reloaded value stored back; the skeleton omits it).
     * - **adjustFlow #2** (@0x4ffe94): **m_flow4→>adjustFlow(
     *   m_yQuery84, m_x44, m_x48, !tableFlag)** — the a2 = the
     *   (possibly rewound) m_x44 via the live register; the result
     *   stored to the DEAD [sp+16] (never read — the skeleton's
     *   adjustFlow is void).
     *
     * THE FLOATING-ITEM WALK (@0x4ffec0): leftX = **m_leftMargin60
     * (POST-ROLLBACK)**; rightX = m_x40 − m_rightMargin64; for each
     * item (QGList::first/next): **item→>m_y12 = m_yQuery84 + 1 +
     * m_x48**; if (isTable()): **item→>verticalBreak(item→>m_y12,
     * m_flow4)**; **m_flow4→>adjustFlow(item→>m_y12, item→>m_w16,
     * item→>m_h20, !isTable())** (the item fields as the args — the
     * twice-call idiom: isTable called twice); placement() == 2 →
     * **rightX −= w16; item→>m_x8 = rightX** (the right-edge
     * decrement); else **item→>m_x8 = leftX; leftX += w16** (the left
     * running); **m_flow4→>registerFloatingItem(item, placement() ==
     * 2)** (the 8cx bool — placement called twice).
     *
     * TEARDOWN: the list vptr restore + the gp-slot[644d9c] rld call
     * + QGList::D2 + ~QFontMetrics — the skeleton's AUTOMATIC member
     * destruction is equivalent (del_item = FALSE — the QCollection
     * default → the borrowed items are NOT deleted). The EH region
     * @0x5002f0-0x500450 (the D2 legs + operator delete) — NOT
     * reproduced. [sp+132] (FLAGGED POINT 3 RESOLVED): init 1; re-set
     * 1 at the ownLine '\n' path; cleared at the save block on
     * isBreakable + the endCheck no-op; gates the unconditional save
     * at the line check. */
    m_x8 = m_x16;
    if (pastEnd())
        return;

    CTextRichString& rich = m_rt0->m_rich60;
    const CTextRichStringElement* e0 =
        (const CTextRichStringElement*)rich.m_array0;
    QFontMetrics metrics(e0->m_format8->m_font8);
    if (p != 0) {
        p->setFont(e0->m_format8->m_font8);
        metrics = p->fontMetrics();
    }
    int leading1 = metrics.leading();
    m_x44 = 0;
    QList<CTextCustomItem> items;
    int maxDesc = 0, maxAsc = 0, maxAscDesc = 0;
    int clearLevel = 0;
    bool tableFlag = false;
    bool breakPending = true;
    int savedDesc = 0, savedAsc = 0, savedAscDesc = 0;
    int x16p1 = m_x16;
    m_x12 = m_x16;
    int s8 = m_x20;
    int prevIdx = m_x16;
    QChar c;
    const CTextRichStringElement *eCur, *ePrev;
    CTextCustomItem* item;
    bool forceBreak;

    for (;;) {
        if (pastEnd())
            break;
        eCur = (const CTextRichStringElement*)((char*)rich.m_array0 +
                                               m_x16 * 16);
        ePrev = (const CTextRichStringElement*)((char*)rich.m_array0 +
                                                prevIdx * 16);
        if (eCur->m_format8 != ePrev->m_format8) {
            if (p != 0) {
                p->setFont(eCur->m_format8->m_font8);
                /* the vendor quirk: NO leading update on the painter
                 * path (the 0x4ffb98/0x50013c leading() reads both hit
                 * the unchanged entry metrics — a no-op). */
            } else {
                metrics = QFontMetrics(eCur->m_format8->m_font8);
                int l2 = metrics.leading();
                if (l2 > leading1)
                    leading1 = l2;
            }
            prevIdx = m_x16;
        }

        c = QChar();
        item = eCur->m_format8->m_item44;
        forceBreak = false;

        if (item != 0) {
            if (item->placement() != 0) {
                items.append(item);
            } else if (m_x16 == m_x8 && item->isTable()) {
                ((CTextTable*)item)->verticalBreak(m_yQuery84,
                                                   m_flow4);
                m_ascent24 = item->m_h20;
                tableFlag = true;
            }
            if (item->ownLine()) {
                if (item->placement() != 0) {
                    /* the accumulate, s0 = 0 (@0x500028) */
                } else if (m_x8 < m_x16) {
                    c = QChar('\n');
                    breakPending = true;
                    goto lineCheck;
                } else {
                    forceBreak = true;
                }
            }
        } else {
            QStringData* d = eCur->m_text12;
            if (d->len != 0)
                c = d->unicode[(int)d->len - 1];
        }
        /* the accumulate (0x4ffc54) */
        {
            int asc = m_ascent24;
            int desc = m_descent28;
            if (maxAscDesc < asc + desc)
                maxAscDesc = asc + desc;
            if (maxAsc < asc) {
                maxAsc = asc;
                if (maxDesc < desc)
                    maxDesc = desc;
            }
        }
        gotoNextItem(p);
        if (item != 0 && (forceBreak || item->breakLine())) {
            c = QChar('\n');
            m_x16 += 1;
            clearLevel = item->clearBehind();
        }

lineCheck:
        if (!((m_x40 - m_rightMargin64) < m_x20)) {
            /* NOT full (0x500050) */
            if (breakPending)
                goto save;
            if (isBreakable(&c, 0))
                goto save;
            if (c == QChar('\n'))
                goto save;
            goto endCheck;
        }
        /* FULL (0x4ffd28) */
        if (breakPending)
            goto save;
        if (c != QChar('\n'))
            goto exitRegion;
        if (isBreakable(&c, 0))
            goto save;
        if (c == QChar('\n'))
            goto save;
        goto endCheck;

endCheck:
        if (m_x16 == rich.m_len8)
            goto save;
        breakPending = false;

lineEndCheck:
        if (c != QChar('\n'))
            continue;
        break;

save:
        x16p1 = m_x16 - 1;
        s8 = m_x20;
        if (isBreakable(&c, 0))
            breakPending = false;
        savedDesc = maxDesc;
        savedAsc = maxAsc;
        savedAscDesc = maxAscDesc;
        goto lineEndCheck;
    }

exitRegion:
    {
        int halfLead = (leading1 + (leading1 >> 31)) >> 1;
        int a2 = savedAsc + halfLead;
        int total = (savedDesc + halfLead) + (a2 + 1);
        int x48 = savedAscDesc;
        if (savedAscDesc < total) {
            m_x12 = x16p1;
            x48 = total;
        }
        m_x48 = x48;
        m_x52 = a2;
        int avail = m_x40 - m_rightMargin64;
        if (m_align92 == 2)
            m_x56 = avail - s8;
        else if (m_align92 == 36) {
            int v = avail - s8;
            m_x56 = (v + (v >> 31)) >> 1;
        } else
            m_x56 = 0;
        if (m_x44 < s8 + m_rightMargin64) {
            m_x16 = x16p1;
            m_x44 = s8 + m_rightMargin64;
        }
        if (m_x40 < m_x44)
            m_x56 = 0;
        if (clearLevel != 0) {
            int lmPre = m_leftMargin60;
            int rmPre = m_rightMargin64;
            int x48Pre = m_x48;
            int r = adjustHorizontalMargins(
                (CTextCustomItem::Clear)clearLevel);
            if (r >= x48Pre)
                m_x48 = adjustHorizontalMargins(
                    (CTextCustomItem::Clear)clearLevel);
            m_leftMargin60 = lmPre;
            m_rightMargin64 = rmPre;
        }
        m_flow4->adjustFlow(m_yQuery84, m_x44, m_x48, !tableFlag);

        int leftX = m_leftMargin60;
        int rightX = m_x40 - m_rightMargin64;
        CTextCustomItem* it;
        for (it = items.first(); it != 0; it = items.next()) {
            it->m_y12 = m_yQuery84 + 1 + m_x48;
            if (it->isTable())
                ((CTextTable*)it)->verticalBreak(it->m_y12, m_flow4);
            m_flow4->adjustFlow(it->m_y12, it->m_w16, it->m_h20,
                                !it->isTable());
            if (it->placement() == 2) {
                rightX -= it->m_w16;
                it->m_x8 = rightX;
            } else {
                it->m_x8 = leftX;
                leftX += it->m_w16;
            }
            m_flow4->registerFloatingItem(it, it->placement() == 2);
        }
    }
}

void CRichTextFormatter::gotoParagraph(QPainter* p, CTextParagraph* par)
{
    /* vendor @0x4faadc (1632 B, _ZN18CRichTextFormatter13gotoParagraph
     * EP8QPainterP14CTextParagraph) — round 8dh, IMPLEMENTED (the full
     * decode). The paragraph positioning hub (the callers: update
     * @0x501618 / updateLayout @0x500480/0x50058c / lazyRightOneItem
     * @0x4fb1a0 (NULL painter) / rightOneItem @0x500bf4 /
     * initParagraph's tail @0x4fb254):
     *
     *  ENTRY (@0x4fab10): if (m_format88 == 0 && p != 0 && the device
     *    type check ([p+4]+8 & 0xf) == 3) → the **DPI-SCALE path**
     *    (@0x4fafa4-0x4fb054): QPaintDeviceMetrics on the device; the
     *    vtable+24 slot calls with a1 = **7** and **8** (the H/V DPI
     *    metrics) → the 0x4EF550 helper = **div.d by the rodata
     *    double 96.0 @0x5CFF68** (the 96-DPI normalization) →
     *    m_scale96 = H-DPI/96.0 + m_x104 = V-DPI/96.0 (the +96/+104
     *    doubles' MEANING RESOLVED — the ctor's 1.0 = the unscaled
     *    default). **IMPLEMENTED round 8dH** (**THE SOURCE FOUND**:
     *    qrichtext.cpp:1884-1890 — the `!formatinuse` gate + the
     *    PRINTER-only (== 3) direction + the scale_factor(logicalDpiX/
     *    Y) → m_scale96/m_x104 — on screen the scales stay the
     *    ctor's 1.0; the layout path is statically dead in the gate).
     *    The painter-NULL / type!=3 cases fall through to the descent.
     *
     *  THE DESCENT (@0x4fab24): if (par == 0) RETURN (@0x4fab2c);
     *    while (par->m_firstChild84 != 0) par = par->m_firstChild84
     *    (@0x4fab34-0x4fab44 — the DEEPEST FIRST CHILD).
     *  m_rt0 = par (@0x4fab4c — [f+0] = the positioned paragraph);
     *  **m_flow4 = par->flow()** (@0x4fab48-0x4f005c — the +4
     *    WRITER RESOLVED: the paragraph's flow; the vendor's ctor
     *    leaves +4 uninitialized, gotoParagraph sets it).
     *  if (par->m_rich60.m_len8 == 0) (@0x4fab60 — the EMPTY
     *    paragraph): **insert " " (str@5d0710) at the END of the rich
     *    string** (@0x4fab70-0x4faba4: insert(m_len8, " ",
     *    *(CTextCharFormat*)(par+8) — the paragraph's fmt member @EM@
     *    the skeleton's m_opaque8 span) + the ~QString(" ") release);
     *    s0 = -1 either way (@0x4fabf0).
     *  THE RESET (@0x4fabf4): m_yQuery84 = 0; m_x56 = 0; m_x52 = 0;
     *    m_x48 = 0; m_x44 = 0; m_x40 = 0; m_x8 = 0; m_x12 = -1;
     *    THEN m_yQuery84 = par->m_origin96 (@0x4fac14-0x4fac20).
     *    NOTE: +68/+72 NOT reset (stale when the parent == 0 — the
     *    literal vendor behavior).
     *  BLOCK A — the top margin (@0x4fac14-0x4facc0):
     *    s0 = par->m_item76->margin(MarginTop=2); -1 → 0
     *    (the twice-call idiom);
     *    if (par->m_prevSibling88 == 0 && par->m_parent0 != 0)
     *        s0 += par->m_parent0->topMargin()
     *        (@0x4faf1c-0x4faf54 — the no-prevSibling → the
     *        parent's top margin; the 8dd topMargin family);
     *    s4 = (int)((double)s0 * m_x104);   (@0x4fac5c-0x4faca8 —
     *      the V-scale double);
     *    m_flow4->adjustFlow(m_yQuery84, m_x44, s4, true)
     *      (@0x4fac78-0x4fabb8 — the int& yQuery);
     *    if (par->m_parent0 != 0) m_yQuery84 += s4
     *      (@0x4facd4-0x4facd8).
     *  BLOCKS B/C — the L/R margin bases (@0x4facdc-0x4fae18; ONLY
     *    when par->m_parent0 != 0 — the parent==0 path skips both
     *    stores (@0x4faf58/0x4faf68 → [f+68]/[f+72] stay 0)):
     *    s3 = par->totalMargin(MarginLeft=0) + the item's
     *      margin(MarginLeft=0) (-1 → skip the add; the twice-call);
     *    m_leftBase68 = (int)((double)s3 * m_scale96);
     *    s3 = par->totalMargin(MarginRight=1) + the item's
     *      margin(MarginRight=1) (-1 → skip);
     *    m_rightBase72 = (int)((double)s3 * m_scale96);
     *    (the margin() calls on the parent==0 path are side-effect
     *    free → the skip is behaviorally identical).
     *  BLOCK D — the label margins (@0x4fae1c-0x4fae8c):
     *    s3 = par->totalLabelMargin() + par->labelMargin();
     *    m_leftIndent76 = (int)((double)s3 * m_scale96).
     *  THE ALIGN CASCADE (@0x4fae90-0x4fb0d8):
     *    s1 = par->m_align116;
     *    if (s1 == -1) { s1 = the item's alignment() (twice-call);
     *      if (s1 == -1) { if (par->m_parent0 != 0)
     *        s1 = par->m_parent0->alignment()  (the
     *        CTextParagraph::alignment @0x4fb0a8 — the 8ck method!);
     *        else s1 = 1 (@0x4fb0d8 li s1,1 — the DEFAULT); } }
     *    m_align92 = s1 ([f+92] @0x4faea4);
     *    m_x40 = m_flow4->m_width0 ([f+40] @0x4faea8-0x4faeb4 —
     *      **gotoParagraph's [f+40] writer: the flow width** @EM@
     *      gotoNextLine's writer: the L result @EM@ the field is the
     *      line's right-boundary state);
     *    res = adjustHorizontalMargins(**par->m_clear112**)
     *      (@0x4faeac-0x4faeb8 — **the paragraph's +112 Clear level
     *      IS the adjustHorizontalMargins argument** @EM@ the 8da
     *      m_clear112 semantics CONFIRMED @EM@ the parse family's
     *      <br clear=> writer target);
     *    if (res != 0) { (@0x4faec4 bnez + the addu s0,s4,v0 delay)
     *      s0b = s4 + res;
     *      m_flow4->adjustFlow(m_yQuery84, m_x44, s0b, true)
     *        (@0x4faf70-0x4faf8c);
     *      m_yQuery84 += s0b (@0x4faf90-0x4fafa0);
     *    }
     *  THE TAIL (@0x4faecc-0x4faef0): m_x20 = m_leftMargin60
     *    ([f+20] = [f+60]); m_x16 = 0; m_x32 = 0; m_x36 = 0;
     *    updateCharFormat(p).
     *
     * The EH cleanup region @0x4fb0dc-0x4fb138 (the " " QString
     * release + the operator delete) — unreachable, NOT reproduced. */
    if (m_format88 == 0 && p != 0) {
        /* ROUND 8dH — the DPI-scale path (@0x4fafa4) now IMPLEMENTED.
         * **THE SOURCE FOUND**: qrichtext.cpp:1884-1890:
         *   if ( !formatinuse ) { // ### a bit hacky
         *       if ( p && p->device()->devType() == QInternal::Printer ) {
         *           QPaintDeviceMetrics metrics(p->device());
         *           xscale = scale_factor( metrics.logicalDpiX() );
         *           yscale = scale_factor( metrics.logicalDpiY() );
         *       }
         *   }
         * — formatinuse = m_format88 (the +88 member — 8dD's map),
         * xscale/yscale = m_scale96/m_x104 (the +96/+104 doubles —
         * the 8db "double 1.0" ctor values — the default), scale_factor
         * = v/96 (qrichtext.cpp:119-122 ≡ the 0x5CFF68 div.d const,
         * 8dp), the devType == Printer (3) check: the 8dp devFlags
         * byte-cast idiom. **The PRINTER-only direction** — on screen
         * the scales stay 1.0 (every *xscale product a no-op) — the
         * == 3 family (the image/hline realize+draw, gotoParagraph)
         * vs the table realize's != 3 (8dB/8dF). The metric(7)/(8)
         * vtable calls = the QPaintDeviceMetrics logicalDpiX/Y public
         * API (the metrics-class-friend path, 8dp). */
        QPaintDevice* devG = p->device();
        const unsigned char* devBytesG = (const unsigned char*)devG;
        if (((devBytesG[8] | (devBytesG[9] << 8)) & 0xf) == 3) {
            QPaintDeviceMetrics metrics(devG);
            m_scale96 = (double)metrics.logicalDpiX() / 96.0;
            m_x104 = (double)metrics.logicalDpiY() / 96.0;
        }
    }
    if (par == 0)
        return;
    while (par->m_firstChild84 != 0)
        par = par->m_firstChild84;
    m_rt0 = par;
    m_flow4 = par->flow();
    int s0 = -1;
    if (par->m_rich60.m_len8 == 0) {
        QString space(" ");
        par->m_rich60.insert(par->m_rich60.m_len8, space,
                             *(const CTextCharFormat*)((const char*)par + 8));
    }
    /* the reset block */
    m_yQuery84 = 0;
    m_x56 = 0;
    m_x52 = 0;
    m_x48 = 0;
    m_x44 = 0;
    m_x40 = 0;
    m_x8 = 0;
    m_x12 = -1;
    m_yQuery84 = par->m_origin96;
    /* Block A — the top margin */
    s0 = par->m_item76->margin(QStyleSheetItem::MarginTop);
    if (s0 == -1)
        s0 = 0;
    if (par->m_prevSibling88 == 0 && par->m_parent0 != 0)
        s0 += par->m_parent0->topMargin();
    int s4 = (int)((double)s0 * m_x104);
    m_flow4->adjustFlow(m_yQuery84, m_x44, s4, true);
    if (par->m_parent0 != 0)
        m_yQuery84 += s4;
    /* Blocks B/C — the L/R margin bases (parent != 0 only) */
    if (par->m_parent0 != 0) {
        int s3 = par->totalMargin(QStyleSheetItem::MarginLeft);
        int m = par->m_item76->margin(QStyleSheetItem::MarginLeft);
        if (m != -1)
            s3 += m;
        m_leftBase68 = (int)((double)s3 * m_scale96);
        s3 = par->totalMargin(QStyleSheetItem::MarginRight);
        m = par->m_item76->margin(QStyleSheetItem::MarginRight);
        if (m != -1)
            s3 += m;
        m_rightBase72 = (int)((double)s3 * m_scale96);
    }
    /* Block D — the label margins → the left indent */
    {
        int s3 = par->totalLabelMargin() + par->labelMargin();
        m_leftIndent76 = (int)((double)s3 * m_scale96);
    }
    /* the align cascade */
    int s1 = par->m_align116;
    if (s1 == -1) {
        s1 = par->m_item76->alignment();
        if (s1 == -1) {
            if (par->m_parent0 != 0)
                s1 = par->m_parent0->alignment();
            else
                s1 = 1;
        }
    }
    m_align92 = s1;
    m_x40 = m_flow4->m_width0;
    int res = adjustHorizontalMargins((CTextCustomItem::Clear)par->m_clear112);
    if (res != 0) {
        int s0b = s4 + res;
        m_flow4->adjustFlow(m_yQuery84, m_x44, s0b, true);
        m_yQuery84 += s0b;
    }
    /* the tail */
    m_x20 = m_leftMargin60;
    m_x16 = 0;
    m_x32 = 0;
    m_x36 = 0;
    updateCharFormat(p);
}/* ---- round 8di: getParBefore + goTo + the left() stub. ---- */

CTextParagraph* CRichText::getParBefore(int y) const
{
    /* vendor @0x4efa9c (340 B, const, _ZNK9CRichText12getParBeforeEi)
     * — round 8di, IMPLEMENTED (the full decode). The paragraph
     * before y:
     *   ENTRY (@0x4efac0): if (m_flag104 != 0) s0 = this; else
     *     s0 = m_exit152 (the CACHE); if (s0 == 0) s0 = this; then
     *     **the descend happens when (m_flag104 != 0 || m_exit152
     *     == 0)** (@0x4efad8 bnez → the cache hit SKIPS the descend):
     *     while (s0->m_firstChild84 != 0) s0 = s0->m_firstChild84
     *     (@0x4efaec-0x4efaf8 — the deepest first child);
     *   THE PREV WALK (@0x4efb10): while (y < s0->m_origin96):
     *     prev = s0->prevInDocument() (the TWICE-CALL idiom
     *     @0x4efb1c/0x4efb34 — no CSE on the opaque call; one call
     *     suffices); if (prev == 0) → the span check with the
     *     unchanged s0 (@0x4efbe4); s0 = prev;
     *   THE SPAN CHECK (@0x4efb58): if (s0->m_origin96 +
     *     s0->m_height100 < y) → the NEXT WALK; else return s0
     *     **UNCACHED** (@0x4efb70 b @0x4efbc8);
     *   THE NEXT WALK (@0x4efba0): loop: next = s0->nextInDocument()
     *     (the twice-call @0x4efba8/0x4efb78... @0x4efba8 + the
     *     reload); if (next == 0) { m_exit152 = s0 (the CACHE WRITE
     *     @0x4efbc4); return s0; } s0 = next; if the new s0's span
     *     still ends below y → loop; else { m_exit152 = s0
     *     (@0x4efb74); return s0; }
     * The m_exit152 writes happen INSIDE the const method → the
     * skeleton's member is **mutable** (the vendor's source needed
     * it too). The caller: goTo @0x50207c (on m_rt80). */
    CTextParagraph* s0;
    if (m_flag104 != 0 || m_exit152 == 0) {
        s0 = (CTextParagraph*)this;
        while (s0->m_firstChild84 != 0)
            s0 = s0->m_firstChild84;
    } else {
        s0 = m_exit152;
    }
    while (y < s0->m_origin96) {
        CTextParagraph* prev = s0->prevInDocument();
        if (prev == 0)
            break;
        s0 = prev;
    }
    if (s0->m_origin96 + s0->m_height100 < y) {
        for (;;) {
            CTextParagraph* next = s0->nextInDocument();
            if (next == 0) {
                m_exit152 = s0;
                return s0;
            }
            s0 = next;
            if (!(s0->m_origin96 + s0->m_height100 < y)) {
                m_exit152 = s0;
                return s0;
            }
        }
    }
    return s0;
}

int CRichTextFormatter::goTo(QPainter* p, int x, int y)
{
    /* vendor @0x50204c (560 B, _ZN18CRichTextFormatter4goToEP8QPainterii)
     * — round 8di, IMPLEMENTED (the full decode). The coordinate
     * jump (x = a2, y = a3):
     *   s1 = m_rt80->getParBefore(y) (@0x50207c-0x4f0098: a0 = [f+80],
     *     a1 = y); if (s1 == 0): left(p); return 0 (@0x502164-0x4f007c
     *     the move v0,zero delay).
     *   LOOP_P (@0x5020ac): gotoParagraph(p, s1); next = m_rt0->
     *     nextInDocument() (@0x5020c4-0x4f00d4 — [f+0]); if (next == 0)
     *     → the LINE LOOP; s1 = next; if (y < m_yQuery84 +
     *     m_rt0->m_height100) (@0x5020e4-0x4f00fc — the CURRENT
     *     paragraph's height) → LOOP_P; else → the LINE LOOP.
     *   LINE LOOP (@0x502104): makeLineLayout(p); rect = lineGeometry()
     *     (the sret s4 @0x502118-0x4f0028); if (!(rect.bottom() < y))
     *     (@0x50212c-0x4f0040 [s4+12] = y2) → the TAIL;
     *     if (gotoNextLine(p)) → loop (@0x502148-0x4f0054 bnez);
     *     else: if (s1 != 0) → LOOP_P (@0x50215c bnez s1); else
     *     left(p); return 0.
     *   TAIL (@0x502180): gotoLineStart(p); QPoint pt(x, y) (@0x502194-
     *     0x4f009c sp+24/28); in = rect.contains(pt, FALSE)
     *     (@0x502198-0x4f00b0 — the proper=FALSE overload
     *     qrect.h:113); if (y < rect.top()) return in (@0x5021b4-
     *     0x4f00c0 — [s4+4] = y1); the final logic (@0x50221c):
     *     computed = m_x20 + m_x36 + rect.left() (@0x502240-0x4f0050
     *     [sp+32] = rect.x1); if (atEndOfLine()): if (x < computed)
     *     left(p); return in; else: while (computed < x) right(p)
     *     (@0x5021ec-0x4f00c — the loop RE-CHECKS atEndOfLine each
     *     iteration @0x50221c); then if (x < computed) left(p);
     *     return in.
     * The skeleton's C++98 structure: the again-flag + the goto tail
     * (the vendor's two cross-jumping loops). */
    CTextParagraph* s1 = m_rt80->getParBefore(y);
    if (s1 == 0) {
        left(p);
        return 0;
    }
    QRect rect;
    int again = 1;
    while (again) {
        again = 0;
        for (;;) {                            /* LOOP_P */
            gotoParagraph(p, s1);
            CTextParagraph* next = m_rt0->nextInDocument();
            if (next == 0)
                break;
            s1 = next;
            if (y < m_yQuery84 + m_rt0->m_height100)
                continue;
            break;
        }
        for (;;) {                            /* LINE LOOP */
            makeLineLayout(p);
            rect = lineGeometry();
            if (!(rect.bottom() < y))
                goto tail;
            if (gotoNextLine(p))
                continue;
            if (s1 != 0) {
                again = 1;
                break;
            }
            left(p);
            return 0;
        }
    }
tail:
    gotoLineStart(p);
    QPoint pt(x, y);
    int in = rect.contains(pt, false);
    if (y < rect.top())
        return in;
    for (;;) {
        int computed = m_x20 + m_x36 + rect.left();
        if (atEndOfLine()) {
            if (x < computed)
                left(p);
            return in;
        }
        if (computed < x) {
            right(p);
            continue;
        }
        if (x < computed)
            left(p);
        return in;
    }
}



/* ---- round 8dj: right() + gotoNextItem() — the mover family's last
 * two stubs. The element m_ref4 MECHANISM RESOLVED (8dj): the +4
 * field = the top-2-BIT FLAGS + the BOTTOM-30-BIT PIXEL-WIDTH CACHE
 * (gotoNextItem computes metrics.width(text, −1) when (flags<<2) < 0
 * and merges (flags & 0xc0000000) | (width & 0x3fffffff) back into
 * elem->m_ref4 @0x4ff7f4-0x4f0018; the 8ch insert `|= 0x3fffffff` +
 * the 8cd setLength `(garbage|0x3fffffff)&0xbfffffff` now make sense
 * as the width-cache invalidation family). ---- */

void CRichTextFormatter::right(QPainter* p)
{
    /* vendor @0x501238 (952 B) — round 8dj, IMPLEMENTED (the full
     * decode). The right advance:
     *   if (!pastEnd()): rightOneItem(p); return (@0x501268-0x4f0094);
     *   if (pastEndOfLine()): rightOneItem(p); return
     *     (@0x5012bc-0x4f00d0 — the pastEnd && !pastEndOfLine pair);
     *   ELSE (the pastEnd && !pastEndOfLine — the LAST-ELEMENT case):
     *     text = elem[m_x16].m_text12 (the QString copy @0x5012ec-
     *       0x4f00f8 — the SAME element access as atEndOfLine);
     *     if (m_x32 < (int)text.len − 1) (@0x501300-0x4f0014: [d+12]
     *       = len; the SIGNED slt — more chars left in the element):
     *       format = elem[m_x16].m_format8;   (@0x4f0078 [elem+8])
     *       QFont font(format->m_font8) local copy (@0x4f0080-8c:
     *         s3 = format+8);
     *       QFontMetrics metrics(font) (@0x4f009c-0x4f00a8);
     *       ~QFont(font);                     (@0x4f00b4-0x4f00c0)
     *       if (p != 0):                      (@0x5013c8 beqz)
     *         font2 copy → p->setFont(font2) → ~font2
     *           (@0x4f00d0-0x4f0010);
     *         metrics = p->fontMetrics() (@0x4f0020-0x4f005c — the
     *           painter's metrics OVERWRITE (the sret + operator= +
     *           the ~QFontMetrics));
     *       m_x32 = m_x32 + 1;                (@0x501464-0x4f0070)
     *       **m_x36 = metrics.width(text, m_x32)** (@0x501474-0x4f0088
     *         — the width(const QString&, int len = -1) overload
     *         qfontmetrics.h:71 — **the width of the first m_x32
     *         chars = the CONSUMED-PREFIX width** (m_x32 = the chars
     *         consumed in this element this line);
     *       ~metrics + ~text (automatic).
     *     ELSE (x32 >= len−1 — the element exhausted): ~text +
     *       rightOneItem(p) (@0x50131c-0x4f0060 → @0x4f0084).
     * The caller: update @0x5016b0 (the second loop — the 8df HAZARD
     * RESOLVED: right() now advances m_x32 on the last-element case).
     */
    if (!pastEnd()) {
        rightOneItem(p);
        return;
    }
    if (pastEndOfLine()) {
        rightOneItem(p);
        return;
    }
    CTextRichString* rich = &m_rt0->m_rich60;
    CTextRichStringElement* elem =
        (CTextRichStringElement*)((char*)rich->m_array0 + m_x16 * 16);
    QString text(*(QString*)&elem->m_text12);
    if (m_x32 < (int)elem->m_text12->len - 1) {
        CTextCharFormat* format = elem->m_format8;
        QFont font(format->m_font8);
        QFontMetrics metrics(font);
        if (p != 0)
            metrics = p->fontMetrics();
        m_x32 = m_x32 + 1;
        m_x36 = metrics.width(text, m_x32);
    } else {
        rightOneItem(p);
    }
}

void CRichTextFormatter::gotoNextItem(QPainter* p)
{
    /* vendor @0x4ff518 (988 B) — round 8dj, IMPLEMENTED (the full
     * decode). The item advance — THREE paths on the element at
     * m_x16, then the SHARED formatCheck:
     *   if (pastEnd()) return;                (@0x4ff548-0x4f005c)
     *   elem = rich.m_array0[m_x16]; format = elem->m_format8;
     *   if (format != m_format88)             (@0x4f0078-0x4f0098:
     *     updateCharFormat(p);                the [f+88] compare!)
     *   item = format->m_item44;              (@0x4f0080 [format+44])
     *   PATH 1 — item != 0 && placement() != 0 (FLOATING):
     *     m_x16 += 1; m_x36 = 0; m_x32 = 0 (@0x4f00cc-0x4f00e0 — NO
     *     x20 change — the floating item doesn't advance the line);
     *     (the placement() call = the vtable+16 slot @0x4f00a8-0x4f00bc).
     *   PATH 2 — item != 0 && placement() == 0 (NON-FLOATING):
     *     m_x20 += item->m_w16 (@0x4f00660-0x4f007c — the item's
     *     width advances the line!); m_x16 += 1; m_x36 = 0; m_x32 = 0.
     *   PATH 3 — item == 0 (PLAIN TEXT @0x4ff6a4):
     *     text = elem->m_text12 (the QString copy);
     *     font = **m_format88**->m_font8 (@0x4ff6b8-0x4ff6c0 — the
     *       CACHED format's font, NOT the elem's!);
     *     QFontMetrics metrics(font); if (p != 0)
     *       metrics = p->fontMetrics() (@0x4ff708-0x4f0054);
     *     flags = elem->m_ref4;
     *     if ((flags << 2) < 0) (@0x4ff760-0x4f0064 — the top bit
     *       set = the width cache INVALID):
     *       w = metrics.width(text, −1) (the FULL text width
     *         @0x4ff7e4-0x4f00ec);
     *       elem->m_ref4 = (flags & 0xc0000000) | (w & 0x3fffffff)
     *         (@0x4ff7f4-0x4f0018 — **the top-2-bit flags preserved,
     *         the bottom-30-bit width cache filled**);
     *       flags = elem->m_ref4;
     *     m_x20 += (flags << 2) >> 2 (@0x4ff76c-0x4f007c — the
     *       sign-extended bottom-30 = the sll+sra pair);
     *     ~metrics + ~text; → the shared x16++ block (@0x4ff5cc).
     *   SHARED (formatCheck @0x4ff5e4): if (m_x16 < rich.m_len8):
     *     if (elem[m_x16_new]->m_format8 != elem[m_x16_new − 1]->
     *     m_format8) updateCharFormat(p) (@0x4f001c-0x4f0058 — the
     *     format-change detection across the advance).
     * The element m_ref4 MECHANISM (8dj RESOLVED): the top-2-bit
     * flags + the bottom-30-bit pixel-width cache — the 8ch insert
     * `|= 0x3fffffff` + the 8cd setLength `(garbage|0x3fffffff) &
     * 0xbfffffff` = the invalidation family. The caller: rightOneItem
     * @0x500b3c. */
    if (pastEnd())
        return;
    CTextRichString* rich = &m_rt0->m_rich60;
    CTextRichStringElement* elem =
        (CTextRichStringElement*)((char*)rich->m_array0 + m_x16 * 16);
    CTextCharFormat* format = elem->m_format8;
    if (format != m_format88)
        updateCharFormat(p);
    CTextCustomItem* item = format->m_item44;
    if (item != 0) {
        if (item->placement() == 0) {
            /* PATH 2 — non-floating: the item width advances the line */
            m_x20 = m_x20 + item->m_w16;
        }
        /* PATH 1 (floating) — no x20 change */
        m_x16 = m_x16 + 1;
        m_x36 = 0;
        m_x32 = 0;
    } else {
        /* PATH 3 — plain text: the width cache + the signext add */
        QString text(*(QString*)&elem->m_text12);
        QFont font(m_format88->m_font8);
        QFontMetrics metrics(font);
        if (p != 0)
            metrics = p->fontMetrics();
        int flags = elem->m_ref4;
        if ((flags << 2) < 0) {
            int w = metrics.width(text, -1);
            elem->m_ref4 = (flags & (int)0xc0000000) | (w & 0x3fffffff);
            flags = elem->m_ref4;
        }
        m_x20 = m_x20 + ((flags << 2) >> 2);
        m_x16 = m_x16 + 1;
        m_x36 = 0;
        m_x32 = 0;
    }
    /* the shared formatCheck */
    if (m_x16 < rich->m_len8) {
        CTextRichStringElement* eNew =
            (CTextRichStringElement*)((char*)rich->m_array0 + m_x16 * 16);
        CTextRichStringElement* eOld =
            (CTextRichStringElement*)((char*)rich->m_array0
                                      + (m_x16 - 1) * 16);
        if (eNew->m_format8 != eOld->m_format8)
            updateCharFormat(p);
    }
}

void CRichTextFormatter::left(QPainter* p)
{
    /* vendor @0x500c24 (1556 B) — round 8dk, IMPLEMENTED (the full
     * decode). The left advance (backspace) — FOUR paths:
     *
     *  PATH 1 (m_x32 > 0 @0x500c54 — chars left in the element):
     *    the EXACT MIRROR of right()'s font path (@0x501238):
     *    text = elem[m_x16].m_text12 (the QString copy @0x500c78-
     *      0x4f0088); format = elem[m_x16].m_format8 (@0x500c8c-
     *      0x4f00a0); QFont font(format->m_font8) local + the
     *      QFontMetrics(font) (@0x500cb0-0x4f00d4); ~QFont; if
     *      (p != 0): font2 copy ->setFont → ~font2 → metrics
     *      = p->fontMetrics() (@0x500cf4-0x4f00e4 — the painter's
     *      metrics OVERWRITE);
     *    **m_x32 = m_x32 - 1** (@0x500d90-0x4f009c);
     *    **m_x36 = metrics.width(text, m_x32)** (@0x500da0-0x4f00b4
     *      — the CONSUMED-PREFIX width, right()'s mirror);
     *    ~metrics + ~text (automatic); return.
     *
     *  PATH 3 (m_x32 <= 0 && m_x16 == 0 @0x500e34/0x500e3c — the
     *    first element: go back a PARAGRAPH):
     *    if (m_rt0->prevInDocument() == 0) return (@0x501054-
     *      0x4f0068 — the first call = the null check);
     *    gotoParagraph(p, m_rt0->prevInDocument()) (@0x501070-
     *      0x4f0094 — the SECOND call = the twice-call idiom);
     *    makeLineLayout(p) (@0x5010a0); gotoLineStart(p) (@0x5010b8);
     *    **while (!atEnd()) rightOneItem(p)** (@0x5010ec-0x4f00108
     *      — the drain loop); return.
     *
     *  PATH 4 (m_x32 <= 0 && m_x16 == m_x8 @0x500e44/0x500e4c — at
     *    the line start: REFRESH):
     *    gotoParagraph(p, m_rt0) (@0x501110-0x4f0018 — re-position
     *      the CURRENT paragraph); makeLineLayout(p) (@0x501128);
     *    → fall into the shared section (@0x500e54).
     *
     *  PATH 2 + the shared section (0 < m_x16 != m_x8 @0x500e54):
     *    gotoLineStart(p) (@0x500e54 — x16 = x8, the line start);
     *    **while (m_x16 < x16orig - 1) rightOneItem(p)** (@0x500e64-
     *      0x4f0098 — the re-advance to the PREVIOUS element; x16orig
     *      = the entry m_x16 @0x500e34, kept in s0 throughout);
     *    text = elem[m_x16].m_text12 (the copy @0x500ea0-0x4f00c0
     *      — the re-advanced element);
     *    if (text.len >= 2) (@0x500ecc-0x4f00d8 — the sltiu len,2
     *      UNSIGNED): format = elem[m_x16].m_format8;
     *      **m_x32 = (int)len - 1** (@0x500ef8/0x4f0004 — the END of
     *      the element); the font/metrics + the painter overwrite
     *      (@0x500f08-0x4f00e4); **m_x36 = metrics.width(text,
     *      m_x32)** (@0x500fe8-0x501000);
     *    ~text (automatic); return.
     *
     * The EH cleanup region @0x501144-0x501238 (the QFont/QFontMetrics
     * destructor legs + the QString releases + the operator delete) —
     * unreachable, NOT reproduced. The callers: goTo @0x502164/
     * @0x502260. */
    if (m_x32 > 0) {
        /* PATH 1 — right()'s font-path mirror */
        CTextRichString* rich = &m_rt0->m_rich60;
        CTextRichStringElement* elem =
            (CTextRichStringElement*)((char*)rich->m_array0 + m_x16 * 16);
        QString text(*(QString*)&elem->m_text12);
        CTextCharFormat* format = elem->m_format8;
        QFont font(format->m_font8);
        QFontMetrics metrics(font);
        if (p != 0)
            metrics = p->fontMetrics();
        m_x32 = m_x32 - 1;
        m_x36 = metrics.width(text, m_x32);
        return;
    }
    int x16orig = m_x16;
    if (x16orig == 0) {
        /* PATH 3 — the first element: back a paragraph */
        if (m_rt0->prevInDocument() == 0)
            return;
        gotoParagraph(p, m_rt0->prevInDocument());
        makeLineLayout(p);
        gotoLineStart(p);
        while (!atEnd())
            rightOneItem(p);
        return;
    }
    if (x16orig == m_x8) {
        /* PATH 4 — at the line start: refresh */
        gotoParagraph(p, m_rt0);
        makeLineLayout(p);
    }
    /* PATH 2 + the shared section */
    gotoLineStart(p);
    while (m_x16 < x16orig - 1)
        rightOneItem(p);
    CTextRichString* rich = &m_rt0->m_rich60;
    CTextRichStringElement* elem =
        (CTextRichStringElement*)((char*)rich->m_array0 + m_x16 * 16);
    QString text(*(QString*)&elem->m_text12);
    if (elem->m_text12->len >= 2) {
        CTextCharFormat* format = elem->m_format8;
        m_x32 = (int)elem->m_text12->len - 1;
        QFont font(format->m_font8);
        QFontMetrics metrics(font);
        if (p != 0)
            metrics = p->fontMetrics();
        m_x36 = metrics.width(text, m_x32);
    }
}


/* ---- round 8dI: CRichTextIterator — IMPLEMENTED (**THE SOURCE
 * FOUND**: vendor-src qt-2.3.10/src/kernel/qrichtext.cpp:1409-1560 —
 * QRichTextIterator renamed CRichTextIterator in the app build; all
 * nine methods transcribed verbatim with the member map). The member
 * map (the 8dD/8dE/8dB identifications): doc → m_doc0, fc → m_fc8,
 * stack → m_stack120, dirty → m_dirty152; Item::fc → fc, Item::it →
 * it. Formatter: paragraph → m_rt0, current → m_x16, currentx →
 * m_x20, currentoffset → m_x32 (the 8dI naming), base → m_x52,
 * richText → CTextRichString m_rich60 (length()/charAt() — 8dA/8dD).
 * Table: cells → m_cells28 (QList<CTextTableCell> — the 8dB map),
 * outerborder → m_x84, height → m_h20. Cell: geometry() → m_rect8
 * (the 8cy accessor), richText → m_rich28 (the 8dz owned CRichText —
 * CRichText : public CTextParagraph (crichtext.h:2060) so
 * gotoParagraph(0, cell->m_rich28) binds). CQtTriple: m_a/m_b/m_c
 * (the 8de map; m_c = [f+32] = currentoffset — the 8dI naming).
 * formatter::format() = paragraph->text.formatAt(current) (8dD);
 * rightOneItem(QPainter* p = 0) / update(QPainter* p = 0) — the 8dI
 * default args; lazyRightOneItem() — the 8dI signature fix.
 * The machine layout (the ctor dump) — EXACTLY reproduced: doc@0 +
 * pad@4 + fc@8 (112 B) + stack@120 (QList<Item> = 32 B — the QGList
 * {vptr, del_item, firstNode, lastNode, curNode, curIndex, numNodes,
 * iterators} — qcollection.h + qglist.h:138-144) + dirty@152 — the
 * checked via crIterStackChk/crIterDirtyChk.
 * The vendor's free operator>(iterator, iterator) — NOT exported by
 * the machine → NOT reproduced. */

CRichTextIterator::CRichTextIterator(CRichText& document)
    : m_doc0(document), m_fc8(document)
{
    /* vendor @0x4fb264 (the ctor dump): the doc reference store
     * (`sw a1,0(s0)` @0x4fb2a4) + the formatter ctor call (a0 =
     * this+8 @0x4fb29c-2a8) + the QGList ctor + the _ZTV...4ItemEE+8
     * vtable store @0x4fb2d0-dc + `li s2,1` / `sb s2,124(s0)` (the
     * **del_item** BYTE store @0x4fb2d4 — the INLINED setAutoDelete
     * (QCollection::setAutoDelete → del_item at QList+4) + the
     * gotoParagraph(0, &document) call (a0 = this+8, a1 = zero, a2 =
     * &doc @0x4fb2e0-f0) + **`sb s2,152(s0)` @0x4fb2fc (the dirty=
     * TRUE BYTE store — AFTER gotoParagraph, at the epilogue)**.
     * The source: : doc(document), fc(document) { stack.setAuto
     * Delete(TRUE); fc.gotoParagraph(0, &document); dirty = TRUE; } */
    m_stack120.setAutoDelete( TRUE );
    m_fc8.gotoParagraph( 0, &document );
    m_dirty152 = TRUE;
}

CQtTriple CRichTextIterator::position() const
{
    /* vendor @0x4efe6c (the machine's position) — qrichtext.cpp:1417-
     * 1420: return (stack.getLast()?stack.getLast()->fc: fc).position
     * () — the TOP-of-stack formatter's position, else the main
     * formatter's. The formatter position() = CQtTriple(paragraph->id,
     * current, currentoffset) (qrichtext.cpp:2725-2728 — the 8dI m_x32
     * confirmation; the skeleton's formatter position() @5565). */
    return (m_stack120.getLast()?m_stack120.getLast()->fc: m_fc8).position();
}

bool CRichTextIterator::right(bool doFormat)
{
    /* vendor @0x5019f4 — qrichtext.cpp:1422-1458: the dirty management
     * (!doFormat → dirty = TRUE; else if dirty → update()) + the f
     * selection (the top-of-stack fc, else fc) + **the INLINE-TABLE
     * DESCENT** (c && c->isTable() && c->placeInline() → the table
     * with cells → new Item(*f, table->cells) + stack.append + the
     * cell formatter init + gotoParagraph → return TRUE) + the
     * rightOneItem/lazyRightOneItem step + **the STACK-POP loop**
     * (!ok && !stack.isEmpty() → ++item->it → the next cell? → init +
     * ok = TRUE : stack.removeLast() → the parent formatter → retry).
     * The 8dI signature fixes feed in here: f->rightOneItem() (the
     * default arg) + f->lazyRightOneItem() (the no-param form). */
    if ( !doFormat )
        m_dirty152 = TRUE;
    else if ( m_dirty152 )
        update();
    CRichTextFormatter* f = m_stack120.getLast()?&m_stack120.getLast()->fc: &m_fc8;

    CTextCustomItem* c = f->format()->customItem();
    if ( c && c->isTable() && c->placeInline() ) {
        CTextTable* table = (CTextTable*) c;
        if ( !table->m_cells28.isEmpty() ) {
            Item* item = new Item( *f, table->m_cells28 );
            m_stack120.append( item );
            CTextTableCell* cell = item->it.current();
            item->fc = CRichTextFormatter( *cell->m_rich28 );
            item->fc.gotoParagraph( 0, cell->m_rich28 );
            return TRUE;
        }
    }
    bool ok = doFormat?f->rightOneItem():f->lazyRightOneItem();
    while ( !ok && !m_stack120.isEmpty() ) {
        Item* item = m_stack120.getLast();
        ++item->it;
        if ( item->it.current() ) {
            CTextTableCell* cell = item->it.current();
            item->fc = CRichTextFormatter( *cell->m_rich28 );
            item->fc.gotoParagraph( 0, cell->m_rich28 );
            ok = TRUE;
            break;
        }
        m_stack120.removeLast();
        f = m_stack120.getLast()?&m_stack120.getLast()->fc: &m_fc8;
        ok = doFormat?f->rightOneItem():f->lazyRightOneItem();
    }
    return ok;
}

QString CRichTextIterator::text() const
{
    /* vendor @0x4f22f0 — qrichtext.cpp:1460-1466: the top-of-stack
     * formatter's current char (paragraph->text.charAt(current)) or
     * QString::null when current >= the length. The member map:
     * paragraph → m_rt0, text → m_rich60 (the CTextRichString —
     * length()/charAt() — 8dA/8dD), current → m_x16. */
    const CRichTextFormatter& f = m_stack120.getLast()?m_stack120.getLast()->fc:m_fc8;
    if ( f.m_x16 < f.m_rt0->m_rich60.length() )
        return f.m_rt0->m_rich60.charAt( f.m_x16 );
    return QString::null;
}

CTextCharFormat* CRichTextIterator::format() const
{
    /* vendor @0x4ef910 — qrichtext.cpp:1468-1472: the top-of-stack
     * formatter's format() (= paragraph->text.formatAt(current) —
     * the 8dD identification). */
    const CRichTextFormatter& f = m_stack120.getLast()?m_stack120.getLast()->fc:m_fc8;
    return f.format();
}

QRect CRichTextIterator::lineGeometry() const
{
    /* vendor @0x501798 — qrichtext.cpp:1474-1496: the dirty check
     * (the const-cast `that->update()` idiom) + the fc.lineGeometry()
     * base + **the stack walk** (QListIterator<Item> — the machine's
     * QGListIterator family) with the geometry accumulation:
     * geom.setRect(geom.x() + currentx + outerborder + r.x() +
     * cell->geometry().x(), geom.y() + base - height + outerborder +
     * r.y() + cell->geometry().y(), r.width(), r.height()). The
     * member map: currentx → m_x20, base → m_x52, outerborder →
     * m_x84, height → m_h20 (the 8dB table map), geometry() →
     * m_rect8 (the 8cy accessor). NOTE: the table cast is from
     * f->format()->customItem() EACH iteration (the f advances to
     * &item->fc at the tail). */
    if ( m_dirty152 ) {
        CRichTextIterator* that = (CRichTextIterator*) this;
        that->update();
    }
    QRect geom( m_fc8.lineGeometry() );
    const CRichTextFormatter* f = &m_fc8;
    QListIterator<Item> it( m_stack120 );
    while ( it.current() ) {
        Item* item = it.current();
        ++it;
        CTextTable* table = (CTextTable*)f->format()->customItem();
        CTextTableCell* cell = item->it.current();
        QRect r( item->fc.lineGeometry() );
        geom.setRect( geom.x() + f->m_x20 + table->m_x84 + r.x() + cell->geometry().x(),
                      geom.y() + f->m_x52 - table->m_h20 + table->m_x84 + r.y() + cell->geometry().y(),
                      r.width(), r.height() );
        f = &item->fc;
    }
    return geom;
}

bool CRichTextIterator::goTo(const QPoint& pos)
{
    /* vendor @0x50227c — qrichtext.cpp:1498-1532: dirty = FALSE +
     * stack.clear() + **the fc.goTo(0, x, y)** (the 8e-formatter
     * goTo — the int return → bool) + **the INLINE-TABLE DESCENT
     * loop** (while c && isTable && placeInline: the cells-empty →
     * return FALSE gate; the coord transform x -= geom.x()+currentx,
     * y -= geom.y()+base-height; the Item push + the cell scan
     * (while !atLast: the p = (x-outerborder, y-outerborder) contains
     * test → break; ++it) + the cell formatter init + the coord
     * transform x/y -= outerborder + cell geometry + the nested
     * goTo + the f/c advance). The member map: currentx → m_x20,
     * base → m_x52, outerborder → m_x84, height → m_h20, geometry()
     * → m_rect8, richText → m_rich28. */
    m_dirty152 = FALSE;
    m_stack120.clear();
    int x = pos.x();
    int y = pos.y();
    bool within = m_fc8.goTo( 0, x, y );
    CRichTextFormatter* f = &m_fc8;
    CTextCustomItem* c = f->format()->customItem();
    while ( c && c->isTable() && c->placeInline() ) {
        CTextTable* table = (CTextTable*) c;
        if ( table->m_cells28.isEmpty() )
            return FALSE;
        QRect geom( f->lineGeometry() );
        x -= geom.x() + f->m_x20;
        y -= geom.y() + f->m_x52 - table->m_h20;
        Item* item = new Item( *f, table->m_cells28 );
        m_stack120.append( item );
        while ( !item->it.atLast() ) {
            QPoint p( x - table->m_x84, y - table->m_x84 );
            QRect r( item->it.current()->geometry() );
            if ( r.contains( p ) )
                break;
            ++item->it;
        }
        CTextTableCell* cell = item->it.current();
        item->fc = CRichTextFormatter( *cell->m_rich28 );
        x -= table->m_x84 + cell->geometry().x();
        y -= table->m_x84 + cell->geometry().y();
        within = item->fc.goTo( 0, x, y );
        f = &item->fc;
        c = f->format()->customItem();
    }
    return within;
}

void CRichTextIterator::goTo(const CQtTriple& pos)
{
    /* vendor @0x501e1c — qrichtext.cpp:1534-1542: **the TRIPLE form**
     * (the CTextEdit selection companion — the 8de CQtTriple family):
     * rawpos = pos with c zeroed + stack.clear() + gotoParagraph(0,
     * &doc) + **the walk loop** (while position() < rawpos && right
     * (FALSE)) — the CQtTriple operator< (@0x4ef7ec — the 8de external
     * definition) + the currentoffset restore (f.currentoffset =
     * pos.c → **f.m_x32 = pos.m_c** — the 8dI currentoffset naming;
     * the top-of-stack formatter, else fc). */
    CQtTriple rawpos = pos; rawpos.m_c = 0;
    m_stack120.clear();
    m_fc8.gotoParagraph( 0, &m_doc0 );
    while ( position() < rawpos && right( FALSE ) ) { }
    CRichTextFormatter& f = m_stack120.getLast()?m_stack120.getLast()->fc: m_fc8;
    f.m_x32 = pos.m_c;
}

void CRichTextIterator::update()
{
    /* vendor @0x5016f0 — qrichtext.cpp:1544-1550: fc.update() (the
     * 8dI default arg — the machine's _ZN18CRichTextFormatter6update
     * EP8QPainter @0x5015f0; the a0 = this+8 store @0x501720) + the
     * stack walk (the QGList first/next family — the loop @0x501740-
     * 78 with the Item's fc.update() at Item+0) + **`sb zero,152
     * (s1)` @0x501780 (the dirty=FALSE BYTE store)**. */
    m_fc8.update();
    for ( Item* i = m_stack120.first(); i; i = m_stack120.next() )
        i->fc.update();
    m_dirty152 = FALSE;
}
