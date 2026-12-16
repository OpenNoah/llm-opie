#ifndef CTEXTEDIT_H
#define CTEXTEDIT_H

/* CTextEdit — dependency-class skeleton (round 8l): the rich-text
 * display area (VLInstructor's +244 member). The vendor compiles a
 * FULL class into VLE (the Qt rich-text-edit prototype lineage:
 * CRichText/CRichTextFormatter/CRichTextCharFormat + the '2timeout()'/
 * 'qt_resizetimer' machinery — init @0x4e5efc builds the engine).
 *
 * ROUND 8ap ARCHITECTURE CORRECTION — the §35a "vtable corruption"
 * was a PHANTOM (a slot-arithmetic slip): C1 @0x4e6564's raw word =
 * lw v0,-28064(gp) → slot 0x645940 → [slot] = 0x643978 =
 * _ZTV9CTextEdit — the vptr IS the correct vtable (0x643980 = _ZTV+8).
 * The full vtable (vptr 0x643980, app-side entries + the .rel.dyn
 * R_MIPS_REL32 relocations for the library slots):
 *   [0]/[1] ~CTextEdit D1/D0; [4]/[5]/[9] metaObject/className/
 *   initMetaObject — **Q_OBJECT**; [50] setGeometry(QRect) (weak
 *   libqte); [55] heightForWidth; [67] keyPressEvent; [69]/[70]
 *   focusIn/OutEvent; [75] resizeEvent; [77] showEvent; [88]
 *   paletteChange; [93]/[94] setWState/setWFlags (weak); [124]-
 *   [128] the viewport*Event overrides; [130] drawContentsOffset;
 *   **[135] the VIRTUAL setText(QString const&, QString const&)
 *   @0x4ed5dc (1164 B)**; [136] text(); [137] context(); [140]/[141]
 *   the _ZThn36_ thunks (the +36 secondary base — the nk2 MI family).
 *   Slot 34 = QWidget::setFocus (the procEnterLab call — relocation-
 *   resolved round 8ap).
 *
 *   Base = QScrollView (verified: C1 @0x4e6564 (156 B) calls
 *   QScrollView::QScrollView(QWidget*, char const*, uint) via the
 *   [0x6460C4] stub — the flags a3 = 0x800000 (lui a3,0x80) — + the
 *   vtable stores incl. the +36 = _ZTV+568 secondary — then
 *   CTextEdit::init() @0x4e5efc (1640 B): the new engine → [this+192]
 *   (0x4e6000), the QColorGroup ctors/copies + the QColor assigns,
 *   '<p></p>' @0x5cfeb0, the QTimer 'qt_resizetimer' @0x5cfeb8 +
 *   the connects '2timeout()'→'1doResize()' @0x5cfec8 +
 *   '1doAutoScroll()' @0x5cfed4.
 *
 *   The CRichText engine ([this+192], the round-8ap field decode):
 *   +8 QMimeSourceFactory* (mimeSourceFactory @0x4e5920 reads it —
 *   defaultFactory() fallback when 0), +12 the QString text
 *   (text() @0x4e5628 copies it), +20 the QString context (context()
 *   @0x4e55e0), +32 the QColorGroup (paper() @0x4e57d4 =
 *   .brush((ColorRole)9); paperColorGroup() @0x4e5304 returns +32
 *   itself), +68 the int format (setTextFormat @0x4e5374 stores it,
 *   then tails the virtual setText(&richText[+12], &richText[+20])).
 *   setText(QString const&) @0x4e52e0 = the TAIL of the virtual
 *   setText(text, QString::null) via [vptr+540] = slot 135.
 *   setMimeSourceFactory @0x4e540c = viewport(); [vp+8] = f; tail
 *   vp->update() — the [vp+8]-vs-+8 mismatch + the 0x4e5450 local
 *   twin ([vp+0] = a1) pending the init/createRichText round.
 *
 *   THE CLUSTER SCALE (the dedicated multi-round project): create-
 *   RichText @0x4e858c (4608 B), doSelection @0x4e97f8 (1852 B),
 *   updateLayout @0x4ea420 (828 B), clearSelection @0x4ea030 (852 B),
 *   selectAll @0x4ea794 (540 B), doAutoScroll @0x4e9f34 (252 B),
 *   heightForWidth @0x4e5988 (380 B), paletteChange @0x4e5494
 *   (136 B), focusInEvent @0x4e5398 (108 B), the two ~CTextEdit
 *   (1016/1036 B) + the CRichTextFormatter/CRichTextCharFormat
 *   engine. The skeleton stands until that round.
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