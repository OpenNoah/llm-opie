#include <qpainter.h>
#include "NSSPublic.h"
#include "NSSVerticalLabel.h"

NSSVerticalLabel::NSSVerticalLabel( QWidget *parent, const char *name )
    : QLabel( parent, name )
{
    m_color = black;
}

NSSVerticalLabel::~NSSVerticalLabel()
{
}

void NSSVerticalLabel::setLineColor( const QColor &color )
{
    m_color = color;
}

void NSSVerticalLabel::drawContents( QPainter *p )
{
    if ( !p )
        return;
    QSize s = size();
    if ( parentWidget() ) {
        QPixmap back( s );
        back.fill( parentWidget(), x(), y() );
        p->drawPixmap( QPoint( 0, 0 ), back );
    }
    p->setRasterOp( OrROP );
    p->setPen( m_color );
    p->fillRect( 1, 0, 1, height(), m_color );
}
