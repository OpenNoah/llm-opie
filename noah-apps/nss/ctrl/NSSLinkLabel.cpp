#include <qpainter.h>
#include <qscrollbar.h>
#include <qscrollview.h>
#include "NSSLinkLabel.h"

NSSLinkLabel::NSSLinkLabel( QWidget *parent )
    : QWidget( parent ), m_pTarget( 0 )
{
}

NSSLinkLabel::~NSSLinkLabel()
{
}

void NSSLinkLabel::setText( const QString &text, QWidget *target )
{
    m_text = text;
    m_pTarget = target;
    repaint( 0, 0, width(), height() );
}

QSize NSSLinkLabel::sizeHint() const
{
    QPainter p( this );
    QFontMetrics fm = p.fontMetrics();
    return QSize( fm.width( m_text ), fm.height() + fm.ascent() );
}

void NSSLinkLabel::paintEvent( QPaintEvent * )
{
    QPainter p( this );
    QPen pen = p.pen();
    p.setPen( blue );
    QFontMetrics fm = p.fontMetrics();
    p.drawText( 0, fm.height(), m_text );
    p.drawLine( 0, fm.height() + 2, fm.width( m_text ), fm.height() + 2 );
    p.setPen( pen );
}

void NSSLinkLabel::mousePressEvent( QMouseEvent *e )
{
    if ( e->button() & LeftButton )
        gotoMove();
}

void NSSLinkLabel::gotoMove()
{
    if ( !m_pTarget )
        return;
    QWidget *w = this;
    while ( ( w = w->parentWidget() ) && !w->inherits( "QScrollView" ) )
        ;
    if ( w ) {
        QScrollView *view = (QScrollView *)w;
        QPoint pos = view->viewportToContents( m_pTarget->mapTo( view->viewport(), QPoint( 0, 0 ) ) );
        int height = view->viewport()->height();
        if ( height - ( view->contentsHeight() - pos.y() ) >= 0 )
            view->verticalScrollBar()->setValue( view->verticalScrollBar()->maxValue() );
        else
            view->verticalScrollBar()->setValue( pos.y() );
    }
}
