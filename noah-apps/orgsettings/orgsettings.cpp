#include <qmap.h>                // RE: first, for the registers in the constructor
#include <stdio.h>
#include <stdlib.h>
#include <qapplication.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include "libpassword.h"
#include "nmpushbutton.h"
#include "orgsettings.h"

static inline QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

bool OrgSettings::eventFilter( QObject *, QEvent *e )
{
    if ( m_busy || m_rebooting )
        return FALSE;
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            clickedOk();
            return TRUE;
        }
    }
    return FALSE;
}

void OrgSettings::clickedOk()
{
    qApp->removeEventFilter( this );
    if ( QMessageBox::warning( this, toUnicode( "提示信息" ), toUnicode( "程序设置及部分用户配置\n数据将被清除，是否继续?" ),
                               toUnicode( "是" ), toUnicode( "否" ), QString::null, 0, -1 ) == 0 ) {
        m_busy = TRUE;
        setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/bg.png" ) );
        m_ok->hide();
        m_cancel->hide();
        QTimer::singleShot( 0, this, SLOT(resetNp1000()) );
    } else
        qApp->installEventFilter( this );
}

void OrgSettings::paintEvent( QPaintEvent *e )
{
    QWidget::paintEvent( e );
    QPainter p( this );
    if ( m_busy ) {
        QPixmap pix( QPEApplication::qpeDir() + "pics/np1000/systemsettings/tis_1.png" );
        p.drawPixmap( ( width() - pix.width() ) / 2, ( height() - pix.height() ) / 2, pix );
        QString text;
        if ( m_rebooting )
            text = toUnicode( "正在重启系统..." );
        else
            text = toUnicode( "处理中...请稍候..." );
        QFontMetrics fm = p.fontMetrics();
        int x = ( width() - fm.width( text ) ) / 2;
        int y = ( fm.height() + height() ) / 2;
        QPen old = p.pen();
        p.setPen( Qt::white );
        p.drawText( x, y, text );
        p.setPen( old );
    } else {
        p.drawText( 69, 48, toUnicode( "出厂设置主要恢复用户修改的设置为" ) );
        p.drawText( 42, 73, toUnicode( "出厂预设值，清除配置区内的部分用户配置" ) );
        p.drawText( 41, 98, toUnicode( "及数据。" ) );
        QPen old = p.pen();
        p.setPen( QColor( 0, 0, 255 ) );
        p.drawText( 103, 146, toUnicode( "是否恢复出厂设置?" ) );
        p.setPen( old );
    }
}

OrgSettings::OrgSettings( QWidget *parent, const char *name, WFlags f )
    : NMQWidget( parent, name, f )
{
    setWFlags( WStyle_ContextHelp );
    m_busy = FALSE;
    m_rebooting = FALSE;
    QTextCodec *codec = qApp->defaultCodec();
    qApp->setDefaultCodec( QTextCodec::codecForName( "GBK" ) );
    bool ok = judgePassword( UserPassword, 0 );
    qApp->setDefaultCodec( codec );
    if ( ok ) {
        setCaption( toUnicode( "出厂设置" ) );
        setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/factory_bg.png" ) );
        m_ok = new NMPushButton( toUnicode( "确定" ), this, 0, 0 );
        m_ok->setFocusPolicy( NoFocus );
        m_ok->setGeometry( 176, 175, 53, 22 );
        connect( m_ok, SIGNAL(clicked()), this, SLOT(clickedOk()) );
        m_cancel = new NMPushButton( toUnicode( "取消" ), this, 0, 0 );
        m_cancel->setFocusPolicy( NoFocus );
        m_cancel->setGeometry( 236, 175, 53, 22 );
        connect( m_cancel, SIGNAL(clicked()), this, SLOT(close()) );
        m_ok->installEventFilter( this );
        m_cancel->installEventFilter( this );
        qApp->installEventFilter( this );
    } else {
        printf( "####exit####\n" );
        abort();
    }
}

OrgSettings::~OrgSettings()
{
}

void OrgSettings::resetNp1000()
{
    execOneCmd( "rm /tmp/np1000_config_bakup/ -rf" );
    execOneCmd( "mkdir /tmp/np1000_config_bakup/eask/ -p" );
    execOneCmd( "mkdir /tmp/np1000_config_bakup/password/ -p" );
    execOneCmd( "cp /Settings/eask/data.db /tmp/np1000_config_bakup/eask/ -rf" );
    execOneCmd( "cp /Settings/password/password.ini /tmp/np1000_config_bakup/password/ -rf" );
    execOneCmd( "rm /Settings/* -rf" );
    execOneCmd( "rm /Settings/* -rf" );
    execOneCmd( "cp /tmp/np1000_config_bakup/* /Settings/ -rf" );
    execOneCmd( "rm /tmp/np1000_config_bakup/ -rf" );
    execOneCmd( "sync" );
    qApp->processEvents();
    m_rebooting = TRUE;
    repaint( TRUE );
    for ( int i = 0; i < 5; i++ )
        qApp->processEvents();
    execOneCmd( "reboot" );
}

void OrgSettings::execOneCmd( const char *command )
{
    printf( "#%s#\n", command );
    system( command );
}
