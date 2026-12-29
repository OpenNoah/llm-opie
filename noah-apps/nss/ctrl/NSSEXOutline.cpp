#include <qpainter.h>
#include "NSSEXOutline.h"

NSSEXOutline::NSSEXOutline( const QPixmap &back, const QPixmap &icon, const QPixmap &open, const QPixmap &close, QWidget *parent )
    : QWidget( parent ), m_bOpen( false ), m_open( open ), m_close( close ), m_back( back ), m_icon( icon ), m_id( -1 )
{
    if ( !m_back.isNull() )
        setFixedSize( m_back.size() );
}

NSSEXOutline::~NSSEXOutline()
{
}

// RE: not called.
void NSSEXOutline::reserved()
{
}

// RE: not called.
bool NSSEXOutline::isOpen() const
{
    return m_bOpen;
}

void NSSEXOutline::setTitle( const QString &title )
{
    m_title = title;
    update();
}

// RE: not called.
void NSSEXOutline::removeChildWidget( QWidget *widget )
{
    m_children.remove( widget );
}

void NSSEXOutline::addChildWidget( QWidget *widget )
{
    m_children.append( widget );
    if ( m_bOpen )
        widget->show();
    else
        widget->hide();
}

void NSSEXOutline::setOpen( bool on )
{
    m_bOpen = on;
    if ( on ) {
        for ( QWidget *widget = m_children.first(); widget; widget = m_children.next() )
            widget->show();
    } else {
        for ( QWidget *widget = m_children.first(); widget; widget = m_children.next() )
            widget->hide();
    }
    repaint();
}

void NSSEXOutline::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
}

void NSSEXOutline::mousePressEvent( QMouseEvent *e )
{
    if ( e->button() & LeftButton ) {
        m_bOpen = !m_bOpen;
        setOpen( m_bOpen );
        emit clicked( m_id );
    }
}

void NSSEXOutline::paintEvent( QPaintEvent *e )
{
    QWidget::paintEvent( e );
    QPainter p( this );
    if ( !m_back.isNull() )
        p.drawPixmap( 0, 0, m_back );
    QPixmap pm;
    if ( m_bOpen )
        pm = m_open;
    else
        pm = m_close;
    if ( !pm.isNull() )
        p.drawPixmap( width() - pm.width() - 6, ( height() - pm.height() ) / 2, pm );
    if ( !m_icon.isNull() )
        p.drawPixmap( 6, ( height() - m_icon.height() ) / 2, m_icon );
    if ( m_title.length() ) {
        p.setPen( QColor( 50, 50, 50 ) );
        int w = m_icon.isNull() ? 0 : m_icon.width();
        p.drawText( w ? w + 12 : 12, 0, width() + w - 18, height(), AlignLeft | AlignVCenter, m_title );
    }
}
