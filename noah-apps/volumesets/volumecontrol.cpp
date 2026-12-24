#include <qapplication.h>
#include <qpainter.h>
#include <qimage.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/resource.h>
#include "nmpushbutton.h"
#include "volumecontrol.h"

// The middle of the ten steps
static const int position[10] = { 26, 49, 75, 102, 131, 157, 182, 209, 240, 276 };

void VolumeControl::volMoved( int index )
{
    m_percent = index * 10;
    m_percent = m_percent > 100 ? 100 : m_percent;
    m_percent = m_percent < 0 ? 0 : m_percent;
    QCopEnvelope( "QPE/System", "setVolume(int,int)" ) << 0 << m_percent;
    writeConfigEntry( "VolumePercent", m_percent );
}

void VolumeControl::readConfig( bool )
{
    Config cfg( "qpe" );
    cfg.setGroup( "Volume" );
    m_percent = cfg.readNumEntry( "VolumePercent", 80 );
    m_index = m_percent / 10;
}

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

VolumeControl::~VolumeControl()
{
    procCancel();
}

void VolumeControl::mouseMoveEvent( QMouseEvent *e )
{
    if ( height() - 33 > e->y() ) {
        int i = volIndex( e->x() );
        if ( i > 9 )
            i = 9;
        if ( i < 0 )
            i = 0;
        if ( i != m_index ) {
            m_index = i;
            update();
            volMoved( m_index );
        }
    }
}

void VolumeControl::mousePressEvent( QMouseEvent *e )
{
    int x = e->x();
    int y = e->y();
    if ( x < 0 || x > width() || y < 0 || y > height() - 33 ) {
        QWidget::mousePressEvent( e );
        return;
    }
    int i = volIndex( x );
    if ( i > 9 )
        i = 9;
    if ( i < 0 )
        i = 0;
    m_index = i;
    volMoved( m_index );
    update();
}

bool VolumeControl::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            procCancel();
            return TRUE;
        } else if ( key == Key_Enter ) {
            procOK();
            return TRUE;
        }
    }
    return FALSE;
}

void VolumeControl::mouseReleaseEvent( QMouseEvent *e )
{
    int x = e->x();
    int y = e->y();
    if ( x < 0 || x > width() || y < 0 || y > height() - 33 ) {
        QWidget::mousePressEvent( e );    // RE: vendor: not mouseReleaseEvent
        return;
    }
    int i = volIndex( x );
    if ( i > 9 )
        i = 9;
    if ( i < 0 )
        i = 0;
    m_index = i;
    volMoved( m_index );
    update();
}

void VolumeControl::paintContent( QPainter &p )
{
    QPixmap pix;
    // RE: vendor: 100 % is step 10, so it is shown as 8
    if ( m_index < 0 || m_index > 9 )
        m_index = 8;
    if ( m_index != 0 ) {
        for ( int i = 0; i <= m_index; i++ ) {
            pix = Resource::loadPixmap( QString( "/np1000/systemsettings/volball_%1.png" ).arg( i ) );
            if ( !pix.isNull() )
                p.drawPixmap( position[i] - pix.width() / 2, 62 - pix.height() / 2, pix );
        }
    } else {
        pix = Resource::loadPixmap( "/np1000/systemsettings/volball_grey_0.png" );
        if ( !pix.isNull() )
            p.drawPixmap( position[0] - pix.width() / 2, 62 - pix.height() / 2, pix );
    }
    for ( int i = m_index + 1; i < 10; i++ ) {
        pix = Resource::loadPixmap( QString( "/np1000/systemsettings/volball_grey_%1.png" ).arg( i ) );
        if ( !pix.isNull() )
            p.drawPixmap( position[i] - pix.width() / 2, 62 - pix.height() / 2, pix );
    }
    for ( int i = 0; i < 10; i++ )
        p.drawText( position[i] - 15, 116, 28, 13, AlignCenter, QString( "%1" ).arg( i ) );
    QPixmap bar = Resource::loadPixmap( "/np1000/systemsettings/slider_grey_bg.png" );
    p.drawPixmap( QPoint( 22, 150 - bar.height() / 2 ), bar );
    if ( m_index > 0 && m_index < 10 ) {
        QPixmap left = Resource::loadPixmap( "/np1000/systemsettings/slider_ball_l.png" );
        int y = 150 - left.height() / 2;
        p.drawPixmap( 19, y, left );
        QImage middle = Resource::loadImage( "/np1000/systemsettings/slider_ball_m.png" );
        int x = 19 + left.width();
        middle = middle.smoothScale( position[m_index] - x, middle.height() );
        p.drawImage( x, y, middle );
    }
    QPixmap ball = Resource::loadPixmap( "/np1000/systemsettings/slider_ball.png" );
    p.drawPixmap( position[m_index] - ball.width() / 2, 150 - ball.height() / 2, ball );
}

void VolumeControl::writeConfigEntry( const char *key, int value )
{
    Config cfg( "qpe" );
    cfg.setGroup( "Volume" );
    cfg.writeEntry( key, value );
}

void VolumeControl::keyReleaseEvent( QKeyEvent *e )
{
    switch ( e->key() ) {
    case Key_Right:
    case Key_F9:
        m_index++;
        if ( m_index < 0 || m_index > 9 )
            m_index = 9;
        break;
    case Key_Left:
    case Key_F10:
        m_index--;
        if ( m_index < 0 || m_index > 9 )
            m_index = 0;
        break;
    default:
        return;
    }
    update();
    volMoved( m_index );
}

void VolumeControl::paintEvent( QPaintEvent *e )
{
    QFrame::paintEvent( e );
    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.topLeft() );
    QPainter p( &pix );
    p.translate( -r.x(), -r.y() );
    paintContent( p );
    p.end();
    bitBlt( this, r.x(), r.y(), &pix );
}

VolumeControl::VolumeControl( QWidget *parent, const char *name, WFlags )
    : QFrame( parent, name, WStyle_Maximize | WStyle_ContextHelp | WRepaintNoErase )
{
    setCaption( toUnicode( "音量调节" ) );
    QPixmap background = Resource::loadPixmap( "/np1000/systemsettings/volumesets_bg.png" );
    setBackgroundPixmap( background );
    m_ok = new NMPushButton( this, 0, 0 );
    m_ok->setFocusPolicy( NoFocus );
    m_ok->setText( toUnicode( "确定" ) );
    m_ok->setBackgroundPixmap( background );
    m_ok->setBackgroundOrigin( ParentOrigin );
    m_ok->setGeometry( 202, 189, 53, 22 );
    connect( m_ok, SIGNAL( clicked () ), this, SLOT( procOK() ) );
    m_cancel = new NMPushButton( this, 0, 0 );
    m_cancel->setFocusPolicy( NoFocus );
    m_cancel->setText( toUnicode( "取消" ) );
    m_cancel->setBackgroundPixmap( background );
    m_cancel->setBackgroundOrigin( ParentOrigin );
    m_cancel->setGeometry( 262, 189, 53, 22 );
    connect( m_cancel, SIGNAL( clicked () ), this, SLOT( procCancel() ) );
    m_barBackground = Resource::loadPixmap( "/np1000/systemsettings/bar_bg.png" );
    m_barPosition = Resource::loadPixmap( "/np1000/systemsettings/bar_pos.png" );
    readConfig( TRUE );
    m_oldPercent = m_percent;
    writeConfigEntry( "VolumePercent", m_percent );
    qApp->setMainWidget( this );
    qApp->installEventFilter( this );
}

// Not used. RE: the binary has no name for it
int VolumeControl::volume()
{
    return m_percent;
}

void VolumeControl::procCancel()
{
    QCopEnvelope( "QPE/System", "setVolume(int,int)" ) << 0 << m_oldPercent;
    writeConfigEntry( "VolumePercent", m_oldPercent );
    close();
}

void VolumeControl::procOK()
{
    m_oldPercent = m_percent;
    writeConfigEntry( "VolumePercent", m_percent );
    close();
}

void VolumeControl::volumeChanged( bool )
{
    readConfig( FALSE );
}

int VolumeControl::volIndex( int x )
{
    if ( x < position[0] + ( position[1] - position[0] ) / 2 )
        return 0;
    for ( int i = 1; i < 9; i++ ) {
        if ( x >= position[i - 1] + ( position[i] - position[i - 1] ) / 2
             && x < position[i] + ( position[i + 1] - position[i] ) / 2 )
            return i;
    }
    if ( x >= position[8] + ( position[9] - position[8] ) / 2 )
        return 9;
    return 8;
}
