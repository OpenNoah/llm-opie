#ifndef CTEXTEDIT_H
#define CTEXTEDIT_H

/* CTextEdit — dependency-class skeleton (round 8l): the rich-text
 * display area (VLInstructor's +244 member). The vendor compiles a
 * FULL class into VLE (the Qt-example-rich-text lineage, vendor-
 * extended):
 *
 *   Base = QScrollView (verified: C1 @0x4e6564 (156 B) calls
 *   QScrollView::QScrollView(QWidget*, char const*, uint) via the
 *   [0x6460C4] stub + the vtable stores incl. the +568 secondary —
 *   the nk2 MI pattern).
 *   sizeof = 196 (initUI's new(196) @0x4ddde0).
 *
 *   setText(QString const&) @0x4e52e0 (36 B).
 *   setTextFormat(Qt::TextFormat) @0x4e5374 (28 B) — initUI calls it
 *       with 1 (RichText).
 *   paperColorGroup() @0x4e5304 (12 B) — the vendor addition.
 *   focusInEvent @0x4e5398 (108 B) / focusOutEvent @0x4e5404 (8 B) /
 *   clipboardChanged @0x4e5390 (8 B) /
 *   setMimeSourceFactory @0x4e540c (68 B) /
 *   paletteChange @0x4e5494 (136 B) /
 *   viewportMouseMoveEvent @0x4e5358 (8 B) /
 *   viewportResizeEvent @0x4e533c (8 B).
 *
 * The CRichText cluster (CRichTextFormatter/CRichTextCharFormat/
 * converRichText @0x4e0ee8 4420 B — the vendor's rich-text engine)
 * is its own round. */

#include <qscrollview.h>
#include <qstring.h>
#include <qbrush.h>

class CTextEdit : public QScrollView
{
public:
    CTextEdit(QWidget* parent = 0, const char* name = 0);
        /* vendor @0x4e6564 — QScrollView base verified */
    ~CTextEdit();

    void setText(const QString& text);
        /* vendor @0x4e52e0 (36 B) — [skeleton stub] */
    void setTextFormat(int fmt);
        /* vendor @0x4e5374 (28 B) — Qt::TextFormat (1 = RichText);
         * the int form avoids the enum-availability question —
         * [skeleton stub] */
    void setPaper(const QBrush& b);
        /* vendor @0x4e5854 (204 B) — the paper/background brush —
         * [skeleton stub] */
    class QMimeSourceFactory* mimeSourceFactory() const;
        /* vendor @0x4e5920 (52 B) — [skeleton stub: 0] */
    void setMimeSourceFactory(class QMimeSourceFactory* f);
        /* vendor @0x4e540c (68 B) — [skeleton stub] */
};

#endif /* CTEXTEDIT_H */