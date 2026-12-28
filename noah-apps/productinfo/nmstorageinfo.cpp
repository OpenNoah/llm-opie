#include <qfont.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/resource.h>
#include "nmstorageinfo.h"

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

QString sizeString( double size )
{
    QString s;
    if ( size > 1024 * 1024 * 1024 )
        s = QString().sprintf( "%.1f", size / ( 1024 * 1024 * 1024 ) ) + "G";
    else if ( size > 1024 * 1024 )
        s = QString().sprintf( "%.1f", size / ( 1024 * 1024 ) ) + "M";
    else if ( size > 1024 )
        s = QString().sprintf( "%.1f", size / 1024 ) + "K";
    else
        s = QString::number( size ) + "B";
    return s;
}

NMStorageInfo::NMStorageInfo( QWidget *parent, const char *name, WFlags f )
    : NMQWidget( parent, name, f, TRUE )
{
    initData();
}

NMStorageInfo::~NMStorageInfo()
{
}

void NMStorageInfo::initData()
{
    // RE: vendor quirk: 2 GB of flash is assumed
    m_total = 2147483648.0;
    if ( Global::Np1000_getUsrDiskSize( m_userTotal, m_userFree ) ) {
        m_system = m_total - m_userTotal;
#ifdef NOAH_HOST_PORT           // the computer's disk, on which the "system" has no part of its own
        m_total = m_userTotal;
        m_system = 0;
#endif
    } else {
        m_userTotal = 0;
        m_userFree = 0;
    }
    // RE: vendor quirk: three times, only the last result counts
    Global::Np1000_getSdSize( m_cardTotal, m_cardFree );
    Global::Np1000_getSdSize( m_cardTotal, m_cardFree );
    if ( !Global::Np1000_getSdSize( m_cardTotal, m_cardFree ) ) {
        m_cardTotal = 0;
        m_cardFree = 0;
    }
}

void NMStorageInfo::paintEvent( QPaintEvent *e )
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

void NMStorageInfo::paintContent( QPainter &p )
{
    QFont font;
    QString s;
    p.drawPixmap( 0, 0, Resource::loadPixmap( "/np1000/systemsettings/productinfo_bg2.png" ) );
    p.setFont( QFont( font.family(), 12 ) );
    p.setPen( colorGroup().color( QColorGroup::ButtonText ) );

    QRect r( 8, 8, width() - 8, 20 );
    s = toUnicode( "本机" );
    p.drawText( r, AlignLeft | AlignVCenter, s );
    p.fillRect( 4, 30, width() - 10, 2, QBrush( gray ) );
    r = QRect( 20, 34, width() - 20, 20 );
    s = toUnicode( "总空间:\t" ) + sizeString( m_total );
    p.drawText( r, AlignLeft | AlignVCenter, s );
    r = QRect( 20, 58, width() - 20, 20 );
#ifdef NOAH_HOST_PORT
    s = toUnicode( "系统空间:\t" ) + toUnicode( "无" );
#else
    s = toUnicode( "系统空间:\t" ) + ( m_userTotal > 0 ? sizeString( m_system ) : toUnicode( "未知" ) );
#endif
    p.drawText( r, AlignLeft | AlignVCenter, s );
    r = QRect( 20, 82, width() - 20, 20 );
    s = toUnicode( "本地磁盘空间:\t" ) + ( m_userTotal > 0 ? sizeString( m_userTotal ) : toUnicode( "未知" ) );
    p.drawText( r, AlignLeft | AlignVCenter, s );
    r = QRect( 20, 106, width() - 20, 20 );
    s = toUnicode( "剩余空间:\t" ) + ( m_userTotal > 0 ? sizeString( m_userFree ) : toUnicode( "未知" ) );
    p.drawText( r, AlignLeft | AlignVCenter, s );

    r = QRect( 8, 134, width() - 8, 20 );
    s = toUnicode( "扩展" );
    p.drawText( r, AlignLeft | AlignVCenter, s );
    p.fillRect( 4, 156, width() - 10, 2, QBrush( gray ) );
    r = QRect( 20, 160, width() - 20, 20 );
    s = toUnicode( "总空间:\t" ) + sizeString( m_cardTotal );
    p.drawText( r, AlignLeft | AlignVCenter, s );
    r = QRect( 20, 184, width() - 20, 20 );
    s = toUnicode( "剩余空间:\t" ) + sizeString( m_cardFree );
    p.drawText( r, AlignLeft | AlignVCenter, s );
}
