/*
 * mynmqtextview.h: MyNMQTextView, a text view without selection by the pen
 * (196 bytes; no Q_OBJECT, no members of its own).
 */
#ifndef MYNMQTEXTVIEW_H
#define MYNMQTEXTVIEW_H

#include <nmqtextview.h>

class MyNMQTextView : public NMQTextView
{
public:
    MyNMQTextView(QWidget *parent = 0, const char *name = 0);
    ~MyNMQTextView();
protected:
    /* Left and Right go to the parent. */
    virtual void keyPressEvent(QKeyEvent *e);
    virtual void viewportMousePressEvent(QMouseEvent *e);
    virtual void viewportMouseReleaseEvent(QMouseEvent *e);
    virtual void viewportMouseMoveEvent(QMouseEvent *e);
};

#endif
