/*
 * libnmdesktop -- NSDSubMenuView, see nsdsubmenuview.h. Reconstructed from the vendor
 * plugin (notes 42).
 */
#include "nsdsubmenuview.h"
#include "nsdhostbg.h"

#include <qlayout.h>
#include <qpixmap.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>


void NSDSubMenuView::setBgPixmap()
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
void NSDSubMenuView::resizeEvent( QResizeEvent *e )
{
    NMQWidget::resizeEvent( e );
    setBgPixmap();
    if ( pSubIAView )
        pSubIAView->resetDesktopBg();
}
#endif

NSDSubMenuView::~NSDSubMenuView()
{
    if ( pAppLnkSet ) {
        delete pAppLnkSet;
        pAppLnkSet = NULL;
    }
    if ( pDirLnk ) {
        delete pDirLnk;
        pDirLnk = NULL;
    }
    if ( pSubIAView ) {
        delete pSubIAView;
        pSubIAView = NULL;
    }
    if ( pLayout ) {
        delete pLayout;
        pLayout = NULL;
    }
}

void NSDSubMenuView::setDir( const QString &dir )
{
    if ( !pSubIAView )
        return;
    strDir = dir;
    pSubIAView->clear();
    if ( pAppLnkSet ) {
        delete pAppLnkSet;
        pAppLnkSet = NULL;
    }
    if ( pDirLnk ) {
        delete pDirLnk;
        pDirLnk = NULL;
    }
    if ( dir.compare( "extendapps/program/" ) == 0 ) {
        setName( "extendapps-menu" );
        setWFlags( getWFlags() | WStyle_ContextHelp );
        pAppLnkSet = new AppLnkSet( QPEApplication::exappDir() + "apps/" );
        pDirLnk = new AppLnk( QPEApplication::exappDir() + "apps/" + ".directory" );
    } else {
        setName( "subdesktop" );
        clearWFlags( WStyle_ContextHelp );
        pAppLnkSet = new AppLnkSet( QPEApplication::qpeDir() + "apps2/" + dir );
        pDirLnk = new AppLnk( QPEApplication::qpeDir() + "apps2/" + dir + ".directory" );
    }
    setIcon( pDirLnk->pixmap() );
    setCaption( pDirLnk->name() );
    QList<AppLnk> list( pAppLnkSet->children() );
    if ( dir.compare( "extendapps/program/" ) == 0 )
        list.insert( 0, new AppLnk( QPEApplication::qpeDir()
                                    + "apps2/undisplay/extendapps.desktop" ) );
    for ( const AppLnk *app = list.first(); app; app = list.next() ) {
        app->bigPixmap();
        // vendor: the sub-menu id is the literal "1Search" (it only has to be non-null
        // and the same for every icon, NSDSubIconAreaView::addItem)
        applicationAdded( "1Search", *app );
    }
    pSubIAView->hide();
    pSubIAView->show();
    pSubIAView->setFocusPolicy( StrongFocus );
    pSubIAView->setFocus();
}

void NSDSubMenuView::closeEvent( QCloseEvent *e )
{
    e->accept();
    NMQWidget::closeEvent( e );
}

NSDSubMenuView::NSDSubMenuView( QWidget *parent, const char *name, WFlags f )
    : NMQWidget( parent, name, f ), pAppLnkSet( NULL ), pDirLnk( NULL )
{
    setBgPixmap();
    pSubIAView = new NSDSubIconAreaView( this, 0, WRepaintNoErase );
    pLayout = new QVBoxLayout( this );
    pLayout->addWidget( pSubIAView );
    pSubIAView->setFocusPolicy( StrongFocus );
    pSubIAView->setFocus();
}

void NSDSubMenuView::resetDesktopBg()
{
    setBgPixmap();
    if ( pSubIAView )
        pSubIAView->resetDesktopBg();
}

void NSDSubMenuView::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
        close();
    NMQWidget::keyPressEvent( e );
}

void NSDSubMenuView::applicationAdded( const QString &id, const AppLnk &app )
{
    if ( pSubIAView )
        pSubIAView->addItem( id, &app );
}
