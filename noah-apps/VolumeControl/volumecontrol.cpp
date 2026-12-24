#include <qapplication.h>
#include <qpainter.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/resource.h>
#include "volumecontrol.h"

void VolumeControl::closeEvent( QCloseEvent *e )
{
    QWidget::closeEvent( e );
}

VolumeControl::VolumeControl( QWidget *parent, const char *name, WFlags )
    : QFrame( parent, name, WType_Popup | WStyle_StaysOnTop | WRepaintNoErase )
{
    setFrameStyle( PopupPanel | Raised );
    QString background = "public/control/msgdlg_bg0.png";
    m_background = Resource::loadPixmap( background );
    setBackgroundPixmap( m_background );
    setBackgroundOrigin( ParentOrigin );
    if ( m_background.mask() )
        setMask( *m_background.mask() );
    setGeometry( ( 320 - m_background.width() ) / 2, ( 240 - m_background.height() ) / 2,
                 m_background.width(), m_background.height() );
    if ( !m_background.isNull() )
        setFixedSize( m_background.size() );
    m_slider = Resource::loadPixmap( "/np1000/systemsettings/slider_small_bg.png" );
    m_bar = Resource::loadImage( "/np1000/systemsettings/slider_grey_bg.png" );
    m_left = Resource::loadPixmap( "/np1000/systemsettings/slider_ball_l.png" );
    m_middle = Resource::loadImage( "/np1000/systemsettings/slider_ball_m.png" );
    m_ball = Resource::loadPixmap( "/np1000/systemsettings/slider_ball.png" );
    setFocusPolicy( NoFocus );
    readConfig( TRUE );
    writeConfigEntry( "VolumePercent", m_percent );
    qApp->setMainWidget( this );
}

void VolumeControl::paintContent( QPainter &p )
{
    p.drawPixmap( 0, 0, m_background );
    int x = ( width() - m_slider.width() ) / 2 - 2;
    int y = height() / 2 + ( height() / 2 - m_slider.height() ) / 2 - 10;
    p.drawPixmap( x, y, m_slider );
    p.setPen( Qt::white );
    p.drawText( x + 10, y - m_slider.height() - 5, m_slider.width() - 20, m_slider.height(),
                AlignLeft | AlignVCenter, "-" );
    p.drawText( x + 10, y - m_slider.height() - 5, m_slider.width() - 20, m_slider.height(),
                AlignCenter, QString( "%1" ).arg( m_index ) );
    p.drawText( x + 10, y - m_slider.height() - 5, m_slider.width() - 20, m_slider.height(),
                AlignRight | AlignVCenter, "+" );
    x += 3;
    y += ( m_slider.height() - m_bar.height() ) / 2;
    m_bar = m_bar.smoothScale( m_slider.width() - 6, m_bar.height() );
    p.drawImage( QPoint( x, y ), m_bar );
    int width = m_slider.width();
    int left = m_left.width();
    if ( m_index > 0 && m_index < 10 ) {
        x -= 1;
        y += ( m_bar.height() - m_left.height() ) / 2;
        p.drawPixmap( x, y, m_left );
        x += m_left.width();
        m_middle = m_middle.smoothScale( ( width - left * 2 ) * m_index / 9, m_middle.height() );
        p.drawImage( x, y, m_middle );
    }
    p.drawPixmap( ( m_background.width() - m_slider.width() ) / 2 + ( m_slider.width() - m_ball.width() ) * m_index / 9 - 1,
                  y + ( m_left.height() - m_ball.height() ) / 2 - 1, m_ball );
}

void VolumeControl::readConfig( bool )
{
    Config cfg( "qpe" );
    cfg.setGroup( "Volume" );
    m_percent = cfg.readNumEntry( "VolumePercent", 50 );
    m_index = m_percent / 10;
}

void VolumeControl::mouseMoveEvent( QMouseEvent *e )
{
    if ( height() / 2 > e->y() ) {
        int i = xToIndex( e->x() );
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
    int y = e->pos().y();
    if ( x < 0 || x > width() || y < 0 || y > height() ) {
        QWidget::mousePressEvent( e );
        return;
    }
    int i = xToIndex( x );
    if ( i > 9 )
        i = 9;
    if ( i < 0 )
        i = 0;
    m_index = i;
    volMoved( m_index );
    update();
}

// Not used. RE: the binary has no name for it
int VolumeControl::volume()
{
    return m_percent;
}

void VolumeControl::mouseReleaseEvent( QMouseEvent *e )
{
    int x = e->x();
    int y = e->pos().y();
    if ( x < 0 || x > width() || y < 0 || y > height() ) {
        QWidget::mousePressEvent( e );    // RE: vendor: not mouseReleaseEvent
        return;
    }
    int i = xToIndex( x );
    if ( i > 9 )
        i = 9;
    if ( i < 0 )
        i = 0;
    m_index = i;
    volMoved( m_index );
    update();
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
    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.topLeft() );
    QPainter p( &pix );
    p.translate( -r.x(), -r.y() );
    paintContent( p );
    p.end();
    bitBlt( this, r.x() + 5, r.y() + 5, &pix, 5, 5, pix.width() - 15, pix.height() - 15 );
}

void VolumeControl::writeConfigEntry( const char *key, int value )
{
    Config cfg( "qpe" );
    cfg.setGroup( "Volume" );
    cfg.writeEntry( key, value );
}

int VolumeControl::xToIndex( int x )
{
    int left = ( width() - m_slider.width() - 5 ) / 2;
    return ( x - left ) / ( m_slider.width() / 10 );
}

void VolumeControl::volumeChanged( bool )
{
    readConfig( FALSE );
}

void VolumeControl::volMoved( int index )
{
    m_percent = index * 10;
    m_percent = m_percent > 100 ? 100 : m_percent;
    m_percent = m_percent < 0 ? 0 : m_percent;
    QCopEnvelope( "QPE/System", "setVolume(int,int)" ) << 0 << m_percent;
    writeConfigEntry( "VolumePercent", m_percent );
}

void VolumeControl::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
        close();
}

void VolumeControl::showMaximized()
{
    int x = ( qApp->desktop()->width() - width() ) / 2;
    int y = ( qApp->desktop()->height() - rect().height() ) / 2;
    move( x, y );
    QWidget::show();
}
