#include "mylistview.h"

MylistView::MylistView(QWidget *parent, const char *name, WFlags f)
    : QListView(parent, name, f)
{
}

void MylistView::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter) {
        e->ignore();
        return;
    }
    QListView::keyPressEvent(e);
}

MylistView::~MylistView()
{
}
