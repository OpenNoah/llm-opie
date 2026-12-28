// CListView: a list that reports the keys for its lines (libqview.so).
#include "clistview.h"

#include <iostream>

CListView::CListView(QWidget *parent)
    : QListView(parent)
{
}

void CListView::keyPressEvent(QKeyEvent *e)
{
    qDebug(tr("key press on ListView, value is %1").arg(e->key()).latin1());
    if (e->key() == Key_Enter)
        emit signal_EnterPress(currentItem());
    else if (e->key() == Key_Delete)
        emit signal_DelPress(currentItem());
    else if (e->key() == Key_Insert)
        emit signal_InsertPress();
    else
        QListView::keyPressEvent(e);
}
