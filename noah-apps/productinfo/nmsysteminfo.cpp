#include <qlabel.h>
#include <qfile.h>
#include <qfont.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qtextstream.h>
#include <qpe/resource.h>
#include "nmsysteminfo.h"

// libserialnum.so
#ifndef NOAH_HOST_PORT          // reads the flash; a computer has no such number
extern "C" int getserialnum( char *number );
#endif

void NMSystemInfo::ButtonClicked( WindowDecorationInterface::Button )
{
}

int NMSystemInfo::GetButtonIntervalWidth( WindowDecorationInterface::Button )
{
    return 0;
}

QString NMSystemInfo::GetButtonImageSrc( WindowDecorationInterface::Button, int )
{
    return "";
}

QString NMSystemInfo::GetButtonImageSrc( WindowDecorationInterface::Button, int ) const
{
    return "";
}

void NMSystemInfo::keyReleaseEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape || e->key() == Key_Enter )
        close();
    else
        QWidget::keyReleaseEvent( e );
}

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

void NMSystemInfo::getSerialNum()
{
#ifdef NOAH_HOST_PORT
    m_serialText = toUnicode( "无" );
#else
    char number[20] = { 0 };
    getserialnum( number );
    m_serialText = QString( number );
#endif
}

void NMSystemInfo::getSoftVer()
{
    QString path( "/opt/.version" );
    QFile file( path );
    if ( file.open( IO_ReadOnly ) ) {
        QTextStream t( &file );
        m_softText = t.readLine();
        file.close();
    }
}

void NMSystemInfo::getDataVer()
{
    QString path( "/opt/QtPalmtop/data/.version" );
    QFile file( path );
    if ( file.open( IO_ReadOnly ) ) {
        QTextStream t( &file );
        m_dataText = t.readLine();
        file.close();
    }
}

void NMSystemInfo::InitParam()
{
    m_typeText = toUnicode( "NP1500i/NP1500" );
    getDataVer();
    getSoftVer();
    getSerialNum();
}

void NMSystemInfo::displayContext()
{
    m_type->setText( m_typeText );
    m_data->setText( m_dataText );
    m_soft->setText( m_softText );
    m_serial->setText( m_serialText );
    m_tel->setText( tr( "0755-89477999" ) );
    m_url->setText( tr( "www.noahedu.com" ) );
}

void NMSystemInfo::createWidget()
{
    QFont font;

    m_typeName = new QLabel( this, 0 );
    m_typeName->setGeometry( 15, 29, 65, 15 );
    m_typeName->setAlignment( AlignLeft | AlignTop );
    m_typeName->setBackgroundOrigin( ParentOrigin );
    m_typeName->setBackgroundPixmap( *backgroundPixmap() );
    m_typeName->setFont( QFont( font.family(), 12 ) );
    m_typeName->setText( toUnicode( "产品型号:" ) );

    m_softName = new QLabel( this, 0 );
    m_softName->setGeometry( 15, 57, 65, 15 );
    m_softName->setAlignment( AlignLeft | AlignTop );
    m_softName->setBackgroundOrigin( ParentOrigin );
    m_softName->setBackgroundPixmap( *backgroundPixmap() );
    m_softName->setFont( QFont( font.family(), 12 ) );
    m_softName->setText( toUnicode( "程序版本:" ) );

    m_dataName = new QLabel( this, 0 );
    m_dataName->setGeometry( 15, 85, 65, 15 );
    m_dataName->setAlignment( AlignLeft | AlignTop );
    m_dataName->setBackgroundOrigin( ParentOrigin );
    m_dataName->setBackgroundPixmap( *backgroundPixmap() );
    m_dataName->setFont( QFont( font.family(), 12 ) );
    m_dataName->setText( toUnicode( "数据版本:" ) );

    m_serialName = new QLabel( this, 0 );
    m_serialName->setGeometry( 15, 113, 65, 15 );
    m_serialName->setAlignment( AlignLeft | AlignTop );
    m_serialName->setBackgroundOrigin( ParentOrigin );
    m_serialName->setBackgroundPixmap( *backgroundPixmap() );
    m_serialName->setFont( QFont( font.family(), 12 ) );
    m_serialName->setText( toUnicode( "机身编号:" ) );

    m_telName = new QLabel( this, 0 );
    m_telName->setGeometry( 15, 141, 65, 15 );
    m_telName->setAlignment( AlignLeft | AlignTop );
    m_telName->setBackgroundOrigin( ParentOrigin );
    m_telName->setBackgroundPixmap( *backgroundPixmap() );
    m_telName->setFont( QFont( font.family(), 12 ) );
    m_telName->setText( toUnicode( "客服电话:" ) );

    m_urlName = new QLabel( this, 0 );
    m_urlName->setGeometry( 15, 169, 65, 15 );
    m_urlName->setAlignment( AlignLeft | AlignTop );
    m_urlName->setBackgroundOrigin( ParentOrigin );
    m_urlName->setBackgroundPixmap( *backgroundPixmap() );
    m_urlName->setFont( QFont( font.family(), 12 ) );
    m_urlName->setText( toUnicode( "下载地址:" ) );

    m_type = new QLabel( this, "ProType" );
    m_type->setGeometry( 85, 29, 210, 15 );
    m_type->setAlignment( AlignLeft | AlignTop );
    m_type->setBackgroundOrigin( ParentOrigin );
    m_type->setBackgroundPixmap( *backgroundPixmap() );
    m_type->setFont( QFont( font.family(), 12 ) );

    m_data = new QLabel( this, "DataVer" );
    m_data->setGeometry( 85, 85, 210, 15 );
    m_data->setAlignment( AlignLeft | AlignTop );
    m_data->setBackgroundOrigin( ParentOrigin );
    m_data->setBackgroundPixmap( *backgroundPixmap() );
    m_data->setFont( QFont( font.family(), 12 ) );

    m_soft = new QLabel( this, "SoftVer" );
    m_soft->setGeometry( 85, 57, 210, 15 );
    m_soft->setAlignment( AlignLeft | AlignTop );
    m_soft->setBackgroundOrigin( ParentOrigin );
    m_soft->setBackgroundPixmap( *backgroundPixmap() );
    m_soft->setFont( QFont( font.family(), 12 ) );

    m_serial = new QLabel( this, "SN" );
    m_serial->setGeometry( 85, 113, 210, 15 );
    m_serial->setAlignment( AlignLeft | AlignTop );
    m_serial->setBackgroundOrigin( ParentOrigin );
    m_serial->setBackgroundPixmap( *backgroundPixmap() );
    m_serial->setFont( QFont( font.family(), 12 ) );

    m_tel = new QLabel( this, "ClientTel" );
    m_tel->setGeometry( 85, 141, 210, 15 );
    m_tel->setAlignment( AlignLeft | AlignTop );
    m_tel->setBackgroundOrigin( ParentOrigin );
    m_tel->setBackgroundPixmap( *backgroundPixmap() );
    m_tel->setFont( QFont( font.family(), 12 ) );

    m_url = new QLabel( this, "DownURL" );
    m_url->setGeometry( 85, 169, 210, 15 );
    m_url->setAlignment( AlignLeft | AlignTop );
    m_url->setBackgroundOrigin( ParentOrigin );
    m_url->setBackgroundPixmap( *backgroundPixmap() );
    m_url->setFont( QFont( font.family(), 12 ) );

    InitParam();
    displayContext();
}

NMSystemInfo::NMSystemInfo( QWidget *parent, const char *name, WFlags f )
    : NMQWidget( parent, name, f, TRUE )
{
    setBackgroundColor( white );
    clearWFlags( WStyle_Minimize );
    QPixmap bg = Resource::loadPixmap( "/np1000/systemsettings/productinfo_bg2.png" );
    setBackgroundPixmap( bg );
    setFixedSize( 320, 214 );
    createWidget();
}

NMSystemInfo::~NMSystemInfo()
{
    if ( m_type ) {
        delete m_type;
        m_type = 0;
    }
    if ( m_data ) {
        delete m_data;
        m_data = 0;
    }
    if ( m_soft ) {
        delete m_soft;
        m_soft = 0;
    }
    if ( m_serial ) {
        delete m_serial;
        m_serial = 0;
    }
    if ( m_tel ) {
        delete m_tel;
        m_tel = 0;
    }
    if ( m_url ) {
        delete m_url;
        m_url = 0;
    }
}
