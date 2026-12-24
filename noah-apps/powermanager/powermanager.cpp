#include <qapplication.h>
#include <qlist.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qwidgetstack.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/resource.h>
#include "nmbatteryview.h"
#include "nmpushbutton.h"
#include "nmradiosview.h"
#include "nmtapbutton.h"
#include "powermanager.h"

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}
PowerManager::PowerManager( QWidget *parent, const char *name, WFlags )
    : QFrame( parent, name, WStyle_Maximize | WStyle_ContextHelp | WRepaintNoErase )
{
    setCaption( toUnicode( "电源管理" ) );
    QPixmap background = Resource::loadPixmap( "/np1000/systemsettings/powermanager_bg.png" );
    setBackgroundPixmap( background );
    m_screenTab = new NMTapButton( this, 0, 0 );
    m_screenTab->setFocusPolicy( NoFocus );
    m_screenTab->setText( toUnicode( "屏幕待机" ) );
    m_screenTab->setBackgroundPixmap( background );
    m_screenTab->setBackgroundOrigin( ParentOrigin );
    m_screenTab->setGeometry( 0, 16, 92, 39 );
    connect( m_screenTab, SIGNAL( clicked () ), this, SLOT( goScreenSet() ) );
    m_shutdownTab = new NMTapButton( this, 0, 0 );
    m_shutdownTab->setFocusPolicy( NoFocus );
    m_shutdownTab->setText( toUnicode( "自动关机" ) );
    m_shutdownTab->setBackgroundPixmap( background );
    m_shutdownTab->setBackgroundOrigin( ParentOrigin );
    m_shutdownTab->setGeometry( 0, 56, 92, 39 );
    connect( m_shutdownTab, SIGNAL( clicked () ), this, SLOT( goShutdownSet() ) );
    m_batteryTab = new NMTapButton( this, 0, 0 );
    m_batteryTab->setFocusPolicy( NoFocus );
    m_batteryTab->setText( toUnicode( "电池状态" ) );
    m_batteryTab->setBackgroundPixmap( background );
    m_batteryTab->setBackgroundOrigin( ParentOrigin );
    m_batteryTab->setGeometry( 0, 96, 92, 39 );
    connect( m_batteryTab, SIGNAL( clicked () ), this, SLOT( goBatterySat() ) );
    m_stack = new QWidgetStack( this );
    m_stack->setGeometry( 92, 0, 224, 184 );
    QList<QString> screen;
    screen.append( new QString( toUnicode( " 30秒" ) ) );
    screen.append( new QString( toUnicode( " 60秒" ) ) );
    screen.append( new QString( toUnicode( " 90秒" ) ) );
    screen.append( new QString( toUnicode( " 120秒" ) ) );
    screen.append( new QString( toUnicode( " 150秒" ) ) );
    screen.append( new QString( toUnicode( " 从不" ) ) );
    m_screen = new NMRadiosView( screen, m_stack, 0 );
    m_screen->setBackgroundOrigin( ParentOrigin );
    m_stack->addWidget( m_screen, 0 );
    QList<QString> shutdown;
    shutdown.append( new QString( toUnicode( " 3分钟" ) ) );
    shutdown.append( new QString( toUnicode( " 5分钟" ) ) );
    shutdown.append( new QString( toUnicode( " 10分钟" ) ) );
    shutdown.append( new QString( toUnicode( " 20分钟" ) ) );
    shutdown.append( new QString( toUnicode( " 30分钟" ) ) );
    shutdown.append( new QString( toUnicode( " 从不" ) ) );
    m_shutdown = new NMRadiosView( shutdown, m_stack, 0 );
    m_shutdown->setBackgroundOrigin( ParentOrigin );
    m_stack->addWidget( m_shutdown, 1 );
    m_battery = new NMBatteryView( m_stack );
    m_battery->setBackgroundOrigin( ParentOrigin );
    m_stack->addWidget( m_battery, 2 );
    m_apply = new NMPushButton( this, 0, 0 );
    m_apply->setFocusPolicy( NoFocus );
    m_apply->setText( toUnicode( "应用" ) );
    m_apply->setBackgroundPixmap( background );
    m_apply->setBackgroundOrigin( ParentOrigin );
    m_apply->setGeometry( 92, 189, 53, 22 );
    connect( m_apply, SIGNAL( clicked () ), this, SLOT( procApply() ) );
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
    qApp->setMainWidget( this );
    qApp->installEventFilter( this );
    initConfig();
    goScreenSet();
}

static inline int dimToIndex( int dim )
{
    if ( dim <= 0 )
        return 5;
    if ( dim > 0 && dim <= 180 )
        return 0;
    if ( dim > 180 && dim <= 300 )
        return 1;
    if ( dim > 300 && dim <= 600 )
        return 2;
    if ( dim > 600 && dim <= 1200 )
        return 3;
    if ( dim > 1200 && dim <= 1800 )
        return 4;
    return 5;
}

static inline int lightOffToIndex( int off )
{
    if ( off > 0 && off <= 30 )
        return 0;
    if ( off > 30 && off <= 60 )
        return 1;
    if ( off > 60 && off <= 90 )
        return 2;
    if ( off > 90 && off <= 120 )
        return 3;
    if ( off > 120 && off <= 150 )
        return 4;
    return 5;
}
void PowerManager::initConfig()
{
    Config cfg( "apm" );
    cfg.setGroup( "Battery" );
    int dim = cfg.readNumEntry( "Dim", 600 );
    int index = dimToIndex( dim );
    m_shutdown->setButton( index );
    int off = cfg.readNumEntry( "LightOff", 150 );
    index = lightOffToIndex( off );
    m_screen->setButton( index );
}

bool PowerManager::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            applyAllChanged();
            close();
            return TRUE;
        }
    }
    return FALSE;
}

void PowerManager::procOK()
{
    applyAllChanged();
    close();
}

void PowerManager::procApply()
{
    applyAllChanged();
}

static inline int indexToDim( int index )
{
    int dim = 180;
    switch ( index ) {
    case 0:
        dim = 180;
        break;
    case 1:
        dim = 300;
        break;
    case 2:
        dim = 600;
        break;
    case 3:
        dim = 1200;
        break;
    case 4:
        dim = 1800;
        break;
    case 5:
        dim = 0;
        break;
    }
    return dim;
}

static inline int indexToLightOff( int index )
{
    int off = 30;
    switch ( index ) {
    case 0:
        off = 30;
        break;
    case 1:
        off = 60;
        break;
    case 2:
        off = 90;
        break;
    case 3:
        off = 120;
        break;
    case 4:
        off = 150;
        break;
    case 5:
        off = 0;
        break;
    }
    return off;
}
void PowerManager::applyAllChanged()
{
    Config cfg( "apm" );
    cfg.setGroup( "Battery" );
    int dim = indexToDim( m_shutdown->id( m_shutdown->selected() ) );
    cfg.writeEntry( "Dim", dim );
    int off = indexToLightOff( m_screen->id( m_screen->selected() ) );
    cfg.writeEntry( "LightOff", off );
    cfg.setGroup( "AC" );
    cfg.writeEntry( "Dim", dim );
    cfg.writeEntry( "LightOff", off );
    QCopEnvelope e( "QPE/System", "setScreenSaverInterval(int)" );
    e << -1;
}

void PowerManager::procCancel()
{
    close();
}

void PowerManager::paintEvent( QPaintEvent *e )
{
    QFrame::paintEvent( e );
    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.topLeft() );
    QPainter p( &pix );
    p.translate( -r.x(), -r.y() );
    p.end();
    bitBlt( this, r.x(), r.y(), &pix );
}

void PowerManager::goScreenSet()
{
    m_screenTab->setSelected( TRUE );
    m_shutdownTab->setSelected( FALSE );
    m_batteryTab->setSelected( FALSE );
    m_stack->raiseWidget( 0 );
}

void PowerManager::goShutdownSet()
{
    m_screenTab->setSelected( FALSE );
    m_shutdownTab->setSelected( TRUE );
    m_batteryTab->setSelected( FALSE );
    m_stack->raiseWidget( 1 );
}

void PowerManager::goBatterySat()
{
    m_screenTab->setSelected( FALSE );
    m_shutdownTab->setSelected( FALSE );
    m_batteryTab->setSelected( TRUE );
    m_stack->raiseWidget( 2 );
}

// Not used. RE: the binary has no name for it
void PowerManager::initialize()
{
}
