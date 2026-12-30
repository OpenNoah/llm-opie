/*
 * wmtextview.cpp: WMTextView (see wmtextview.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qevent.h>
#include "wmtextview.h"

bool WMTextView::event(QEvent *e)
{
    if (e->type() == QEvent::KeyRelease || e->type() == QEvent::KeyPress) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_PageUp:
        case Key_PageDown:
            return FALSE;
        }
    }
    return QTextView::event(e);
}

WMTextView::WMTextView(QWidget *parent, const char *name)
    : QTextView(parent, name)
{
}

WMTextView::~WMTextView()
{
}
