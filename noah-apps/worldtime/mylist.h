#ifndef MYLIST_H
#define MYLIST_H

#include <qlistbox.h>

// The list of the cities, over the whole window.
class MyList : public QListBox
{
public:
    MyList(QWidget *parent = 0, const char *name = 0);

    void show();

protected:
    void focusOutEvent(QFocusEvent *e);
};

#endif
