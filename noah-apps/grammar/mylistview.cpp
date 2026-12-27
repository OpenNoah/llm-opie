// MYListView (see mylistview.h).

#include "mylistview.h"

MYListView::MYListView(QWidget *parent, const char *name)
    : QListView(parent, name)
{
}

MYListView::~MYListView()
{
}

void MYListView::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Right || e->key() == Key_Left)
        return;
    QListView::keyPressEvent(e);
}
