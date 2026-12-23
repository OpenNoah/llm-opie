/*
 * listbox.cpp: ListBox (see listbox.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qevent.h>
#include "listbox.h"

ListBox::ListBox(QWidget *parent, const char *name)
    : QListBox(parent, name)
{
}

/* Despite the signals' names and the messages ("key release") this is the
   key press. Passes the event to QWidget, not to QListBox (vendor). */
bool ListBox::event(QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Enter) {
            qDebug("点输入键拉");
            emit releasedKeyOk();
        }
        if (ke->key() == Key_Return) {
            qDebug("点返回键拉");
            emit releasedKeyReture();
        }
    }
    return QWidget::event(e);
}
