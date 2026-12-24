/*
 * xzgltextbrowser.h: XZGLTextBrowser, the text view of an article: no selection
 * with the pen, no left and right.
 *
 * Reconstructed from the vendor binary (sizeof 196).
 */
#ifndef XZGLTEXTBROWSER_H
#define XZGLTEXTBROWSER_H

#include "nmqtextview.h"

class XZGLTextBrowser : public NMQTextView
{
public:
    XZGLTextBrowser(QWidget *parent = 0, const char *name = 0);
    ~XZGLTextBrowser();

protected:
    void viewportMousePressEvent(QMouseEvent *e);
    void viewportMouseMoveEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);
};

#endif
