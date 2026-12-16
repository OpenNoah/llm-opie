#ifndef CRICHTEXT_H
#define CRICHTEXT_H

/* CRichText cluster — SKELETON (round 8ba).
 *
 * The vendor's rich-text engine (a Qt-3-era rich-text-edit prototype
 * lineage compiled into VLE). The FULL method map (dynsym):
 *   CRichText: parse @0x5108dc (16040), parseOpenTag @0x50757c (5168),
 *     parseHTMLSpecialChar @0x4f6334 (1952), parseWord @0x4f87dc
 *     (1632), parsePlainText @0x4f82a4 (1336), init(QString,int&)
 *     @0x5148ec (2204), 9-arg ctor @0x515188 (772), 6-arg ctor
 *     @0x5174e8 (1444), ~CRichText @0x5031f4 (396), append @0x514784
 *     (360), eatCloseTag @0x4f8f60 (980), eatSpace @0x4f0c34 (344),
 *     eat @0x4ef58c (124), lookAhead @0x4ef608 (84), hasPrefix
 *     @0x4ef65c (96)/@0x4ef6bc (156), doLayout @0x500598 (256),
 *     draw @0x50e2d0 (584), space_ (.bss char @0x647ec0)
 *   CTextParagraph: ctors @0x50ad04 (1004)/@0x50b370 (640), dtors
 *     @0x502a94/@0x502e44 (944 each), init @0x50a2ac (1644),
 *     listStyle @0x50b8e4 (1852), numberOfSubParagraph @0x50b5f0
 *     (756), invalidateLayout @0x4ef954 (104), flow @0x4efc44 (12),
 *     alignment/top/bottom/totalMargin/labelMargin (WEAK),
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
 *     (76), update @0x5015f0 (256), pastEnd @0x4efdd4 (28)
 *   CRichTextIterator: goTo @0x50227c (960); CTextTable:
 *     verticalBreak @0x4f09f8 (404); QDict<CTextCharFormat>:
 *     count/deleteItem/clear/~QDict @0x4edc10-0x4edddc (template
 *     instantiations); QList<CRichTextIterator::Item> family.
 *
 * This skeleton models ONLY the offsets PROVEN by the decoded callers
 * (CTextEdit::setText @0x4ed5dc, createRichText @0x4e858c,
 * CTextParagraph::flow @0x4efc44 = [this+120]). The bodies are
 * documented stubs — the full classes are the cluster rounds.
 *
 * Inheritance: CRichText derives from CTextParagraph (PROVEN: setText
 * passes richText() — a CRichText* — to CTextParagraph::invalidateLayout
 * and CTextParagraph::flow; the [rt+4] QDict<CTextCharFormat>* teardown
 * in setText reads it through the same pointer). Member attribution
 * (base vs derived) is PENDING — the skeleton puts everything in the
 * base and sizes it so sizeof(CRichText) = 156 (the vendor's
 * new(156) @0x4e8694). */

#include <qstring.h>
#include <qmap.h>
#include <qdict.h>
#include <qfont.h>
#include <string.h>      /* memset — the skeleton zero-init */

class QMimeSourceFactory;
class QStyleSheet;

/* The char format — opaque in the skeleton (full class = cluster
 * round). Only needs to be complete for the QDict<CTextCharFormat>
 * template instantiation (deleteItem deletes items — the vendor
 * instantiates it @0x4edc1c, 56 B). */
class CTextCharFormat
{
public:
    ~CTextCharFormat() {}   /* the vendor's real destructor: pending */
};

/* The text flow — the layout container (full class = cluster round:
 * ctor 244 B / dtor 308 B; the +16/+48 sub-object constructions in
 * initialize() are pending identification). */
class CTextFlow
{
public:
    void initialize(int width);
        /* vendor @0x4efff8 (84 B): [this+0] = width, [this+4] = 0,
         * [this+8] = 0 (@0x4f001c-0x4f0024), then two gp-slot calls
         * constructing sub-objects at +16 (@0x4f0028) and +48
         * (@0x4f0038-0x4f0044, the tail) — pending. The skeleton
         * does the three proven stores only. */
    int  m_width0;   /* +0  — the width (initialize's arg) */
    int  m_x4;       /* +4  — 0 after initialize */
    int  m_x8;       /* +8  — 0 after initialize */
    char m_opaque[64]; /* +12.. — the rest: pending */
};

/* The paragraph — full class = cluster round (init 1644 B, the two
 * ctors 1004/640 B). The skeleton models the proven offsets:
 *   +4   the QDict<CTextCharFormat>* (setText's teardown deletes it
 *        explicitly AFTER ~CRichText — so neither destructor owns it)
 *   +80  the QMap<QString,QString> attribute map (createRichText
 *        copies it — the QShared ref++ on the QMapPrivate — and walks
 *        its QMapNode tree: left@+0/right@+4, key@+20, the QString
 *        data@+16; qmap.h:47-79 + the QShared count@0)
 *   +120 the CTextFlow* (flow() @0x4efc44 = `lw v0,120(a0); jr ra`)
 * sizeof padded so sizeof(CRichText) = 156 (the vendor's new(156)). */
class CTextParagraph
{
public:
    CTextParagraph()
    {
        m_dict4 = 0;
        memset(m_opaque8, 0, sizeof(m_opaque8));
        memset(m_opaque84, 0, sizeof(m_opaque84));
        m_flow120 = 0;
        memset(m_opaque124, 0, sizeof(m_opaque124));
    }
    /* VIRTUAL (round 8ba): the vendor's member offsets (+4 dict,
     * +80 map, +120 flow) prove a vptr at +0 — the skeleton's
     * virtual destructor materializes it (sizeof → 156). */
    virtual ~CTextParagraph() {}   /* the vendor's real dtors (944 B x2): pending */

    void invalidateLayout();
        /* vendor @0x4ef954 (104 B) — cluster-dependent stub. */
    CTextFlow* flow() const { return m_flow120; }
        /* vendor @0x4efc44 (12 B): return [this+120]. */

    QDict<CTextCharFormat>* m_dict4;   /* +4 */
    char m_opaque8[72];                /* +8..+79 */
    QMap<QString, QString> m_attr80;   /* +80 — the style-attribute map */
    char m_opaque84[36];               /* +84..+119 */
    CTextFlow* m_flow120;              /* +120 */
    char m_opaque124[32];              /* +124..+155 */
};                                   /* sizeof == 156 == the vendor's new(156) */

/* The rich text — the parser + the document root (a CTextParagraph).
 * Full class = the cluster rounds. */
class CRichText : public CTextParagraph
{
public:
    CRichText(const QString& source, const QFont& f1,
              const QString& context, int margin,
              const QMimeSourceFactory* factory, const QStyleSheet* ss);
        /* vendor @0x5174e8 (1444 B): the 6-arg ctor called from
         * createRichText @0x4e86bc with (eng+16 the source, the
         * viewport font, eng+20 the context, the s6 margin int,
         * mimeSourceFactory(), styleSheet()). The 9-arg ctor
         * @0x515188 (772 B) — (QMap<QString,QString> const&, QString
         * const&, int&, QStyleSheetItem const*, CTextCharFormat
         * const&, QString const&, int, QMimeSourceFactory const*,
         * QStyleSheet const*) — is presumably the one it tails.
         * SKELETON: zero-inits the base only. */
    ~CRichText();
        /* vendor @0x5031f4 (396 B) — the real teardown: pending. The
         * setText caller deletes [rt+4] separately (not owned here).
         * Virtual (the base's vptr@0 — see CTextParagraph). */
};

#endif /* CRICHTEXT_H */