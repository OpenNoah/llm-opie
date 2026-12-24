#include "mybutton.h"
#include <qpainter.h>

MyButton::MyButton( const QString &normal, const QString &down, const QString &disabled, const QString &text, QWidget *parent, const char *name )
    : QPushButton( parent, name )
{
    if ( normal == QString::null )
        m_normal = QPixmap();
    else
        m_normal = QPixmap( normal );
    if ( down == QString::null )
        m_down = QPixmap();
    else
        m_down = QPixmap( down );
    if ( disabled == QString::null )
        m_disabled = QPixmap();
    else
        m_disabled = QPixmap( disabled );
    m_text = text;
}

void MyButton::drawButton( QPainter *p )
{
    int w = width();
    int h = height();
    if ( isEnabled() ) {
        if ( isDown() ) {
            if ( m_down.isNull() )
                QPushButton::drawButton( p );
            else
                p->drawPixmap( 0, 0, m_down );
        } else {
            if ( m_normal.isNull() )
                QPushButton::drawButton( p );
            else
                p->drawPixmap( 0, 0, m_normal );
        }
    } else {
        if ( m_disabled.isNull() ) {
            p->drawPixmap( 0, 0, m_normal );
            p->setPen( gray );
            p->drawText( 0, 0, w, h, AlignCenter, m_text );
        } else {
            p->drawPixmap( 0, 0, m_disabled );
        }
    }
}
