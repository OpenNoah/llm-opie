#include "mylabel.h"
#include <qpainter.h>

void MyLabel::paintEvent( QPaintEvent *e )
{
    if ( !e )
        return;
    if ( m_special ) {
        // The square in the middle
        int x = 0;
        int y = 0;
        int w = width();
        int h = height();
        if ( w > h ) {
            x = ( w - h ) / 2;
            w = h;
        } else {
            y = ( h - w ) / 2;
            h = w;
        }
        QPainter p( this );
        if ( m_focus ) {
            p.setPen( black );
            p.setBrush( QColor( 134, 206, 255 ) );
            p.drawRect( x, y, w, h );
            p.setPen( QPen( foregroundColor() ) );
            p.drawText( x, y, w, h, AlignCenter, text() );
        } else {
            p.fillRect( x, y, w, h, QColor( 134, 206, 255 ) );
            p.setPen( QPen( foregroundColor() ) );
            p.drawText( x, y, w, h, AlignCenter, text() );
        }
    } else {
        QFrame::paintEvent( e );
    }
}

MyLabel::MyLabel( QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    setBackgroundColor( white );
    setAlignment( AlignCenter );
    setFocusPolicy( NoFocus );
    m_special = FALSE;
    m_focus = FALSE;
}

void MyLabel::drawSpecial( bool focus )
{
    m_special = TRUE;
    m_focus = focus;
    update();
}

void MyLabel::drawUsual()
{
    m_special = FALSE;
    m_focus = FALSE;
    update();
}
