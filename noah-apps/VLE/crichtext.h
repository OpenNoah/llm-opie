#ifndef CRICHTEXT_H
#define CRICHTEXT_H

/* CRichText cluster — SKELETON (round 8ba) + the ctor chain (8bf).
 *
 * The vendor's rich-text engine (a Qt-3-era rich-text-edit prototype
 * lineage compiled into VLE). The FULL method map (dynsym):
 *   CRichText: parse @0x5108dc (16040), parseOpenTag @0x50757c (5168),
 *     parseHTMLSpecialChar @0x4f6334 (1952), parseWord @0x4f87dc
 *     (1632), parsePlainText @0x4f82a4 (1336), init(QString,int&)
 *     @0x5148ec (2204), 9-arg ctor @0x515188 (772 — NO CALLERS: dead,
 *     documented not reproduced), 6-arg ctor @0x5174e8 (1444),
 *     ~CRichText @0x5031f4 (396), append @0x514784 (360), eatCloseTag
 *     @0x4f8f60 (980), eatSpace @0x4f0c34 (344), eat @0x4ef58c (124),
 *     lookAhead @0x4ef608 (84), hasPrefix @0x4ef65c (96)/@0x4ef6bc
 *     (156), doLayout @0x500598 (256), draw @0x50e2d0 (584), space_
 *     (.bss char @0x647ec0)
 *   CTextParagraph: 4-arg ctor @0x50a918 (1004), 5-arg ctor (+QMap)
 *     @0x50b370 (640), dtors @0x502a94/@0x502e44 (944 each), init
 *     @0x50a2ac (1644), listStyle @0x50b8e4 (1852),
 *     numberOfSubParagraph @0x50b5f0 (756), invalidateLayout
 *     @0x4ef954 (104), flow @0x4efc44 (12), the margin family,
 *     lastChild/nextInDocument/prevInDocument
 *   CTextFlow: ctor @0x4f3020 (244), dtor @0x4f2db8 (308),
 *     initialize(int) @0x4efff8 (84), adjustFlow @0x4efef8 (172),
 *     adjustLMargin @0x4f0448 (216)/adjustRMargin @0x4f0364 (228),
 *     drawFloatingItems @0x4f01bc (424), registerFloatingItem
 *     @0x4f0b8c (168)
 *   CRichTextFormatter: ctor(CRichText&) @0x4efd24 (132),
 *     makeLineLayout @0x4ff8f4 (2912), gotoNextItem @0x4ff518 (988),
 *     drawLabel @0x50c020 (2332), rightOneItem @0x500ad4 (336),
 *     lazyRightOneItem @0x4fb13c (220), initParagraph @0x4fb218
 *     (76), update @0x5015f0 (256), pastEnd @0x4efdd4 (28),
 *     updateLayout(QPainter*,int) @0x4fa... (the doResize leg)
 *   CTextCharFormat: ctor(QFont const&, QColor const&) @0x4f9f38
 *     (732), copy ctor @0x4fa4f0 (520), dtor @0x4f9708 (712),
 *     createKey @0x4f938c (892), makeTextFormat @0x4fb578 (4968)
 *   CTextFormatCollection: ctor @0x4f196c (96), registerFormat
 *     @0x4fa6f8 (560), unregisterFormat @0x4f182c (320)
 *   CRichTextIterator: goTo @0x50227c (960); CTextTable:
 *     verticalBreak @0x4f09f8 (404); QDict<CTextCharFormat>:
 *     count/deleteItem/clear/~QDict @0x4edc10-0x4edddc (template
 *     instantiations); QList<CRichTextIterator::Item> family.
 *
 * This skeleton models ONLY the offsets PROVEN by the decoded callers
 * (CTextEdit::setText @0x4ed5dc, createRichText @0x4e858c,
 * CTextParagraph::flow @0x4efc44 = [this+120], the CRichText 6-arg
 * ctor @0x5174e8). The bodies are documented stubs — the full classes
 * are the cluster rounds.
 *
 * Inheritance: CRichText derives from CTextParagraph (PROVEN: setText
 * passes richText() — a CRichText* — to CTextParagraph::invalidateLayout
 * and CTextParagraph::flow; the 6-arg ctor calls the CTextParagraph
 * 4-arg base ctor). sizeof(CRichText) = 156 (the vendor's new(156)
 * @0x4e8694); CRichText adds NO members beyond the base's 156 B (the
 * +128..+155 fields are written through the CRichText this but the
 * sizes force them into the base's span — base-vs-derived attribution
 * PENDING the base ctor/init decode). */

#include <qstring.h>
#include <qmap.h>
#include <qdict.h>
#include <qfont.h>
#include <qfontmetrics.h>  /* QFontMetrics — labelMargin (round 8cl) */
#include <qcolor.h>
#include <qstylesheet.h>   /* QStyleSheetItem — PUBLIC (include/qstylesheet.h:54) */
#include <qmime.h>
#include <qlist.h>         /* QList<T> : public QGList (qlist.h:46 — the
                            * PUBLIC ctor/dtor/clear re-exposing the
                            * protected QGList ones) */
#include <string.h>      /* memset — the skeleton zero-init */
#include <stddef.h>      /* offsetof — the round-8cs layout checks */
#include <qshared.h>     /* QShared — the QStringData base (qshared.h:46:
                          * `uint count@+0`, ref()/deref()) */

class QMimeSourceFactory;
class QStyleSheet;
class QPainter;
class CRichText;
class CTextFormatCollection;   /* fwd — the CTextCharFormat back-ptr field (8cs) */
class QRegion;                 /* fwd — CTextCustomItem::draw's QRegion& param (8cx) */
class QColorGroup;             /* fwd — draw's QColorGroup const& (qpalette.h:50) */
class CTextOptions;            /* fwd — draw's CTextOptions const& (the vendor's
                                * own type — NOT Qt; the skeleton never
                                * instantiates it; the full model is a
                                * draw-cluster round) */

/* QString::shared_null — a PRIVATE static member (qstring.h:553), but
 * libqte EXPORTS it (dynsym _ZN7QString11shared_nullE @0x5432d0 OBJECT;
 * the VLE GOT slot 0x6467D4 holds &it — runtime-verified, notes §36).
 * The vendor's inlined ~QString (qstring.h:651-658: `if (d->deref())
 * { if (d == shared_null) shared_null = 0; d->deleteSelf(); }`)
 * invalidates the cache on release — the skeleton reaches the same
 * storage via the mangled name (the same trick as the nk2_qdVtable
 * externs). */
extern QStringData* nk2_qte_shared_null __asm__("_ZN7QString11shared_nullE");

/* The char format — skeleton (full class = cluster round: the
 * (QFont,QColor) ctor 732 B, the copy ctor 520 B, the dtor 712 B,
 * createKey 892 B, makeTextFormat 4968 B). Only the ctor/dtor are
 * needed by the decoded callers; the complete type serves the
 * QDict<CTextCharFormat> instantiation (deleteItem deletes items —
 * the vendor instantiates it @0x4edc1c, 56 B).
 *
 * **THE DEFINITIVE 52-B LAYOUT MAP** (round 8cr — the offsets from the
 * ctor @0x4f9f38 / copy ctor @0x4fa4f0 / createKey @0x4f938c decodes
 * 8cf/8cg; sizeof(QFont) = 4 CONFIRMED — `QFontData *d` is QFont's only
 * member, qfont.h:234 — so the fields sum EXACTLY to 52 = the
 * CTextParagraph m_opaque8[52] span):
 *   +0  vptr          (4 — _ZTV15CTextCharFormat+8 = 0x63cc00; the
 *                      vtable = {D1 @0x4f99d0, D0 @0x4f9708} — a
 *                      VIRTUAL dtor, NOT abstract (the pure virtual is
 *                      CTextCustomItem's slot 2, a different class);
 *                      the ctor stores it @0x4f9f84 `sw v0,0(a0)`)
 *   +4  refcount      (4 — int; init 1, `sw v1,4(a0)` @0x4f9f80; the
 *                      registerFormat/unregisterFormat deref target)
 *   +8  font          (4 — QFont = {QFontData* d}; the ctor @obj+8
 *                      `addiu s4,a0,8`)
 *   +12 color         (8 — QColor = {uint pix@0, QRgb rgbVal@4},
 *                      qcolor.h:146-147; the ctor @obj+12 `addiu
 *                      a0,s1,12`)
 *   +20 key           (4 — QString = {QStringData* d}; createKey's
 *                      QTextStream output target, `addiu a1,s3,20`)
 *   +24 field24       (4 — int; init 3, `li v1,3` + `sw v1,24(s1)`
 *                      @0x4f9fe4)
 *   +28 pointSize     (4 — int; QFont::pointSize() @0x4f9fe8-ff4 →
 *                      `sw v0,28(s1)` @0x4fa008)
 *   +32 str32         (4 — QString; shared_null ref++ @0x4fa00c-01c;
 *                      a createKey key component)
 *   +36 str36         (4 — QString; shared_null ref++ @0x4fa028-034;
 *                      a createKey key component + the createKey a1)
 *   +40 backptr       (4 — CTextFormatCollection*; init 0, `sw zero,
 *                      40(s1)` @0x4fa03c; the registerFormat/unreg-
 *                      isterFormat [format+40]==this check; the copy
 *                      ctor ZEROES it)
 *   +44 field44       (4 — int/unsigned; createKey prints it as
 *                      unsigned long @0x4f95c0; a key component)
 *   +48 flags         (4 — int; init |= 1, `ori v1,v1,0x1` + `sw
 *                      v1,48(s1)` @0x4fa040-044)
 *   TOTAL = 52 B — EXACTLY the CTextParagraph m_opaque8[52] fmt span
 *   (+8..+59). The implementation path (make CTextCharFormat a real
 *   class + model QGDict in CTextFormatCollection → the real
 *   registerFormat/unregisterFormat/insert bodies) is UNBLOCKED by
 *   this map — PENDING (a large structural round). */
class CTextCharFormat
{
public:
    CTextCharFormat(const QFont& f, const QColor& c);
        /* vendor @0x4f9f38 (732 B) — SKELETON stub. The PROLOGUE
         * (round 8cf) decoded the layout PREFIX: `[obj+0] =
         * _ZTV15CTextCharFormat+8` (@0x4f9f68-74/0x4f9f84 — the vptr =
         * 0x63cc00; the vtable = {D1 @0x4f99d0, D0 @0x4f9708} —
         * CTextCharFormat is POLYMORPHIC with a virtual dtor), `[obj+4]
         * = 1` (@0x4f9f80 — the REFCOUNT, init 1), the QFont member
         * **@+8** (the QFont ctor @0x4f9f88-90, a0 = obj+8 — `addiu
         * s4,a0,8`), the QColor member **@+12** (the QColor ctor
         * @0x4f9fa0-08, a0 = obj+12 — the delay slot `addiu a0,s1,12`
         * @0x4f9fac). The ctor then: shared_null → key@+20 (ref++
         * @0x4f9fc0-7e0), `[obj+24] = 3` (@0x4f9fe4), QFont::
         * pointSize() → `[obj+28]` (@0x4f9fe8-ff4/0x4fa008),
         * shared_null → +32 (ref++ @0x4fa00c-01c) and +36 (ref++
         * @0x4fa028-034) — the THREE QString members are **+20 (key) /
         * +32 / +36**; `[obj+40] = 0` (@0x4fa03c — the collection
         * back-ptr, UNREGISTERED); `[obj+48] |= 1` (@0x4fa040-044 — a
         * FLAG); `[obj+44] = 0` (@0x4fa048); then **createKey()**
         * (@0x4fa050 — a0 = obj, a1 = obj+36 — `addiu s0,s1,36`
         * @0x4fa05c). The makeSharedNull ×3 @0x4fa088/0a4/0c0 = the
         * null-fallback detours (jump back to 0x4f9fd0/0x4fa028/
         * 0x4fa00c). */
    virtual ~CTextCharFormat();
        /* vendor D1 @0x4f99d0 (692 B, the COMPLETE dtor — vtable slot
         * 0) + D0 @0x4f9708 (712 B, the DELETING dtor — vtable slot 1
         * = {D1; operator delete}) — the dtor is VIRTUAL (round 8cs:
         * the skeleton's `virtual ~CTextCharFormat()` gives the
         * compiler D1+D0 = the {D1, D0} vtable). The BODY stays a
         * stub — the members (QFont/QColor/QString) auto-destruct; the
         * vendor D1 does more (the refcount checks) — pending. (The 8cb
         * note's "~CTextCharFormat @0x4f9708" was D0 — round 8cf.) */
    CTextCharFormat(const CTextCharFormat& other);
        /* vendor @0x4fa4f0 (520 B) — SKELETON stub (the 9-arg CRichText
         * ctor uses it — that ctor is dead (no callers) but the copy
         * ctor stays for the QDict surface).
         *
         * The STRUCTURE (round 8cb, decoded from this copy ctor; the
         * offsets NOW MAPPED round 8cf — see the ctor comment): it
         * copies a **font** (QFont ctor @0x4fa520 → member @+8), a
         * **color** (QColor ctor @0x4fa554 → member @+12), **three
         * QStrings** (the key **+20** among them + **+32/+36** —
         * QString ctor ×3 @0x4fa56c/594/5ac), the plain-word fields
         * **+24 (the 3) / +28 (pointSize) / +44 / +48 (the flags)**,
         * and **ZEROES +40** (`sw zero,40(s0)` — the collection
         * BACK-POINTER; a fresh copy is unregistered → corroborates
         * registerFormat's [format+40]==this check, 8bz).
         * CTextCharFormat is ≥ 52 B (fills the CTextParagraph
         * m_opaque8 [+8..+59] fmt member; the 8bn "16 B" note confirmed
         * off). */

    /* createKey() — vendor @0x4f938c (892 B, 186 inst) — investigated
     * (round 8cg; STUB — the skeleton's CTextCharFormat is opaque; the
     * key format DECODED): it opens an IN-PLACE QTextStream over the
     * **key member @+20** (`addiu a1,s3,20` @0x4f93d4; the QTextStream
     * ctor @0x4f93c4 with filemode = **2** — the write direction; the
     * stream object lives at sp+28 with the QTextOStream vptr
     * _ZTV12QTextOStream+8 @0x4f93e4-0x4f93ec; setEncoding(RawUnicode)
     * — qtextstream.cpp:500-512) and serializes:
     *
     *   << font.pointSize()        (QFont member @+8 — @0x4f93f0-3fc)
     *   << '_'                     (the 0x5d079c literal)
     *   << font.weight()           (@0x4f943c-448)
     *   << '_'
     *   << font.underline()        (@0x4f9484-490)
     *   << font.italic()           (@0x4f94b4-4c0 — NO '_' between!)
     *   << **[this+32]** (the 2nd QString — @0x4f94e4-4f0)
     *   << '_'
     *   << **[this+36]** (the 3rd QString — @0x4f9514-520)
     *   << '_'
     *   << color: if (color.rgbVal@+4 >= 0) << color.pix@+0 (uint)
     *      ELSE QColor::alloc() first (@0x4f9664-66c — the colormap
     *      allocation) then << the pixel (@0x4f953c-568 — the QColor
     *      member @+12; {pix@0, rgbVal@4} — qcolor.h:146-147)
     *   << font.family()           (the QString temp @sp+24, released
     *      inline @0x4f95d0-4f9618 — @0x4f9578-59c)
     *   << '_'
     *   << **[this+44]** (as unsigned long — @0x4f95c0-5cc)
     *
     * then ~QTextStream (D2 @0x4f9620). So the KEY =
     * "pointSize_weight_underlineitalic[+32]_[+36]_color_family_[+44]".
     * **The +32/+36 QStrings + the +44 word are PART OF THE KEY** —
     * they are format-identity fields (which reframes the
     * unregisterFormat [[format+32]+12] gate, 8cf: +32 is a key
     * component, not an incidental member). createKey stays a STUB
     * (round 8cs: the fields now EXIST, but createKey's key-building
     * is still pending — the ctor leaves the key shared_null). */

    /* ---- the REAL 52-B field layout (round 8cs — the 8cr map made
     * concrete). The virtual dtor puts the vptr @+0; the declaration
     * order + the 4-B alignment (QFont=4, QColor=8, QString=4, all
     * 4-aligned — no padding) give the exact vendor offsets. ---- */
    int m_ref4;                          /* +4  refcount (init 1 @0x4f9f80) */
    QFont m_font8;                       /* +8  font (QFont = {QFontData* d}, 4 B) */
    QColor m_color12;                    /* +12 color (QColor = {pix, rgbVal}, 8 B) */
    QString m_key20;                     /* +20 key (createKey's QTextStream target; init shared_null) */
    int m_field24;                       /* +24 (init 3 @0x4f9fe4) */
    int m_pointSize28;                   /* +28 pointSize (QFont::pointSize() @0x4f9fe8) */
    QString m_str32;                     /* +32 (init shared_null; a createKey key component) */
    QString m_str36;                     /* +36 (init shared_null; a key component + the createKey a1) */
    CTextFormatCollection* m_backptr40;  /* +40 back-ptr (init 0 @0x4fa03c; the copy ctor ZEROES it) */
    int m_field44;                       /* +44 (createKey prints it as unsigned long @0x4f95c0) */
    int m_flags48;                       /* +48 flags (init |= 1 @0x4fa040) */
};

/* ---- the round-8cs COMPILE-TIME layout verification (C++98 — gcc 4.1.2
 * has no static_assert; a NEGATIVE array size = a compile error on
 * mismatch). The vendor CTextCharFormat is 52 B (the CTextParagraph
 * m_opaque8[52] span); the real class + the member sizes must match:
 * sizeof(QFont)=4 (QFontData* d — qfont.h:234), sizeof(QColor)=8
 * ({pix, rgbVal} — qcolor.h:146-147), sizeof(QString)=4 (QStringData* d)
 * → the vptr + the 11 fields sum to EXACTLY 52. ---- */
typedef char crQFontSzChk[(sizeof(QFont) == 4) ? 1 : -1];
typedef char crQColorSzChk[(sizeof(QColor) == 8) ? 1 : -1];
typedef char crQStringSzChk[(sizeof(QString) == 4) ? 1 : -1];
typedef char crCTextCharFormatSzChk[(sizeof(CTextCharFormat) == 52) ? 1 : -1];
/* the field-offset checks (offsetof — GCC accepts it on the non-POD
 * members; -w silences the -Winvalid-offsetof warning): */
typedef char crOffKeyChk[(offsetof(CTextCharFormat, m_key20) == 20) ? 1 : -1];
typedef char crOffBackChk[(offsetof(CTextCharFormat, m_backptr40) == 40) ? 1 : -1];
typedef char crOffFlagsChk[(offsetof(CTextCharFormat, m_flags48) == 48) ? 1 : -1];

/* The format collection — SKELETON (full class = cluster round).
 * DECODED (round 8bp): the ctor @0x4f196c (96 B) = QGDict::QGDict
 * (199, StringKey, TRUE, FALSE) (the base ctor @0x4f1988 — a1 = 199
 * the bucket count, a2 = 0 = StringKey, a3 = 1 = case-sensitive,
 * [sp+16] = 0 = copyk) + [s0+16] = 0 (numItems) + **the vptr =
 * _ZTV5QDictI15CTextCharFormatE+8** (@0x4f19ac-0x4f19b8) — CONFIRMING
 * CTextFormatCollection : QDict<CTextCharFormat> with NO own virtuals
 * (no _ZTV9CTextFormatCollection — shares the QDict's vtable; the
 * 8bn inference proven).
 * registerFormat(CTextCharFormat const&) @0x4fa6f8 (560 B, 126 inst) —
 * investigated (round 8bz; STUB): the format INTERN —
 *   - `[format+40]` = a COLLECTION BACK-POINTER; if == this → the
 *     already-registered early path (@0x4fa728 beq → 0x4fa854);
 *   - compares the format's QString KEY @+20 vs an existing entry's
 *     key (`[collection+28]+20`, operator==(QString,QString) @0x4fa740)
 *     + QGDict::look_string(key, ...) (@0x4fa7c8/0x4fa8bc);
 *   - if absent: `new` + the CTextCharFormat COPY ctor (@0x4fa790/
 *     0x4fa8a4) + the QDict insert; returns the format handle (the
 *     CTextCharFormat* stored at the rich-string element+8 — 8by).
 * **CTextCharFormat structure — NOW MAPPED (round 8cf, from the ctor
 * @0x4f9f38 prologue — see the class comment above)**: vptr@+0
 * (_ZTV15CTextCharFormat+8 = 0x63cc00; the vtable = {D1 @0x4f99d0, D0
 * @0x4f9708} — POLYMORPHIC, virtual dtor), refcount@+4 (init 1),
 * QFont@+8, QColor@+12, key QString@+20, field@+24 (= 3), pointSize@+28,
 * QString@+32, QString@+36, collection back-ptr@+40 (init 0), +44,
 * flags@+48 (|= 1). ≥ 52 B — fills the CTextParagraph m_opaque8
 * [+8..+59] fmt member (the 8bn "16 B" note off).
 * unregisterFormat @0x4f182c (320 B) — investigated (round 8cf; the
 * decode in the declaration comment below). Round 8ct: the skeleton's
 * CTextFormatCollection is now a REAL QDict<CTextCharFormat> base (the
 * m_opaque[32] span replaced by the QGDict fields + the QDict vtable).
 * Round 8cu: + the **+28 "current format" cache member** (m_current28
 * — BEYOND the 28-B QGDict, so CTextFormatCollection-SPECIFIC; the
 * vendor's new(32) == QGDict's 28 + this 4-B ptr; the ctor inits it 0
 * @0x4f19a8). sizeof == 32 + offsetof(m_current28) == 28 verified. */
class CTextFormatCollection : public QDict<CTextCharFormat>
{
public:
    CTextFormatCollection() : QDict<CTextCharFormat>(199, TRUE)
    { m_current28 = 0; }   /* the vendor `sw zero,28(s0)` @0x4f19a8 —
                            * the +28 cache member inits to 0 (round 8cu) */
        /* vendor @0x4f196c (96 B) — the QDict base ctor: the vendor runs
         * QGDict(199, StringKey, TRUE, FALSE) (@0x4f1988 — 199 buckets,
         * STRING keys, case-sensitive, no copy; 8bp/8cr). QDict's ctor
         * `QDict(size=17, caseSensitive=TRUE) : QGDict(size, StringKey,
         * caseSensitive, FALSE)` (qdict.h:49-50) → QDict<CTextCharFormat>
         * (199, TRUE) = the SAME QGDict(199, StringKey, TRUE, FALSE).
         * Round 8ct: the collection is now a REAL QDict<CTextCharFormat>
         * base (the m_opaque[32] span is replaced by the QGDict fields +
         * the QDict vtable). The CRichText ctor's `new CTextFormatCollection`
         * now runs the real QGDict init. */
    void unregisterFormat(const CTextCharFormat& format);
        /* vendor @0x4f182c (320 B) — IMPLEMENTED (round 8cw; CTextRichString::
         * clear @0x4f7bb0 calls it per active element — the vendor passes
         * [elem+8] verbatim, no null check). The BODY is the mirror of
         * registerFormat (the 8cf decode in crichtext.cpp): the
         * [[format+32]+12] gate (= m_str32.length(), the SAME as
         * registerFormat's path 3) selects:
         *   - the GATE (@0x4f1850-60): v1 = [format+32] (the SECOND
         *     QString member); v0 = [[format+32]+12] (the QStringData
         *     field @+12 — len per qstring.h:337-353); if (v0 != 0) →
         *     PATH A, else PATH B. The gate's MEANING pending (why a
         *     non-empty +32-string takes the dict-free path?).
         *   - PATH A (@0x4f1864-0x4f18ac — format NOT dict-managed):
         *     ref = [format+4] (the refcount); [format+4] = ref-1; if
         *     (ref-1 != 0) return; else if (format == [this+28])
         *     [this+28] = 0 (@0x4f195c-60 — the "current format" cache);
         *     TAIL format->vtable[1]() = **D0 — the DELETING dtor**
         *     (@0x4f188c-0x4f18ac — [format+0] = the vptr; +4 = slot 1
         *     = D0 @0x4f9708).
         *   - PATH B (@0x4f18b0-0x4f1938 — the dict path): if
         *     ([format+40] == this) entry = format (@0x4f1954-58 —
         *     registered in THIS collection); else entry =
         *     QGDict::look_string(key@+20, 0, 0) (@0x4f18bc-0x4f18cc);
         *     if (!entry) return; ref = [entry+4]; [entry+4] = ref-1;
         *     if (ref-1 != 0) return; else if (entry == [this+28])
         *     [this+28] = 0 (@0x4f1964-68); QGDict::remove_string
         *     (key@+20, 0) (@0x4f1900-0x4f1910); TAIL
         *     entry->vtable[1]() = D0 (@0x4f1914-0x4f1938).
         *   - **[this+28]** = the collection's "current format" cache
         *     (zeroed before the D0 in both paths) — the same +28 the
         *     registerFormat key-compare reads ([collection+28]+20,
         *     8bz) — the +28 member = m_current28 (8cu).
         *   - IMPLEMENTED (round 8cw) — the gate CHECK (m_str32.length
         *     () != 0) is all the impl needs; the +28 member is m_current28
         *     (8cu). The [format+32] MEANING (what makes +32 non-empty —
         *     makeTextFormat for style-derived formats?) is the only
         *     pending piece. */
    CTextCharFormat* registerFormat(const CTextCharFormat& format);
        /* vendor @0x4fa6f8 (560 B) — IMPLEMENTED (round 8cv; the 8cu/
         * 38bt decode; the body in crichtext.cpp). The format INTERN —
         * the 5 paths: (1) backptr==this → m_current28=format,
         * format.m_ref4++, return format; (2) m_current28 key-match →
         * m_current28->m_ref4++, return m_current28; (3) the
         * [[format+32]+12] gate (= m_str32.length()) NON-EMPTY →
         * new(52) copy, m_current28=new, return new (NOT dict-managed);
         * (4) +32 EMPTY, find(key) HIT → m_current28=entry,
         * entry->m_ref4++, return entry; (5) +32 EMPTY, MISS →
         * new(52) copy, new->m_backptr40=this, insert(key,new),
         * m_current28=new, return new. The gate is the SAME as
         * unregisterFormat's (8cf) — the [format+32] MEANING pending. */
    /* the m_opaque[32] span is REPLACED by the QDict<CTextCharFormat>
     * base (round 8ct) — the QGDict fields (28 B: vptr + del_item +
     * vec/vlen/numItems/bitfields/iterators — qgdict.h:148-155) + the
     * QDict vtable — PLUS the +28 cache member below (round 8cu). */
    CTextCharFormat* m_current28;      /* +28 — the "CURRENT FORMAT" cache
                                        * (round 8cu — BEYOND the 28-B QGDict,
                                        * so a CTextFormatCollection-SPECIFIC
                                        * member; the vendor's new(32) == the
                                        * QGDict's 28 + this 4-B ptr). init 0
                                        * (the ctor `sw zero,28(s0)` @0x4f19a8).
                                        * registerFormat @0x4fa730/0x4fa7a4/
                                        * 0x4fa858 + unregisterFormat @0x4f187c/
                                        * 0x4f18f0 read/write it: registerFormat
                                        * compares the new format's key@+20 vs
                                        * [m_current28]+20 (operator== @0x4fa740
                                        * — the cache fast-path) and stores the
                                        * registered handle here; unregisterFormat
                                        * ZEROES it before the D0 (both paths).
                                        * The QGDict<CTextCharFormat> + this =
                                        * 32 B == the vendor's new(32). */
};

/* ---- the round-8cu layout verification: the vendor CTextFormatCollection
 * is new(32) (QGDict's 28 + the +28 cache ptr). C++98 negative-array
 * checks (gcc 4.1.2 — no static_assert): sizeof == 32, m_current28 @ +28. ---- */
typedef char crCTFCSizeChk[(sizeof(CTextFormatCollection) == 32) ? 1 : -1];
typedef char crCTFCOff28Chk[(offsetof(CTextFormatCollection, m_current28) == 28) ? 1 : -1];

/* The custom item — REAL BASE CLASS (round 8cx). The TYPE is needed
 * here — the CTextFlow +16/+48 QList members' parameter.
 *
 * **CTextCustomItem is an ABSTRACT POLYMORPHIC BASE** — its vtable
 * (_ZTV15CTextCustomItem @0x63cd78, 56 B = 2 header words + 12 slots;
 * the vptr = _ZTV+8 = 0x63cd80 — the D1 @0x518200-210 stores exactly
 * that):
 *   +0  D1  (~CTextCustomItem complete dtor @0x5181f4, 32 B — the vptr
 *       reset ONLY; NO data destruction — the members are POD)
 *   +4  D0  (deleting dtor @0x5181d4, 32 B — the vptr reset + the TAIL
 *       operator delete(_ZdlPv @0x5181e4))
 *   +8  **draw** — the PURE virtual (slot 2 = 0 in the base vtable —
 *       the 8cp "__cxa_pure_virtual" reading was a placeholder; the
 *       DERIVED classes implement it: mangled
 *       _ZN10CTextTable4drawEP8QPainteriiiiiiiiR7QRegionRK11QColor
 *       GroupRK12CTextOptions = draw(QPainter*, int x8, int, int, int,
 *       int, int, int, int, QRegion&, QColorGroup const&, CTextOptions
 *       const&) — 8 ints; CTextTable::draw @0x50e9c0 (2396 B),
 *       CTextImage::draw @0x4f1ac0 (1216 B), CTextLineBreak::draw
 *       @0x5180f4 (EMPTY — `jr ra; nop`), CTextHorizontalLine::draw
 *       @0x4f125c)
 *   +12 realize(QPainter*)      @0x518030 (8 B — **NOT empty**: the
 *       DELAY SLOT `sw zero,16(a0)` stores 0 into m_w16 — the base
 *       resets the width on (re-)realize; the 8cp "empty default"
 *       reading MISSED the delay slot)
 *   +16 placement()             @0x518038 (8 B — `jr ra; move v0,zero`
 *       — the base returns 0; the DERIVED override: CTextTable reads
 *       [this+96] @0x518118, CTextImage reads [this+44] @0x5180fc —
 *       the placement value 2 = RIGHT (PROVEN: the sole caller
 *       makeLineLayout @0x4fff10 passes (item->placement() == 2) as
 *       the bool — the vtable+16 call + `xori v0,v0,2` + `sltiu a2,
 *       v0,1` @0x4fff04-1c))
 *   +20 breakLine()             @0x518040 (56 B — DELEGATES: the vtable
 *       +36 slot call = ownLine() — `lw t9,36(v0); jalr t9` @0x518054-
 *       5c; CTextLineBreak overrides → 1 @0x5180e0)
 *   +24 clearBehind()           @0x518078 (8 B — return 0; CTextLine
 *       Break overrides → **[this+24]** @0x5180e8 — a DERIVED-specific
 *       int field at +24 (the "clear level"; the Clear enum values
 *       feed adjustHorizontalMargins))
 *   +28 noErase()               @0x518080 (8 B — return 0; CTextTable
 *       overrides → 1 @0x518108)
 *   +32 expandsHorizontally()   @0x518088 (8 B — return 0; CTextTable
 *       → 1 @0x518110, CTextHorizontalLine → 1 @0x5180d8)
 *   +36 ownLine()               @0x518090 (56 B — DELEGATES to the
 *       vtable +32 slot = expandsHorizontally() @0x5180a4)
 *   +40 resize(QPainter*, int)  @0x5180c8 (8 B — **NOT empty**: the
 *       DELAY SLOT `sw a2,16(a0)` stores the int arg into m_w16 — the
 *       8cp "EMPTY" reading MISSED the delay slot; CTextTable overrides
 *       @0x4f15cc (608 B))
 *   +44 isTable()               @0x5180d0 (8 B — return 0; CTextTable
 *       overrides → 1 @0x518124)
 *
 * **THE GEOMETRY QUAD LIVES IN THE BASE (round 8cx — CORRECTS 8cq's
 * "BASE is VPTR-ONLY / geometry lives ENTIRELY in the DERIVED")**: the
 * base's OWN out-of-line methods write [this+16] (realize → 0, resize
 * → the arg) — a vptr-only base could not legally emit those stores, so
 * the base DECLARES the member. The full quad (x@+8, y@+12, w@+16,
 * h@+20) is proven by the consumers: CTextFlow::drawFloatingItems
 * @0x4f01bc passes [item+8]/[item+12] as the draw() x/y args (@0x4f0248-
 * 4c) — x/y are DRAW COORDINATES; adjustLMargin @0x4f0448 computes
 * [item+8]+[item+16]+extra (x+w = the right edge — the left-margin
 * candidate); adjustRMargin @0x4f0364 computes m_width0-[item+8]-extra
 * (the right-margin candidate); both gate on [item+12] <= arg1 <
 * [item+12]+[item+20] (the y..y+h vertical span). D1/D0 destroy
 * NOTHING — the quad is POD (the 8cq "no data destruction" observation
 * stands; the "no data MEMBERS" conclusion was WRONG).
 *
 * **the derived family** (each stores its OWN vtable @+0 — CTextTable
 * ctor @0x4fcf7c `sw v0,0(a0)` = _ZTV10CTextTable; ALL FOUR D1/D0s are
 * the base pattern — vptr → _ZTV15CTextCustomItem+8 (the compiler
 * merged the derived dtor into the base reset) + D0 tails operator
 * delete — so NO derived class destroys data either; CTextLineBreak/
 * CTextHorizontalLine verified @0x4f23a4-0x4f2440):
 *   - **CTextTable**    (_ZTV10CTextTable @0x63cc58, 56 B; ctor
 *     @0x4fcf38, 4848 B — parseTable @0x50f384 calls it; overrides:
 *     draw/realize/placement([+96])/noErase(1)/expandsHorizontally(1)/
 *     resize/isTable(1); + addCell @0x4f0130 (140 B — called by the
 *     CTextTableCell ctor @0x515df4 + 0x516ca0), adjustCells(int,int)
 *     @0x4f084c (428 B), verticalBreak
 *     (int, CTextFlow*) @0x4f09f8 (404 B); placement@+96 → sizeof >=
 *     100; the cells = a QList<CTextTableCell> (_ZTV5QListI14CText
 *     TableCellE @0x63cd48) — the FULL layout is the next round's
 *     decode (the 4848-B ctor))
 *   - **CTextImage**    (_ZTV10CTextImage @0x63cd00, 56 B; overrides:
 *     draw/realize @0x4f0f68 (360 B)/placement([+44]); D1 @0x5089ac
 *     (3064 B!) / D0 @0x503970 (3340 B!) — the BIG dtors (an owned
 *     resource — QImage? QString? — the layout decode pending)
 *   - **CTextLineBreak** (_ZTV14CTextLineBreak... _ZTV @0x63cc90, 56 B;
 *     overrides: draw (EMPTY)/breakLine(1)/clearBehind([+24]); D1
 *     @0x4f23a4 / D0 @0x4f2444 — the base pattern; the +24 int field
 *     (the "clear level"))
 *   - **CTextHorizontalLine** (_ZTV @0x63ccc8, 56 B; overrides: draw
 *     @0x4f125c/realize @0x4f19cc/expandsHorizontally(1); D1 @0x4f2404
 *     / D0 @0x4f23e4 — the base pattern)
 *   - CTextTableCell is SEPARATE (_ZTV14CTextTableCell @0x63cc08, 76 B
 *     = 2 header words + 11 slots + 6 pad: D1/D0 + the QLayoutItem-
 *     shaped accessors sizeHint @0x4f11d4/minimumSize @0x4f1148/
 *     maximumSize @0x4f1248/expanding @0x4effa4/setGeometry(QRect
 *     const&) @0x500a0c/geometry() @0x4effb4/isEmpty @0x4effac/
 *     hasHeightForWidth @0x4effdc/heightForWidth(int) @0x500954; the
 *     ctor @0x51548c (3756 B — 10 params: (CTextTable*, int, int,
 *     QMap<QString,QString> const&, QStyleSheetItem const&,
 *     CTextCharFormat const&, CTextCharFormat const&,
 *     QMimeSourceFactory const&, QStyleSheet const*&, int&) — parseTable
 *     @0x50ff48 calls it))
 *
 * **QList<CTextCustomItem>::deleteItem @0x51812c (56 B)**: if
 * ([list+4] the del_item flag != 0) and (item != 0) → TAIL the virtual
 * **D0** (item->vtable[1] @0x518144-54); else return — EXACTLY the
 * Qt 2.3 template `QList<type>::deleteItem { if (del_item) delete
 * (type*)d; }` (qlist.h:104-107) with the virtual D0 = the deleting
 * dtor. The skeleton's QList<CTextCustomItem> members model this
 * (QGList is NODE-based — QLNode {data,prev,next} (qglist.h:46-58) —
 * so the polymorphic base is list-safe).
 *
 * The derived-class DECLARATIONS (the layouts) are the NEXT round —
 * nothing in the skeleton instantiates them yet (parseTable is a
 * stub); the base + the CTextFlow floating-item family (implemented
 * below) are self-contained. */
class CTextCustomItem
{
public:
    /* The nested "clear level" enum — the mangled adjustHorizontal
     * Margins(CTextCustomItem::Clear) proves the type; the VENDOR's
     * enumerator NAMES are unknowable from the binary (the mangled
     * name carries only the type). The VALUES are proven by
     * CRichTextFormatter::adjustHorizontalMargins @0x4f0520's tests:
     * clear == 1 or 3 → the L-margin FIXPOINT pre-check (@0x4f05cc-
     * d4); clear == 2 or 3 → the R-margin fixpoint (@0x4f064c-58:
     * (clear-2) < 2 unsigned). CTextLineBreak::clearBehind returns its
     * +24 field (a Clear value). */
    enum Clear { Clear0 = 0, Clear1 = 1, Clear2 = 2, Clear3 = 3 };

    virtual ~CTextCustomItem();
        /* vendor D1 @0x5181f4 (32 B): the vptr reset ONLY — no data
         * destruction (the quad is POD). The empty body == D1; D0 =
         * the implicit { vptr reset; operator delete } == the vendor's
         * @0x5181d4. */

    virtual void draw(QPainter*, int, int, int, int, int, int, int, int,
                      QRegion&, QColorGroup const&, CTextOptions const&) = 0;
        /* vendor vtable slot 2 = 0 (PURE) — the mangled derived
         * impls prove the signature: draw(QPainter*, 8 ints, QRegion&,
         * QColorGroup const&, CTextOptions const&). The 8 ints =
         * (item x, item y, the 6 forwarded args) — drawFloatingItems
         * @0x4f0240-0x4f0280. */

    virtual void realize(QPainter*);
        /* vendor @0x518030 (8 B): m_w16 = 0 (the delay-slot store
         * `sw zero,16(a0)`). */

    virtual int placement() const;
        /* vendor @0x518038 (8 B): return 0. Derived: CTextTable
         * [this+96], CTextImage [this+44]; 2 = RIGHT (the makeLine
         * Layout caller test). */

    virtual int breakLine() const;
        /* vendor @0x518040 (56 B): return ownLine() (the vtable +36
         * slot call). CTextLineBreak overrides → 1. */

    virtual int clearBehind() const;
        /* vendor @0x518078 (8 B): return 0. CTextLineBreak overrides
         * → its +24 field. */

    virtual int noErase() const;
        /* vendor @0x518080 (8 B): return 0. CTextTable → 1. */

    virtual int expandsHorizontally() const;
        /* vendor @0x518088 (8 B): return 0. CTextTable/CTextHorizontal
         * Line → 1. */

    virtual int ownLine() const;
        /* vendor @0x518090 (56 B): return expandsHorizontally() (the
         * vtable +32 slot call). */

    virtual void resize(QPainter*, int);
        /* vendor @0x5180c8 (8 B): m_w16 = the arg (the delay-slot
         * store `sw a2,16(a0)`). CTextTable overrides @0x4f15cc. */

    virtual int isTable() const;
        /* vendor @0x5180d0 (8 B): return 0. CTextTable → 1. */

    int m_flag4;  /* +4  — CTextTable's ctor writes **1** here FIRST
                  * (@0x4fcf74-78 `li v0,1; sw v0,4(a0)` — before the
                  * vptr store @0x4fcf8c). The MEANING IS PENDING: no
                  * read/write of [item+4] appears in any decoded
                  * function (registerFloatingItem/drawFloatingItems/
                  * adjustLM-RMargin/realize/resize/addCell all skip
                  * it); the other derived ctors are inlined in the
                  * parse family (not yet decoded). NOT QLayoutItem's
                  * `align` (qabstractlayout.h:93) — CTextCustomItem
                  * is NOT a QLayoutItem (different vtable; the CELL
                  * class is the QLayoutItem — next round). It exists
                  * to place the geometry quad at +8..+20 (the
                  * base's realize/resize prove +16 is a base member;
                  * the quad's +8 start proves a 4-B field at +4). */
    int m_x8;    /* +8  — x (drawFloatingItems → draw's x arg;
                  * adjustLMargin's x+w; adjustRMargin's width-x;
                  * CTextTable's ctor zeroes it @0x4fcf90) */
    int m_y12;   /* +12 — y (drawFloatingItems → draw's y arg; the
                  * margin gate's span start; the ctor zeroes it
                  * @0x4fcf94) */
    int m_w16;   /* +16 — w (realize → 0; resize → arg; adjustLMargin
                  * reads x+w; CTextTable's ctor sets **-1** @0x4fcf80
                  * `li v1,-1; sw v1,16(a0)` — the "unset/auto"
                  * sentinel) */
    int m_h20;   /* +20 — h (the margin gate's span: y..y+h; the ctor
                  * zeroes it @0x4fcf98) */
};

/* ---- the round-8cx layout verification: the +4 flag + the geometry
 * quad (x@+8/y@+12/w@+16/h@+20 — the base's realize/resize write +16;
 * drawFloatingItems reads +8/+12; the margin functions read all four;
 * CTextTable's ctor @0x4fcf78-98 initializes +4=1/+8=0/+12=0/+16=-1/
 * +20=0). C++98 negative-array checks (gcc 4.1.2 — no static_assert).
 * ---- */
typedef char crCTCIOff4Chk[(offsetof(CTextCustomItem, m_flag4) == 4) ? 1 : -1];
typedef char crCTCIOff8Chk[(offsetof(CTextCustomItem, m_x8) == 8) ? 1 : -1];
typedef char crCTCIOff12Chk[(offsetof(CTextCustomItem, m_y12) == 12) ? 1 : -1];
typedef char crCTCIOff16Chk[(offsetof(CTextCustomItem, m_w16) == 16) ? 1 : -1];
typedef char crCTCIOff20Chk[(offsetof(CTextCustomItem, m_h20) == 20) ? 1 : -1];

/* The text flow — the layout container (the floating-item family
 * adjustLMargin/adjustRMargin/registerFloatingItem/drawFloatingItems
 * IMPLEMENTED round 8cx; the remaining method = adjustFlow @0x4efef8
 * (172 B — SKIPPED: the real body has a `break 0x7` div-zero trap,
 * round 8-series decision). The +16/+48 members are
 * the **QList<CTextCustomItem>** lists (PROVEN round 8bm: the ctor
 * runs QGList::QGList() (libqte 0x136440 — the runtime GOT probe) +
 * the vptr stores (_ZTV5QListI15CTextCustomItemE+8); initialize()
 * calls **QGList::clear()** (libqte 0x1371EC — the same probe) on
 * both; the dtor = ~QList()'s { clear(); } + ~QGList — EXACTLY the
 * QList<T> shape (qlist.h:46-72: the public ctor/dtor/clear
 * re-exposing the protected QGList ones; ~QList() { clear(); } @51,
 * clear() @72). sizeof(QList<CTextCustomItem>) = sizeof(QGList) =
 * 32 (verified). sizeof(CTextFlow) = 80 — the vendor's new(80)
 * @0x514e18. */
/* One CTextRichString array element — 16 B (decoded round 8by from
 * insert @0x4fa928; the array = m_array0 + i*16 with the 4-B capacity
 * header at m_array0-4 — 8bx/8cc). The vendor treats these as raw
 * 16-B blocks; the struct only NAMES the layout. */
struct CTextRichStringElement
{
    int m_x0;                     /* +0 — PENDING (copied verbatim by
                                   * insert's shift; never read decoded) */
    int m_ref4;                   /* +4 — the REFCOUNT/flags (insert:
                                   * `|= 0x3fffffff` @0x4fa9dc — a
                                   * shared/detached refcount; clear/
                                   * setLength-shrink do NOT touch it) */
    CTextCharFormat* m_format8;   /* +8 — the format handle = the
                                   * registerFormat result (8bz) */
    QStringData* m_text12;        /* +12 — the text (a QStringData*;
                                   * released with the inlined-~QString
                                   * pattern — clear/insert-replace/
                                   * setLength-shrink) */
};

/* The rich string — skeleton (full class = cluster round: ctor
 * (CTextFormatCollection*) @0x4efc64 (20 B — TRIVIAL: stores the
 * collection), dtor @0x4f7fc0 (28 B), operator= @0x4f7cd8 (744 B),
 * insert(int, QString const&, CTextCharFormat const&) @0x4fa928
 * (436 B), clear @0x4f7bb0 (296 B), setLength(int) @0x4f7674
 * (896 B), length()...). EMBEDDED at CTextParagraph+60 (16 B —
 * +60..75; the base ctor constructs it @0x50a978-0x50a984 with the
 * coll @+4). */
class CTextRichString
{
public:
    CTextRichString(CTextFormatCollection* coll)
    { m_array0 = 0; m_cap4 = 0; m_len8 = 0; m_coll = coll; }
        /* vendor @0x4efc64 (20 B) — CTextRichString::CTextRichString
         * (CTextFormatCollection*) — FULLY DECODED (round 8bw — CORRECTS
         * 8bn): `sw a1,12(a0)` @0x4efc64 stores the collection at
         * **+12** (NOT +0 — the 8bn "trivial coll store @+0" model was
         * WRONG); `sw zero,4/0/8(a0)` @0x4efc68-74 zeroes +0/+4/+8. The
         * caller (the CTextParagraph 4-arg ctor @0x50a978) passes
         * a1 = [this+4] = the m_dict4 collection. */
    ~CTextRichString() { clear(); }
        /* vendor @0x4f7fc0 (28 B) — FULLY DECODED (round 8cc): a TAIL
         * CALL to clear() (@0x4f7fcc `lw t9,-22136(gp)` — the slot
         * annotated _ZN15CTextRichString5clearEv; `jr t9`). The
         * skeleton dtor = {clear();} — equivalent. */
    void clear();
        /* vendor @0x4f7bb0 (296 B) — IMPLEMENTED (round 8cc; the decode
         * in crichtext.cpp). Two release phases + the free:
         *  1. for i in [0, m_len8): m_coll->unregisterFormat(
         *     *element[i].m_format8) — NO null check (the vendor
         *     @0x4f7bf0 passes [elem+8] verbatim);
         *  2. for the WHOLE CAPACITY (backwards, elem = m_array0 +
         *     i*16, i from cap-1 down to 0): the inlined ~QString
         *     release of element[i].m_text12 (deref; if the data ==
         *     QString::shared_null → shared_null = 0; deleteSelf);
         *  3. operator delete[](m_array0 - 4) (the alloc with the 4-B
         *     capacity header @m_array0-4 — the grow's `v1 = alloc+4`,
         *     `sw s3,-4(v1)` @0x4f7734); then m_cap4 = 0, m_array0 = 0,
         *     m_len8 = 0 (+12 m_coll KEPT — not owned).
         * The same release idiom repeats in setLength's SHRINK path
         * @0x4f78ac-0x4f7930 (the truncated elements' texts). */
    void setLength(int length);
        /* vendor @0x4f7674 (896 B) — IMPLEMENTED (round 8cd; the decode
         * in crichtext.cpp):
         *  - EARLY EXIT (cap >= length): m_len8 = length; return
         *    (@0x4f76b0-6f4 — the arg is saved at 76(sp) in the blez
         *    delay slot @0x4f76c0 and reloaded @0x4f76f8).
         *  - GROW: newCap = max(length*2, **40**) (`sll s3,v0,0x1` +
         *    `slti v0,s3,40` → `li s3,40` @0x4f7934-7938); m_cap4 =
         *    newCap (@0x4f7718 — BEFORE the alloc); alloc =
         *    operator new[](newCap*16+4) (_Znaj @0x4f7710); header
         *    [alloc+0] = newCap (@0x4f7734); m_array0 = alloc+4.
         *  - INIT loop (newCap-1 iterations — elements 0..newCap-2; the
         *    LAST element newCap-1 is left UNINITIALIZED — benign: the
         *    vendor never reads/writes it): flags = (garbage|
         *    0x3fffffff)&0xbfffffff (@0x4f7788-798); +8 = 0 (the delay
         *    slot @0x4f77a0); +12 = shared_null with ref++ (the
         *    makeSharedNull fallback @0x4f77a4-7b0 when shared_null == 0
         *    — reached via a default-constructed QString, qstring.h:645).
         *  - COPY loop (i < the OLD m_len8): +0 copied; +4 = the
         *    TWO-STAGE flags merge (the first store @0x4f7834 is DEAD —
         *    overwritten @0x4f784c: final = (old & 0x40000000) |
         *    (old & 0x3fffffff)); +8 = the old format VERBATIM (no
         *    registerFormat refcount); +12 via QString::operator=
         *    (_ZN7QStringaSERKS_ @0x4f7854 — replaces the init's
         *    shared_null, releasing it).
         *  - OLD-ARRAY RELEASE (if m_array0 != 0): the whole OLD
         *    capacity backwards — the inlined-~QString text release +
         *    operator delete[](old m_array0 - 4) (@0x4f7880-4f7914).
         *  - m_len8 = length (@0x4f7920); m_array0 = the new alloc+4
         *    (@0x4f7928). */
    CTextRichString& operator=(const CTextRichString& src);
        /* vendor @0x4f7cd8 (744 B, _ZN15CTextRichStringaSERKS_) —
         * IMPLEMENTED (round 8ce; the decode in crichtext.cpp):
         * clear() (@0x4f7d14) + **m_coll = src.m_coll** (@0x4f7d34 —
         * the collection ptr is COPIED — shared, not owned) + m_len8 =
         * src.m_len8 (@0x4f7d38) + a fresh alloc of EXACTLY src.m_len8
         * elements (@0x4f7d80-7d98 — NO *2, NO min-40 — unlike
         * setLength's grow) + the same init loop (newCap-1 iterations —
         * the last element uninitialized) + the copy loop with the
         * per-element **format refcount++** (@0x4f7ee4-f8 — the
         * setLength grow has NO such increment: a PROVEN divergence) +
         * the text via QString::operator= (@0x4f7ec4). The vendor's
         * SRC-array release walk (@0x4f7f18-0x4f7f94) is **UNREACHABLE
         * DEAD CODE** (no branch targets it; the copy loop exits via
         * `b` @0x4f7f10 to the epilogue) — the src array's texts are
         * NEVER released (a leak; reproduced literally). Returns this
         * (@0x4f7f0c move v0,s4). */
    void insert(int position, const QString& text,
                const CTextCharFormat& format);
        /* vendor @0x4fa928 (436 B, _ZN15CTextRichString6insertEiRK7
         * QStringRK15CTextCharFormat) — IMPLEMENTED (round 8ch; the
         * decode in crichtext.cpp):
         *  1. handle = m_coll->registerFormat(format) (@0x4fa968-78 —
         *     BEFORE the setLength; a1 = the format arg a3);
         *  2. if (position >= m_len8) setLength(position+1)
         *     (@0x4fa988-0x4fa9a4 — the `slt` + the delay-slot
         *     m_len8+1) else setLength(m_len8+1) (@0x4faa1c-28) + the
         *     SHIFT loop: elements [position..len-2] move UP to
         *     [position+1..len-1] (dst = m_array0 + (len-1)*16 down;
         *     the +0 copy + the TWO-STAGE flags merge — final = (dst &
         *     0x80000000) | (src & 0x7fffffff) — the +8 format VERBATIM
         *     (NO refcount++, unlike operator='s copy!) + the +12 text
         *     via QString::operator=; the loop guard `position < s1`
         *     pre-checked @0x4faa38 + re-checked @0x4faac4);
         *  3. element[position]: +12 text = text (operator= @0x4fa9b8-
         *     7c4 — releases the old); +4 |= 0x3fffffff (@0x4fa9d4-7e4
         *     — OR ONLY, no mask); +8 = handle (@0x4fa9e8). +0 (m_x0)
         *     UNTOUCHED. Returns void. */
     int m_array0;                   /* +0 — the ELEMENT-ARRAY allocation
                                     * pointer (zeroed by the ctor
                                     * @0x4efc6c; setLength's GROW stores
                                     * alloc+4 @0x4f7928 `sw v0,0(s5)` —
                                     * the 8bx note's "0x4f78c4" was the
                                     * shrink walk's REFCOUNT store, not
                                     * this). The alloc =
                                     * `operator new[](capacity*16 + 4)`
                                     * (_Znaj @0x4f7710): a 4-BYTE
                                     * CAPACITY HEADER at alloc+0
                                     * (`sw s3,-4(v1)` @0x4f7734) + the
                                     * 16-BYTE ELEMENTS at alloc+4
                                     * (`sll a0,s3,0x4` @0x4f7714 — 16
                                     * B/element; m_array0 = alloc+4). */
    int m_cap4;                     /* +4 — the CAPACITY (element count).
                                     * setLength: `lw v0,4(a0)` + `slt
                                     * v0,v0,len` @0x4f76b0-6b8 (grow when
                                     * capacity < length); the grow sets
                                     * capacity = length*2 (`sll s3,v0,0x1`
                                     * @0x4f7700 + `sw s3,4(s5)` @0x4f7718).
                                     * Zeroed by the ctor @0x4efc68. */
    int m_len8;                     /* +8 — the LENGTH (setLength's arg:
                                     * `sw a1,8(a0)` @0x4f76c4 / `sw v1,8
                                     * (s5)` @0x4f7920 — PROVEN 8bw; zeroed
                                     * by the ctor @0x4efc74). The formatter's
                                     * atEnd/pastEnd read [rt+68] =
                                     * m_rich60+8 = THIS (the CRichText +68;
                                     * m_rich60 spans +60..75). */
    CTextFormatCollection* m_coll;  /* +12 — the collection (the ctor's
                                     * arg @0x4efc64 `sw a1,12(a0)` —
                                     * CORRECTS 8bn's m_coll@0) */
};
/* setLength(int) @0x4f7674 (896 B) — the resize (investigated 8bx,
 * STUB): if (m_cap4 >= length) { m_len8 = length; return } else GROW —
 * newCap = length*2; alloc = new(newCap*16 + 4) (the 4-B capacity header
 * + the 16-B elements); [alloc+0] = newCap; copy the old elements; the
 * old alloc → operator delete[] (_ZdaPv); m_array0 = alloc; m_cap4 =
 * newCap; m_len8 = length.
 *
 * The ELEMENT (16 B each — decoded round 8by from insert @0x4fa928):
 *   +4  = the REFCOUNT/flags (`|= 0x3fffffff` @0x4fa9dc; the shift
 *        path manipulates with 0x3fffffff/0xbfffffff/0xc000/0x40000000
 *        masks — a shared/detached refcount);
 *   +8  = the FORMAT — a CTextCharFormat* = the result of
 *        CTextFormatCollection::registerFormat(format) (`sw s7,8(s0)`
 *        @0x4fa9e8 — registerFormat @0x4fa6f8, 560 B);
 *   +12 = the TEXT — a QStringData* (the OLD one → QStringData::
 *        deleteSelf @0x4fa9c0 on replace; clear's deleteSelf walk);
 *   +0  = pending (copied verbatim by the shift).
 * So CTextRichString = an ARRAY of formatted text-runs {text, format},
 * NOT a plain string.
 *
 * insert(int position, QString const& text, CTextCharFormat const&
 * format) @0x4fa928 (436 B) — investigated (STUB; needs registerFormat):
 *   1. coll->registerFormat(format) → the format handle (s7);
 *   2. if (position >= m_len8): setLength(position+1) (grow to fit);
 *      else: setLength(m_len8+1) (grow by 1) + SHIFT the elements
 *      [position..len) up by one (the 16-B copy with the refcount
 *      mask dance @0x4faa2c+);
 *   3. element[position]: deleteSelf(old text@+12); +4 |= 0x3fffffff;
 *      +8 = the format handle (the new text store pending confirmation).
 * clear @0x4f7bb0 (296 B): per element unregisterFormat(coll, format@+8)
 * + QStringData::deleteSelf(text@+12) + operator delete[] the array,
 * then zero +0/+4/+8. */

class CTextFlow
{
public:
    CTextFlow() { m_width0 = 0; m_x4 = 0; m_x8 = 0; m_x12 = 0; }
        /* vendor @0x4f3020 (244 B): the two QList ctors (QGList()
         * + the vptr stores @0x4f3058-0x4f3080) + [this+0/4/8/12] = 0
         * (@0x4f3084-0x4f3090). */
    ~CTextFlow() {}
        /* vendor @0x4f2db8 (308 B): per list (+48 first, then +16 —
         * the tail @0x4f2e5c): the vptr switch + QGList::clear() +
         * QGList::~QGList (D2) = exactly ~QList() { clear(); } +
         * the base dtor. The member destructors cover it. */
    void initialize(int width);
        /* vendor @0x4efff8 (84 B): [this+0] = width, [this+4] = 0,
         * [this+8] = 0 (@0x4f001c-0x4f0024), then **QGList::clear()**
         * on both lists (+16 @0x4f0028, +48 @0x4f0038 — the tail
         * jump) — "re-init = width + clear both custom-item lists"
         * (the 8ba "constructing sub-objects" reading was WRONG —
         * the slots resolve to QGList::clear(), 8bm). */
    int adjustLMargin(int y, int margin, int extra);
        /* vendor @0x4f0448 (216 B, _ZN9CTextFlow13adjustLMarginEiii) —
         * IMPLEMENTED (round 8cx; the bodies in crichtext.cpp). The
         * LEFT-margin fixpoint input: walks **m_items16** (the
         * left-placed floating items — registerFloatingItem routes
         * placement==0 here), gating each on the VERTICAL span
         * (m_y12 <= y < m_y12+m_h20), and accumulates
         * margin = max(margin, m_x8 + m_w16 + extra) — the widest
         * (item right edge + extra gap) wins. The vendor walks via the
         * UNTYPED QGList::first()/next() stubs (-20568/-25348(gp));
         * the skeleton uses the typed QList<T> wrappers (qlist.h:88-91
         * — identical casts). The caller adjustHorizontalMargins
         * @0x4f0520 passes (y = [f+84]+s1, margin = [f+68], extra =
         * (int)((double)[f+96]*4.0)). */
    int adjustRMargin(int y, int margin, int extra);
        /* vendor @0x4f0364 (228 B, _ZN9CTextFlow13adjustRMarginEiii) —
         * IMPLEMENTED (round 8cx). The MIRROR: walks **m_items48**
         * (the right-placed items), the same y-span gate, accumulating
         * margin = max(margin, m_width0 - m_x8 - extra) — for a
         * right-placed item only its LEFT edge matters (the item runs
         * to the page edge); extra SUBTRACTS (vs adjustLMargin's
         * add). */
    void registerFloatingItem(CTextCustomItem* item, bool right);
        /* vendor @0x4f0b8c (168 B, _ZN9CTextFlow20registerFloatingItem
         * EP15CTextCustomItemb) — IMPLEMENTED (round 8cx). The
         * registration: `and a2,a2,0xff` (the bool ABI hygiene) → if
         * (right) dedupe+append to **m_items48**, else **m_items16**
         * (QGList::contains -22896(gp) then append -25588(gp); the
         * contains-false path TAILS append @0x4f0c2c). The SOLE caller
         * makeLineLayout @0x4fff10 passes **(item->placement() == 2)**
         * (the vtable+16 placement call @0x4ffef8 + `xori v0,v0,2`
         * @0x4fff04 + `sltiu a2,v0,1` @0x4fff1c) — placement 2 =
         * RIGHT. */
    void drawFloatingItems(QPainter* p, int i2, int i3, int i4, int i5,
                           int i6, int i7, QRegion& r, QColorGroup const& cg,
                           CTextOptions const& opts);
        /* vendor @0x4f01bc (424 B, _ZN9CTextFlow17drawFloatingItems
         * EP8QPainteriiiiiiR7QRegionRK11QColorGroupRK12CTextOptions) —
         * IMPLEMENTED (round 8cx). TWO passes (m_items16 @0x4f01f8
         * first, then m_items48 @0x4f02b0 — s0 = this+48), each: for
         * every item, the vtable +8 slot = **draw** (@0x4f0274
         * `lw t9,8(v0)`), called as draw(p, item->m_x8, item->m_y12,
         * i2, i3, i4, i5, i6, r, cg, opts) — the item's OWN x/y become
         * draw's first two ints (@0x4f0248-4c), the six forwarded args
         * follow (the outgoing stack 16..36(sp) = v1/s8/s7/s6/s5/s4
         * @0x4f0250-68; the refs at 40/44/48 = s3/s2/s1). The callers:
         * CRichText::draw @0x50e4bc + CTextEdit::drawContentsOffset
         * @0x4ecafc. */
    int  m_width0;   /* +0  — the width (initialize's arg; adjustRMargin
                      * reads it — the page width) */
    int  m_x4;       /* +4  — 0 after initialize */
    int  m_x8;       /* +8  — 0 after initialize */
    int  m_x12;      /* +12 — the ctor zeroes it; initialize leaves it */
    QList<CTextCustomItem> m_items16; /* +16 */
    QList<CTextCustomItem> m_items48; /* +48 */
};                                   /* sizeof == 80 == the vendor's new(80) */

/* The paragraph — full class = cluster round (init 1644 B, the ctors
 * 1004/640 B). The skeleton models the proven offsets:
 *   +4   the QDict<CTextCharFormat>* (setText's teardown deletes it
 *        explicitly AFTER ~CRichText — so neither destructor owns it)
 *   +76  the QStyleSheetItem* (the base ctor's item arg — PROVEN: the
 *        6-arg CRichText ctor copies [this+76] → +132 @0x51766c/0x517680
 *        and drives the item setters through +132)
 *   +80  the QMap<QString,QString> attribute map (createRichText
 *        copies it — the QShared ref++ on the QMapPrivate — and walks
 *        its QMapNode tree: left@+0/right@+4, key@+20, the QString
 *        data@+16; qmap.h:47-79 + the QShared count@0)
 *   +120 the CTextFlow* (flow() @0x4efc44 = `lw v0,120(a0); jr ra`)
 *   +128 the QString context (the 6-arg ctor: [this+128] = shared_null
 *        .d ref++ then operator=(context) @0x517668-0x517690)
 *   +132 the QStyleSheetItem* (the +76 copy — the setters' receiver)
 *   +136 the QStyleSheet* (the 6-arg ctor: ss ?: defaultSheet; ZEROED
 *        after init @0x517848)
 *   +140 the QMimeSourceFactory* (factory ?: defaultFactory; ZEROED
 *        after init @0x51784c)
 *   +148 the byte flag = 1 (the 6-arg ctor @0x51782c `sb v0,148`)
 * sizeof padded so sizeof(CRichText) = 156 (the vendor's new(156)). */
class CTextParagraph
{
public:
    CTextParagraph(CTextParagraph* parent, CTextFormatCollection* coll,
                   const CTextCharFormat& fmt, const QStyleSheetItem* item);
        /* vendor @0x50a918 (1004 B) — FULLY DECODED (round 8bn),
         * call-flow-level (the cpp documents the sequence):
         * [this+0] = parent; [this+4] = coll; CTextCharFormat copy
         * ctor → +8; CTextRichString(this+60, coll); [this+76] =
         * item; the +80 map default-ctor (inline new(12)+new(24)+
         * shared_null — the member's automatic construction is
         * identical); CTextParagraph::init() @0x50aa2c. The EH
         * cleanup region @0x50aaa4-0x50acd0 (the dtor cluster —
         * unreachable in the normal flow) NOT reproduced. */
    CTextParagraph(CTextParagraph* parent, CTextFormatCollection* coll,
                   const CTextCharFormat& fmt, const QStyleSheetItem* item,
                   const QMap<QString, QString>& attr);
        /* vendor @0x50b370 (640 B) — the 5-arg variant (+ the QMap
         * attribute map → the +80 member) used by the dead 9-arg
         * CRichText ctor. SKELETON stub. */
    ~CTextParagraph() {}
        /* the vendor's real dtors (944 B x2 @0x502a94 D1 /0x502e44
         * D2) — round 8bt INVESTIGATION (the teardown IDENTIFIED; the
         * full control flow PENDING — it is ambiguous + the skeleton
         * can't reproduce the opaque legs):
         *   D1 == D2 — IDENTICAL (the same instructions from the
         *   entry; the compiler emitted both for the non-polymorphic
         *   class — a vendor build artifact). NON-VIRTUAL (8bn): NO
         *   _ZTV14CTextParagraph/_ZTV9CRichText/_ZTV9CTextFlow in the
         *   dynsym; the base ctor stores the parent at +0 (@0x50a95c);
         *   every call site is direct.
         *   The teardown (D2 @0x502e44):
         *     1. the [this+84] child teardown — a LOOP
         *        (@0x502e70-0x502eb4 — D1's @0x502ac0-0x502b04 is the
         *        same: s0 = [this+84] = the FIRST CHILD (8ci); while
         *        (s0) { v0 = [s0+92] = the NEXT sibling; [this+84] = v0
         *        (unlink); ~CTextParagraph D1(s0) (the RECURSIVE child
         *        dtor, the -30716(gp) slot) + operator delete(s0)
         *        (@0x502aec — the D0 equivalent inlined); s0 = [this+84]
         *        → loop }) — walks the firstChild's sibling chain = ALL
         *        direct children; the paragraph TREE teardown.
         *     2. QMapPrivate<QString,QString>::clear (@0x502ee4 —
         *        the m_attr80 +80 map) + the node deletes.
         *     3. ~CTextRichString D1 (@0x502fd8 — the m_rich60 +60).
         *     4. ~CTextCharFormat D1 (@0x502ff0 — the +8 fmt — OPAQUE
         *        in the skeleton: m_opaque8[52], NOT a typed member).
         *     5. QStringData::deleteSelf (@0x502f48/0x502f90 — the
         *        m_context128 +128 QString) + the operator deletes.
         *   The teardown sequence appears TWICE in the 944 B (the
         *   @0x502ec0-0x502ff0 + @0x503018-0x503160 legs) — the exact
         *   reason (two paths / EH pad / the D1-D2 merge) PENDING.
         * OWNERSHIP (proven by what the dtor does NOT touch):
         *   ~CTextParagraph destroys fmt(+8)/m_rich60(+60)/m_attr80
         *   (+80)/m_context128(+128) + the [this+84] children; it does
         *   NOT touch the flow(+120) / item(+76) — those are ~CRichText's
         *   (8bp: ~CRichText D1 deletes them then tails D2 here) — nor
         *   the dict4(+4) collection — setText's teardown owns it.
         * The skeleton's empty dtor is the practical max: the TYPED
         * members (m_rich60/m_attr80/m_context128) auto-destroy
         * (== legs 2/3/5); the fmt(+8) + [this+84] children are OPAQUE
         * (legs 1/4) — and no children exist anyway (parse is a stub).
         * No behavior change; the gate is unaffected. */

    void init();
        /* vendor @0x50a2ac (1644 B) — the FIELD initializer (called
         * by the base ctor @0x50aa2c — initializes the +84/+88/+92
         * list pointers, the +100 height, the +120 flow, ...).
         * Cluster-dependent STUB. */

    void invalidateLayout();
        /* vendor @0x4ef954 (104 B) — cluster-dependent stub. */
    CTextFlow* flow() const { return m_flow120; }
        /* vendor @0x4efc44 (12 B): return [this+120]. */

    int alignment() const;
        /* vendor @0x5184fc (636 B, const) — IMPLEMENTED (round 8ck;
         * the decode in crichtext.cpp): the effective alignment —
         * m_align116 if != -1 (@0x51851c-24); else m_item76->
         * alignment() if != -1 (@0x518544-58); else the +0 parent
         * chain (the same two checks per ancestor — the vendor UNROLLS
         * 10 levels @0x51857c-0x518754 + TAIL-self-recurses
         * alignment(parent) @0x51876c for deeper chains); else -1
         * (@0x51852c/0x518584). */

    int labelMargin() const;
        /* vendor @0x4f7ff8 (508 B, const) — IMPLEMENTED (round 8cl;
         * the decode in crichtext.cpp): the LIST-LABEL margin — 0
         * unless m_item76->displayMode() == DisplayListItem(2)
         * (qstylesheet.h:68-73); else the width of the placeholder
         * label "123. " (str@5d070c) in the paragraph FORMAT's font
         * (QFontMetrics::width — qfontmetrics.h:71). The font read is
         * the RAW this+16 (= the fmt member @+8's font @+8 — 8cf; the
         * skeleton's m_opaque8[52] is opaque/unconstructed — the raw
         * read mirrors the vendor's memory model). */

    int totalLabelMargin() const;
        /* vendor @0x519688 (528 B, const) — IMPLEMENTED (round 8cm;
         * the decode in crichtext.cpp): **labelMargin(this) + the sum
         * of labelMargin over the WHOLE +0 parent chain** (the list
         * label indent accumulated over all nesting levels). The
         * vendor UNROLLS 8 parent levels (@0x5196c8-0x519740 — s2..s0
         * = P1..P8) + TAIL-recurses totalLabelMargin([s0+0] = P9) for
         * longer chains (@0x519758-6c; the delay-slot `move s8,zero`
         * @0x519754 init s8 on both paths) + accumulates labelMargin
         * per level (@0x519770-0x519838 — the null exits @0x519878-94
         * jump into the accumulation with s0 = 0). The skeleton: the
         * equivalent while-loop. */

    int totalMargin(QStyleSheetItem::Margin m) const;
        /* vendor @0x518bc4 (940 B, const) — IMPLEMENTED (round 8co;
         * the decode in crichtext.cpp): **the sum of item->margin(m)
         * over this + the WHOLE +0 parent chain** (the Margin-
         * parameterized totalLabelMargin); the -1 (UNSET) margins
         * contribute 0. The vendor UNROLLS 8 parent levels
         * (@0x518c04-0x518c84 — s3..s1 = P1..P8) + TAIL-recurses
         * totalMargin([P8+0] = P9, m) for deeper chains
         * (@0x518c94-0x518ca8 — the result seeds the 24(sp)
         * accumulator) + accumulates margin per level (the `beq v0,-1`
         * skip @0x518cbc-7cc4 etc.); **this is added LAST** (@0x518eac
         * — the 72(sp) reload). The null exits @0x518f28-0x518f6c jump
         * into the accumulation with the accumulator = 0. The skeleton:
         * the equivalent while-loop (the sum is commutative). */

    int bottomMargin() const;
        /* vendor @0x4edfbc (1100 B, const) — INVESTIGATED (round 8cn;
         * STUB — the margin-COLLAPSING semantics PENDING the full
         * 18-block trace; the structure DECODED in crichtext.cpp):
         * 18 QStyleSheetItem::margin() call sites (the Margin enum
         * qstylesheet.h:117-125 — MarginLeft=0, MarginRight=1,
         * MarginTop=2, **MarginBottom=3**, MarginAll=4, MarginVertical=
         * 5, MarginHorizontal=6); the **-1 return = the UNSET
         * sentinel**; the **SIBLING-DEPENDENT branching** ([this+92]
         * nextSibling controls "return own margin" vs "walk the
         * parent"); the **ACCUMULATING parent walk** (s1 += s2 per
         * level, @0x4ee084+ — the last-child margin escape); the
         * 18-level unrolling + the TAIL-self-recursion
         * bottomMargin([s0+0]) @0x4ee3ec for deeper chains. The
         * semantics = the CSS-style margin collapsing (a last child's
         * bottom margin escapes to the parent; a non-last child's
         * stays) — HYPOTHESIS, pending the full trace. */
    int topMargin() const;
        /* vendor @0x518778 (1100 B, const) — the MIRROR of bottomMargin
         * (MarginTop=2; the same 1100 B size). Investigated-pending
         * WITH bottomMargin (round 8cn). */

    /* ---- the document-order navigation (round 8ca — control flow
     * DECODED; the +84/+88/+92 tree-link semantics RESOLVED round 8ci:
     * +0 = parent, +84 = firstChild, +88 = prevSibling, +92 =
     * nextSibling — see the field comments; nextInDocument = the
     * inorder SUCCESSOR, prevInDocument = the inorder PREDECESSOR,
     * lastChild = the deepest last descendant. IMPLEMENTED round 8cj
     * — unused in the gate (parse is a stub)) ---- */
    CTextParagraph* lastChild() const;
        /* vendor @0x4efbf0 (84 B, const): a0 = [this+84]; if (a0 == 0)
         * return this; while ([a0+92] != 0) a0 = [a0+92]; return
         * lastChild(a0) — the TAIL recursion (@0x4efc2c/-29036(gp) =
         * lastChild itself). Descends the +92 chain then recurses into
         * a0's subtree. */
    CTextParagraph* nextInDocument() const;
        /* vendor @0x4ef9bc (96 B, const): v0 = [this+92]; if (v0 != 0)
         * { while ([v0+84] != 0) v0 = [v0+84]; return v0; } (@0x4ef9e4
         * descends the +84 chain); else if ([this+0] the parent) return
         * nextInDocument(parent) — the TAIL recursion (@0x4efa0c/-28228
         * (gp) = nextInDocument); else return 0. */
    CTextParagraph* prevInDocument() const;
        /* vendor @0x4efa1c (128 B, const): v0 = [this+88]; if (v0 == 0)
         * → the parent path; else v1 = [v0+84]; if (v1 == 0) return v0;
         * the loop (@0x4efa48-64) descends the +92/+84 chains; the
         * parent path (@0x4efa74): if ([this+0]) return
         * prevInDocument(parent) (tail, -23264(gp)); else return v0. */

    CTextParagraph* m_parent0;         /* +0 — the parent (the first
                                        * arg — PROVEN round 8bn: the
                                        * base ctor stores a1 at +0
                                        * @0x50a95c; prevInDocument
                                        * falls back to [this+0]
                                        * @0x4efa74) */
    QDict<CTextCharFormat>* m_dict4;   /* +4 — the SECOND arg: the
                                        * CTextFormatCollection*
                                        * (@0x50a960 — CTextFormatCollection
                                        * derives QDict<CTextCharFormat>
                                        * with NO own vtable — shares
                                        * the QDict's; setText's teardown
                                        * deletes it as QDict<CTextCharFormat>*) */
    char m_opaque8[52];                /* +8..+59 — the CTextCharFormat
                                        * member (the third arg's copy
                                        * ctor → this+8 @0x50a950-
                                        * 0x50a96c — the vendor's
                                        * CTextCharFormat size pending —
                                        * opaque) */
    CTextRichString m_rich60;          /* +60..75 — the rich-string
                                        * member (constructed from the
                                        * coll @0x50a978-0x50a984) */
    QStyleSheetItem* m_item76;         /* +76 — the fourth arg (item)
                                        * (@0x50a990) */
    QMap<QString, QString> m_attr80;   /* +80 — the style-attribute map
                                        * (the base ctor's inline
                                        * default-ctor @0x50a994-0x50aa28:
                                        * new(12) QMapPrivate{count=1,
                                        * node_count=0} + new(24) header
                                        * node{leaf, data/key = shared_null
                                        * refs} + [this+80] = sh @0x50aa18
                                        * — the member's automatic
                                        * construction is IDENTICAL) */
    CTextParagraph* m_firstChild84;    /* +84 — the FIRST CHILD (tree link,
                                        * round 8ci — the semantics RESOLVED
                                        * from the readers + the writer): the
                                        * paragraph tree = a FIRST-CHILD /
                                        * NEXT-SIBLING representation with a
                                        * parent back-pointer: **+0 = parent,
                                        * +84 = firstChild, +88 = prevSibling,
                                        * +92 = nextSibling**. Proof:
                                        * nextInDocument @0x4ef9bc = the
                                        * inorder SUCCESSOR (nextSibling →
                                        * its leftmost descendant via +84;
                                        * else climb the +0 parent);
                                        * prevInDocument @0x4efa1c = the
                                        * inorder PREDECESSOR (prevSibling →
                                        * its rightmost descendant);
                                        * lastChild @0x4efbf0 = the deepest
                                        * last descendant; ~CTextParagraph
                                        * D1 @0x502ac0-0x502b04 walks the
                                        * firstChild's +92 sibling chain
                                        * (= ALL direct children) destroying
                                        * each (D1 + operator delete). The
                                        * WRITER: CRichText::parse @0x511110-
                                        * 511138 — the append-to-sibling-chain
                                        * idiom (v1 = [a0+84]; while ([v1+92])
                                        * v1 = [v1+92]; [s6+88] = v1;
                                        * [v1+92] = s6). */
    CTextParagraph* m_prevSibling88;   /* +88 — the PREVIOUS sibling (the
                                        * prevInDocument entry @0x4efa28;
                                        * the parse writer @0x511130
                                        * `sw v1,88(s6)`) */
    CTextParagraph* m_nextSibling92;   /* +92 — the NEXT sibling (the
                                        * nextInDocument entry @0x4ef9c8;
                                        * the dtor's walk @0x502ad0; the
                                        * parse writer @0x511138
                                        * `sw s6,92(v1)`) */
    char m_opaque96[4];                /* +96..+99 — the tail of the old
                                        * m_opaque84[16] span (unknown —
                                        * never touched by the decoded
                                        * tree code) */
    int m_height100;                   /* +100 — the HEIGHT field:
                                        * doLayout writes it;
                                        * heightForWidth returns it
                                        * ([sp+144] = rt+100 @0x4e5a80) */
    char m_flag104;                    /* +104 — the byte flag = 1
                                        * (init @0x50a2fc — pairs with
                                        * the +108 id) */
    char m_flag105;                    /* +105 — init zeroes the byte
                                        * (@0x50a318) */
    char m_pad106[2];                  /* +106..+107 */
    int m_id108;                       /* +108 — the paragraph ID: the
                                        * global .bss counter @0x647EAC
                                        * (accessed via the [0x6446FC]
                                        * data.rel.ro base + 32452 —
                                        * @0x50a2e8-0x50a300) */
    int m_x112;                        /* +112 — init zeroes it before
                                        * the 'clear' attribute leg
                                        * (@0x50a50c) */
    int m_align116;                    /* +116 — the ALIGNMENT: default
                                        * -1 (@0x50a344/0x50a350); the
                                        * 'align' attribute (@0x5d07f0):
                                        * value.lower() == "center"
                                        * (@0x5d0864) → **36**
                                        * (@0x50a4a8/0x50a4ac); the
                                        * other compares (@0x50a790 —
                                        * left/right/justify?) pending */
    CTextFlow* m_flow120;              /* +120 — the FLOW: init ZEROES
                                        * it then INHERITS: if (parent)
                                        * [this+120] = parent->flow()
                                        * (@0x50a31c beqz skip — the
                                        * CRichText root passes parent =
                                        * 0); CTextEdit::init: new
                                        * CTextFlow (new(80)) when 0
                                        * @0x514e0c */
    char m_flag124;                    /* +124 — the STICKY eat flag:
                                        * eat @0x4ef58c sets it (1 =
                                        * matched, 0 = failed) and a
                                        * 0 makes eat/hasPrefix#1 fail
                                        * WITHOUT comparing (the
                                        * failure sticks across the
                                        * chain); init sets it 1
                                        * (@0x5149c8) */
    char m_pad125[3];                  /* +125..+127 */
    QString m_context128;              /* +128 — the context */
    QStyleSheetItem* m_item132;        /* +132 — the +76 copy */
    QStyleSheet* m_ss136;              /* +136 — zeroed after init;
                                        * init: item = ss->item("")
                                        * (the CONST overload) */
    QMimeSourceFactory* m_factory140;  /* +140 — zeroed after init */
    const QStyleSheetItem* m_rootItem144; /* +144 — init: the root item
                                        * from ss->item("") @0x514978
                                        * (the CONST overload) */
    char m_flag148;                    /* +148 — the byte flag (= 1 —
                                        * the 6-arg ctor @0x51782c;
                                        * init branches on it) */
    char m_pad149[3];                  /* +149..+151 */
    int m_exit152;                     /* +152 — init zeroes it at
                                        * every exit (@0x514a7c /
                                        * @0x514e00) */
};                                   /* sizeof == 156 == the vendor's new(156) */

/* The formatter — SKELETON (full class = the formatter round: ctor
 * (CRichText&) @0x4efd24 (132 B), makeLineLayout @0x4ff8f4 (2912 B),
 * gotoNextItem @0x4ff518 (988 B), drawLabel @0x50c020 (2332 B),
 * rightOneItem @0x500ad4 (336 B), lazyRightOneItem @0x4fb13c (220 B),
 * initParagraph @0x4fb218 (76 B), update @0x5015f0 (256 B), pastEnd
 * @0x4efdd4 (28 B), updateLayout(QPainter*, int) — the doResize/doLayout
 * driver). doLayout @0x500598 constructs it as a STACK local @sp+24
 * and drives it. */
class CRichTextFormatter
{
public:
    CRichTextFormatter(CRichText& rt);
        /* vendor @0x4efd24 (132 B) — FULLY DECODED (round 8bv),
         * implemented: [this+0] = [this+80] = &rt; [this+12] = -1;
         * the float consts $f0 = 0.0 (@0x5CD3B0) / $f1 = 1.875
         * (@0x5CD3B4) → [this+96] = [this+104] = 0.0, [this+100] =
         * [this+108] = 1.875; zeroes +8, +16..+72, +84, +88. The
         * vendor leaves +4/+76/+92 UNINITIALIZED (a latent bug masked
         * by the allocator) — the skeleton ZEROES them (the defensive
         * deviation, documented). */
    void initParagraph(QPainter* p, CTextParagraph* par);
        /* vendor @0x4fb218 (76 B) — decoded (round 8bv): propagates
         * [par+96] DOWN the [par+84] child chain (each child's +96 =
         * the parent's; [par+100] = 0) then TAILS gotoParagraph(p,
         * par) (@0x4fb254 — the -19728(gp) slot). STUB (the child
         * +96/+84 fields are opaque + gotoParagraph pending). */
    void updateLayout(QPainter* p, int width);
        /* vendor — SKELETON stub. doLayout calls it (p, **-1** — the
         * `li a2,-1` delay slot @0x50065c) — the +100 height write
         * happens in here or initParagraph (the heightForWidth return
         * field) — PENDING the formatter round. */

    /* ---- the small predicates (round 8bw — FULLY DECODED) ---- */
    bool pastEndOfLine() const;
        /* vendor @0x4efdf0 (16 B, const): return [this+12] < [this+16]
         * (the m_x12 position vs the m_x16 end-of-line threshold). */
    bool atEnd() const;
        /* vendor @0x4efdb8 (28 B, const): return [rt+68]-2 < [this+16]
         * = (m_rt0->m_rich60.m_len8 - 2 < m_x16) — the rich-string
         * LENGTH (CTextRichString+8, 8bw) minus 2 vs the threshold. */
    bool pastEnd() const;
        /* vendor @0x4efdd4 (28 B, const): return [rt+68]-1 < [this+16]
         * = (m_rt0->m_rich60.m_len8 - 1 < m_x16). */

private:
    /* The vendor's formatter state — the ctor @0x4efd24 writes +0..
     * +108 (sizeof 112; doLayout's 160-B stack frame @0x5005a4 fits
     * it). The semantics are MOSTLY OPAQUE (the layout engine decodes
     * pending) — modeled by offset; the gaps (+4/+76/+92, which the
     * vendor's ctor leaves uninitialized) are folded into the pad
     * arrays and ZEROED (the defensive deviation). */
    CRichText* m_rt0;        /* +0  — the CRichText& (stored at +0 AND +80) */
    char       m_pad4[8];    /* +4..+11 — the +4 gap + the +8 zero */
    int        m_x12;        /* +12 — = -1 (the ctor); pastEndOfLine reads it */
    int        m_x16;        /* +16 — the END-OF-LINE threshold (named 8bw:
                             * gotoLineStart sets it from +8; all three
                             * predicates compare against it) */
    char       m_op20[60];   /* +20..+79 — the +20..+72 zeroes + the +76
                             * gap (+20/+32/+36/+40/+44/+48/+56/+60 are the
                             * layout state gotoLineStart/lineGeometry read
                             * + write — the typed model pending) */
    CRichText* m_rt80;       /* +80 — the CRichText& (the second store) */
    char       m_pad84[12];  /* +84..+95 — the +84/+88 zeroes + the +92 gap */
    float      m_f96;        /* +96  — 0.0  */
    float      m_f100;       /* +100 — 1.875 */
    float      m_f104;       /* +104 — 0.0  */
    float      m_f108;       /* +108 — 1.875 */
};

/* The rich text — the parser + the document root (a CTextParagraph).
 * Full class = the cluster rounds. */
class CRichText : public CTextParagraph
{
public:
    CRichText(const QString& source, const QFont& font,
              const QString& context, int margin,
              const QMimeSourceFactory* factory, const QStyleSheet* ss);
        /* vendor @0x5174e8 (1444 B) — FULLY DECODED (round 8bf),
         * implemented at call-flow level (the cpp documents the
         * sequence: the new(32) collection + the (QFont,QColor())
         * char format + the new(4) QStyleSheetItem(NULL, "") + the
         * 4-arg base ctor + the item setters (DisplayBlock, the font
         * properties, setLogicalFontSize(3), setMargin(MarginAll,
         * margin)) + the +128 context + the +136/+140 ss/factory
         * (zeroed after init) + the +148 flag + CRichText::init.
         * The dead teardown region @0x51790c-0x517a8c (~CTextParagraph
         * + collection delete + dtors — unreachable in the ctor) is
         * NOT reproduced. The 9-arg ctor @0x515188 (772 B — the
         * copy-variant with the 5-arg base ctor + the QMap) has NO
         * callers (dead — documented not reproduced). */
    ~CRichText();
        /* vendor @0x5031f4 (396 B) — the real teardown: pending. The
         * setText caller deletes [rt+4] separately (not owned here).
         * NON-virtual (round 8bn: CTextParagraph is not polymorphic
         * — no _ZTV9CRichText; setText calls ~CRichText D1 directly). */

    void init(const QString& source, int& state);
        /* vendor @0x5148ec (2204 B) — the parser init — FULLY DECODED
         * (round 8bh), call-flow-level implementation (the parse family
         * are the documented stubs below). */

    /* ---- the parser family (skeleton stubs — the cluster rounds) ---- */
    static char space_;
        /* the vendor's CRichText::space_ — the static char @0x647ec0
         * (.bss); init zeroes it (@0x5149cc) */

    void parse(CTextParagraph* par, const QStyleSheetItem* item,
               CTextParagraph* par2, const CTextCharFormat& fmt,
               const QString& source, int& state,
               QStyleSheetItem::WhiteSpaceMode wsm);
        /* vendor @0x5108dc (16040 B) — the parser body. NO sret (a0 =
         * this @0x514a14 — void return; the result is unused at the
         * call site) — 7 declared args: this/par/item/par2 in
         * a0-a3, fmt/source/state/wsm on the stack ([sp+16..28] — the
         * fmt slot carries the ADDRESS @0x5149fc (the by-value
         * mangling quirk family — the reference declaration matches
         * the data flow)). The call @0x4a1c: parse(this, this,
         * m_item76, 0, fmt, source, state, WhiteSpaceNormal=0). */
    QString parseOpenTag(const QString& source, int& pos,
                         QMap<QString, QString>& attrs, bool& b);
        /* vendor @0x50757c (5168 B) — RETURNS QString (the hidden
         * sret a0 @0x514bc0 = init's local @sp+48; this = a1; source
         * = a2; pos = a3 — read + written back @0x5075e4; attrs =
         * [sp+136] (the QMap detach inlined @0x507990); b = [sp+140]
         * — *b = 0 at entry @0x5075e8). Decoded so far: hasPrefix
         * (pos+1, '!') then hasPrefix#2 (pos+2, "--") — the "<!"/
         * "<!--" comment/declaration detection (@0x5075bc-0x507640,
         * "--" @0x5d085c). The rest = the cluster round. */
    QString parseCloseTag(const QString& source, int& pos);
        /* vendor @0x4f8e3c (292 B) — RETURNS QString (the hidden sret
         * a0 @0x514d24 = init's local @sp+52; this = a1 (the delay-
         * slot pre-set @0x514b08); source = a2; pos = a3) — FULLY
         * DECODED (round 8bk), implemented. */

    int eatCloseTag(const QString& source, int& pos,
                    const QString& name);
        /* vendor @0x4f8f60 (980 B) — CRichText::eatCloseTag(QString
         * const&, int&, QString const&) — FULLY DECODED (round 8bq),
         * call-flow-level: parseCloseTag + the m_flag124 state
         * machine + the two "QText Warning: Document not valid"
         * reports via QStyleSheet::error (vtable slot 17 — the
         * libqte reloc @0x52d9d4) + returns the match flag. LIVE —
         * called from parse() @0x5124d0/0x512d58/0x512fb4 (the GOT
         * slot -25312(gp)); the caller tests the return (beqz v0 →
         * the mismatch/skip path @0x513d4c). */

    QString parseWord(const QString& source, int& pos, bool b1, bool b2);
        /* vendor @0x4f87dc (1632 B) — RETURNS QString (the hidden
         * sret: parseCloseTag passes ITS OWN sret straight through
         * @0x4f8e8c — a0 = sret, a1 = this, a2 = source, a3 = pos,
         * [sp+16]/[sp+20] = the two bools; the prologue saves s3 = a0
         * (sret), s5 = a1 (this), s1 = a2 (source), s4/s6 = the
         * bools @0x4f8828/0x4f882c). The word/tag-name parser —
         * STUB (the cluster round). */

    QChar parseHTMLSpecialChar(const QString& source, int& pos);
        /* vendor @0x4f6334 (1952 B) — RETURNS **QChar** (NOT QString!)
         * via the hidden sret (a0 = the caller's 2-byte buffer) —
         * PROVEN round 8bu: BOTH callers feed the sret buffer straight
         * to QString::operator+=(QChar) (parseWord @0x4f8ae8 a1=s2 =
         * the sret @0x4f8ac4 `addiu s2,sp,26`; parsePlainText
         * @0x4f85cc a1=s1 = the sret @0x4f85a8) — so the decoded
         * entity is ONE QChar (QChar is non-trivial — the user-defined
         * copy ctor → the sret/invisible-ref ABI). The HTML entity
         * parser (&name; / &#NNN;): builds an internal
         * QMap<QCString,QChar> entity table (the QGArray +
         * QMapPrivate<QString,QChar>::copy + strcmp + QCString::toInt
         * for the numeric form) + isSpace/strlen/mid. The full body
         * decode is PENDING (the container tangle is deep — round 8bu
         * investigation). STUB. */
    QString parsePlainText(const QString& source, int& pos,
                           QStyleSheetItem::WhiteSpaceMode wsm, bool b);
        /* vendor @0x4f82a4 (1336 B) — RETURNS **QString** via the
         * hidden sret — PROVEN round 8bu: the sret is init'd to a NULL
         * QString (@0x4f8308 `sw v1,0(s3)` = shared_null.d) then the
         * chars append. The plain-text parser: loops source[pos..],
         * stops at '<' (@0x4f834c), handles NBSP (160, @0x4f8390),
         * isSpace, the WhiteSpaceMode (s5=[sp+96]) + bool (s4=
         * [sp+100]) cases, dispatches '&' (38, @0x4f8510) to
         * parseHTMLSpecialChar, uses isBreakable (@0x4f8364 — round
         * 8br), appends via operator+=(QChar/char), writes m_flag124
         * (@0x4f8598). The WhiteSpaceMode branches make the full
         * decode PENDING. STUB. */

    void doLayout(QPainter* p, int width);
        /* vendor @0x500598 (256 B) — CRichText::doLayout(QPainter*,
         * int) — FULLY DECODED (round 8bl), call-flow-level: the
         * formatter local + invalidateLayout + flow()->initialize
         * (width) + fmt.initParagraph(p, this) + fmt.updateLayout
         * (p, **-1**) — the formatter = stubs. */

    /* ---- the parser primitives (round 8bg — FULLY DECODED) ---- */
    bool eat(const QString& source, int& pos, QChar c);
        /* vendor @0x4ef58c (124 B) */
    bool lookAhead(const QString& source, int& pos, QChar c);
        /* vendor @0x4ef608 (84 B) */
    bool hasPrefix(const QString& source, int pos, QChar c);
        /* vendor @0x4ef65c (96 B) */
    bool hasPrefix(const QString& source, int pos, const QString& s);
        /* vendor @0x4ef6bc (156 B) */
    bool eatSpace(const QString& source, int& pos, bool b);
        /* vendor @0x4f0c34 (344 B) */
};

#endif /* CRICHTEXT_H */