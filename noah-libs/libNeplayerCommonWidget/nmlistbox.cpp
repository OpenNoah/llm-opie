#include "nmlistbox.h"

int NMListBox::ID(const QListBoxItem *item)
{
    int id = ids->find((QListBoxItem *)item).data();
    return id;
}

QListBoxItem *NMListBox::GetItemFromID(int id)
{
    QMap<QListBoxItem *, int>::Iterator it;
    for (it = ids->begin(); it != ids->end(); ++it)
        if (it.data() == id)
            return it.key();
    return 0;
}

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
    ids->insert(it, id);
}

NMListBox::~NMListBox()
{
    if (ids)
        delete ids;
}

void NMListBox::clear()
{
    QListBox::clear();
    ids->clear();
}

NMListBox::NMListBox(QWidget *parent, const char *name, WFlags f)
    : QListBox(parent, name, f)
{
    ids = new QMap<QListBoxItem *, int>;
}

bool NMListBox::event(QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *k = (QKeyEvent *)e;
        if (currentItem() == 0 && k->key() == Key_Up) {
            emit releasedKeyUpAtTopItem(item(0));
            return false;
        }
        if (currentItem() == (int)count() - 1 && k->key() == Key_Down) {
            emit releasedKeyDownAtBottomItem(item(count() - 1));
            return false;
        }
        if (k->key() == Key_Enter) {
            emit releasedKeyEnter(item(currentItem()));
            return false;
        }
    }
    return QListBox::event(e);
}

QListBoxItem *NMListBox::GetSelectedItem()
{
    for (uint i = 0; i < count(); i++)
        if (isSelected(i))
            return item(i);
    return 0;
}
