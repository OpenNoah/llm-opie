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
#include <qcolor.h>
#include <qstylesheet.h>   /* QStyleSheetItem — PUBLIC (include/qstylesheet.h:54) */
#include <qmime.h>
#include <qlist.h>         /* QList<T> : public QGList (qlist.h:46 — the
                            * PUBLIC ctor/dtor/clear re-exposing the
                            * protected QGList ones) */
#include <string.h>      /* memset — the skeleton zero-init */

class QMimeSourceFactory;
class QStyleSheet;
class QPainter;
class CRichText;

/* The char format — skeleton (full class = cluster round: the
 * (QFont,QColor) ctor 732 B, the copy ctor 520 B, the dtor 712 B,
 * createKey 892 B, makeTextFormat 4968 B). Only the ctor/dtor are
 * needed by the decoded callers; the complete type serves the
 * QDict<CTextCharFormat> instantiation (deleteItem deletes items —
 * the vendor instantiates it @0x4edc1c, 56 B). */
class CTextCharFormat
{
public:
    CTextCharFormat(const QFont& f, const QColor& c);
        /* vendor @0x4f9f38 (732 B) — SKELETON stub. */
    ~CTextCharFormat();
        /* vendor @0x4f9708 (712 B) — SKELETON stub. */
    CTextCharFormat(const CTextCharFormat& other);
        /* vendor @0x4fa4f0 (520 B) — SKELETON stub (the 9-arg CRichText
         * ctor uses it — that ctor is dead (no callers) but the copy
         * ctor stays for the QDict surface). */
};

/* The format collection — skeleton (full class = cluster round:
 * ctor 96 B, registerFormat 560 B, unregisterFormat 320 B). The
 * vendor news 32 B (@0x517530 — sizeof(CTextFormatCollection) = 32;
 * the skeleton pads to match). */
class CTextFormatCollection
{
public:
    CTextFormatCollection() {}   /* vendor @0x4f196c (96 B) — stub */
    char m_opaque[32];           /* the vendor's 32-B span */
};

/* The custom item — skeleton (full class = cluster round: the
 * registerFloatingItem @0x4f0b8c / drawFloatingItems @0x4f01bc /
 * CTextFlow list machinery reference it). Only the TYPE is needed
 * here — the CTextFlow +16/+48 QList members' parameter. */
class CTextCustomItem
{
};

/* The text flow — the layout container (full class = cluster round:
 * the remaining methods — adjustFlow/adjustLM-RMargin/
 * drawFloatingItems/registerFloatingItem). The +16/+48 members are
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
    int  m_width0;   /* +0  — the width (initialize's arg) */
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
    CTextParagraph()
    {
        m_dict4 = 0;
        memset(m_opaque8, 0, sizeof(m_opaque8));
        m_item76 = 0;
        memset(m_opaque84, 0, sizeof(m_opaque84));
        m_height100 = 0;
        memset(m_opaque104, 0, sizeof(m_opaque104));
        m_flow120 = 0;
        m_flag124 = 0;
        memset(m_pad125, 0, sizeof(m_pad125));
        m_item132 = 0;
        m_ss136 = 0;
        m_factory140 = 0;
        m_rootItem144 = 0;
        m_flag148 = 0;
        memset(m_pad149, 0, sizeof(m_pad149));
        m_exit152 = 0;
    }
    CTextParagraph(CTextParagraph* parent, CTextFormatCollection* coll,
                   const CTextCharFormat& fmt, const QStyleSheetItem* item);
        /* vendor @0x50a918 (1004 B) — the 4-arg base ctor called by
         * the CRichText 6-arg ctor @0x5175e8 (parent = 0). It stores
         * the item at +76 (PROVEN by the derived's +76→+132 copy).
         * SKELETON: stores the item only — APPROXIMATE. */
    CTextParagraph(CTextParagraph* parent, CTextFormatCollection* coll,
                   const CTextCharFormat& fmt, const QStyleSheetItem* item,
                   const QMap<QString, QString>& attr);
        /* vendor @0x50b370 (640 B) — the 5-arg base ctor (+ the QMap
         * attribute map — the +80 member) used by the dead 9-arg
         * CRichText ctor. SKELETON stub. */
    /* VIRTUAL (round 8ba): the vendor's member offsets (+4 dict,
     * +80 map, +120 flow) prove a vptr at +0 — the skeleton's
     * virtual destructor materializes it (sizeof → 156). */
    virtual ~CTextParagraph() {}   /* the vendor's real dtors (944 B x2): pending */

    void invalidateLayout();
        /* vendor @0x4ef954 (104 B) — cluster-dependent stub. */
    CTextFlow* flow() const { return m_flow120; }
        /* vendor @0x4efc44 (12 B): return [this+120]. */

    QDict<CTextCharFormat>* m_dict4;   /* +4 */
    char m_opaque8[68];                /* +8..+75 — the +8 LEG: the
                                        * CTextCharFormat member (the
                                        * 4-arg base ctor's fmt copy —
                                        * PROVEN: init @0x5149f4/0x514db0
                                        * copies a CTextCharFormat from
                                        * this+8; the skeleton's type is
                                        * empty so the region stays
                                        * opaque — init reaches it via
                                        * the documented reinterpret) */
    QStyleSheetItem* m_item76;         /* +76 — the base's item */
    QMap<QString, QString> m_attr80;   /* +80 — the style-attribute map */
    char m_opaque84[16];               /* +84..+99 */
    int m_height100;                   /* +100 — the HEIGHT field:
                                        * doLayout writes it;
                                        * heightForWidth returns it
                                        * ([sp+144] = rt+100 @0x4e5a80) */
    char m_opaque104[16];              /* +104..+119 */
    CTextFlow* m_flow120;              /* +120 — init: new CTextFlow
                                        * (new(80)) when 0 @0x514e0c */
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
        /* vendor @0x4efd24 (132 B) — SKELETON stub. */
    void initParagraph(QPainter* p, CTextParagraph* par);
        /* vendor @0x4fb218 (76 B) — SKELETON stub. */
    void updateLayout(QPainter* p, int width);
        /* vendor — SKELETON stub. doLayout calls it (p, **-1** — the
         * `li a2,-1` delay slot @0x50065c) — the +100 height write
         * happens in here or initParagraph (the heightForWidth return
         * field) — PENDING the formatter round. */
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
         * Virtual (the base's vptr@0 — see CTextParagraph). */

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

    QString parseWord(const QString& source, int& pos, bool b1, bool b2);
        /* vendor @0x4f87dc (1632 B) — RETURNS QString (the hidden
         * sret: parseCloseTag passes ITS OWN sret straight through
         * @0x4f8e8c — a0 = sret, a1 = this, a2 = source, a3 = pos,
         * [sp+16]/[sp+20] = the two bools; the prologue saves s3 = a0
         * (sret), s5 = a1 (this), s1 = a2 (source), s4/s6 = the
         * bools @0x4f8828/0x4f882c). The word/tag-name parser —
         * STUB (the cluster round). */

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