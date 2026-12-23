/*
 * dictlistbox.h: DICTListBox, a QListBox with an id per item; an early
 * version of libNMCommonWidget's NMListBox.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 200); names are ours.
 */
#ifndef DICTLISTBOX_H
#define DICTLISTBOX_H

#include <qlistbox.h>
#include <qmap.h>

class DICTListBox : public QListBox
{
    Q_OBJECT
public:
    DICTListBox(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~DICTListBox();
    QListBoxItem *GetSelectedItem();
    void insertItem(int id, const QString &text, int index = -1);
    int ID(const QListBoxItem *item);
    void clear();

signals:
    /* Never emitted (vendor). */
    void releasedKeyDownAtBottomItem(QListBoxItem *item);
    void releasedKeyUpAtTopItem(QListBoxItem *item);
    void releasedKeyEnter(QListBoxItem *item);

private:
    QMap<QListBoxItem *, int> *m_ids;   /* +0xc4 */
};

#endif
