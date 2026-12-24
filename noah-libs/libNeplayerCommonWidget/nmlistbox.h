#ifndef NMLISTBOX_H
#define NMLISTBOX_H

#include <qlistbox.h>
#include <qmap.h>

/* A list box with a number per item and signals for the keys that leave the list. libNMCommonWidget has the same class
   without GetItemFromID(). */
class NMListBox : public QListBox
{
    Q_OBJECT
public:
    NMListBox(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NMListBox();
    void clear();
    void insertItem(int id, const QString &text, int index = -1);
    int ID(const QListBoxItem *item);
    QListBoxItem *GetItemFromID(int id);
    QListBoxItem *GetSelectedItem();

signals:
    void releasedKeyDownAtBottomItem(QListBoxItem *);
    void releasedKeyUpAtTopItem(QListBoxItem *);
    void releasedKeyEnter(QListBoxItem *);

protected:
    bool event(QEvent *e);

private:
    QMap<QListBoxItem *, int> *ids;
};

#endif
