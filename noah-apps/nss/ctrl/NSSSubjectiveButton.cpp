#include <stdlib.h>
#include <qpainter.h>
#include "NSSPublic.h"
#include "NSSSubjectiveButton.h"

// RE: not used.
NSSSubjectiveButton::NSSSubjectiveButton( QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    setBackgroundColor( white );
    m_state = 0;
    m_color = blue;
    setFrameStyle( Box );
    m_noPixmap = QPixmap( NSS_PIC( "edit_no.png" ) );
    m_okPixmap = QPixmap( NSS_PIC( "edit_ok.png" ) );
    setFixedSize( 60, 20 );
}

NSSSubjectiveButton::~NSSSubjectiveButton()
{
}

void NSSSubjectiveButton::setState( int state )
{
    m_state = state;
}

void NSSSubjectiveButton::mouseReleaseEvent( QMouseEvent * )
{
    emit clicked();
}

void NSSSubjectiveButton::setFileName( const QString &file )
{
    m_file = file;
}

void NSSSubjectiveButton::setColor( const QColor &color )
{
    m_color = color;
}

void NSSSubjectiveButton::drawContents( QPainter *p )
{
    if ( !p )
        return;
    QSize s = size();
    if ( parentWidget() ) {
        QPixmap back( s );
        back.fill( parentWidget(), x(), y() );
        p->drawPixmap( QPoint( 0, 0 ), back );
    }
    QFont f;
    QFontMetrics fm( f );
    int w = fm.width( text() );
    p->setRasterOp( OrROP );
    p->setPen( m_color );
    p->drawRect( 0, 0, width(), height() );
    p->drawText( 3, 0, w, height(), AlignVCenter, text() );
    if ( m_state == 0 )
        p->drawPixmap( w + 4, 2, m_noPixmap );
    else if ( m_state == 1 )
        p->drawPixmap( w + 4, 2, m_okPixmap );
}
