// MYListView: a list without the keys left and right.

#ifndef MYLISTVIEW_H
#define MYLISTVIEW_H

#include <qlistview.h>

class MYListView : public QListView
{
    Q_OBJECT
public:
    MYListView(QWidget *parent = 0, const char *name = 0);
    ~MYListView();

protected:
    void keyPressEvent(QKeyEvent *e);
};

#endif
