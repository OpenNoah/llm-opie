#include "mytoolbar.h"
#include "nk2skinbutton.h"
#include <qevent.h>
#include <qobjectlist.h>
#include "vlpainter.h"
#include <string.h>

MyToolBar::MyToolBar(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    init();
}

MyToolBar::~MyToolBar()
{

    if (m_childList) {
        m_childList->clear();
        delete m_childList;
        m_childList = 0;
    }
}

/* buttonChildNum: the same walk, counting the matches. */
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
            && strcmp("NK2SkinButton", item->className()) == 0)
            count++;
    }
    return count;
}

NK2SkinButton *MyToolBar::childButton(int no)
{
    if (no < 0)
        return 0;
    /* vendor quirk: no null test on children — the iterator is built straight from it. A toolbar
     * without children would crash; MyToolBar always has its buttons. */
    QObjectListIt it(*children());
    QObject *item;
    int count = 0;
    while ((item = it.current())) {
        ++it;
        if (item->isWidgetType()
            && !((QWidget *)item)->isHidden()
            && strcmp("NK2SkinButton", item->className()) == 0) {
            if (count == no)
                return (NK2SkinButton *)item;
            count++;
        }
    }
    return 0;
}

/* Nobody calls it; the name is ours. */
void MyToolBar::saveChildren()
{
    QObjectListIt it(*children());
    m_childList->clear();
    QObject *o;
    while ((o = it.current()) != 0) {
        ++it;
        if (o->isWidgetType())
            m_childList->append(o);
    }
}

/* Nobody calls it; the name is ours. */
QObject *MyToolBar::newChild()
{
    QObjectListIt it(*children());
    QObjectListIt it2(*m_childList);
    QObject *c;
    while ((c = it.current()) != 0) {
        ++it;
        m_childList->first();
        QObject *o;
        while ((o = it2.current()) != 0) {
            ++it2;
            if (o == c)
                break;
        }
        if (!o)
            return c;
    }
    return 0;
}

void MyToolBar::childEvent(QChildEvent *e)
{
    if (!e)
        return;
    QObject::childEvent(e);

    if (e->type() == QEvent::ChildInserted) {
        QObject *child = e->child();
        if (child && child->isWidgetType() && child->parent() == this
            && strcmp("NK2SkinButton", child->className()) == 0)
            widgetChildInserted((QWidget *)child);
    } else if (e->type() == QEvent::ChildRemoved) {
        QObject *child = e->child();
        if (child && child->isWidgetType() && child->parent() == this
            && strcmp("NK2SkinButton", child->className()) == 0)
            widgetChildRemoved((QWidget *)child);
    }
}

void MyToolBar::init()
{
    m_flag153 = 0;
    m_canAddCustom = 0;
    m_childList = new QObjectList;
    m_childList->setAutoDelete(FALSE);
}

void MyToolBar::setCanAddCustom(int i)
{
    m_canAddCustom = i;
}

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
        no = 0;
    QObjectList* rebuilt = new QObjectList;

    SetChildNoIt it(*children());
    int appended;                           /* s7 — the child's final index */
    if (children()->autoDelete()) {         /* [QGList+4] = del_item */
        qDebug("autoDelete is true, cannot setChildNo");
        appended = -1;                      /* rebuilt leaks on this path */
    } else {
        int count = 0;
        appended = -1;
        QObject* item;
        while ((item = it.current()) != 0) {
            it.next();                      /* advance BEFORE processing */
            if (!item->isWidgetType())      /* [item+4]&2 */
                continue;
            if (no == count) {
                rebuilt->append(child);
                appended = count;
            }
            if (child != item)
                rebuilt->append(item);
            removeChild(item);
            count++;
        }
        if (appended < 0) {
            rebuilt->append(child);
            appended = count;
        }
        SetChildNoIt it2(*rebuilt);
        while ((item = it2.current()) != 0) {
            it2.next();
            insertChild(item);
        }
        delete rebuilt;
    }
    return appended;                        /* the child's final index */
}

const int SYSTEM_BUTTON_WIDTH = 32;
const int SYSTEM_BUTTON_HEIGHT = 19;
const int USER_BUTTON_WIDTH = 20;
const int USER_BUTTON_HEIGHT = 20;
const int MENU_BUTTON_WIDTH = 33;
const int MENU_BUTTON_HEIGHT = 20;
const int TITLE_BUTTON_SPACE = 1;
const int YI_FONT_HEIGHT = 15;
const int YI_FONT_WIDTH = 21;

