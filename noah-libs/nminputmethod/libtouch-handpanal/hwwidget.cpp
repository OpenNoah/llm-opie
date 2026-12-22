/*
 * libtouch-handpanal.so (NP1501): HWWidget (hwwidget.h). Reconstructed from the vendor
 * binary; the definitions follow the vendor's .text order.
 */
#include "hwwidget.h"

#include <qpe/config.h>
#include <qwindowsystem_qws.h>
#include <qcopchannel_qws.h>

#include <string.h>

void HWWidget::paintEvent( QPaintEvent * )
{
}

void HWWidget::slotSettingBg( QPixmap *bg )
{
    m_bg = bg;
}

void HWWidget::setGeometry( const QRect &r )
{
    QWidget::setGeometry( r );
    if ( r.width() < 2 )
        m_bActive = FALSE;
    else
        m_bActive = TRUE;
}

void HWWidget::setGeometry( int x, int y, int w, int h )
{
    QWidget::setGeometry( x, y, w, h );
    if ( w < 2 )
        m_bActive = FALSE;
    else
        m_bActive = TRUE;
}

// An empty panel, no points.
void HWWidget::reset()
{
    m_rect = rect();
    if ( isVisible() && m_bg ) {
        QPainter p( this );
        p.drawPixmap( 0, 0, *m_bg );
    }
    m_bWriting = FALSE;
    m_timer->stop();
    memset( m_points, -1, m_count * sizeof( SamplePoint ) );
    m_count = 0;
}

// The pen has been up long enough: the character ends.
void HWWidget::checkRecognizeTimer()
{
    m_timer->stop();
    m_points[m_count].x = -1;
    m_points[m_count].y = -1;
    m_count++;
    if ( m_bActive )
        emit writingEnd( m_points, m_count );
    reset();
}

HWWidget::~HWWidget()
{
}

// Whether `p` is at least `distance` from the last point, in x or y.
bool HWWidget::CheckPoint( const QPoint &p, int distance )
{
    int dx = p.x() > m_last.x() ? p.x() - m_last.x() : m_last.x() - p.x();
    int dy = p.y() > m_last.y() ? p.y() - m_last.y() : m_last.y() - p.y();
    return dx >= distance || dy >= distance;
}

void HWWidget::HWDrawLine( const QPoint &from, const QPoint &to )
{
    if ( from.x() >= 0 && to.x() >= 0 ) {
        m_painter.begin( this );
        m_painter.setPen( QPen( QColor( m_red, m_green, m_blue ), m_lineWidth ) );
        m_painter.drawLine( from, to );
        m_painter.end();
    }
}

// Adds a point, or with x -1 the end of the stroke (which starts the timer). With the
// buffer full the timer runs at once.
void HWWidget::AddOnePoint( const QPoint &p )
{
    if ( p.x() == -1 || m_rect.contains( p ) ) {
        if ( m_count == 0 ) {
            if ( m_bActive )
                emit writingStart();
            m_last = p;
        }
        if ( m_count < HW_MAX_POINTS - 4 ) {
            m_points[m_count].x = p.x();
            m_points[m_count].y = p.y();
            m_count++;
            if ( m_last.x() == -1 )
                m_last = p;
            HWDrawLine( m_last, p );
            m_last = p;
            if ( m_count < HW_MAX_POINTS - 4 ) {
                if ( p.x() == -1 ) {
                    m_bWriting = FALSE;
                    m_timer->changeInterval( m_interval );
                } else {
                    m_bWriting = TRUE;
                    m_timer->stop();
                }
                return;
            }
        }
        if ( m_points[m_count - 1].x != -1 ) {
            m_points[m_count].x = -1;
            m_points[m_count].y = 0;
            m_count++;
        }
        m_timer->changeInterval( 0 );
    }
}

// The pen: `type` 1 down or moved, 0 up. 0x101 (which no caller passes) takes a stroke of
// one point back and sends the press to the server as a mouse event.
bool HWWidget::mouseEventProcess( const QPoint &p, int type )
{
    if ( !isVisible() )
        return FALSE;
    if ( type == 1 ) {
        if ( !m_bWriting ) {
            AddOnePoint( p );
            return TRUE;
        }
        if ( CheckPoint( p, 5 ) )
            AddOnePoint( p );
        return TRUE;
    } else if ( type == 0x101 ) {
        if ( !m_bWriting )
            return FALSE;
        if ( m_count == 1 ) {
            QWSServer::sendMouseEvent( p, 0x8001 );
            m_bWriting = FALSE;
            m_count = 0;
        }
        return TRUE;
    } else if ( type == 0 ) {
        if ( m_bWriting ) {
            AddOnePoint( p );
            AddOnePoint( QPoint( -1, 0 ) );
            return TRUE;
        }
    }
    return FALSE;
}

void HWWidget::mouseReleaseEvent( QMouseEvent *e )
{
    mouseEventProcess( e->pos(), 0 );
}

void HWWidget::mouseMoveEvent( QMouseEvent *e )
{
    mouseEventProcess( e->pos(), 1 );
}

void HWWidget::mousePressEvent( QMouseEvent *e )
{
    mouseEventProcess( e->pos(), 1 );
}

void HWWidget::resetHandwriting()
{
    Config cfg( "hwsetting" );
    cfg.setGroup( "lineWidth" );
    m_lineWidth = cfg.readNumEntry( "value", 2 );
    cfg.setGroup( "LineColor" );
    m_red = cfg.readNumEntry( "red", 255 );
    m_green = cfg.readNumEntry( "green", 82 );
    m_blue = cfg.readNumEntry( "blue", 35 );
    cfg.setGroup( "interval" );
    m_interval = cfg.readNumEntry( "value", 500 );
}

void HWWidget::procServerMessage( const QCString &msg, const QByteArray & )
{
    if ( msg == "updateHandwriting()" )
        resetHandwriting();
}

HWWidget::HWWidget( QWidget *parent, const char *name, WFlags f, QPixmap *bg )
    : QWidget( parent, name, f )
{
    m_bg = 0;
    m_last.setX( 0 );
    m_last.setY( 0 );
    m_bActive = FALSE;
    setBackgroundMode( NoBackground );
    resetHandwriting();
    m_timer = new QTimer( this, "recognize timer" );
    connect( m_timer, SIGNAL(timeout()), this, SLOT(checkRecognizeTimer()) );
    if ( bg )
        m_bg = bg;
    m_bWriting = FALSE;
    m_count = 0;
    QCopChannel *channel = new QCopChannel( "QPE/HWProperty", this );
    connect( channel, SIGNAL(received(const QCString&,const QByteArray&)),
             this, SLOT(procServerMessage(const QCString&,const QByteArray&)) );
}
