/* MyToolBar — round 8eC (§38dm): the real decodes (the +36 secondary-vptr
 * mystery SOLVED — Qt 2.3.10 `QWidget : QObject, QPaintDevice`; the [+36]
 * vptr = the QPaintDevice sub-object, standard MI). Dead behind the
 * integrity gate. See notes/16-vle.md §38dl/§38dm + mytoolbar.h. */

#include "mytoolbar.h"
#include "nk2skinbutton.h"
#include <qevent.h>
#include <qobjectlist.h>
#include <string.h>

/* Vendor ctor @0x45f3c4: QWidget(parent, name, 0) + the two vptrs + init().
 * (The machine calls the 3-arg QWidget ctor with wFlags=0; the 2-arg form
 * defaults identically.) */
MyToolBar::MyToolBar(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    init();
}

/* Vendor dtor @0x45f134: delete the m_childList (+ the [this+160]=0 store)
 * then ~QWidget. (QObjectList::~QObjectList calls clear().) */
MyToolBar::~MyToolBar()
{
    delete m_childList;
    m_childList = 0;
}

/* init @0x45f088: m_flag153=0 (byte), m_canAddCustom=0 (int), and
 * m_childList = new QObjectList — the vendor: new(32) + QGList::QGList() +
 * the _ZTV11QObjectList vptr (@0x63c890). */
void MyToolBar::init()
{
    m_flag153 = 0;
    m_canAddCustom = 0;
    m_childList = new QObjectList;
}

/* setCanAddCustom @0x45f080 (8 B — the tail-store form): m_canAddCustom = i. */
void MyToolBar::setCanAddCustom(int i)
{
    m_canAddCustom = i;
}

/* childEvent @0x45f4fc (380 B): the vendor's first action is a call through
 * a PERMANENTLY-ZERO GOT slot (the §9c artifact — would trap if reached);
 * the (this, QChildEvent*) signature + position = the base QObject::childEvent
 * (a confirmed no-op in Qt 2.3) — reproduced. Then: for ChildInserted(70)/
 * ChildRemoved(71), if the event's child isWidgetType && parent==this &&
 * className=="NK2SkinButton", emit widgetChildInserted / widgetChildRemoved.
 * (The vendor reads the raw [child+4]&2 isWidget / [child+12] parentObj /
 * vtable[5] className; the skeleton uses the public isWidgetType()/parent()/
 * className() — equivalent.) */
void MyToolBar::childEvent(QChildEvent *e)
{
    if (!e)
        return;
    QObject::childEvent(e);   /* the vendor's zero-slot base call (no-op) */
    if (e->type() == QEvent::ChildInserted || e->type() == QEvent::ChildRemoved) {
        QObject *child = e->child();
        if (child && child->isWidgetType() && child->parent() == this
            && strcmp(child->className(), "NK2SkinButton") == 0) {
            if (e->type() == QEvent::ChildInserted)
                widgetChildInserted((QWidget *)child);
            else
                widgetChildRemoved((QWidget *)child);
        }
    }
}

/* The shared filter: the vendor's childButton/buttonChildNum walk
 * QObject::childObjects ([this+16] = children()) with a QGListIterator and
 * keep the entries that are isWidget && !ForceHide ([item+56]&8 =
 * WState_ForceHide = isHidden()) && className=="NK2SkinButton". The skeleton
 * uses the public children()/QObjectListIt + isWidgetType()/isHidden()/
 * className() — equivalent. (The vendor's childButton does NOT null-check
 * children(); the skeleton guards — the intended behaviour, §9c precedent.) */
NK2SkinButton *MyToolBar::childButton(int no)
{
    if (no < 0)
        return 0;
    const QObjectList *list = children();
    if (!list)
        return 0;
    QObjectListIt it(*list);
    QObject *item;
    int count = 0;
    while ((item = it.current())) {
        ++it;
        if (item->isWidgetType()
            && !((QWidget *)item)->isHidden()
            && strcmp(item->className(), "NK2SkinButton") == 0) {
            if (count == no)
                return (NK2SkinButton *)item;
            count++;
        }
    }
    return 0;
}

/* buttonChildNum @0x45fac0 (380 B): the same walk, counting the matches. */
int MyToolBar::buttonChildNum()
{
    const QObjectList *list = children();
    if (!list)
        return 0;
    QObjectListIt it(*list);
    QObject *item;
    int count = 0;
    while ((item = it.current())) {
        ++it;
        if (item->isWidgetType()
            && !((QWidget *)item)->isHidden()
            && strcmp(item->className(), "NK2SkinButton") == 0)
            count++;
    }
    return count;
}

/* setChildNo @0x45fc3c (764 B) — RECONSTRUCTED (round 8eM, §38dw): the
 * widget-child reordering — moves `child` to position `no` via a
 * removeChild/insertChild round-trip; returns the child's FINAL INDEX (or
 * -1). The 8eB blueprint's pending items, RESOLVED:
 *   - [children+4] = QCollection::del_item (QGList : QCollection —
 *     qglist.h:68 / qcollection.h:51-67) = the **autoDelete guard**:
 *     if (children()->autoDelete()) { qDebug("autoDelete is true, cannot
 *     setChildNo") (@0x5CD088); return -1; } — the round-trip needs a
 *     list that doesn't own/delete the items.
 *   - The QGListIterator access: its ctor + get()/operator++ are
 *     PROTECTED (qglist.h:212-238 — friend QGList only) — the vendor's
 *     source reached them via a LOCAL SUBCLASS (the trivial forwarders
 *     inline into setChildNo → the machine shows the direct
 *     QGListIterator::QGListIterator/operator++/~QGListIterator calls ✓).
 *     The iterator layout: list@0, curNode@4 (QLNode = {data@0, prev@4,
 *     next@8} — qglist.h:50-60 — the machine's [sp+28] cur read +
 *     [curNode+0] data load = the inlined get() `curNode ? curNode->data
 *     : 0` (qglist.h:251-254) ✓).
 *   - The `new QObjectList` machine shape: new(32) + QGList::QGList()
 *     (the inherited protected ctor via QList's public one — qlist.h:46
 *     QList<type> : public QGList) + the **vptr fixup to
 *     _ZTV11QObjectList+8** (0x63c890 — the standard gcc template
 *     behaviour: the libqt base ctor sets the base vptr, the caller fixes
 *     it up to the most-derived).
 *   - The corner + the return: the child is appended when `count == no`
 *     (the corner @0x45fe64 — appended = count = no); if never appended
 *     (the s7 < 0 check @0x45fd7c) it's appended at the END (@0x45fea8 —
 *     appended = the total). The return = s7 = the child's FINAL INDEX
 *     (not a plain count). `no < 0` CLAMPS to 0 (@0x45fec8 — NOT an
 *     error). The child==0 path returns -1 BEFORE any allocation
 *     (@0x45fea0).
 *   - THE LEAK: the normal + autoDelete paths NEVER delete(rebuilt)
 *     (only the exception path @0x45fed4 does) — the vendor leaks the
 *     temp list on every call. Reproduced LITERALLY.
 * The iteration: it++ BEFORE processing (0x45fd10 — the node being
 * removeChild'd is already passed → safe); the !isWidget items are
 * neither appended nor removed (they stay in place); the widget children
 * are removed + re-inserted in the new order (insertChild appends — so
 * the final children order = the non-widget children (original) + the
 * widget children (new order)). isWidget = [item+4]&2 = the QObject
 * bitfield's isWidget bit ≡ isWidgetType() (qobject.h:82 — inline, EXACT).
 * insertChild/removeChild = vtable[7]/[8] — PUBLIC virtuals (qobject.h:
 * 103-104). */
namespace {
/* the vendor's QGListIterator access (the local-subclass pattern — the
 * protected base ctor/get/operator++ accessible from the derived; the
 * forwarders inline → the machine's direct base calls). */
struct SetChildNoIt : QGListIterator {
    SetChildNoIt(const QGList& l) : QGListIterator(l) {}
    QObject* current() { return (QObject*)get(); }
    void next() { operator++(); }
};
}

int MyToolBar::setChildNo(QObject *child, int no)
{
    if (!child)
        return -1;
    if (no < 0)
        no = 0;                             /* the clamp (0x45fec8) */
    QObjectList* rebuilt = new QObjectList; /* the vendor LEAKS this on
                                             * every normal path (0x45fe34:
                                             * return s7 — no delete; only
                                             * the exception path deletes —
                                             * 0x45fed4) — reproduced */
    if (children()->autoDelete()) {         /* [QGList+4] = del_item */
        qDebug("autoDelete is true, cannot setChildNo");
        return -1;                          /* the vendor leaks rebuilt here too */
    }
    int count = 0;
    int appended = -1;                      /* s7 — the child's final index */
    {
        SetChildNoIt it(*children());
        QObject* item;
        while ((item = it.current()) != 0) {
            it.next();                      /* advance BEFORE processing */
            if (!item->isWidgetType())      /* [item+4]&2 */
                continue;
            if (no == count) {              /* the corner (0x45fe64) */
                rebuilt->append(child);
                appended = count;
            }
            if (child != item)
                rebuilt->append(item);
            removeChild(item);              /* vtable[8] */
            count++;
        }
        if (appended < 0) {                 /* 0x45fd7c — never appended */
            rebuilt->append(child);         /* 0x45fea8 — at the END */
            appended = count;
        }
    }
    {
        SetChildNoIt it(*rebuilt);
        QObject* item;
        while ((item = it.current()) != 0) {
            it.next();
            insertChild(item);              /* vtable[7] — appends */
        }
    }
    rebuilt->clear();                       /* vtable[12] = QCollection::clear */
    return appended;                        /* the child's final index */
}

/* round 8dY — the .moc include (MOCGROUPS). round 8dZ — the four signals. */
#include "mytoolbar.moc"