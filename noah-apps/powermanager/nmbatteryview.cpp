#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <stdio.h>
#include <string.h>
#include <qpe/power.h>
#include <qpe/resource.h>
#include "nmbatteryview.h"

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}
void NMBatteryView::paintEvent( QPaintEvent *e )
{
    QWidget::paintEvent( e );
    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.topLeft() );
    QPainter p( &pix );
    p.translate( -r.x(), -r.y() );
    paintContent( p );
    p.end();
    bitBlt( this, r.x(), r.y(), &pix );
}

void NMBatteryView::paintContent( QPainter &p )
{
    p.drawText( 18, 29, toUnicode( "当前电量" ) );
    QPixmap line = Resource::loadPixmap( "np1000/systemsettings/separation_line.png" );
    p.drawPixmap( ( width() - line.width() ) / 2, 32, line );
    QString name = QString( "np1000/systemsettings/battery%1.png" ).arg( m_level );
    QPixmap battery = Resource::loadPixmap( name );
    p.drawPixmap( ( width() - battery.width() ) / 2, ( height() - 58 - battery.height() ) / 2 + 58, battery );
}

NMBatteryView::NMBatteryView( QWidget *parent, const char *name, WFlags )
    : QWidget( parent, name, WRepaintNoErase ), m_timer( 0 )
{
    m_level = 1;
    showBattery();
}

NMBatteryView::~NMBatteryView()
{
    if ( m_timer ) {
        m_timer->stop();
        delete m_timer;
    }
}

void NMBatteryView::showBattery()
{
    updateStatus();
    if ( !m_timer ) {
        m_timer = new QTimer( this );
        connect( m_timer, SIGNAL(timeout()), this, SLOT(showBattery()) );
        m_timer->start( 500 );
    }
    update();
}

void NMBatteryView::updateStatus()
{
    static int count = 0;
    if ( count > 10 )
        count = 0;
    if ( count == 0 ) {
        FILE *f = fopen( "/proc/jz/udc", "r" );
        if ( f ) {
            char text[32];
            fscanf( f, "%s", text );
            fclose( f );
            if ( strstr( text, "INSERT" ) )
                m_charging = 1;
            else
                m_charging = 0;
        }
    }
    count++;
    PowerStatus::BatteryStatus status = PowerStatusManager::readStatus().batteryStatus();
    if ( m_charging == 1 ) {
        if ( status == PowerStatus::Np1000Ac ) {
            m_level = 5;
        } else {
            m_level++;
            if ( m_level < 0 || m_level > 4 )
                m_level = 0;
        }
    } else {
        switch ( status ) {
        case PowerStatus::High:
            m_level = 4;
            break;
        case PowerStatus::Low:
            m_level = 3;
            break;
        case PowerStatus::VeryLow:
            m_level = 2;
            break;
        case PowerStatus::Critical:
            m_level = 1;
            break;
        case PowerStatus::NotPresent:
            m_level = 0;
            break;
        case PowerStatus::Np1000Ac:
            m_level = 5;
            break;
        default:
            m_level = 0;
            break;
        }
    }
}

// Not used. RE: the binary has no name for it
void NMBatteryView::setLevel( int level )
{
    m_value = level;
    m_level = level;
    showBattery();
}
