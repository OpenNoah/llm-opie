#include <qapplication.h>
#include <qlist.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qwidgetstack.h>
#include <qpe/config.h>
#include <qpe/resource.h>
#include "nmbatteryview.h"
#include "nmpushbutton.h"
#include "nmradiosview.h"
#include "nmtapbutton.h"
#include "powermanager.h"
#include "tts.h"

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

void PowerManager::procCancel()
{
    close();
}

bool PowerManager::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( ( (QKeyEvent *)e )->key() == Key_Enter ) {
            applyAllChanged();
            close();
            return TRUE;
        }
    }
    return FALSE;
}

void PowerManager::goScreenSet()
{
    m_roleTab->setSelected( TRUE );
    m_speedTab->setSelected( FALSE );
    m_stack->raiseWidget( 0 );
}

void PowerManager::procOK()
{
    applyAllChanged();
    close();
}

void PowerManager::goShutdownSet()
{
    m_roleTab->setSelected( FALSE );
    m_speedTab->setSelected( FALSE );
    m_stack->raiseWidget( 1 );
}

void PowerManager::applyAllChanged()
{
    Config cfg( "tts" );
    cfg.setGroup( "config" );
    m_speed = m_speedView->value();
    cfg.writeEntry( "VoiceSpeed", m_speed );
    m_role = m_roles->id( m_roles->selected() );
    cfg.writeEntry( "Role", m_role );
    cfg.write();
    TTS_TtsModeChanged();
}

void PowerManager::goBatterySat()
{
    m_roleTab->setSelected( FALSE );
    m_speedTab->setSelected( TRUE );
    m_stack->raiseWidget( 2 );
}

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

// Not used. RE: the binary has no name for it
void PowerManager::initialize()
{
}

PowerManager::PowerManager( QWidget *parent, const char *name, WFlags )
    : QFrame( parent, name, WStyle_Maximize | WStyle_ContextHelp | WRepaintNoErase )
{
    setCaption( toUnicode( "TTS设置" ) );
    QPixmap background = Resource::loadPixmap( "/np1000/systemsettings/powermanager_bg.png" );
    setBackgroundPixmap( background );
    m_roleTab = new NMTapButton( this, 0, 0 );
    m_roleTab->setFocusPolicy( NoFocus );
    m_roleTab->setText( toUnicode( "发音类型" ) );
    m_roleTab->setBackgroundPixmap( background );
    m_roleTab->setBackgroundOrigin( ParentOrigin );
    m_roleTab->setGeometry( 0, 16, 92, 39 );
    connect( m_roleTab, SIGNAL( clicked () ), this, SLOT( goScreenSet() ) );
    m_speedTab = new NMTapButton( this, 0, 0 );
    m_speedTab->setFocusPolicy( NoFocus );
    m_speedTab->setText( toUnicode( "速度调节" ) );
    m_speedTab->setBackgroundPixmap( background );
    m_speedTab->setBackgroundOrigin( ParentOrigin );
    m_speedTab->setGeometry( 0, 56, 92, 39 );
    connect( m_speedTab, SIGNAL( clicked () ), this, SLOT( goBatterySat() ) );
    m_stack = new QWidgetStack( this );
    m_stack->setGeometry( 92, 0, 224, 184 );
    QList<QString> roles;
    roles.append( new QString( toUnicode( " 女声" ) ) );
    roles.append( new QString( toUnicode( " 男声" ) ) );
    m_roles = new NMRadiosView( roles, m_stack, 0 );
    m_roles->setBackgroundOrigin( ParentOrigin );
    m_stack->addWidget( m_roles, 0 );
    m_speedView = new NMBatteryView( m_stack );
    m_speedView->setBackgroundOrigin( ParentOrigin );
    m_stack->addWidget( m_speedView, 2 );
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

void PowerManager::initConfig()
{
    Config cfg( "tts" );
    cfg.setGroup( "config" );
    m_speed = cfg.readNumEntry( "VoiceSpeed", 5 );
    m_role = cfg.readNumEntry( "Role", 0 );
    if ( m_role >= 0 && m_role < 2 )
        m_roles->setButton( m_role );
    if ( m_speed >= 0 && m_speed <= 10 )
        m_speedView->setValue( m_speed );
}

void PowerManager::procApply()
{
    applyAllChanged();
}
