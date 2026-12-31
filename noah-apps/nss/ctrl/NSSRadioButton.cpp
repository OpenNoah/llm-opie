#include <iostream>
#include <qpainter.h>
#include <qpixmap.h>
#include <qsimplerichtext.h>
#include <qstyle.h>
#include "NSSRadioButton.h"

// RE: neither the constructors nor the class are used.
NSSRadioButton::NSSRadioButton( QWidget *parent, const char *name )
    : QRadioButton( parent, name )
{
    if ( parent ) {
        setBackgroundColor( parent->backgroundColor() );
        setBackgroundOrigin( ParentOrigin );
    }
    m_text = "";
}

NSSRadioButton::NSSRadioButton( const QString &text, QWidget *parent, const char *name )
    : QRadioButton( text, parent, name )
{
    if ( parent ) {
        setBackgroundColor( parent->backgroundColor() );
        setBackgroundOrigin( ParentOrigin );
    }
    m_text = text;
}

NSSRadioButton::~NSSRadioButton()
{
}

void NSSRadioButton::setText( const QString &text )
{
    m_text = text;
}

void NSSRadioButton::drawButton( QPainter *p )
{
    if ( !p )
        return;
    QSize s = size();
    if ( parentWidget() ) {
        QPixmap back( s );
        back.fill( parentWidget(), x(), y() );
        p->drawPixmap( QPoint( 0, 0 ), back );
    }
    QFontMetrics fm( fontMetrics() );
    QSize ts = fm.size( ShowPrefix, text() );
    QSize is = style().exclusiveIndicatorSize();
    int top = ( height() - ts.height() + fm.height() - is.height() ) / 2;
    const QColorGroup &group = colorGroup();
    style().drawExclusiveIndicator( p, 0, top, s.width(), s.height(), group, isOn(), isDown(), isEnabled() );
    QRect r( 0, 0, s.width(), s.height() );
    QSimpleRichText *rich = new QSimpleRichText( m_text, font() );
    rich->setWidth( 10 );
    rich->setWidth( p, r.width() );
    QColorGroup cg = colorGroup();
    if ( style() == WindowsStyle && !isEnabled() )
        cg.setColor( QColorGroup::Text, gray );
    rich->draw( p, r.x() + 25, r.y(), r, cg );
    delete rich;
}
