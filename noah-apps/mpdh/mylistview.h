#ifndef MYLISTVIEW_H
#define MYLISTVIEW_H

#include <qlistview.h>

// Not used.
class MylistView : public QListView
{
public:
    MylistView(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~MylistView();

protected:
    void keyPressEvent(QKeyEvent *e);
};

#endif
