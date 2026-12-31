#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qimage.h>
#include <qpainter.h>
#include <qpixmapcache.h>
#include "NSSPublic.h"
#include "NSSScoreWidget.h"

static const QString resultpixmapfile[4] = { "manage_right", "manage_half right", "manage_wrong", "" };
QString numpixmapfile[10] = { "num_0", "num_1", "num_2", "num_3", "num_4", "num_5", "num_6", "num_7", "num_8", "num_9" };

NSSScoreWidget::NSSScoreWidget( QWidget *parent )
    : QWidget( parent, "", WStyle_Customize | WStyle_NoBorder | WStyle_StaysOnTop ), m_result( -1 ), m_score( 0 )
{
    initUI();
}

NSSScoreWidget::~NSSScoreWidget()
{
}

void NSSScoreWidget::initUI()
{
    m_files.setAutoDelete( false );
    m_files.insert( "manage_right", &resultpixmapfile[0] );
    m_files.insert( "manage_half right", &resultpixmapfile[1] );
    m_files.insert( "manage_wrong", &resultpixmapfile[2] );
    for ( int i = 0; i < 10; i++ )
        m_files.insert( numpixmapfile[i], &numpixmapfile[i] );
}

void NSSScoreWidget::paintEvent( QPaintEvent * )
{
}

// All but the colour.
QBitmap NSSScoreWidget::CreateMaskBitmap( const QPixmap &pm, const QColor &color )
{
    QImage img = pm.convertToImage();
    if ( img.depth() != 32 )
        img = img.convertDepth( 32 );
    int w = img.width();
    int h = img.height();
    QImage mask( w, h, 1, 2, QImage::LittleEndian );
    mask.fill( 0xff );
    for ( int y = 0; y < h; y++ ) {
        QRgb *src = (QRgb *)img.scanLine( y );
        uchar *dst = mask.scanLine( y );
        for ( int x = 0; x < w; x++ ) {
            if ( ( *src & 0xffffff ) == ( color.rgb() & 0xffffff ) )
                *dst &= ~( 1 << ( x % 8 ) );
            src++;
            if ( x % 8 == 7 )
                dst++;
        }
    }
    QBitmap bitmap;
    bitmap.convertFromImage( mask );
    return bitmap;
}

QPixmap NSSScoreWidget::getPixmap( const char *name )
{
    QPixmap pm;
    if ( !QPixmapCache::find( name, pm ) ) {
        QString file = *m_files.find( name ) + ".png";
        if ( file.latin1() ) {
            if ( pm.load( NSS_PIC( file ) ) )
                QPixmapCache::insert( name, pm );
        }
    }
    return pm;
}

void NSSScoreWidget::getScorezPixmap( int score, QValueList<QPixmap> &list )
{
    char buf[4];
    sprintf( buf, "%d", score % 101 );
    int n = strlen( buf );
    if ( n == 1 && buf[0] == '0' )
        return;
    for ( int i = 0; i < n; i++ ) {
        QPixmap pm = getPixmap( numpixmapfile[QString( QChar( buf[i] ) ).toInt()].latin1() );
        if ( !pm.isNull() )
            list.append( pm );
    }
}

void NSSScoreWidget::setScore( int result, int score )
{
    QValueList<QPixmap> list;
    if ( result >= 0 && result < 3 ) {
        list.clear();
        m_result = result;
        m_score = score;
        {
            QPixmap pm = getPixmap( resultpixmapfile[result].latin1() );
            if ( !pm.isNull() )
                list.append( pm );
            if ( m_result == 0 || m_result == 1 ) {
                list.append( QPixmap( NSS_PIC( "num_add.png" ) ) );
                getScorezPixmap( score, list );
            }
        }
        int w = 0;
        int h = 0;
        QValueList<QPixmap>::Iterator it;
        for ( it = list.begin(); it != list.end(); ++it ) {
            w += ( *it ).width();
            if ( h < ( *it ).height() )
                h = ( *it ).height();
        }
        QPixmap all( w, h, 32, QPixmap::NoOptim );
        QPainter p( &all );
        p.fillRect( 0, 0, w, h, white );
        int x = 0;
        for ( it = list.begin(); it != list.end(); ++it ) {
            p.drawPixmap( x, ( h - ( *it ).height() ) / 2, *it );
            x += ( *it ).width();
        }
        p.end();
        m_pixmap = all;
        setBackgroundPixmap( m_pixmap );
        setFixedSize( w, h );
        setMask( CreateMaskBitmap( all, white ) );
    } else {
        NSSLOG( 96, ( "result error\n" ) );
        return;
    }
}
