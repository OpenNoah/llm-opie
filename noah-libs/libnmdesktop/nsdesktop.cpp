/*
 * libnmdesktop -- NSDesktop, see nsdesktop.h, and the plugin entry point. Reconstructed
 * from the vendor plugin (notes 42).
 */
#include "nsdesktop.h"
#include "desktopbar.h"
#include "nsdtabview.h"
#include "nsdiconareaview.h"
#include "nsdsubmenuview.h"
#include "nsdanimateview.h"
#include "nsdapplistview.h"

#include <qpe/config.h>
#include <qapplication.h>
#include <qlayout.h>
#include <qtranslator.h>
#include <qtextcodec.h>
#include <iostream>
#include <stdlib.h>

// The plugin entry point qpe resolves with dlsym (core/launcher Launcher::newDesktop).
extern "C" NMDesktopBase *createNMDesktop( QWidget *parent )
{
    return new NSDesktop( parent, 0, Qt::WStyle_Customize );
}

void NSDesktop::showAppList()
{
    if ( !pAppListView )
        return;
    pAppListView->close();
    pAppListView->showAppList();
}

void NSDesktop::initUI()
{
    pVLayout = new QVBoxLayout( this );
    pDesktopBar = new DesktopBar( this );
    pHLayout = new QHBoxLayout();
    pTabView = new NSDTabView( this, 0, WStyle_Customize );
    pIconAreaView = new NSDIconAreaView( this, 0, WStyle_Customize | WRepaintNoErase );
    pDesktopBar->setFixedSize( 320, 24 );
    pTabView->setFixedSize( 69, 216 );
    pIconAreaView->setFixedSize( 251, 216 );
    // (the vendor's signatures, spaces included)
    connect( pTabView, SIGNAL( tabChange(const QString &,bool ) ),
             pIconAreaView, SLOT( slotShowIA(const QString &,bool ) ) );
    connect( pIconAreaView, SIGNAL( tabChange(const QString &) ),
             pTabView, SLOT( slotShowWA(const QString &) ) );
    connect( pTabView, SIGNAL( mousePress() ), pIconAreaView, SLOT( stopIFocusTimer() ) );
    connect( pIconAreaView, SIGNAL( focuseIn() ), pTabView, SLOT( initPlaySound() ) );
    connect( pIconAreaView, SIGNAL( focuseOut() ), pTabView, SLOT( DestroyPlaySound() ) );
    connect( pDesktopBar, SIGNAL( clickStatusIcon(int, int) ),
             this, SIGNAL( clickStatusIcon(int, int) ) );
    connect( pDesktopBar, SIGNAL( clickAppListIcon() ), this, SLOT( showAppList() ) );
    pHLayout->addWidget( pTabView );
    pHLayout->addWidget( pIconAreaView );
    pVLayout->addWidget( pDesktopBar );
    pVLayout->addLayout( pHLayout );
    pDesktopBar->setFocusPolicy( NoFocus );
    pTabView->setFocusPolicy( NoFocus );
    pIconAreaView->setFocusPolicy( StrongFocus );

    pSubMenuView = new NSDSubMenuView();
    connect( pIconAreaView, SIGNAL( showSubWindow(const QString &) ),
             this, SLOT( showSubWindow(const QString &) ) );
    pSubMenuView->hide();
    pAnimateView = new NSDAnimateView();
    pAnimateView->hide();
    pAppListView = new NSDAppListView();
    connect( pAppListView, SIGNAL( setAppListIcon(int) ), pDesktopBar, SLOT( setAppListIcon(int) ) );
    pAppListView->hide();
}

// Escape closes whichever top-level window is up.
void NSDesktop::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    if ( e->key() == Key_Escape ) {
        if ( pSubMenuView && pSubMenuView->isVisible() )
            pSubMenuView->close();
        if ( pAnimateView && pAnimateView->isVisible() )
            pAnimateView->close();
        if ( pAppListView && pAppListView->isVisible() )
            pAppListView->close();
    }
    QWidget::keyPressEvent( e );
}

NSDesktop::~NSDesktop()
{
    // the child widgets and pVLayout go with the widget
    if ( pHLayout ) {
        delete pHLayout;
        pHLayout = 0;
    }
    if ( pSubMenuView ) {
        delete pSubMenuView;
        pSubMenuView = 0;
    }
    if ( pAnimateView ) {
        delete pAnimateView;
        pAnimateView = 0;
    }
    if ( pAppListView ) {
        delete pAppListView;
        pAppListView = 0;
    }
}

void NSDesktop::setStatusIcon( int type, int value )
{
    if ( pDesktopBar )
        pDesktopBar->setStatusIcon( type, value );
}

void NSDesktop::setTask( const AppLnk &app, int status )
{
    switch ( status ) {
    case 0:
        pAnimateView->startAnimate( &app, 2 );
        pAppListView->setTask( app, 0 );
        break;
    case 1:
        pAppListView->setTask( app, 1 );
        break;
    case 2:
        pAnimateView->startAnimate( &app, 0 );
        break;
    case 3:
        pAnimateView->startAnimate( &app, 1 );
        break;
    case 4:
        pAnimateView->startAnimate( &app, 3 );
        break;
    }
}

void NSDesktop::newView( const QString &name, const QPixmap &pix, const QString &text )
{
    if ( pTabView )
        pTabView->insertTab( name, pix, text );
}

void NSDesktop::resetDesktopBg()
{
    QString defBg = QString( getenv( "OPIEDIR" ) ) + "/data/system/turnon/bg/bg1.png";
    Config cfg( "qpe" );
    cfg.setGroup( "Appearance" );
    QString bg = cfg.readEntry( "DesktopBg", defBg );
    setBackgroundPixmap( QPixmap( bg ) );
    if ( pDesktopBar )
        pDesktopBar->redrawAll();
    if ( pIconAreaView )
        pIconAreaView->resetDesktopBg();
    if ( pTabView )
        pTabView->resetDesktopBg();
    if ( pSubMenuView )
        pSubMenuView->resetDesktopBg();
    if ( pAppListView )
        pAppListView->resetDesktopBg();
}

void NSDesktop::applicationAdded( const QString &type, const AppLnk &app )
{
    if ( pIconAreaView )
        pIconAreaView->addItem( type, &app );
}

void NSDesktop::DestroyPlaySound()
{
    if ( pTabView )
        pTabView->DestroyPlaySound();
}

void NSDesktop::showSubWindow( const QString &dir )
{
    if ( !pSubMenuView )
        return;
    pSubMenuView->setCaption( dir );
    pSubMenuView->setDir( dir );
    pSubMenuView->close();
    pSubMenuView->showMaximized();
}

void NSDesktop::initAllPointNULL()
{
    pVLayout = 0;
    pHLayout = 0;
    pDesktopBar = 0;
    pTabView = 0;
    pIconAreaView = 0;
    pSubMenuView = 0;
    pAnimateView = 0;
    pAppListView = 0;
}

NSDesktop::NSDesktop( QWidget *parent, const char *name, WFlags f )
    : NMDesktopBase( parent, name, f | WStyle_Customize )
{
    initAllPointNULL();
    // vendor bug: the translator is a local, so it is removed from qApp again (its
    // destructor) when the constructor returns
    QTranslator trans( 0 );
    QString fn( "libnmdesktop.qm" );
    QString dir = QString( getenv( "OPIEDIR" ) ) + "/i18n/" + QTextCodec::locale();
    if ( trans.load( fn, dir ) )
        qApp->installTranslator( &trans );
    setFixedSize( 320, 240 );
    setBackgroundColor( white );
    resetDesktopBg();
    initUI();
}
