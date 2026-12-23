#ifndef NK2TABBAR_H
#define NK2TABBAR_H

/* NK2TabBar + NK2TabItem — the vendor's lab tab-bar widget classes
 * (VLInstructor's +304 member; initTabBar appends the rubric names).
 * The vendor compiles the full classes into VLE. Round 8k: the map
 * below; round 8aj: the small-method cluster + the NK2TabItem core.
 *
 *   NK2TabBar — base QWidget (verified via the C1's first call:
 *   the [0x644FB8] stub = _ZN7QWidgetC2EPS_PKcj). The vendor fields
 *   (all after the QWidget base): +156 the QMap<long,NK2TabItem*>
 *   (the operator[] stub _ZN4QMapIlP10NK2TabItemEixERKl), +168 the
 *   rightKeyPress gate int (semantics pending the reNew/C1 round),
 *   +192 the carousel edge int (left: -- when cur == edge; right: ++
 *   on the special path), +208 the insert counter (= count()), +240
 *   the current item. The vtable _ZTV9NK2TabBar @0x63eb70 (452 B —
 *   the size quirk documented not reproduced).
 *
 *   C1(bool, bool, QWidget*, char const*) @0x459020 (2384 B): the
 *       QWidget(parent, name, 0) base + the full tab-bar UI build
 *       (initUI @0x458a34, 1516 B) — PENDING.
 *   appendItem(QString&) @0x45c1b0 (672 B) — round 8aj IMPLEMENTED
 *       (the int-arg artifact documented in the .cpp).
 *   insertItem(NK2TabItem*) @0x4589dc (88 B) — round 8aj.
 *   setCurrentItem(int) @0x4588fc (196 B) — round 8aj (the tail =
 *       the selected(int) signal via [0x645e20]).
 *   count() @0x4588b8 (12 B) — `lw v0,208(a0)` = the counter.
 *   reNew() @0x45b3ac (2656 B) — PENDING [skeleton].
 *   keyPressEvent @0x4588c4 (28 B) / focusInEvent @0x4588e0 (28 B) —
 *       PURE QWidget base tails (runtime-probed: [0x646fc0] =
 *       QWidget::keyPressEvent, [0x646c3c] = QWidget::focusInEvent).
 *   leftbtnClicked @0x45c194 (28 B) — tail leftKeyPress ([0x644f04]
 *       = 0x45c020 direct). rightbtnClicked @0x45c004 (28 B) — tail
 *       rightKeyPress ([0x645b34] = 0x45be68; the old "setOpen
 *       artifact" was an off-by-8 slot address).
 *   leftKeyPress @0x45c020 (372 B) / rightKeyPress @0x45be68
 *       (412 B) — round 8aj IMPLEMENTED (the carousel logic).
 *   selectionChanged(int) @0x4589c0 (28 B) — tail setCurrentItem.
 *   D1 @0x45a2c0 (1460 B) / D0 @0x45a874 (1436 B) — PENDING.
 *
 *   NK2TabItem — the item class (QWidget + the 48-B priv):
 *   C1(QString const&, int, QString const&, QString const&, QWidget*,
 *   char const*, unsigned) @0x45e64c (296 B) — round 8aj. init_param
 *   @0x45e2cc (400 B), setPixmap @0x45e100 (460 B), setPixmapData
 *   @0x45dff4 (112 B), setActive @0x45dfd4 (32 B), mousePress
 *   @0x45dfb0, mouseRelease @0x45df40 — round 8aj. clicked(int)
 *   @0x5b2ea4 (36 B) = the SIGNAL (activate_signal "clicked(int)"
 *   @0x5d35c0). D1 @0x45e8e4 (376 B) — PENDING.
 *   NK2TabButton — the third class (drawButton @0x45d180, C1
 *   @0x45d27c, D1 @0x45ddb8) — its own round. */

#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qmap.h>
#include <qpoint.h>
#include <qscrollview.h>
#include <qbutton.h>

/* ---- NK2TabButton — the tab-strip arrow button (QButton-derived) ---- */

class NK2TabButton : public QButton
{
public:
    NK2TabButton(const QString& normal, const QString& clickedName,
                 const QString& gray, QWidget* parent = 0,
                 const char* name = 0);
        /* vendor @0x45d27c (1116 B) — round 8al IMPLEMENTED */
    ~NK2TabButton();
        /* vendor D1 @0x45dbfc (408 B) — PENDING [skeleton stub] */

    void drawButton(QPainter*);
        /* vendor @0x45d180 (252 B) — round 8al IMPLEMENTED: the
         * three-state render (gray when disabled — unconditional;
         * clicked when isDown; normal otherwise; the bits-null
         * fallback to QButton::drawButton) */

private:
    QImage  m_imgNormal;   /* +172 — nk2LoadPixmap(normal) when the
                            * name is not a genuine null */
    QImage  m_imgClicked;  /* +176 — nk2LoadPixmap(clickedName) when
                            * not null */
    QImage  m_imgGray;     /* +180 — nk2LoadPixmap(gray) ALWAYS */
    QString m_str184;      /* +184 — the null QString (the shared_null
                            * ref++ @0x45d33c-0x45d360) — consumer
                            * pending (drawButton round?) */
};
    /* No Q_OBJECT in the vendor (no NK2TabButton::staticMetaObject —
     * the QButton meta-object serves; the clicked() signal is QButton's
     * — initUI's connects target it). The vendor's second vtable at
     * +36 = _ZTV12NK2TabButton+464 @0x45d2ec — the MI quirk (the
     * NK2TabBar/NK2TabItem family), not reproduced. */

#include "nk2tabitem.h"

/* ---- NK2TabBar ---- */

class NK2TabBar : public QWidget
{
    Q_OBJECT
public:
    NK2TabBar(bool, bool, QWidget* parent = 0, const char* name = 0);
        /* vendor @0x459020 (2384 B), identical: the QWidget(parent,
         * name, WResizeNoErase) base, the field stores, an explicit
         * m_map.clear() (inline, 0x459190..0x4593a4), initUI, the
         * point math, the reparents and the QScrollView("scroll")
         * build. The +36 vtable store is the QPaintDevice base of
         * QWidget. */
    ~NK2TabBar();
        /* vendor D1 @0x45a2c0 / D0 @0x45a874, identical */

    void appendItem(QString& text);
        /* vendor @0x45c1b0 (672 B) — round 8aj */
    void insertItem(NK2TabItem* item);
        /* vendor @0x4589dc (88 B) — round 8aj: m_map[count++] = item */
    void setCurrentItem(int item);
        /* vendor @0x4588fc (196 B) — round 8aj */
    int  count();
        /* vendor @0x4588b8 (12 B): `lw v0,208(a0)` — the counter —
         * **NON-const** (the mangling `_ZN9NK2TabBar5countEv` — no K —
         * round 8eR fix: the 8k `const` made ours `_ZNK...` — a
         * mangling mismatch, vendor-only) */

    /* uncalled in VLO, names ours */
    bool flag160() const;
    bool flag161() const;
    void setFlag160(bool);
    void setFlag161(bool);
    void setSpacing(int);
    void setVisibleCount(int);
    void showLast();

public slots:
    void reNew();
        /* vendor @0x45b3ac (2656 B) — round 8an IMPLEMENTED: the
         * edge setEnabled pair + the full disconnect walk + the
         * edge192-window reconnect/addChild(item, x*64, 0) walk +
         * the right-button reparent(m_pt232) + update tail */
    void leftbtnClicked();
        /* vendor @0x45c194 — tail leftKeyPress */
    void rightbtnClicked();
        /* vendor @0x45c004 — tail rightKeyPress */
    void initUI();
        /* vendor @0x458a34 (1516 B) — round 8ak IMPLEMENTED: the two
         * NK2TabButton arrows + the clicked()→left/rightbtnClicked
         * connects */
    void selectionChanged(int);
        /* vendor @0x4589c0 (28 B) — tail setCurrentItem */

signals:
    void isSelected(NK2TabItem*);   /* vendor signal (moc table; no emitter in VLE) */
    void selected(int);
        /* vendor @0x5b2774 (36 B) — initUI connects it to
         * VLInstructor::procSelectTab(int) ("2selected(int)"
         * @0x5cfddc → "1procSelectTab(int)" @0x5cfdec) */

public:
    void leftKeyPress();
        /* vendor @0x45c020 (372 B) — round 8aj */
    void rightKeyPress();
        /* vendor @0x45be68 (412 B) — round 8aj */

protected:
    void keyPressEvent(QKeyEvent*);
        /* vendor @0x4588c4 — the pure QWidget base tail (probe) */
    void focusInEvent(QFocusEvent*);
        /* vendor @0x4588e0 — the pure QWidget base tail (probe) */

private:
    QMap<long, NK2TabItem*> m_map;   /* the vendor +156 */
    bool m_b160;      /* +160 = 1 (C1 init) */
    bool m_b161;      /* +161 = 1 (C1 init) */
    bool m_b162;      /* +162 = C1 arg 2 — the left-button reparent
                       * guard (0x4593e4) */
    bool m_b163;      /* +163 = C1 arg 3: true = horizontal scroll
                       * view (259 x 29), false = vertical (65 x 259) */
    int  m_x164;      /* +164 = 1 — the width-math factor */
    int  m_gate168;   /* +168 = 4 — the rightKeyPress gate + the
                       * width-math multiplier (semantics pending the
                       * reNew round) */
    QString m_x172;   /* +172 — the null QString (the shared_null
                       * ref++ @0x459110-0x459174) — consumer pending */
    int  m_x176;      /* +176 = 0: +224.x = m_x176 + 30 + m_x164 */
    int  m_x180;      /* +180 = 0: +224.y */
    int  m_btnW184;   /* +184 = 63 — the tab/button width */
    int  m_btnH188;   /* +188 = 25 — the tab/button height */
    int  m_edge192;   /* +192 = 0 — the carousel edge */
    NK2TabButton* m_right196;  /* +196 — initUI */
    NK2TabButton* m_left200;   /* +200 — initUI */
    QScrollView*  m_scroll204; /* +204 — the "scroll" container (C1) */
    int  m_count208;  /* +208 — the insert counter (= count()) */
    NK2TabItem* m_x212;
        /* +212 = 0 — the reNew save slot: the LAST processed item
         * (Phase 1: the pre-disconnect store @0x45b73c; Phase 4: the
         * post-connect store @0x45bb30 — addChild reads it back
         * @0x45bb4c). Consumer pending. */
    QPoint m_pt216;   /* +216 = (-1, 0) — the left-button position */
    QPoint m_pt224;   /* +224 = (31, 0) — the scroll-view position */
    QPoint m_pt232;   /* +232 = (291, 0) on both ctor paths: where
                       * reNew puts the right button */
    int  m_cur240;    /* +240 = 0 — the current item */
};

#endif /* NK2TABBAR_H */