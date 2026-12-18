/*
 * RingConfirmBox -- see ringconfirmbox.h. Approximate bodies (RE open items).
 */
#include "ringconfirmbox.h"
#include "rcbbutton.h"

#include <qlabel.h>
#include <qtimer.h>
#include <qpainter.h>
#include <qevent.h>
#include <qtopia/resource.h>

RingConfirmBox::RingConfirmBox( QWidget *parent, const char *name, uint f )
    : QWidget( parent, name, f )
{
    m_result = ButtonNone;
    m_autoClose = FALSE;
    m_autoDelete = FALSE;
    m_autoStopRing = FALSE;

    m_timer = new QTimer( this, "ring confirm timer" );
    m_ringTimer = new QTimer( this, "ring timer" );
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( procTimeout() ) );
    connect( m_ringTimer, SIGNAL( timeout() ), this, SLOT( procStopRing() ) );

    m_icon = new QLabel( this, 0 );
    m_text = new QLabel( this, 0 );
    for ( int i = 0; i < 3; i++ ) {
        m_buttons[ i ] = new RCBButton( this, 0 );
        m_buttons[ i ]->hide();
    }
    connect( m_buttons[ 0 ], SIGNAL( clicked() ), this, SLOT( procButton0Clicked() ) );
    connect( m_buttons[ 1 ], SIGNAL( clicked() ), this, SLOT( procButton1Clicked() ) );
    connect( m_buttons[ 2 ], SIGNAL( clicked() ), this, SLOT( procButton2Clicked() ) );
    setBackgroundMode( PaletteBase );
}

RingConfirmBox::~RingConfirmBox()
{
}

void RingConfirmBox::setAutoClose( bool on )
{
    m_autoClose = on;
}

void RingConfirmBox::setAutoDelete( bool on )
{
    m_autoDelete = on;
}

void RingConfirmBox::setAutoStopRing( bool on )
{
    m_autoStopRing = on;
}

void RingConfirmBox::setButton( Button b, const QString &text, const QObject *receiver,
                                const char *slot )
{
    RCBButton *btn = m_buttons[ b ];
    btn->setText( text );
    if ( receiver )
        connect( btn, SIGNAL( clicked() ), receiver, slot );
    btn->show();
}

void RingConfirmBox::setButtons( const QString &b0, const QString &b1 )
{
    setButton( Button0, b0, this, SLOT( procOk() ) );
    setButton( Button1, b1, this, SLOT( procCancel() ) );
}

void RingConfirmBox::setCustomBgPixmap( QPixmap pm )
{
    m_bgPixmap = pm;
}

void RingConfirmBox::setIconImage( const QPixmap &pm )
{
    m_icon->setPixmap( pm );
}

void RingConfirmBox::setIconImage( const QString &path )
{
    m_icon->setPixmap( Resource::loadPixmap( path ) );
}

void RingConfirmBox::setIcon( Icon )
{
}

void RingConfirmBox::setImage( const QString &path )
{
    m_bgPixmap = Resource::loadPixmap( path );
}

void RingConfirmBox::setRing( const QString &path, bool )
{
    m_ringPath = path;
}

void RingConfirmBox::setRingTimer( int ms )
{
    m_ringTimer->start( ms, TRUE );
}

void RingConfirmBox::setText( const QString &text )
{
    m_text->setText( text );
    adjustForm();
}

void RingConfirmBox::setTimer( int ms )
{
    m_timer->start( ms, TRUE );
}

void RingConfirmBox::show()
{
    adjustForm();
    QWidget::show();
}

void RingConfirmBox::close()
{
    emit preClose( QCString() );
    QWidget::close( FALSE );
}

bool RingConfirmBox::isGrabable()
{
    return TRUE;
}

void RingConfirmBox::preShow( bool )
{
}

void RingConfirmBox::procAppActive()
{
}

void RingConfirmBox::procAppDeactive()
{
}

void RingConfirmBox::procAutoDelete()
{
    if ( m_autoDelete )
        delete this;
}

void RingConfirmBox::procButton0Clicked()
{
    procButtonEvent( Button0 );
}

void RingConfirmBox::procButton1Clicked()
{
    procButtonEvent( Button1 );
}

void RingConfirmBox::procButton2Clicked()
{
    procButtonEvent( Button2 );
}

void RingConfirmBox::procButtonEvent( Button b )
{
    m_result = b;
    if ( m_autoStopRing )
        procStopRing();
    if ( b == Button0 )
        emit accepted();
    else
        emit rejected();
    if ( m_autoClose )
        close();
}

void RingConfirmBox::procCancel()
{
    procButtonEvent( Button1 );
}

void RingConfirmBox::procOk()
{
    procButtonEvent( Button0 );
}

// Vendor 0x2b648: `jr ra; nop` — empty (2026-12-18 review; was m_ringTimer->stop()).
void RingConfirmBox::procStopRing()
{
}

void RingConfirmBox::procSystemMsg( const QCString &, const QArray<char> & )
{
}

void RingConfirmBox::procTimeout()
{
    procButtonEvent( Button1 );
}

bool RingConfirmBox::event( QEvent *e )
{
    return QWidget::event( e );
}

void RingConfirmBox::keyPressEvent( QKeyEvent *e )
{
    QWidget::keyPressEvent( e );
}

void RingConfirmBox::mousePressEvent( QMouseEvent *e )
{
    QWidget::mousePressEvent( e );
}

void RingConfirmBox::mouseReleaseEvent( QMouseEvent *e )
{
    QWidget::mouseReleaseEvent( e );
}

void RingConfirmBox::adjustForm()
{
    // RE open item: the vendor's layout (adjustForm/adjustString) is not reconstructed.
    m_text->setGeometry( 0, 0, width(), height() );
}

QString RingConfirmBox::adjustString( const QString &s, QFont, int, int )
{
    return s;
}

#include "ringconfirmbox.moc"
