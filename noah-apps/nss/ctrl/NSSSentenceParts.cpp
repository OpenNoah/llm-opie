#include <qlayout.h>
#include <qpainter.h>
#include "NSSSentenceParts.h"
#include "mycdqlabel.h"

int NSSSentenceParts::static_index = 0;

NSSSentenceParts::NSSSentenceParts( QWidget *parent )
    : QFrame( parent )
{
    setFrameShape( Panel );
    setFrameShadow( Raised );
    initUI();
    setActive( true );
}

NSSSentenceParts::~NSSSentenceParts()
{
}

void NSSSentenceParts::initUI()
{
    m_pId = new NSSSentenceIDLabel( this );
    connect( m_pId, SIGNAL( clicked(int) ), this, SIGNAL( clicked(int) ) );
    m_pText = new MyCDQLabel( this );
    m_pText->setTextFormat( RichText );
    m_pText->setAutoResize( true );
    m_pText->installEventFilter( this );
    QHBoxLayout *layout = new QHBoxLayout( this );
    layout->addWidget( m_pId );
    layout->addWidget( m_pText );
}

void NSSSentenceParts::setContent( int id, const QString &text )
{
    m_pId->setIndex( static_index );
    m_pText->setText( text );
    static_index++;
    m_id = id;
}

void NSSSentenceParts::setActive( bool on )
{
    m_pId->setActive( on );
    m_pText->setBackgroundColor( on ? QColor( 193, 239, 249 ) : QColor( 224, 224, 224 ) );
}

bool NSSSentenceParts::eventFilter( QObject *o, QEvent *e )
{
    if ( o == m_pText && e->type() == QEvent::MouseButtonRelease && m_pId->isActive() ) {
        if ( ( (QMouseEvent *)e )->button() == LeftButton ) {
            if ( ( (QWidget *)o )->rect().contains( ( (QMouseEvent *)e )->pos() ) ) {
                emit clicked( m_pId->index() );
                return true;
            }
        }
    }
    return QObject::eventFilter( o, e );
}

NSSSentenceIDLabel::NSSSentenceIDLabel( QWidget *parent )
    : QFrame( parent ), m_index( -1 ), m_bActive( true )
{
    setBackgroundColor( QColor( 204, 204, 204 ) );
    setFixedWidth( 32 );
    setMinimumHeight( 32 );
}

NSSSentenceIDLabel::~NSSSentenceIDLabel()
{
}

void NSSSentenceIDLabel::mouseReleaseEvent( QMouseEvent *e )
{
    if ( ( e->button() & LeftButton ) && m_bActive )
        emit clicked( m_index );
    QWidget::mouseReleaseEvent( e );
}

void NSSSentenceIDLabel::paintEvent( QPaintEvent *e )
{
    QFrame::paintEvent( e );
    QPainter p( this );
    QBrush brush = p.brush();
    QPen pen = p.pen();
    if ( m_bActive ) {
        p.setPen( QColor( 123, 123, 192 ) );
        p.setBrush( QColor( 123, 123, 192 ) );
    } else {
        p.setPen( QColor( 160, 160, 160 ) );
        p.setBrush( QColor( 160, 160, 160 ) );
    }
    p.drawEllipse( 6, 6, 20, 20 );
    p.setPen( white );
    p.drawText( 6, 6, 20, 20, AlignCenter, QString::number( m_index + 1 ) );
    p.setPen( pen );
    p.setBrush( brush );
}
