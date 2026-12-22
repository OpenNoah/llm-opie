/*
 * nmlineedit.cpp: NMLineEdit. Every key release is swallowed and emitted
 * as pressFunKey(key).
 */
#include "nmlineedit.h"

NMLineEdit::NMLineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
}

NMLineEdit::~NMLineEdit()
{
}

bool NMLineEdit::event(QEvent *e)
{
    if (e->type() == QEvent::KeyRelease) {
        emit pressFunKey(((QKeyEvent *)e)->key());
        return FALSE;
    }
    if (e->type() == QEvent::FocusOut) {
        /* Vendor quirk: the result is not used; only the calls remain. */
        if (topLevelWidget() && topLevelWidget()->isActiveWindow()) {
        }
        return QLineEdit::event(e);
    }
    return QLineEdit::event(e);
}
