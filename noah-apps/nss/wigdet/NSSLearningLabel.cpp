#include <iostream>
#include <stdlib.h>
#include <qpainter.h>
#include "NSSLearningLabel.h"
#include "NSSPublic.h"

NSSLearningLabel::NSSLearningLabel( QWidget *parent, const char *name )
    : MyCDQLabel( parent, name )
{
    m_line = NOLINE;
    m_color = QColor( (QRgb)0 );
    setAlignment( AlignCenter );
    setTextFormat( RichText );
}

NSSLearningLabel::~NSSLearningLabel()
{
}

void NSSLearningLabel::setLine( int line )
{
    m_line = line;
}

void NSSLearningLabel::setLabelColor( const QColor &color )
{
    m_color = color;
}

void NSSLearningLabel::mouseReleaseEvent( QMouseEvent * )
{
    emit clicked();
}

QPixmap NSSLearningLabel::getImage()
{
    return m_image;
}

void NSSLearningLabel::setImage( QString name )
{
    m_image = QPixmap( NSS_PIC( name + ".png" ) );
    setFixedSize( m_image.size() );
}

void NSSLearningLabel::drawContents( QPainter *p )
{
    if ( !p )
        return;
    QSize s = size();
    if ( parentWidget() ) {
        QPixmap back( s );
        back.fill( parentWidget(), x(), y() );
        p->drawPixmap( QPoint( 0, 0 ), back );
    }
    QFont font;
    QFontMetrics fm( font );
    int w = fm.width( text() );
    p->drawPixmap( 0, 0, m_image );
    p->setRasterOp( OrROP );
    p->setPen( m_color );
    if ( m_line == RECTANGLE ) {
        p->drawRect( 0, 0, width(), height() );
        p->drawText( 0, 0, w, height(), AlignVCenter, text() );
    }
    else if ( m_line == TITLE ) {
        p->setFont( QFont( "Noah", 24, QFont::Bold ) );
        p->drawText( 0, 0, width(), height(), AlignCenter, text() );
    }
    else if ( m_line == UNDERLINE ) {
        QPen pen( DotLine );
        p->setPen( pen );
        p->drawLine( 0, height() - 1, 650, height() - 1 );
        p->drawText( 0, 0, w, height(), AlignVCenter, text() );
    }
    else
        p->drawText( 0, 0, w, height(), AlignVCenter, text() );
}

// RE: empty, not called.
void NSSLearningLabel::adjust()
{
}
