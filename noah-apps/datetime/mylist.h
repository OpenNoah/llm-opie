// A menu: goes away with the focus.
#ifndef MYLIST_H
#define MYLIST_H

#include <qlistbox.h>

class MyList : public QListBox
{
public:
    MyList( QWidget *parent = 0, const char *name = 0 );
    void show();

protected:
    void focusOutEvent( QFocusEvent *e );
};

#endif
