/*
 * mynmqtextview.cpp: see mynmqtextview.h. Reconstructed from the vendor
 * library (NP1501, g++ 4.1.2).
 */
#include "mynmqtextview.h"

MyNMQTextView::MyNMQTextView(QWidget *parent, const char *name)
    : NMQTextView(parent, name)
{
}

MyNMQTextView::~MyNMQTextView()
{
}

void MyNMQTextView::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Left:
        e->ignore();
        break;
    case Key_Right:
        e->ignore();
        break;
    default:
        NMQTextView::keyPressEvent(e);
        break;
    }
}

void MyNMQTextView::viewportMousePressEvent(QMouseEvent *)
{
}

void MyNMQTextView::viewportMouseReleaseEvent(QMouseEvent *)
{
}

void MyNMQTextView::viewportMouseMoveEvent(QMouseEvent *)
{
}
