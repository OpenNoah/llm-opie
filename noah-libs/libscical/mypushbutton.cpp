/*
 * MyPushButton -- see mypushbutton.h.
 */
#include "mypushbutton.h"

MyPushButton::MyPushButton( const QString &text, QWidget *parent, const char *name )
    : QPushButton( text, parent, name )
{
    // RE: fixed size 30x23 (setFixedSize(0x1e, 0x17) in both constructor copies).
    setFixedSize( 30, 23 );
}
