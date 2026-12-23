/*
 * dictlistbox.cpp: DICTListBox (see dictlistbox.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "dictlistbox.h"

DICTListBox::DICTListBox(QWidget *parent, const char *name, WFlags f)
    : QListBox(parent, name, f)
{
    m_ids = new QMap<QListBoxItem *, int>;
}

DICTListBox::~DICTListBox()
{
    if (m_ids) {
        delete m_ids;
        m_ids = 0;
    }
}

void DICTListBox::clear()
{
    QListBox::clear();
    m_ids->clear();
}

QListBoxItem *DICTListBox::GetSelectedItem()
{
    for (uint i = 0; i < count(); i++)
        if (isSelected(i))
            return item(i);
    return 0;
}

void DICTListBox::insertItem(int id, const QString &text, int index)
{
    QListBox::insertItem(text, index);
    QListBoxItem *it;
    if (index == -1)
        it = item(count() - 1);
    else
        it = item(index);
    if (!it)
        return;
    m_ids->insert(it, id);
}

int DICTListBox::ID(const QListBoxItem *item)
{
    QMap<QListBoxItem *, int>::Iterator it = m_ids->find((QListBoxItem *)item);
    if (it == m_ids->end())
        return -1;
    return it.data();
}
