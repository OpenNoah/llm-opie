#include <time.h>
#include <qapplication.h>
#include <qfontmetrics.h>
#include <qimage.h>
#include <qpainter.h>
#include <qtimer.h>
#include "NSSPushButton.h"

extern QPoint qt_backgroundOffset( const QWidget * );

NSSPushButton::NSSPushButton( const QPixmap &normal, const QPixmap &hit, QWidget *parent, const char *name )
    : QButton( parent, name ), m_normal( normal ), m_hit( hit ), m_bNoFrame( true )
{
    m_iHitTop = -1;
    m_iId = -1;
    m_bHideText = false;
    setFocusPolicy( NoFocus );
    connect( this, SIGNAL( clicked() ), this, SLOT( tmpclicked() ) );
    connect( this, SIGNAL( pressed() ), this, SLOT( tmppressed() ) );
    connect( this, SIGNAL( released() ), this, SLOT( tmpreleased() ) );
    m_pTimer = new QTimer( this );
    connect( m_pTimer, SIGNAL( timeout() ), this, SLOT( showFous() ) );
    if ( !normal.isNull() )
        setFixedSize( normal.width(), normal.height() );
    setBackgroundMode( NoBackground );
}

NSSPushButton::NSSPushButton( QWidget *parent, const char *name, uint flags )
    : QButton( parent, name, flags ), m_bNoFrame( true )
{
    m_iHitTop = -1;
    m_iId = -1;
    m_bHideText = false;
    setFocusPolicy( NoFocus );
    connect( this, SIGNAL( clicked() ), this, SLOT( tmpclicked() ) );
    connect( this, SIGNAL( pressed() ), this, SLOT( tmppressed() ) );
    connect( this, SIGNAL( released() ), this, SLOT( tmpreleased() ) );
    m_pTimer = new QTimer( this );
    connect( m_pTimer, SIGNAL( timeout() ), this, SLOT( showFous() ) );
    setBackgroundMode( NoBackground );
    setMouseTracking( true );
}

NSSPushButton::~NSSPushButton()
{
}

void NSSPushButton::setNormalPixmap( const QPixmap &pm )
{
    m_normal = pm;
    if ( !m_normal.isNull() )
        setFixedSize( m_normal.width(), m_normal.height() );
    update();
}

void NSSPushButton::setHitPixmap( const QPixmap &pm )
{
    m_hit = pm;
}

void NSSPushButton::setGrayPixmap( const QPixmap &pm )
{
    m_gray = pm;
    update();
}

void NSSPushButton::setBackgroundPixmap( const QPixmap &pm )
{
    m_background = pm;
}

void NSSPushButton::setTextColor( const QColor &color )
{
    QPalette pal = palette();
    pal.setColor( QColorGroup::Foreground, color );
    setPalette( pal );
}

void NSSPushButton::setText( const QString &text )
{
    m_text = text;
    if ( m_normal.isNull() ) {
        QFontMetrics fm( font() );
        int w = fm.width( m_text );
        int h = fm.height();
        setFixedSize( w + 6, h + 6 );
    }
    update();
}

// RE: not called.
void NSSPushButton::setTextRect( int x, int y, int w, int h )
{
    m_textRect = QRect( x, y, w, h );
}

// RE: not called.
void NSSPushButton::setTextRect( QRect rect )
{
    m_textRect = rect;
}

// RE: not called.
void NSSPushButton::setHitTop( int top )
{
    m_iHitTop = top;
}

// RE: not called.
void NSSPushButton::setNoFocusFrame( bool on )
{
    m_bNoFrame = on;
}

// RE: not called.
void NSSPushButton::setButtonId( int id )
{
    m_iId = id;
}

// RE: not called.
int NSSPushButton::buttonId() const
{
    return m_iId;
}

void NSSPushButton::setToggleButton( bool on )
{
    QButton::setToggleButton( on );
}

void NSSPushButton::setOn( bool on )
{
    if ( isToggleButton() )
        setState( on ? On : Off );
}

void NSSPushButton::toggle()
{
    if ( isToggleButton() )
        setState( isOn() ? Off : On );
}

void NSSPushButton::tmpclicked()
{
    emit play( m_iId );
}

void NSSPushButton::tmppressed()
{
    emit playpressed( m_iId );
}

void NSSPushButton::tmpreleased()
{
    emit playreleased( m_iId );
}

bool NSSPushButton::hitButton( const QPoint &pos ) const
{
    QRect r = rect();
    if ( m_iHitTop <= 0 || m_iHitTop >= height() )
        return r.contains( pos );
    r.setTop( m_iHitTop );
    return r.contains( pos );
}

void NSSPushButton::mouseMoveEvent( QMouseEvent *e )
{
    QButton::mouseMoveEvent( e );
    if ( focusPolicy() != NoFocus )
        setFocus();
}

void NSSPushButton::focusInEvent( QFocusEvent *e )
{
    QButton::focusInEvent( e );
    if ( !m_bNoFrame ) {
        m_pTimer->start( 300 );
        showFous();
    }
}

void NSSPushButton::focusOutEvent( QFocusEvent *e )
{
    QButton::focusOutEvent( e );
    if ( !m_bNoFrame )
        m_pTimer->stop();
}

void NSSPushButton::keyReleaseEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Return )
        emit clicked();
    QButton::keyReleaseEvent( e );
}

// A frame in another colour each second.
void NSSPushButton::showFous()
{
    QColor colors[8] = { black, white, red, green, blue, cyan, magenta, yellow };
    QPainter p( this );
    if ( hasFocus() ) {
        QPen old = p.pen();
        QPen pen( colors[time( 0 ) % 8], 1, DashLine );
        p.setPen( pen );
        QRect r = rect();
        p.drawRoundRect( 8, 8, r.width() - 16, r.height() - 16, 10, 10 );
        p.drawRoundRect( 7, 7, r.width() - 14, r.height() - 14, 10, 10 );
        p.setPen( old );
    }
}

void NSSPushButton::drawButtonLabel( QPainter * )
{
}

void NSSPushButton::drawButton( QPainter *p )
{
    QPixmap buffer( width(), height() );
    QPainter *painter = new QPainter( &buffer );
    if ( !m_background.isNull() ) {
        QPoint offset = qt_backgroundOffset( this );
        painter->drawTiledPixmap( 0, 0, width(), height(), m_background, offset.x(), offset.y() );
    } else if ( parentWidget() ) {
        QPixmap back( QSize( width(), height() ) );
        back.fill( parentWidget(), x(), y() );
        painter->drawPixmap( QPoint( 0, 0 ), back );
    } else
        painter->fillRect( 0, 0, width(), height(), backgroundColor() );
    if ( !isEnabled() ) {
        if ( m_gray.isNull() ) {
            if ( !m_normal.isNull() )
                m_gray = getGrayPixmap( m_normal );
        }
        if ( !m_gray.isNull() )
            painter->drawPixmap( QPoint( 0, 0 ), m_gray );
    } else if ( isDown() || isOn() ) {
        if ( !m_hit.isNull() )
            painter->drawPixmap( QPoint( 0, 0 ), m_hit );
    } else if ( hasFocus() && m_bNoFrame ) {
        if ( m_focus.isNull() && !m_normal.isNull() )
            m_focus = getFogPixmap( m_normal );
        if ( !m_focus.isNull() )
            painter->drawPixmap( QPoint( 0, 0 ), m_focus );
    } else {
        if ( !m_normal.isNull() )
            painter->drawPixmap( QPoint( 0, 0 ), m_normal );
    }
    if ( m_text.length() != 0 ) {
        QRect r;
        if ( m_textRect.isNull() )
            r = QRect( 0, 0, width(), height() );
        else
            r = m_textRect;
        painter->setPen( p->pen() );
        if ( !isEnabled() )
            painter->setPen( lightGray );
        if ( !m_bHideText )
            painter->drawText( r, AlignCenter, m_text );
    }
    delete painter;
    p->drawPixmap( 0, 0, buffer );
}

// RE: not called.
const QPixmap *NSSPushButton::currentPixmap() const
{
    if ( !isEnabled() )
        return &m_gray;
    if ( isDown() )
        return &m_hit;
    if ( hasFocus() )
        return &m_focus;
    return &m_normal;
}

// RE: not called.
void NSSPushButton::isAlphaPixmap( const QPixmap &pm )
{
    QImage img = pm.convertToImage();
}

QPixmap NSSPushButton::getGrayPixmap( const QPixmap &pm )
{
    QPixmap gray;
    QImage img = pm.convertToImage();
    unsigned char **lines = img.jumpTable();
    if ( lines ) {
        int w = img.width();
        int h = img.height();
        unsigned char *line = lines[0];
        if ( img.depth() == 32 ) {
            for ( int i = 0; i < h; i++ ) {
                unsigned char *p = line;
                for ( int j = 0; j < w; j++ ) {
                    if ( p[3] != 0 ) {
                        unsigned char value = (unsigned char)( p[0] * 0.114 + p[1] * 0.587 + p[2] * 0.299 );
                        p[0] = value;
                        p[1] = value;
                        p[2] = value;
                    }
                    p += 4;
                }
                line += w * 4;
            }
            img.setAlphaBuffer( true );
            gray.convertFromImage( img, 7 );
            img.detach();
        }
    }
    return gray;
}

// The same as in a fog, for the button that has the focus.
QPixmap NSSPushButton::getFogPixmap( const QPixmap &pm )
{
    QPixmap fog;
    QImage img = pm.convertToImage();
    unsigned char **lines = img.jumpTable();
    if ( lines ) {
        int w = img.width();
        int h = img.height();
        unsigned char *line = lines[0];
        if ( img.depth() == 32 ) {
            for ( int i = 0; i < h; i++ ) {
                unsigned char *p = line;
                for ( int j = 0; j < w; j++ ) {
                    if ( p[3] != 0 ) {
                        p[0] = (unsigned char)( p[0] * 0.5f + 127.5f + 0.5 );
                        p[1] = (unsigned char)( p[1] * 0.5f + 127.5f + 0.5 );
                        p[2] = (unsigned char)( p[2] * 0.5f + 127.5f + 0.5 );
                    }
                    p += 4;
                }
                line += w * 4;
            }
            img.setAlphaBuffer( true );
            fog.convertFromImage( img, 7 );
            img.detach();
        }
    }
    return fog;
}
