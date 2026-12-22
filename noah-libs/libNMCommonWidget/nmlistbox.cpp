/*
 * nmlistbox.cpp: NMListBox. Up on the first item, Down on the last item
 * and Enter are reported as signals instead of being passed to QListBox
 * (the names say released, the events are key presses).
 */
#include "nmlistbox.h"

void NMListBox::insertItem(int id, const QString &text, int index)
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

NMListBox::NMListBox(QWidget *parent, const char *name, WFlags f)
    : QListBox(parent, name, f)
{
    m_ids = new QMap<QListBoxItem *, int>;
    setMargins(0, 8, 0, 8);
}

bool NMListBox::event(QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *k = (QKeyEvent *)e;
        if (currentItem() == 0 && k->key() == Key_Up) {
            emit releasedKeyUpAtTopItem(item(0));
            return FALSE;
        }
        if (currentItem() == (int)count() - 1 && k->key() == Key_Down) {
            emit releasedKeyDownAtBottomItem(item(count() - 1));
            return FALSE;
        }
        if (k->key() == Key_Enter) {
            emit releasedKeyEnter(item(currentItem()));
            return FALSE;
        }
    }
    return QListBox::event(e);
}

void NMListBox::clear()
{
    QListBox::clear();
    m_ids->clear();
}

NMListBox::~NMListBox()
{
    if (m_ids) {
        delete m_ids;
        m_ids = 0;
    }
}

QListBoxItem *NMListBox::GetSelectedItem()
{
    for (uint i = 0; i < count(); i++)
        if (isSelected(i))
            return item(i);
    return 0;
}

int NMListBox::ID(const QListBoxItem *item)
{
    QMap<QListBoxItem *, int>::Iterator it = m_ids->find((QListBoxItem *)item);
    if (it == m_ids->end())
        return -1;
    return it.data();
}
