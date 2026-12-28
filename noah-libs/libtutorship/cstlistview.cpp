// CSTListView: a list that reports the keys for its lines (libtutorship.so).
#include "cstlistview.h"

CSTListView::CSTListView(QWidget *parent)
    : QListView(parent)
{
}

void CSTListView::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Escape) {
        emit signal_return();
        return;
    }
    if (e->key() == Key_Enter)
        emit signal_enter(currentItem());
    QListView::keyPressEvent(e);
}
