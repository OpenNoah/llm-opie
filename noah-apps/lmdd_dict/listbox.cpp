/*
 * listbox.cpp: LmddListBox (see listbox.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "listbox.h"

LmddListBox::~LmddListBox()
{
}

LmddListBox::LmddListBox(QWidget *parent, const char *name)
    : QListBox(parent, name, 0)
{
}

/* The up/down and page keys are not handled here (QWidget::event, not
   QListBox's key handling). */
bool LmddListBox::event(QEvent *e)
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
        case Key_Up:
        case Key_Down:
        case Key_Prior:
        case Key_Next:
            return FALSE;
        }
    }
    return QWidget::event(e);
}
