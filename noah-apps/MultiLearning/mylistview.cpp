// MyListView (see mylistview.h).

#include "mylistview.h"

void MyListView::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Left:
        e->ignore();
        break;
    case Key_Right:
        e->ignore();
        break;
    default:
        QListView::keyPressEvent(e);
        break;
    }
}

MyListView::MyListView(QWidget *parent, const char *name, WFlags f)
    : QListView(parent, name, f)
{
}

MyListView::~MyListView()
{
}
