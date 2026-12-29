#include <stdio.h>
#include <qpainter.h>
#include "NSSLabelButton.h"

NSSLabelButton::NSSLabelButton( const QPixmap &normal, const QPixmap &hit, QWidget *parent, const char *name )
    : NSSPushButton( normal, hit, parent, name )
{
    m_region = QRegion( rect() );
    m_number = 0;
    setBackgroundMode( NoBackground );
}

// RE: not called.
NSSLabelButton::NSSLabelButton( QWidget *parent, const char *name, WFlags flags )
    : NSSPushButton( parent, name, flags )
{
    m_region = QRegion( rect() );
    QFont f = font();
    f.setWeight( QFont::Bold );
    setFont( f );
    setBackgroundMode( NoBackground );
}

NSSLabelButton::~NSSLabelButton()
{
}

void NSSLabelButton::setNumberRects( const QRect &r0, const QRect &r1, const QRect &r2, const QRect &r3 )
{
    m_rects[0] = r0;
    m_rects[1] = r1;
    m_rects[2] = r2;
    m_rects[3] = r3;
}

void NSSLabelButton::setNumber( int number )
{
    m_number = number % 10000;
    update();
}

void NSSLabelButton::paintEvent( QPaintEvent * )
{
    QPixmap pm( width(), height() );
    QPainter p( &pm );
    drawButton( &p );
    char digits[8];
    sprintf( digits, "%04d", m_number );
    for ( int i = 0; i < 4; i++ ) {
        char digit[2] = { digits[i], 0 };
        p.setPen( QPen( red, 6, SolidLine ) );
        p.drawText( m_rects[i], AlignCenter, digit );
    }
    QPainter q( this );
    q.drawPixmap( 0, 0, pm );
}

// RE: not called.
void NSSLabelButton::setHitRegion( const QRegion &region )
{
    m_region = region;
}

bool NSSLabelButton::hitButton( const QPoint &pos ) const
{
    return m_region.contains( pos );
}
