#ifndef NK2TABBAR_H
#define NK2TABBAR_H

/* NK2TabBar — dependency-class skeleton (round 8k): VLInstructor's
 * tab-bar widget (the +304 member; initTabBar appends the rubric's
 * item names to it). The vendor compiles a FULL class into VLE
 * (vtable @0x63eb70, 452 B — the size quirk documented not
 * reproduced):
 *
 *   C1(bool, bool, QWidget*, char const*) @0x459020 (2384 B):
 *       QWidget(parent, name, 0) via the [0x644FB8] stub
 *       (_ZN7QWidgetC2EPS_PKcj — verified) + the full tab-bar UI
 *       (initUI @0x458a34, 1516 B).
 *   appendItem(QString&) @0x45c1b0 (672 B) — initTabBar's target.
 *   insertItem(NK2TabItem*) @0x4589dc (88 B).
 *   setCurrentItem(int) @0x4588fc (196 B).
 *   count() @0x4588b8 (12 B).
 *   reNew() @0x45b3ac (2656 B).
 *   keyPressEvent @0x4588c4 (28 B) / focusInEvent @0x4588e0 (28 B).
 *   leftbtnClicked @0x45c194 (28 B) / rightbtnClicked @0x45c004
 *   (28 B) / leftKeyPress @0x45c020 (372 B) / rightKeyPress
 *   @0x45be68 (412 B) / selectionChanged(int) @0x4589c0 (28 B).
 *   D1 @0x45a2c0 (1460 B) / D0 @0x45a874 (1436 B).
 *   NK2TabItem — the item class (init_param(QString&, int,
 *   QWidget*) seen at 0x45e374) — its own round.
 *
 * The base = QWidget (verified via the C1's first call). Q_OBJECT +
 * the selected(int) signal + the left/right button slots added in
 * round 8l (initUI's connect/connectItem strings target them — the
 * meta-object must carry them for the runtime resolution). */

#include <qwidget.h>
#include <qstring.h>

class NK2TabItem;

class NK2TabBar : public QWidget
{
    Q_OBJECT
public:
    NK2TabBar(bool, bool, QWidget* parent = 0, const char* name = 0);
        /* vendor @0x459020 — QWidget base verified; UI build pending */
    ~NK2TabBar();
        /* vendor D1 @0x45a2c0 / D0 @0x45a874 — pending */

    void appendItem(QString& text);
        /* vendor @0x45c1b0 (672 B) — [skeleton stub] */
    void insertItem(NK2TabItem* item);
        /* vendor @0x4589dc (88 B) — [skeleton stub] */
    void setCurrentItem(int item);
        /* vendor @0x4588fc (196 B) — [skeleton stub] */
    int  count() const;
        /* vendor @0x4588b8 (12 B) — [skeleton stub: 0] */

public slots:
    void leftbtnClicked();
        /* vendor @0x45c194 (28 B) — the QAccel key-4114 target
         * (initUI's connectItem); [skeleton stub] */
    void rightbtnClicked();
        /* vendor @0x45c004 (28 B) — the QAccel key-4116 target;
         * [skeleton stub] */

signals:
    void selected(int);
        /* vendor signal — initUI connects it to
         * VLInstructor::procSelectTab(int) ("2selected(int)"
         * @0x5cfddc → "1procSelectTab(int)" @0x5cfdec) */
};

#endif /* NK2TABBAR_H */