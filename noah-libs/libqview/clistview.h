// A list that reports the keys for its lines (libqview.so).
#ifndef CLISTVIEW_H
#define CLISTVIEW_H

#include <qlistview.h>

class CListView : public QListView
{
    Q_OBJECT
public:
    CListView(QWidget *parent = 0);

signals:
    void signal_EnterPress(QListViewItem *item);
    void signal_DelPress(QListViewItem *item);
    void signal_InsertPress();
    void signal_EditPress(QListViewItem *item);

protected:
    void keyPressEvent(QKeyEvent *e);
};

#endif
