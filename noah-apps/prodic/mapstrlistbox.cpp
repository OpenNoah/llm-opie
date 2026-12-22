/*
 * mapstrlistbox.cpp: MapStrListBox (see mapstrlistbox.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "mapstrlistbox.h"
/* Not used. gcc 4.1's code for insertItem() depends on the number of
   declarations before it (notes 21); with this header it is the vendor's. */
#include <qtextcodec.h>

MapStrListBox::MapStrListBox(QWidget *parent, const char *name, WFlags f)
    : QListBox(parent, name, f)
{
    m_pMap = new QMap<QListBoxItem *, QString>;
}

MapStrListBox::~MapStrListBox()
{
    if (m_pMap) {
        delete m_pMap;
        m_pMap = 0;
    }
}

/* The string of item, null for one that is not in the box. */
QString MapStrListBox::PATH(const QListBoxItem *item)
{
    return m_pMap->find((QListBoxItem *)item).data();
}

void MapStrListBox::insertItem(QString path, const QString &text, int index)
{
    QListBox::insertItem(text, index);
    QListBoxItem *it;
    if (index == -1)
        it = item(count() - 1);
    else
        it = item(index);
    if (it)
        m_pMap->insert(it, path);
}

void MapStrListBox::clear()
{
    QListBox::clear();
    m_pMap->clear();
}

static __attribute__((used)) QListBoxItem *firstSelected(QListBox *box)
{
    int count = box->count();
    for (int i = 0; i < count; i++) {
        if (box->isSelected(i))
            return box->item(i);
    }
    return 0;
}
