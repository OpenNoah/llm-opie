/*
 * NMSlider -- see nmslider.h. The track, the filled groove, the knob and the tick marks are
 * drawn from the system settings images; paintEvent draws into an offscreen pixmap and
 * blits it.
 */
#include "nmslider.h"

#include <qpainter.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qevent.h>
#include <qtopia/resource.h>

NMSlider::NMSlider( QWidget *parent, const char *name, int min, int max )
    : QWidget( parent, name ), m_min( min ), m_max( max ), m_value( ( min + max ) / 2 )
{
}

NMSlider::~NMSlider()
{
}

void NMSlider::setValue( int value )
{
    int v = m_min;
    if ( value < m_min || ( v = m_max, v < value ) ) {
        m_value = v;
        return;
    }
    m_value = value;
}

void NMSlider::mouseMoveEvent( QMouseEvent *e )
{
    int w = width();
    int v = m_min + ( ( ( m_max - m_min ) + 1 ) * e->x() ) / w;
    if ( v == m_value )
        return;
    setValue( v );
    update();
    emit clicked( m_value );
}

void NMSlider::mousePressEvent( QMouseEvent *e )
{
    int w = width();
    int v = m_min + ( ( ( m_max - m_min ) + 1 ) * e->x() ) / w;
    if ( v == m_value )
        return;
    setValue( v );
    update();
}

void NMSlider::mouseReleaseEvent( QMouseEvent *e )
{
    // Audit 2026-12-15 (libnm 3): the vendor calls mousePressEvent(e) through
    // the vtable (slot 0xf8 = NMSlider::mousePressEvent, 0x359d4..0x359e4) and
    // then emits clicked(m_value); ours called releaseMouse() (which does not
    // update the value to the release position).
    mousePressEvent( e );
    emit clicked( m_value );
}

void NMSlider::paintEvent( QPaintEvent *e )
{
    QRect r = e->rect();
    int x = r.x();
    int y = r.y();
    int w = r.width();
    int h = r.height();

    QPixmap buffer( QSize( w, h ), -1, QPixmap::DefaultOptim );
    buffer.fill( this, x, y );

    QPainter p( &buffer );
    p.translate( -x, -y );
    paintContent( p );
    p.end();

    bitBlt( this, x, y, &buffer, 0, 0, -1, -1, CopyROP, FALSE );
}

// Not identical: registers only.
void NMSlider::paintContent( QPainter &p )
{
    QPixmap groove0 = Resource::loadPixmap( "/np1000/systemsettings/slider_groove_0.png" );
    QImage groove1 = Resource::loadImage( "/np1000/systemsettings/slider_groove_1.png" );
    QPixmap knob = Resource::loadPixmap( "/np1000/systemsettings/slider.png" );
    QPixmap tick0 = Resource::loadPixmap( "/np1000/systemsettings/slider_tick_0.png" );
    QPixmap tick1 = Resource::loadPixmap( "/np1000/systemsettings/slider_tick_1.png" );

    p.drawPixmap( knob.width() / 3, height() / 3 + ( height() / 3 - groove0.height() ) / 2,
                  groove0, 0, 0, -1, -1 );

    int fill = ( width() - ( knob.width() << 1 ) / 3 ) * ( m_value - m_min ) / ( m_max - m_min );
    if ( fill >= 0 ) {
        if ( fill != 0 ) {
            groove1 = groove1.smoothScale( fill, groove1.height() );
            p.drawImage( knob.width() / 3, height() / 3 + ( height() / 3 - groove1.height() ) / 2,
                         groove1, 0, 0, -1, -1 );
        }
    }

    int step = ( ( ( rect().right() - rect().left() ) - ( knob.width() << 1 ) / 3 ) - 3 )
               / ( m_max - m_min );
    for ( int i = m_min; i <= m_max; i++ )
        p.drawPixmap( step * ( i - m_min ) + knob.width() / 3 + 2,
                      ( height() * 2 ) / 3 + ( height() / 3 - tick0.height() ) / 2,
                      tick0, 0, 0, -1, -1 );

    int x = step * ( m_value - m_min ) + knob.width() / 3 + 2;
    // Vendor quirk: centred by the height of the other tick.
    p.drawPixmap( x, ( height() * 2 ) / 3 + ( height() / 3 - tick0.height() ) / 2, tick1,
                  0, 0, -1, -1 );
    p.drawPixmap( x - knob.width() / 2, height() / 3 + ( height() / 3 - knob.height() ) / 2,
                  knob, 0, 0, -1, -1 );

    // Audit 2026-12-15 (libnm 4): the vendor aligns the label/value vertically
    // centred (li v0,33 / li v0,34 = AlignLeft|AlignVCenter / AlignRight|
    // AlignVCenter, 0x3652c/0x365a8); ours used AlignTop (9/10).
    p.drawText( 0, 0, width(), 20, AlignLeft | AlignVCenter, m_label );
    p.drawText( 0, 0, width(), 20, AlignRight | AlignVCenter, QString( "%1" ).arg( m_value ) );
}

#include "nmslider.moc"
