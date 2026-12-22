/*
 * libnmdesktop -- DesktopBar, see desktopbar.h. Reconstructed from the vendor plugin
 * (notes 42).
 */
#include "desktopbar.h"

#include <qpainter.h>
#include <qtimer.h>
#include <qdatetime.h>
#include <qpe/config.h>
#include <stdlib.h>

// The status icons' pictures (setStatusIcon 0..7; 6 and 7 are loaded by name there).
static const char * const TRAY_ICON[] = {
    "volume", "desktopsearch", "sdcard", "usb", "alarm", "network", "wifi", "power_%1", ""
};
static const char TASK_ICON[] = "task";

static QString DB_PICS_PATH = QString( getenv( "OPIEDIR" ) ) + "/pics/np1000/system/tray/";
static QRect taskRect( 2, 0, 18, 24 );      // the application list button
static QRect timeRect( 130, 0, 60, 24 );    // the clock (drawTime recentres it)

QPixmap dbLoadPixmap( const QString &name )
{
    QString strFile( name );
    QPixmap pix( strFile );
    if ( pix.isNull() ) {
        strFile = DB_PICS_PATH + name + ".png";
        pix.load( strFile );
    }
    return pix;
}

void DesktopBar::paintEvent( QPaintEvent * )
{
    if ( pBufPix ) {
        bitBlt( pBufPix, 0, 0, &barPix, 0, 0, 320, 24 );
        drawTime();
        bitBlt( this, 0, 0, pBufPix );
    }
}

DesktopBar::~DesktopBar()
{
    if ( pBgPix ) {
        delete pBgPix;
        pBgPix = NULL;
    }
    if ( pBufPix ) {
        delete pBufPix;
        pBufPix = NULL;
    }
    for ( int i = 0; i < 9; i++ ) {
        if ( pTrayImg[i] ) {
            delete pTrayImg[i];
            pTrayImg[i] = NULL;
        }
    }
    if ( pTimer )
        delete pTimer;
    pTimer = NULL;
}

void DesktopBar::drawTime()
{
    QPainter p( pBufPix );
    QFontMetrics fm( p.font() );
    timeRect.setWidth( fm.width( strTime ) );
    timeRect.setHeight( fm.height() );
    // vendor: setX/setY move only the top-left corner, so the text's baseline
    // (bottom() + 1) stays where setHeight put it
    timeRect.setX( ( 320 - timeRect.width() ) / 2 );
    timeRect.setY( ( 24 - timeRect.height() ) / 2 );
    p.setPen( white );
    p.drawText( timeRect.x(), timeRect.bottom() + 1, strTime );
}

void DesktopBar::mouseReleaseEvent( QMouseEvent *e )
{
    QWidget::mouseReleaseEvent( e );
}

void DesktopBar::setAppListIcon( int show )
{
    iAppList = show;
    redrawAll();
}

void DesktopBar::drawBattery( QPainter *p )
{
    if ( !pTrayImg[7] )
        return;
    if ( p ) {
        p->drawImage( ( 26 - pTrayImg[7]->width() ) / 2 + 294,
                      ( 24 - pTrayImg[7]->height() ) / 2, *pTrayImg[7] );
    } else {
        QPainter *pp = new QPainter( &barPix );
        pp->drawImage( ( 26 - pTrayImg[7]->width() ) / 2 + 294,
                       ( 24 - pTrayImg[7]->height() ) / 2, *pTrayImg[7] );
        delete pp;
    }
    repaint( 0, 0, width(), height(), FALSE );
}

DesktopBar::DesktopBar( QWidget *parent, const char *name )
    : QWidget( parent, name )
{
    init();
}

void DesktopBar::mousePressEvent( QMouseEvent *e )
{
    QWidget::mousePressEvent( e );
    if ( taskRect.contains( e->pos() ) ) {
        if ( iAppList ) {
            qDebug( "show appliction list" );
            emit clickAppListIcon();
        }
    } else if ( timeRect.contains( e->pos() ) ) {
        qDebug( "adjust time" );
        emit clickStatusIcon( 8 );
    } else {
        QRect rc;
        rc.setX( 294 );
        rc.setY( 0 );
        rc.setWidth( 26 );
        rc.setHeight( 24 );
        if ( rc.contains( e->pos() ) ) {
            qDebug( "clicked %d", 7 );
            emit clickStatusIcon( 7 );
        } else {
            int x = 294;
            for ( int i = 0; i < 7; i++ ) {
                if ( iStatus[i] ) {
                    x -= 18;
                    rc.setX( x );
                    rc.setY( 0 );
                    rc.setWidth( 18 );
                    rc.setHeight( 24 );
                    if ( rc.contains( e->pos() ) ) {
                        emit clickStatusIcon( i );
                        return;
                    }
                }
            }
        }
    }
}

void DesktopBar::setStatusIcon( int icon, int status )
{
    if ( icon < 0 )
        return;
    if ( icon > 8 )
        return;
    if ( iStatus[icon] == status && icon != 8 )
        return;
    iStatus[icon] = status;
    switch ( icon ) {
    case 8:
        resetTime();
        break;
    case 7: {
        if ( !pTrayImg[7] )
            pTrayImg[7] = new QImage;
        QString str( "power_%1" );
        *pTrayImg[7] = dbLoadImage( str.arg( status ) );
        drawBattery( NULL );
        break;
    }
    case 6:
        if ( status ) {
            if ( !pTrayImg[6] )
                pTrayImg[6] = new QImage;
            QString str( "wifi" );
            if ( status == 1 )
                str = "wifi_unable";
            *pTrayImg[6] = dbLoadImage( str );
            redrawAll();
        } else {
            redrawAll();
        }
        break;
    default:
        if ( status && !pTrayImg[icon] ) {
            pTrayImg[icon] = new QImage;
            QString str( TRAY_ICON[icon] );
            *pTrayImg[icon] = dbLoadImage( str );
        }
        redrawAll();
        break;
    }
}

void DesktopBar::updateDateTime()
{
    QTime t = QDateTime::currentDateTime().time();
    if ( bAmPm ) {
        int h = t.hour();
        if ( h == 0 )
            h = 12;
        else if ( h > 12 )
            h -= 12;
        strTime.sprintf( "%02d:%02d%s", h, t.minute(), t.hour() >= 12 ? "PM" : "AM" );
    } else {
        strTime.sprintf( "%02d:%02d", t.hour(), t.minute() );
    }
    repaint( FALSE );
}

void DesktopBar::readTimeFormat()
{
    Config cfg( "myTimeSetting" );
    cfg.setGroup( "timesetting" );
    bAmPm = cfg.readNumEntry( "timeFormat", 0 ) == 0;
}

void DesktopBar::init()
{
    setFixedSize( 320, 24 );
    pBufPix = new QPixmap( 320, 24 );
    pBgPix = new QPixmap( 320, 24 );
    for ( int i = 0; i < 9; i++ ) {
        iStatus[i] = 0;
        pTrayImg[i] = NULL;
    }
    iStatus[7] = 100;
    iAppList = 0;
    setBackgroundMode( NoBackground );
    taskImg = dbLoadImage( TASK_ICON );
    bAmPm = false;
    pTimer = new QTimer( this );
    connect( pTimer, SIGNAL( timeout() ), this, SLOT( updateDateTime() ) );
    pTimer->start( 1000 );
    resetTime();
    redrawAll();
}

void DesktopBar::redraw( int )
{
}

void DesktopBar::biuldBar()
{
    barPix = *pBgPix;
    QPainter p( &barPix );
    if ( iAppList )
        p.drawImage( taskRect.x() + ( taskRect.width() - taskImg.width() ) / 2,
                     taskRect.y() + ( taskRect.height() - taskImg.height() ) / 2, taskImg );
    int x = 294;
    for ( int i = 0; i < 7; i++ ) {
        if ( iStatus[i] && pTrayImg[i] ) {
            x -= 18;
            p.drawImage( x + ( 18 - pTrayImg[i]->width() ) / 2,
                         ( 24 - pTrayImg[i]->height() ) / 2, *pTrayImg[i] );
        }
    }
    drawBattery( &p );
    repaint( FALSE );
}

void DesktopBar::resizeEvent( QResizeEvent *e )
{
    if ( e->size().width() != 320 || e->size().height() != 24 )
        setFixedSize( 320, 24 );
    else
        QWidget::resizeEvent( e );
}

void DesktopBar::resetTime()
{
    readTimeFormat();
    updateDateTime();
}

QImage dbLoadImage( const QString &name )
{
    QString strFile( name );   // a full path, or a name in DB_PICS_PATH
    QImage img( strFile );
    if ( img.isNull() ) {
        strFile = DB_PICS_PATH + name + ".png";
        img.load( strFile );
    }
    return img;
}

void DesktopBar::redrawAll()
{
    if ( parentWidget() )
        bitBlt( pBgPix, 0, 0, parentWidget()->backgroundPixmap(), 0, 0, 320, 24 );
    else
        *pBgPix = dbLoadPixmap( "taskbar_bg" );
    QString strDir( getenv( "OPIEDIR" ) );
    QImage img = dbLoadImage( strDir + "/pics/np1000/system/background/menu_tab.png" );
    QPainter p( pBgPix );
    p.drawImage( 0, 0, img );
    p.end();
    biuldBar();
}
