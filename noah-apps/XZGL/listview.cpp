/*
 * listview.cpp: CListView (see listview.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qheader.h>
#include "listview.h"

CListView::CListView(QWidget *parent)
    : QListView(parent)
{
    addColumn(tr("目录"));
    header()->hide();
    setItemMargin(4);
    setSorting(-1);
    setHScrollBarMode(AlwaysOff);
}

void CListView::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Enter)
        emit signal_EnterPress(currentItem());
    else if (e->key() == Key_Delete)
        emit signal_DelPress(currentItem());
    else if (e->key() == Key_Insert)
        emit signal_InsertPress();
    else if (e->key() != Key_Left && e->key() != Key_Right)
        QListView::keyPressEvent(e);
}

void CListView::resizeEvent(QResizeEvent *e)
{
    QListView::resizeEvent(e);
    setColumnWidth(0, width());
}
