// MyToolBar (see mytoolbar.h).

#include "mytoolbar.h"
#include "nk2skinbutton.h"
#include <qapplication.h>
#include <qevent.h>
#include <string.h>

int MyToolBar::setChildNo(QObject *child, int no)
{
    if (!child)
        return -1;
    if (no < 0)
        no = 0;
    QObjectList *rebuilt = new QObjectList;
    QObjectListIt it(*children());
    int index;
    if (children()->autoDelete()) {
        qDebug("autoDelete is true, cannot setChildNo");
        index = -1;     // vendor: the new list is not deleted here
    } else {
        int count = 0;
        index = -1;
        QObject *item;
        while ((item = it.current())) {
            ++it;
            if (!item->isWidgetType())
                continue;
            if (no == count) {
                rebuilt->append(child);
                index = count;
            }
            count++;
            if (child != item)
                rebuilt->append(item);
            removeChild(item);
        }
        if (index < 0) {
            rebuilt->append(child);
            index = count;
        }
        QObjectListIt it2(*rebuilt);
        while ((item = it2.current())) {
            ++it2;
            insertChild(item);
        }
        delete rebuilt;
    }
    return index;
}

void MyToolBar::setCanAddCustom(int i)
{
    m_canAddCustom = i;
}

MyToolBar::MyToolBar(QMainWindow *parent, const char *name)
    : QToolBar(parent, name)
{
    init();
}

MyToolBar::MyToolBar(const QString &label, QMainWindow *mainWindow, QWidget *parent,
                     bool newLine, const char *name, WFlags f)
    : QToolBar(label, mainWindow, parent, newLine, name, f)
{
    init();
}

MyToolBar::MyToolBar(const QString &label, QMainWindow *mainWindow, QMainWindow::ToolBarDock dock,
                     bool newLine, const char *name)
    : QToolBar(label, mainWindow, dock, newLine, name)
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

void MyToolBar::init()
{
    m_flag = 0;
    m_canAddCustom = 0;
    m_childList = new QObjectList;
    m_childList->setAutoDelete(FALSE);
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
            emit widgetChildInserted((QWidget *)child);
    } else if (e->type() == QEvent::ChildRemoved) {
        QObject *child = e->child();
        if (child && child->isWidgetType() && child->parent() == this
            && strcmp("NK2SkinButton", child->className()) == 0)
            emit widgetChildRemoved((QWidget *)child);
    }
}

void MyToolBar::mousePressEvent(QMouseEvent *e)
{
    if (parentWidget())
        qApp->notify(parentWidget(), e);
}

void MyToolBar::mouseMoveEvent(QMouseEvent *e)
{
    if (parentWidget())
        qApp->notify(parentWidget(), e);
}

NK2SkinButton *MyToolBar::childButton(int no)
{
    QObjectListIt it(*children());
    QObject *item;
    int count = 0;
    while ((item = it.current())) {
        ++it;
        if (item->isWidgetType() && !((QWidget *)item)->isHidden()
            && strcmp("NK2SkinButton", item->className()) == 0) {
            if (count == no)
                return (NK2SkinButton *)item;
            count++;
        }
    }
    return 0;
}

QObject *MyToolBar::getNewChild()
{
    QObjectListIt it(*children());
    QObjectListIt old(*m_childList);
    QObject *item;
    while ((item = it.current())) {
        ++it;
        // Vendor: rewinds the list's own cursor, not the iterator, so the search for
        // the next child goes on from where the previous one stopped.
        m_childList->first();
        QObject *o;
        do {
            if (!(o = old.current()))
                return item;
            ++old;
        } while (o != item);
    }
    return 0;
}

void MyToolBar::saveOldChildren()
{
    QObjectListIt it(*children());
    m_childList->clear();
    QObject *item;
    while ((item = it.current())) {
        ++it;
        if (item->isWidgetType())
            m_childList->append(item);
    }
}

int MyToolBar::buttonChildNum()
{
    QObjectListIt it(*children());
    QObject *item;
    int count = 0;
    while ((item = it.current())) {
        ++it;
        if (item->isWidgetType() && !((QWidget *)item)->isHidden()
            && strcmp("NK2SkinButton", item->className()) == 0)
            count++;
    }
    return count;
}
