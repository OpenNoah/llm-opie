/*
 * listbox.h: ListBox, a QListBox that reports the release of the Enter and
 * Return keys: the lists of classdic.
 *
 * Reconstructed from the vendor binary (sizeof 196).
 */
#ifndef LISTBOX_H
#define LISTBOX_H

#include <qlistbox.h>

class ListBox : public QListBox
{
    Q_OBJECT
public:
    ListBox(QWidget *parent, const char *name = 0);

signals:
    void releasedKeyDownAtBottomItem(); /* never emitted */
    void releasedKeyUpAtTopItem();      /* never emitted */
    void releasedKeyOk();
    void releasedKeyReture();           /* the vendor's spelling */

protected:
    bool event(QEvent *e);
};

#endif
