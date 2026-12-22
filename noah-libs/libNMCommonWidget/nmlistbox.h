/*
 * nmlistbox.h: QListBox with an id per item and signals for the keys that
 * leave the list, 200 bytes.
 */
#ifndef NMLISTBOX_H
#define NMLISTBOX_H

#include <qlistbox.h>
#include <qmap.h>

class NMListBox : public QListBox
{
    Q_OBJECT
public:
    NMListBox(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NMListBox();
    QListBoxItem *GetSelectedItem();
    void insertItem(int id, const QString &text, int index = -1);
    int ID(const QListBoxItem *item);
    void clear();

signals:
    void releasedKeyDownAtBottomItem(QListBoxItem *);
    void releasedKeyUpAtTopItem(QListBoxItem *);
    void releasedKeyEnter(QListBoxItem *);

protected:
    bool event(QEvent *e);

private:
    QMap<QListBoxItem *, int> *m_ids;   /* +0xc4 */
};

#endif
