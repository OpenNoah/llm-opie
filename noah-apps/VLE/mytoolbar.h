#ifndef MYTOOLBAR_H
#define MYTOOLBAR_H

/* MyToolBar — the NK2 framework's titlebar toolstrip: holds the custom
 * WindowDecorationInterface buttons as NK2SkinButton children and emits
 * widgetChildInserted/Removed so the host dialog can refresh its button
 * geometry (NK2Dialog::titleBarChild*).
 *
 * PARTIAL DECLARATION (round 3a, 2026-12-16): only the surface NK2Dialog
 * uses, so nk2dialog.cpp can be built and linked. The vendor's full class
 * lives statically in bin/VLE (+ siblings) — ~4.5 KB of code:
 *   MyToolBar::MyToolBar(QWidget*,char const*) @0x45f3c4 (156 B)
 *   init @0x45f088, childEvent @0x45f4fc (380 B),
 *   childButton(int) @0x45f92c (404 B), buttonChildNum() @0x45fac0 (380 B),
 *   setChildNo(QObject*,int) @0x45fc3c (764 B), setCanAddCustom(int) @0x45f080,
 *   widgetChild{Inserted,Removed,Show,Hide}(QWidget*) @0x5b3530-0x5b3d00
 *   (500 B each), Q_OBJECT metaobject @0x5b3160-0x5b3480, _ZTV @0x63ef40.
 * Signals observed as connect sources in NK2Dialog:
 *   "widgetChildInserted(QWidget *)", "widgetChildRemoved(QWidget *)".
 * The bodies here are DOCUMENTED STUBS (dead behind the integrity gate);
 * full reconstruction = a later round, at which point the stubs get real
 * bodies and the Q_OBJECT/signals move in. */

#include <qwidget.h>

class NK2SkinButton;

class MyToolBar : public QWidget
{
    /* round 8dY — **Q_OBJECT ADDED** (the vendor's MyToolBar has the
     * full meta machinery — _ZN9MyToolBar metaObject/className/
     * initMetaObject/staticMetaObject T symbols @the vendor binary —
     * the skeleton's header LACKED the macro (the "Q_OBJECT" grep
     * hits were COMMENTS) — moc: "No relevant classes found" — the
     * MOCGROUPS/include wiring (8dY stage 1) was necessary but NOT
     * sufficient. **VTABLE-SAFE**: Qt 2.3.10's Q_OBJECT (qobjectdefs.
     * h:79-92) adds NO virtual functions (metaObject() INLINE +
     * className/staticMetaObject/initMetaObject NON-virtual + the
     * metaObj static + QT_TR_FUNCTION) — the vtable layout is
     * UNCHANGED. The remaining MyToolBar vendor-only symbols
     * (childEvent/init/widgetChildHide/Show/Inserted/Removed — the
     * stage-2 reconstruction) = FUTURE rounds. */
    Q_OBJECT
public:
    MyToolBar(QWidget *parent = 0, const char *name = 0);
    ~MyToolBar();

    NK2SkinButton *childButton(int no);
    int  buttonChildNum();
    void setCanAddCustom(int);
    void setChildNo(QObject *child, int no);
};

#endif /* MYTOOLBAR_H */