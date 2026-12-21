/*
 * listbox.cpp: NTListBox (see listbox.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "listbox.h"

NTListBox::NTListBox(QWidget *parent, const char *name)
    : QListBox(parent, name)
{
    setMargins(2, 8, 0, 8);
}

bool NTListBox::event(QEvent *e)
{
    if (e->type() == QEvent::KeyRelease) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Down:
            emit keyDown();
            return FALSE;
        case Key_Up:
            emit keyUp();
            return FALSE;
        case Key_Prior:
        case Key_Next:
            return FALSE;
        }
    } else if (e->type() == QEvent::KeyPress) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Prior:
        case Key_Next:
            return FALSE;
        }
    }
    return QListBox::event(e);
}

NTListBox::~NTListBox()
{
}
