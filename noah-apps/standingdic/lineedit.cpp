/*
 * lineedit.cpp: LineEdit (see lineedit.h): a line edit that takes the focus
 * back when it loses it.
 *
 * Reconstructed from the vendor binary. The functions are defined in the
 * reverse of the vendor's address order: gcc emits this file's functions
 * last-defined first, so this order gives the vendor's event, destructors,
 * constructors. Nothing in standingdic calls the constructor; it is in the
 * binary (both copies), but without a dynamic symbol, since nothing
 * references it through the GOT.
 */
#include <qevent.h>
#include "lineedit.h"

LineEdit::LineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    m_bKeepFocus = TRUE;
}

LineEdit::~LineEdit()
{
}

bool LineEdit::event(QEvent *e)
{
    if (m_bKeepFocus && e->type() == QEvent::FocusOut) {
        setFocus();
        return FALSE;
    }
    return QLineEdit::event(e);
}
