#include <qtextcodec.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qwidgetstack.h>
#include <qapplication.h>
#include <qpe/resource.h>
#include "nmtapbutton.h"
#include "nmsysteminfo.h"
#include "nmstorageinfo.h"
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include "productinfo.h"

bool ProductInfo::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        if ( ( (QKeyEvent *)e )->key() == Key_Escape ) {
            close();
            return TRUE;
        }
    }
    return FALSE;
}

void ProductInfo::keyReleaseEvent( QKeyEvent * )
{
}

void ProductInfo::initData()
{
}

void ProductInfo::goSystemInfo()
{
    m_systemButton->setSelected( TRUE );
    m_storageButton->setSelected( FALSE );
    m_stack->raiseWidget( 0 );
}

static QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}

void ProductInfo::paintEvent( QPaintEvent *e )
{
    QFrame::paintEvent( e );
    // RE: vendor quirk: the buffer is drawn although nothing was painted into it
    QRect r = e->rect();
    QPixmap pix( r.size() );
    pix.fill( this, r.topLeft() );
    QPainter p( &pix );
    p.translate( -r.left(), -r.top() );
    p.end();
    bitBlt( this, r.x(), r.y(), &pix );
}

// RE: vendor quirk: parent is used, but f is not
ProductInfo::ProductInfo( QWidget *parent, const char *name, WFlags f )
    : QFrame( parent, name, WStyle_Maximize | WStyle_ContextHelp | WRepaintNoErase )
{
    NOAH_STAGE( 320, 240 )
    NOAH_VIEW_SCALED( this )
    setCaption( toUnicode( "产品信息" ) );
    QPixmap bg = Resource::loadPixmap( "/np1000/systemsettings/productinfo_bg.png" );
    setBackgroundPixmap( bg );

    m_systemButton = new NMTapButton( this, 0, 0 );
    m_systemButton->setText( toUnicode( "系统信息" ) );
    m_systemButton->setBackgroundPixmap( bg );
    m_systemButton->setBackgroundOrigin( ParentOrigin );
    m_systemButton->setGeometry( 0, 16, 92, 39 );
    m_systemButton->setFocusPolicy( NoFocus );
    connect( m_systemButton, SIGNAL( clicked () ), this, SLOT( goSystemInfo() ) );

    m_storageButton = new NMTapButton( this, 0, 0 );
    m_storageButton->setText( toUnicode( "空间信息" ) );
    m_storageButton->setBackgroundPixmap( bg );
    m_storageButton->setBackgroundOrigin( ParentOrigin );
    m_storageButton->setGeometry( 0, 56, 92, 39 );
    m_storageButton->setFocusPolicy( NoFocus );
    connect( m_storageButton, SIGNAL( clicked () ), this, SLOT( goStorageInfo() ) );

    m_stack = new QWidgetStack( this, 0 );
    m_stack->setGeometry( 92, 0, 229, 213 );
    m_systemInfo = new NMSystemInfo( m_stack, 0, 0 );
    m_stack->addWidget( m_systemInfo, 0 );
    m_storageInfo = new NMStorageInfo( m_stack, 0, 0 );
    m_storageInfo->setBackgroundPixmap( bg );
    m_storageInfo->setBackgroundOrigin( ParentOrigin );
    m_stack->addWidget( m_storageInfo, 1 );

    qApp->setMainWidget( this );
    qApp->installEventFilter( this );
    goSystemInfo();
}

void ProductInfo::goStorageInfo()
{
    m_systemButton->setSelected( FALSE );
    m_storageButton->setSelected( TRUE );
    m_stack->raiseWidget( 1 );
}
