/* VIcon2Button -- see vicon2button.h. */
#include "vicon2button.h"

#include <qpainter.h>

VIcon2Button::VIcon2Button( QString icon, QString iconOn, QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f ), m_pressed( false ), m_icon( 0 ), m_iconOn( 0 )
{
    m_icon = new QPixmap( icon );
    m_iconOn = new QPixmap( iconOn );
    setBackgroundMode( NoBackground );
    setFixedSize( m_icon->width(), m_icon->height() );
}

VIcon2Button::~VIcon2Button()
{
    if ( m_icon )
        delete m_icon;
    m_icon = 0;
    if ( m_iconOn )
        delete m_iconOn;
    m_iconOn = 0;
}

void VIcon2Button::paintEvent( QPaintEvent *e )
{
    QRect r = e->rect();
    QPixmap pix( r.size() );
    if ( parentWidget() ) {
        QPoint p = mapToParent( QPoint( 0, 0 ) );
        pix.fill( parentWidget(), p.x(), p.y() );
    } else {
        pix.fill( white );
    }
    QPainter p( &pix );
    p.translate( -r.x(), -r.y() );
    QPixmap *icon;
    if ( !m_pressed )
        icon = m_icon;
    else
        icon = m_iconOn;
    if ( icon )
        p.drawPixmap( ( width() - icon->width() ) / 2, ( height() - icon->height() ) / 2, *icon );
    p.end();
    bitBlt( this, r.x(), r.y(), &pix );
}

void VIcon2Button::mouseReleaseEvent( QMouseEvent * )
{
    m_pressed = false;
    update();
    emit clicked();
}

void VIcon2Button::mousePressEvent( QMouseEvent * )
{
    m_pressed = true;
    update();
}
