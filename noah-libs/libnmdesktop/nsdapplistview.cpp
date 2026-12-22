/*
 * libnmdesktop -- NSDAppListView, see nsdapplistview.h. Reconstructed from the vendor
 * plugin (notes 42).
 */
#include "nsdapplistview.h"
#include "nsdhostbg.h"
#include <qtopia/noahresize.h>

#include <qlayout.h>
#include <qpushbutton.h>
#include <qpixmap.h>
#include <qlist.h>
#include <qpe/config.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef NOAH_HOST_ROOTFS
extern "C" void noahQpeKill( const char *app );    // core/launcher/applauncher.cpp
#endif


NSDAppListView::~NSDAppListView()
{
    if ( pHLayout ) {
        delete pHLayout;
        pHLayout = NULL;
    }
}

void NSDAppListView::setBgPixmap()
{
    QString strBg = QString( getenv( "OPIEDIR" ) ) + "/data/system/turnon/bg/bg1.png";
    Config cfg( "qpe" );
    cfg.setGroup( "Appearance" );
    QString strFile = cfg.readEntry( "DesktopBg", strBg );
#ifdef NOAH_HOST_RESIZE
    setBackgroundPixmap( nsdHostBg( QPixmap( strFile ), size() ) );
#else
    setBackgroundPixmap( QPixmap( strFile ) );
#endif
}

#ifdef NOAH_HOST_RESIZE
void NSDAppListView::resizeEvent( QResizeEvent *e )
{
    QWidget::resizeEvent( e );
    setBgPixmap();
    if ( pTaskIAView )
        pTaskIAView->resetDesktopBg();
}
#endif

NSDAppListView::NSDAppListView( QWidget *parent, const char *name, WFlags f )
    : QWidget( parent, name, f )
{
    pHLayout = NULL;
    pTaskIAView = NULL;
    setFixedWidth( 280 );
    setBackgroundColor( Qt::blue );
    setCaption( tr( "TaskManager" ) );
    setBgPixmap();
    initUI();
}

void NSDAppListView::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
        hide();
    QWidget::keyPressEvent( e );
}

void NSDAppListView::initUI()
{
    pVLayout = new QVBoxLayout( this );
    pVLayout->setMargin( 0 );
    pVLayout->setSpacing( 0 );
    pTaskIAView = new NSDTaskIconAreaView( this, 0, WRepaintNoErase );
    pHLayout = new QHBoxLayout();
    pHLayout->setMargin( 0 );
    pBtnSwitch = new QPushButton( tr( "Switch" ), this );
    pBtnKill = new QPushButton( tr( "Kill" ), this );
    pBtnKillAll = new QPushButton( tr( "KillAll" ), this );
#ifdef NOAH_HOST_RESIZE
    pTaskIAView->setMinimumWidth( 280 );
    noahOwnLayout( this );      // pVLayout
#else
    pTaskIAView->setFixedWidth( 280 );
#endif
    pBtnSwitch->setFixedHeight( 24 );
    pBtnKill->setFixedHeight( 24 );
    pBtnKillAll->setFixedHeight( 24 );
    pHLayout->addWidget( pBtnSwitch );
    pHLayout->addWidget( pBtnKill );
    pHLayout->addWidget( pBtnKillAll );
    pVLayout->addWidget( pTaskIAView );
    pVLayout->addLayout( pHLayout );
    connect( pTaskIAView, SIGNAL( setAppListIcon(int) ), this, SIGNAL( setAppListIcon(int) ) );
    connect( pTaskIAView, SIGNAL( switchWindow() ), this, SLOT( hide() ) );
    connect( pBtnSwitch, SIGNAL( clicked() ), this, SLOT( clickedBtnSwitch() ) );
    connect( pBtnKill, SIGNAL( clicked() ), this, SLOT( clickedBtnKill() ) );
    connect( pBtnKillAll, SIGNAL( clicked() ), this, SLOT( clickedBtnKillAll() ) );
    pTaskIAView->setFocusPolicy( StrongFocus );
    pTaskIAView->setFocus();
    pBtnSwitch->setFocusPolicy( NoFocus );
    pBtnKill->setFocusPolicy( NoFocus );
    pBtnKillAll->setFocusPolicy( NoFocus );
}

void NSDAppListView::clickedBtnSwitch()
{
    if ( !pTaskIAView ) {
        puts( "error: NULL==pTaskIAView" );
        return;
    }
    int i = pTaskIAView->getIFocusNo();
    int n = pTaskIAView->list.count();
    if ( i < 0 || i >= n )
        return;
    pTaskIAView->clickIcon( i );
    hide();
}

void NSDAppListView::clickedBtnKill()
{
    if ( !pTaskIAView ) {
        puts( "error: NULL==pTaskIAView" );
        return;
    }
    int i = pTaskIAView->getIFocusNo();
    int n = pTaskIAView->list.count();
    if ( i >= 0 && i < n ) {
        const AppLnk *pApp = pTaskIAView->getApp( i );
        if ( !pApp ) {
            printf( "%s NULL==pApp \n", __PRETTY_FUNCTION__ );
            return;
        }
#ifdef NOAH_HOST_ROOTFS
        noahQpeKill( pApp->exec().latin1() );
#else
        char cmd[128];
        sprintf( cmd, "killall -9 %s", pApp->exec().latin1() );
        system( cmd );
#endif
    }
    if ( n == 0 )
        hide();
    else
        update();
}

void NSDAppListView::resetDesktopBg()
{
    setBgPixmap();
    if ( pTaskIAView )
        pTaskIAView->resetDesktopBg();
}

void NSDAppListView::clickedBtnKillAll()
{
    if ( !pTaskIAView ) {
        puts( "error: NULL==pTaskIAView" );
        return;
    }
    int n = pTaskIAView->list.count();
    QList<AppLnk> appList;
    for ( int i = 0; i < n; i++ )
        appList.append( pTaskIAView->getApp( i ) );
    pTaskIAView->clear();
    for ( int i = 0; i < n; i++ ) {
        const AppLnk *pApp = appList.at( i );
        if ( pApp ) {
#ifdef NOAH_HOST_ROOTFS
            noahQpeKill( pApp->exec().latin1() );
#else
            char cmd[128];
            sprintf( cmd, "killall -9 %s", pApp->exec().latin1() );
            system( cmd );
#endif
        } else {
            printf( "%s NULL==pApp \n", __PRETTY_FUNCTION__ );
            return;
        }
    }
    appList.clear();
    hide();
    setAppListIcon( 0 );
}

void NSDAppListView::setTask( const AppLnk &app, int state )
{
    if ( pTaskIAView ) {
        pTaskIAView->setTask( app, state );
        if ( isVisible() ) {
            if ( pTaskIAView->list.count() == 0 )
                hide();
            else
                update();
        }
    }
}

void NSDAppListView::showAppList()
{
    setGeometry( 20, 40, 280, 184 );
    if ( pTaskIAView ) {
#ifdef NOAH_HOST_RESIZE
        pTaskIAView->setMinimumHeight( 160 );
#else
        pTaskIAView->setFixedHeight( 160 );
#endif
        pTaskIAView->setFocusPolicy( StrongFocus );
        pTaskIAView->setFocus();
        pTaskIAView->setIFocusNo( -1 );
    }
    show();
}
