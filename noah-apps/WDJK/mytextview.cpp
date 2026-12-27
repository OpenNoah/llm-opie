#include "mytextview.h"
#include "myqtextview_p.h"

myTextView::myTextView(QWidget *parent, const char *name)
    : MyQTextView(parent, name)
{
    initUI();
}

myTextView::~myTextView()
{
}

void myTextView::initUI()
{
    setFocusPolicy(NoFocus);
    setMargins(0, 0, 0, 0);
    setTextFormat(RichText);
}

// Scrolling and paging belong to the window.
void myTextView::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Prior || e->key() == Key_Next || e->key() == Key_Up || e->key() == Key_Down)
        return;
    MyQTextView::keyPressEvent(e);
}

void myTextView::viewportMousePressEvent(QMouseEvent *e)
{
    MyQTextView::viewportMousePressEvent(e);
}

void myTextView::viewportMouseMoveEvent(QMouseEvent *)
{
}

void myTextView::viewportMouseReleaseEvent(QMouseEvent *e)
{
    MyQTextView::viewportMouseReleaseEvent(e);
    if (d->wordSelected && selectedText().simplifyWhiteSpace() != "") {
        emit clickedTextSelected(selectedText(), d->wordRect, d->wordPos);
        d->wordSelected = FALSE;
        clearSelection();
    }
}

void myTextView::viewportResizeEvent(QResizeEvent *e)
{
    MyQTextView::viewportResizeEvent(e);
}

void myTextView::drawContentsOffset(QPainter *p, int ox, int oy, int cx, int cy, int cw, int ch)
{
    MyQTextView::drawContentsOffset(p, ox, oy, cx, cy, cw, ch);
}

void myTextView::vSSrcollbarMoved(int)
{
}
