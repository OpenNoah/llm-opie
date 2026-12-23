/*
 * mylistbox.h: MyListBox, the list of word book groups. Enter, Up and Down
 * are left to the window (WBMainWnd::event handles them as accelerators).
 *
 * Reconstructed from the vendor binary.
 */
#ifndef MYLISTBOX_H
#define MYLISTBOX_H

#include <qlistbox.h>

class MyListBox : public QListBox
{
public:
    MyListBox(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MyListBox();

protected:
    void keyPressEvent(QKeyEvent *e);
};

#endif
