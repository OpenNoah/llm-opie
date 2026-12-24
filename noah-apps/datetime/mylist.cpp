#include "mylist.h"

MyList::MyList( QWidget *parent, const char *name )
    : QListBox( parent, name )
{
    setScrollBar( FALSE );
    setFrameStyle( QFrame::Box | QFrame::Plain );
    setLineWidth( 1 );
}

void MyList::show()
{
    setFocus();
    QScrollView::show();
}

void MyList::focusOutEvent( QFocusEvent *e )
{
    if ( !e )
        return;
    hide();
}
