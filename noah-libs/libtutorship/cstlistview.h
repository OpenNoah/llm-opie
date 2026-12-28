// A list that reports the keys for its lines (libtutorship.so).
#ifndef CSTLISTVIEW_H
#define CSTLISTVIEW_H

#include <qlistview.h>

class CSTListView : public QListView
{
    Q_OBJECT
public:
    CSTListView(QWidget *parent = 0);

signals:
    void signal_return();
    void signal_enter(QListViewItem *item);

protected:
    void keyPressEvent(QKeyEvent *e);
};

#endif
