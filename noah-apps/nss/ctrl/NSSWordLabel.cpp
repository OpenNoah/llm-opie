#include "NSSWordLabel.h"

// RE: not called.
NSSWordLabel::NSSWordLabel( int id, QWidget *parent )
    : QLabel( parent )
{
    m_id = id;
    m_bClicked = false;
    setFrameShape( Panel );
    setFrameShadow( Raised );
    setClicked( m_bClicked );
}

NSSWordLabel::NSSWordLabel( int id, const QString &text, QWidget *parent )
    : QLabel( text, parent )
{
    m_id = id;
    m_bClicked = false;
    setFrameShape( Panel );
    setFrameShadow( Raised );
    QPalette pal = palette();
    pal.setColor( QColorGroup::Background, !m_bClicked ? QColor( 224, 224, 224 ) : QColor( 193, 239, 249 ) );
    QWidget::setPalette( pal );
    QFrame::setMargin( 6 );
}

NSSWordLabel::~NSSWordLabel()
{
}

void NSSWordLabel::setClicked( bool on )
{
    m_bClicked = on;
    QPalette pal = palette();
    pal.setColor( QColorGroup::Background, !m_bClicked ? QColor( 224, 224, 224 ) : QColor( 193, 239, 249 ) );
    setPalette( pal );
}

void NSSWordLabel::mousePressEvent( QMouseEvent *e )
{
    if ( e->button() & LeftButton ) {
        emit clicked( m_id, !m_bClicked );
        setClicked( !m_bClicked );
    }
    QWidget::mousePressEvent( e );
}
