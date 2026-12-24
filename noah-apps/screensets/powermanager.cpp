#include <qapplication.h>
#include <qlist.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qwidgetstack.h>
#include <qpe/resource.h>
#include "nmimagesets.h"
#include "nmledsets.h"
#include "nmpushbutton.h"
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
    setCaption( toUnicode( "屏幕设置" ) );
    QPixmap background = Resource::loadPixmap( "/np1000/systemsettings/powermanager_bg.png" );
    setBackgroundPixmap( background );
    m_ledTab = new NMTapButton( this, 0, 0 );
    m_ledTab->setText( toUnicode( "显示调节" ) );
    m_ledTab->setBackgroundPixmap( background );
    m_ledTab->setBackgroundOrigin( ParentOrigin );
    m_ledTab->setGeometry( 0, 16, 92, 39 );
    m_ledTab->setFocusPolicy( NoFocus );
    connect( m_ledTab, SIGNAL( clicked () ), this, SLOT( goLedSets() ) );
    m_bgTab = new NMTapButton( this, 0, 0 );
    m_bgTab->setText( toUnicode( "桌面背景" ) );
    m_bgTab->setBackgroundPixmap( background );
    m_bgTab->setBackgroundOrigin( ParentOrigin );
    m_bgTab->setGeometry( 0, 56, 92, 39 );
    m_bgTab->setFocusPolicy( NoFocus );
    connect( m_bgTab, SIGNAL( clicked () ), this, SLOT( goDesktopBgSets() ) );
    m_stack = new QWidgetStack( this );
    m_stack->setGeometry( 92, 0, 224, 184 );
    m_ledSets = new NMLedSets( m_stack );
    m_ledSets->setBackgroundOrigin( ParentOrigin );
    m_stack->addWidget( m_ledSets, 0 );
    QList<QString> names;
    names.append( new QString( toUnicode( "背景一" ) ) );
    names.append( new QString( toUnicode( "背景二" ) ) );
    names.append( new QString( toUnicode( "背景三" ) ) );
    m_imageSets = new NMImageSets( names, m_stack, 0 );
    m_imageSets->setBackgroundOrigin( ParentOrigin );
    m_stack->addWidget( m_imageSets, 1 );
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
    goLedSets();
}

void PowerManager::procOK()
{
    m_ledSets->applyAllChanged( TRUE );
    m_imageSets->SaveConfig();
    close();
}

bool PowerManager::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            close();
            return TRUE;
        } else if ( key == Key_Enter ) {
            m_ledSets->applyAllChanged( TRUE );
            m_imageSets->SaveConfig();
            close();
            return TRUE;
        }
    }
    return FALSE;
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

void PowerManager::goLedSets()
{
    m_ledTab->setSelected( TRUE );
    m_bgTab->setSelected( FALSE );
    m_stack->raiseWidget( 0 );
}

void PowerManager::goDesktopBgSets()
{
    m_ledTab->setSelected( FALSE );
    m_bgTab->setSelected( TRUE );
    m_stack->raiseWidget( 1 );
}

void PowerManager::procApply()
{
    m_ledSets->applyAllChanged( TRUE );
    m_imageSets->SaveConfig();
}

void PowerManager::goThemeSets()
{
}

// Not used. RE: the binary has no name for it
void PowerManager::initialize()
{
}

void PowerManager::keyReleaseEvent( QKeyEvent * )
{
}
