#include <iostream>
#include <qpainter.h>
#include <qsimplerichtext.h>
#include "../../noah-libs/libnm/nmcheckbox.h"
#include "MyCheckBox.h"
#include "NSSPublic.h"

// RE: not used.
MyCheckBox::MyCheckBox( QWidget *parent, const char *name )
    : QCheckBox( parent, name )
{
    m_text = "";
}

MyCheckBox::~MyCheckBox()
{
}

// RE: not called, the name is not known.
void MyCheckBox::setContent( const QString &text )
{
    m_text = text;
    int length = text.length();
    int n = 0;
    for ( int i = 0; i < length; i++ ) {
        uint c = text[i].unicode();
        if ( c == 0 )
            break;
        if ( c < 0x80 )
            n++;
        else
            n += 2;
    }
    setFixedSize( n * 8 + 15, 25 );
}

void MyCheckBox::drawButton( QPainter *p )
{
    if ( !p )
        return;
    QSize s = size();
    if ( parentWidget() ) {
        QPixmap back( s );
        back.fill( parentWidget(), x(), y() );
        p->drawPixmap( QPoint( 0, 0 ), back );
    }
    int top = 5;
    if ( "" != m_text ) {
        QRect r( 0, 0, s.width(), s.height() );
        QSimpleRichText *rich = new QSimpleRichText( m_text, font() );
        rich->setWidth( p, r.width() );
        QColorGroup cg = colorGroup();
        if ( style() == WindowsStyle && !isEnabled() )
            cg.setColor( QColorGroup::Text, gray );
        rich->draw( p, r.x() + 30, r.y(), r, cg );
        int h = rich->height();
        if ( h < 25 )
            h = 25;
        setFixedSize( rich->widthUsed() + 40, h );
        delete rich;
        if ( h > 25 )
            top = ( h - 10 ) / 2;
    }
    style().drawIndicator( p, 10, top, s.width(), s.height(), colorGroup(), state(), isDown(), isEnabled() );
}
