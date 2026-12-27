// MyListView: the list of the course files; the left and right keys go on to the window.

#ifndef MYLISTVIEW_H
#define MYLISTVIEW_H

#include <qlistview.h>

class MyListView : public QListView
{
public:
    MyListView(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MyListView();

protected:
    void keyPressEvent(QKeyEvent *e);
};

#endif
