#ifndef MYTOOLBAR_H
#define MYTOOLBAR_H

/* MyToolBar — the NK2 framework's titlebar toolstrip: holds the custom
 * WindowDecorationInterface buttons as NK2SkinButton children and emits
 * widgetChildInserted/Removed so the host dialog can refresh its button
 * geometry (NK2Dialog::titleBarChild*).
 *
 * ROUND 8eC (§38dm, 2026-12-17) — RECONSTRUCTED (the +36 secondary-vptr
 * mystery that blocked it is SOLVED — Qt 2.3.10 `QWidget : QObject,
 * QPaintDevice`; see notes/16-vle.md §38dl/§38dm). The vendor class
 * (bin/VLE @0x45f080-0x45ff38 + the moc bodies @0x5b3xxx):
 *   MyToolBar(QWidget*,char const*) @0x45f3c4 (156 B) — QWidget(parent,name,0)
 *       + the two vptrs + init()
 *   init @0x45f088 — m_flag153=0, m_canAddCustom=0, m_childList=new QObjectList
 *   childEvent @0x45f4fc (380 B) — the ChildInserted(70)/ChildRemoved(71)
 *       filter → widgetChildInserted/Removed (IMPLEMENTED)
 *   childButton(int) @0x45f92c (404 B) / buttonChildNum() @0x45fac0 (380 B)
 *       — the nth / count of the NK2SkinButton children (IMPLEMENTED)
 *   setCanAddCustom(int) @0x45f080 (8 B) — m_canAddCustom=i (IMPLEMENTED)
 *   setChildNo(QObject*,int) @0x45fc3c (764 B) — IMPLEMENTED (round 8eM,
 *       §38dw — the removeChild/insertChild rebuild + the QGListIterator
 *       local-subclass access + the autoDelete guard + the no<0 clamp +
 *       the corner/return-index semantics; the temp list leaks only on
 *       the autoDelete path)
 *   widgetChild{Inserted,Removed,Show,Hide}(QWidget*) — the signals (8dZ)
 * The bodies below are the real decodes (dead behind the integrity gate).
 *
 * Historical (round 3a, 2026-12-16): partial surface-only declaration. */

#include <qwidget.h>
#include <qobjectlist.h>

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
    int  setChildNo(QObject *child, int no);   /* vendor returns int (-1 err / count) */
    QObject *newChild();                       /* uncalled; name ours */
    void saveChildren();                       /* uncalled; name ours */

protected:
    /* round 8eC — the vendor's childEvent override (@0x45f4fc, 380 B):
     * filters the ChildInserted(70)/ChildRemoved(71) events for NK2SkinButton
     * children and emits the widgetChild* signals. The vendor's first action
     * is the base QObject::childEvent via global GOT entry 0x64686c (once misread
     * as a permanently-zero §9c slot; corrected 2026-12-18) — reproduced. */
    virtual void childEvent(QChildEvent *e);

private:
    /* round 8eC — init (@0x45f088): m_flag153 = 0; m_canAddCustom = 0;
     * m_childList = new QObjectList (the vendor: new(32) + QGList::QGList()
     * + the _ZTV11QObjectList vptr @0x63c890). The ctor calls it. */
    void init();

    char         m_flag153;      /* +153 vendor; init = 0; semantics TBD */
    int          m_canAddCustom; /* +156 vendor; setCanAddCustom */
    QObjectList *m_childList;    /* +160 vendor; init = new; dtor = delete */

signals:
    void widgetChildInserted(QWidget*);
    void widgetChildRemoved(QWidget*);
    void widgetChildShow(QWidget*);
    void widgetChildHide(QWidget*);

    /* round 8dZ — **THE FOUR SIGNALS** (the vendor's moc-generated
     * bodies: widgetChildRemoved @0x5b3530 / widgetChildInserted
     * @0x5b3724 / widgetChildHide @0x5b3918 / widgetChildShow
     * @0x5b3b0c — 500 B each (0x1f4 — IDENTICAL sizes = the moc
     * signal-emission pattern: QObject::receivers("widgetChildX
     * (QWidget*)") + the connection walk + the slot calls — the
     * mtwcr.txt dump: receivers(str@5d35fc) + the [this+4]&0x10
     * guard + the 5b3590 exit). The declaration order here (Hide/
     * Show/Inserted/Removed) — the machine's address order
     * (Removed/Inserted/Hide/Show) — the meta-object signal-table
     * order UNVERIFIED (the connect is string-based — the behavior
     * identical either way — documented). The signals are NON-
     * virtual (moc-generated T functions — no vtable impact). */
};

/* Layout constants defined in mytoolbar.cpp (vendor .rodata
 * 0x5CD0B0..0x5CD0D3, the tail of this TU). The six named ones are in
 * the vendor's dynsym; the three *_HEIGHT names are ours (nothing reads
 * them, so the vendor exports no name). Notes 16 §60. */
extern const int SYSTEM_BUTTON_WIDTH;    /* 32 */
extern const int SYSTEM_BUTTON_HEIGHT;   /* 19 */
extern const int USER_BUTTON_WIDTH;      /* 20 */
extern const int USER_BUTTON_HEIGHT;     /* 20 */
extern const int MENU_BUTTON_WIDTH;      /* 33 */
extern const int MENU_BUTTON_HEIGHT;     /* 20 */
extern const int TITLE_BUTTON_SPACE;     /* 1 */
extern const int YI_FONT_HEIGHT;         /* 15 */
extern const int YI_FONT_WIDTH;          /* 21 */

#endif /* MYTOOLBAR_H */