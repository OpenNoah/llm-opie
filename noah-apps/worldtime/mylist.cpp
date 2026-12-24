#include <qpalette.h>
#include "mylist.h"

MyList::MyList(QWidget *parent, const char *name)
    : QListBox(parent, name)
{
    hide();
    setFrameStyle(QFrame::NoFrame);
    QPalette pal(palette());
    pal.setColor(QColorGroup::Base, QColor(221, 225, 230));
    pal.setColor(QColorGroup::Highlight, QColor(167, 172, 176));
    setPalette(pal);
}

void MyList::focusOutEvent(QFocusEvent *e)
{
    if (e)
        QListBox::focusOutEvent(e);
}

void MyList::show()
{
    setFocus();
    QListBox::show();
}
