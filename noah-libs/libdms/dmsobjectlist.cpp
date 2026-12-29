// The objects of a drawing in the order of the file. Reads and writes them.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <qdatastream.h>

#include "dmsbaseattribute.h"
#include "dmscartoondlg.h"
#include "dmsglobals.h"
#include "dmshandle.h"
#include "dmsobjectlist.h"
#include "dmspoint.h"
#include "dmsvariables.h"

// An object may have deleted others of the list with itself (DMSVectorOP); the vendor deletes them twice.
#ifdef __mips__
#define DELETE_ITEM(item) delete item
#else
#define DELETE_ITEM(item) if (DMSBaseAttribute::exists(item)) delete item
#endif

DMSObjectList::DMSObjectList()
{
    m_4.setAutoDelete(false);
    m_36.setAutoDelete(false);
    m_4.clear();
    m_36.clear();
    m_68 = false;
}

DMSObjectList::~DMSObjectList()
{
    m_4.clear();
    m_36.clear();
}

void DMSObjectList::initialize()
{
    DMSBaseAttribute *item;
    for (item = m_36.first(); item; item = m_36.next())
        DELETE_ITEM(item);
    m_36.clear();
    for (item = m_4.last(); item; item = m_4.prev())
        DELETE_ITEM(item);
    m_4.clear();
    m_68 = false;
}

void DMSObjectList::deleteItems()
{
    DMSBaseAttribute *item;
    for (item = m_36.first(); item; item = m_36.next())
        DELETE_ITEM(item);
    m_36.clear();
    for (item = m_4.last(); item; item = m_4.prev())
        DELETE_ITEM(item);
    m_4.clear();
}

void DMSObjectList::removeAllItem()
{
    DMSBaseAttribute *item;
    for (item = m_36.first(); item; item = m_36.next())
        DELETE_ITEM(item);
    for (item = m_4.last(); item; item = m_4.prev())
        DELETE_ITEM(item);
}

void DMSObjectList::addToList(DMSBaseAttribute *item)
{
    if (m_4.count() != 0) {
        for (DMSBaseAttribute *p = m_4.first(); p; p = m_4.next()) {
            if (item == p) {
                m_4.remove(item);
                break;
            }
        }
    }
    m_4.append(item);
    m_36.clear();
    m_68 = true;
}

bool DMSObjectList::insertFrontObject(DMSBaseAttribute *item, DMSBaseAttribute *before)
{
    int i = m_4.find(before);
    if (i != -1)
        return m_4.insert(i, item);
    return false;
}

// Objects made by the program itself have numbers below -9 and are in a list of DMSHandle.
DMSBaseAttribute *DMSObjectList::find(int id)
{
    DMSBaseAttribute *p = 0;
    if (id < -9) {
        QList<DMSBaseAttribute> list = m_phandle->m_568;
        if (list.count() != 0) {
            for (p = list.first(); p; p = list.next()) {
                if (id == p->m_76)
                    break;
            }
        }
    } else {
        QList<DMSBaseAttribute> list = DMSBaseAttribute::m_ItemIdList;
        if (list.count() != 0) {
            for (p = list.last(); p; p = list.prev()) {
                if (id == p->m_76)
                    break;
            }
        }
    }
    return p;
}

// Is there an object with this name?
int DMSObjectList::find(const QString &name)
{
    if (m_4.count() != 0) {
        DMSBaseAttribute *p;
        for (p = m_4.first(); p; p = m_4.next()) {
            if (name == QString(p->m_124))
                return 1;
        }
        for (p = m_36.first(); p; p = m_36.next()) {
            if (name == QString(p->m_124))
                return 1;
        }
    }
    return 0;
}

int DMSObjectList::getLastObjId()
{
    if (m_4.count() != 0)
        return m_4.getLast()->m_76;
    return -1;
}

// Takes an object out of the relations of all others, and everything created after it out of the list of all objects.
void DMSObjectList::removeFormAllList(DMSBaseAttribute *item)
{
    QListIterator<DMSBaseAttribute> it(DMSBaseAttribute::m_ItemIdList);
    it.toFirst();
    DMSBaseAttribute *p;
    while ((p = it.current()) != 0) {
        switch (p->getRTTI() & 0xff00) {
        case 0x300:
            ((DMSPoint *)p)->RemovefromList(item);
            break;
        }
        p->RemoveFromRel(item);
        ++it;
    }
    QList<DMSBaseAttribute> *list = &DMSBaseAttribute::m_ItemIdList;
    int n = list->count();
    int i;
    for (i = 0; i < n; i++) {
        if (item == list->at(i))
            break;
    }
    for (int k = n - 1; k >= i; k--) {
        DMSBaseAttribute *last = list->getLast();
        if ((last->getRTTI() & 0xff00) == 0xa00) {
            variablelist.remove((DMSVariables *)last);
        } else {
            switch (last->m_176) {
            case 0:
            case 1:
                last->m_176 = 1;
                if (m_phandle)
                    m_phandle->m_408->stopMoveObject(last);
                break;
            }
        }
        list->removeLast();
    }
}

// The colour of an object can depend on variables: takes a variable out of all of them.
void DMSObjectList::removeColorVariable(DMSVariables *variable)
{
    for (DMSBaseAttribute *p = DMSBaseAttribute::m_ItemIdList.first(); p; p = DMSBaseAttribute::m_ItemIdList.next()) {
        if (p->m_245) {
            QList<DMSVariables> *list = &p->m_248;
            for (DMSVariables *v = list->first(); v; v = list->next()) {
                if (variable == v) {
                    list->remove(variable);
                    break;
                }
            }
            if (list->count() == 0)
                p->m_245 = false;
        }
    }
}

// Removes the last object; a link or solid goes with the object before it.
void DMSObjectList::undo()
{
    if (m_4.count() != 0) {
        DMSBaseAttribute *last = m_4.getLast();
        m_4.removeLast();
        if (last->getRTTI() != 0xc70 && last->getRTTI() != 0xc20) {
            removeFormAllList(last);
            if (last->getRTTI() == 0xa01)
                removeColorVariable((DMSVariables *)last);
            delete last;
        } else {
            removeFormAllList(last);
            delete last;
            undo();
        }
        m_68 = true;
    }
}

void DMSObjectList::redo()
{
}

void DMSObjectList::saveAllObjectToFile(QDataStream &s)
{
    s << m_4.count();
    if (m_4.count() != 0) {
        for (DMSBaseAttribute *p = m_4.first(); p; p = m_4.next())
            s << *p;
    }
    m_68 = false;
}

bool DMSObjectList::loadAllObjectFormFile(QDataStream &s)
{
    int n;
    bool ok = true;
    m_4.clear();
    s >> n;
    for (int i = 0; i < n; i++) {
        DMSBaseAttribute *item;
        s >> &item;
        if (item && m_4.find(item) == -1)
            m_4.append(item);
        if (!bLoadSuccess) {
            ok = false;
            break;
        }
    }
    m_68 = false;
    return ok;
}
