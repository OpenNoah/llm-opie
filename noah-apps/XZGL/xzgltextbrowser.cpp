/*
 * xzgltextbrowser.cpp: XZGLTextBrowser (see xzgltextbrowser.h).
 *
 * Reconstructed from the vendor binary.
 */
#include "xzgltextbrowser.h"

XZGLTextBrowser::XZGLTextBrowser(QWidget *parent, const char *name)
    : NMQTextView(parent, name)
{
}

XZGLTextBrowser::~XZGLTextBrowser()
{
}

void XZGLTextBrowser::viewportMousePressEvent(QMouseEvent *)
{
}

void XZGLTextBrowser::viewportMouseMoveEvent(QMouseEvent *)
{
}

void XZGLTextBrowser::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Left || e->key() == Key_Right)
        return;
    NMQTextView::keyPressEvent(e);
}
