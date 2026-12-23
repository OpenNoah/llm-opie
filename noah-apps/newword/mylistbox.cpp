/*
 * mylistbox.cpp: MyListBox (see mylistbox.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "mylistbox.h"

MyListBox::MyListBox(QWidget *parent, const char *name, WFlags f)
    : QListBox(parent, name, f)
{
}

void MyListBox::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Enter:
    case Key_Up:
    case Key_Down:
        e->ignore();
        break;
    default:
        QListBox::keyPressEvent(e);
    }
}

MyListBox::~MyListBox()
{
}
