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

/* setChildNo @0x45fc3c (764 B) — STUB. DECODED BLUEPRINT (the structure is
 * resolved; the QGList internals + the edge paths are not — implementation
 * deferred, dead gate):
 *   if (!child) return -1;
 *   if (no < 0) no = 0;
 *   rebuilt = new QObjectList;                       (the vendor: new(32)+QGList+vtable)
 *   if (children()-><+4>) { qDebug("..."); return -1; }   (the error path @0x45fe80)
 *   LOOP 1 — iterate children():
 *       for each isWidget item:
 *           if (count == no) rebuilt.append(child);   (insert at position no)
 *           if (item != child) rebuilt.append(item);
 *           removeChild(item);                        (vtable[8])
 *           count++;
 *   LOOP 2 — iterate rebuilt: insertChild(item) for each (vtable[7]);
 *   rebuilt->clear();  return count;                  (s7)
 * The removeChild/insertChild round-trip re-parents the children in the new
 * order; the exact QGList node handling + the [children+4] error condition +
 * the double-child-append corner are PENDING a full QGList-internals pass. */
int MyToolBar::setChildNo(QObject *child, int no)
{
    return 0;
}

/* round 8dY — the .moc include (MOCGROUPS). round 8dZ — the four signals. */
#include "mytoolbar.moc"