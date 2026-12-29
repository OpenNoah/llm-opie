/*  This file is part of the KDE project
    Copyright (C) 2005-2006 ROAD Gmbh <info@road-gmbh.de>
    Copyright (C) 2005-2006 basysKom Gmbh <info@basyskom.com>

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Library General Public
    License as published by the Free Software Foundation; either
    version 2 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Library General Public License for more details.

    You should have received a copy of the GNU Library General Public License
    along with this library; see the file COPYING.LIB.  If not, write to
    the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
    Boston, MA 02110-1301, USA.
*/

#ifdef KONQ_GUI_ROAD

#include "mainwindow_road.h"
#include "popupaction.h"


#include <qpopupmenu.h>
#include <qtoolbar.h>
#include <qaction.h>
#include <qmenubar.h>
#include <qlineedit.h>
#include <qstatusbar.h>
#include <qcombobox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qhbuttongroup.h>
#include <qaccel.h>
#include <qhbox.h>
#include <qtextcodec.h> // vendor:
#include <qtooltip.h>
#include <stdio.h>

#ifdef _QT_QPE_
#include <qtopia/qcopenvelope_qws.h>
#endif

#include <config.h>

#include <roadmode.h>
#include <roadtabbar.h>
#include <websearcher.h>
#include <toggletoolbutton.h>
#include <urlcombo.h>

#include <klocale.h>
#include <kstdaction.h>
#include <kfiledialog.h>

#include "khtml_part.h"

#include "gbkstring.h" // vendor:
#ifdef NOAH_HOST_PORT
#include <qpe/noahstage.h>
#endif

CreateAction::CreateAction( QWidget *parent, QWidget *addToWidget, KActionCollection *actionCollection)
    : m_parent( parent ),
      m_addToWidget( addToWidget ),
      m_actionCollection( actionCollection )
{}

KAction *CreateAction::operator() ( const QString &text, int accel, const char *name, bool toggle, QString tip ) // vendor:
{
    return activate( new QAction( QString::null, text,
                           accel,
                           m_parent, name, toggle ), tip );
}

KAction *CreateAction::operator() ( const QIconSet &icon, int accel, const char *name, bool toggle, QString tip ) // vendor:
{
    return activate( new QAction( QString::null, icon, QString::null,
                           accel,
                           m_parent, name, toggle ), tip );
}

KAction *CreateAction::activate( QAction *qa, QString tip )
{
    qa->setToolTip( tip ); // vendor:
    qa->addTo( m_addToWidget );
    KAction *kAct = m_actionCollection->action( qa->name() );
    if (kAct)
    {
        kAct->setEnabled( true );
    }
    return kAct;
}

////////////////////////////////////////////////////////////////////////////////////

MainWindowRoad::MainWindowRoad( QStringList args ) // vendor:
    : MainWindowBase( 0, 0, WType_TopLevel|WStyle_Customize|WDestructiveClose ),
      m_toolBarShown( false ),
      m_defaultModeToolBarIdx( -1 ),
      m_defaultModeIdx( -1 ),
      m_webSearcher( 0 ),
      m_searchBackward( 0 ),
      m_zoomIn( 0 ),
      m_zoomOut( 0 ),
      m_showSecurity( 0 ),
      m_roadcfg("roadrc"),
      m_closeTab( 0 ),
      m_tabCountBtn( 0 ),
      m_mmCloseView( 0 ),
      m_qfullscreenAction( 0 ),
      m_popupMainMenuAction( 0 ), // vendor:
      m_args( args )
{
   KConfig *config = KGlobal::config();
   KConfigGroupSaver saver( config, QString::fromLatin1( "General" ) );

   m_securityIcons[NotCrypted] = getPngPixmap( "decrypted" );
   m_securityIcons[Encrypted] = getPngPixmap( "encrypted" );
   m_securityIcons[Mixed] = getPngPixmap( "halfencrypted" );

   // vendor: nothing starts this timer
   m_fullScreenTimer = new QTimer( this );
   connect( m_fullScreenTimer, SIGNAL( timeout() ), this, SLOT( setFullScreen() ) );

   s_winStyle = STYLE_MAXIMIZED;

   // vendor:
   m_zoom = true;
   m_fullScreenOnly = false;
   m_noToolBar = false;

#ifdef _QT_QPE_
   connect(qApp, SIGNAL(appMessage( const QCString&, const QByteArray& )),
            this, SLOT(message(const QCString &, const QByteArray &)) );
#endif

   // vendor: the options
   QString arg;
   for ( QStringList::Iterator it = args.begin(); it != args.end(); ++it )
   {
       (*it).latin1();
       arg = QString( (*it).latin1() );
       arg.ascii();
       if ( arg.startsWith( "--zoom-close" ) )
           m_zoom = false;
       else if ( arg.startsWith( "--title" ) )
           ;
       else if ( arg.startsWith( "--toolbar" ) )
       {
           m_noToolBar = true;
           printf( "*************MainWindowRoad::MainWindowRoad===--toolbar=== \n" );
       }
       else if ( arg.startsWith( "--frame" ) )
           ;
       else if ( arg.startsWith( "--size" ) )
           ;
       else if ( arg.startsWith( "--fullscreen" ) )
           m_fullScreenOnly = true;
   }
}

MainWindowRoad::~MainWindowRoad()
{
}

void MainWindowRoad::createNewWindow( const KURL &url, const KParts::URLArgs &args,
				    const KParts::WindowArgs &windowArgs,
				    KParts::ReadOnlyPart *&part )
{
    BrowserView *view = createNewView( url, args, windowArgs, part );
    view->setOpenedByJS( true );
    updateTabCountDisplay();
}


BrowserView *MainWindowRoad::createNewViewInternal(const KURL &url,
	const KParts::URLArgs &args, bool /*withStatus*/)
{
    BrowserView *v = MainWindowBase::createNewViewInternal(url, args);
#if QT_VERSION < 0x030000
    v->document()->view()->setVScrollBarMode(QScrollView::Auto);
    v->document()->view()->setHScrollBarMode(QScrollView::Auto);
#else
    v->document()->view()->setVScrollBarMode(QScrollView::Auto);
    v->document()->view()->setHScrollBarMode(QScrollView::Auto);
#endif 
    updateTabCountDisplay();
    return v;
}

void MainWindowRoad::setDocument( const QString &document )
{
#ifdef _QT_QPE_
    DocLnk lnk( document );
    createNewView( lnk.file().prepend( "file:" ) );
#else
//    QMainWindow::setDocument( document );
#endif
}


KURL MainWindowRoad::startupURL() const
{
    if ( !m_zoom ) // vendor:
        BrowserView::zoomFactor = 100;
    return BrowserView::homeURL();
}

QPtrListIterator<RoadMode> MainWindowRoad::getModeIterator()
{
    return QPtrListIterator<RoadMode>( m_modes );
}

int MainWindowRoad::getDefaultMode() const
{
    return m_defaultModeIdx;
}

void MainWindowRoad::setDefaultMode( int modeIdx )
{
    // shift the mode bars around to reflect the new default mode:
    // only the default bar doesn't get its own line.
    QPtrListIterator<RoadMode> it = getModeIterator();
    it.toFirst();
    for (int i = 0; it.current(); ++it, ++i)
    {
        const bool isDefault = (i == modeIdx );
        it.current()->setDefault( isDefault, m_defaultModeToolBarIdx );
    }
    m_defaultModeIdx = modeIdx;
}

void MainWindowRoad::defaultLook()
{
    kdDebug() << "MainWindowRoad::defaultLook" << endl; // vendor:
    // HACK: calling showMaximized after having been in fullscreen mode
    //       doesn't restore the window correctly, so we showNormal in between.
    if ( STYLE_MAXIMIZED == s_winStyle )
        showNormal();
    MainWindowBase::defaultLook();
}

void MainWindowRoad::initGUI()
{
    setToolBarsMovable( false );
    initMainToolbar( );
    initModeSelector( );
    disableUnusedComponents();
    if ( m_fullScreenOnly ) // vendor:
        setFullScreen();
}

void MainWindowRoad::addNewView( View *view )
{
    MainWindowBase::addNewView( view );
    emit announceNewView( view );
    stopEnabled( false );

    updateTabCountDisplay();
}

void MainWindowRoad::disconnectView( View *view )
{
    KAction *kAct = view->actionCollection()->action( "go_stop" );
    if (kAct)
        disconnect( kAct, SIGNAL( enabled( bool ) ), this, SLOT( stopEnabled( bool ) ) );
    connect( m_searchBackward, SIGNAL( clicked() ), this, SLOT( findPrev() ) );

    MainWindowBase::disconnectView( view );
}

void MainWindowRoad::connectView( View *view )
{
    MainWindowBase::connectView( view );

    KAction *kAct = view->actionCollection()->action( "go_stop" );
    if (kAct)
        connect( kAct, SIGNAL( enabled( bool ) ), this, SLOT( stopEnabled( bool ) ) );
    connect( m_searchBackward, SIGNAL( clicked() ), this, SLOT( findPrev() ) );
    BrowserView *bView = view->isBrowser();
    if ( bView )
    {
        connect( bView->document()->browserExtension(), SIGNAL( setPageSecurity( int ) ),
                 this, SLOT( showSecurity( int ) ) );
    }

    emit( viewConnected( view ) );
}

void MainWindowRoad::showSecurity( int )
{
    // vendor: nothing, so the program does not show whether a page is encrypted
}

void MainWindowRoad::showCertificate()
{
    // vendor: nothing
}

void MainWindowRoad::setupView( View *view )
{
    MainWindowBase::setupView( view );

    KAction *kAct = view->actionCollection()->action( "go_stop" );
    if (kAct)
        stopEnabled( kAct->isEnabled() );
}

void MainWindowRoad::statusMessage(const QString&, bool)
{
    // ignore the message
}

void MainWindowRoad::viewWidgetDestroyed()
{
    QWidget *widget = const_cast<QWidget *>( static_cast<const QWidget *>( sender() ) );
    if ( widget )
        emit announceViewWidgetDestroyed( m_widgetStack->id( widget ) );
    MainWindowBase::viewWidgetDestroyed();

    updateTabCountDisplay();
}

void MainWindowRoad::updateTabCountDisplay()
{
/*
    int validTabs=0;
    QPtrListIterator<View> it(m_views);
    for(;it.current();++it)
    {
        if (!static_cast<BrowserView*>(*it)->openedByJS())
            validTabs++;
    }*/
    if (!m_tabCountBtn)
        return;
    m_tabCountBtn->setFont( QFont( "System", 12, QFont::Bold ) ); // vendor:
    if ( m_views.count() <= 1 )
        m_tabCountBtn->setTextLabel( QString::null );
    else if ( m_views.count() > 99 )
        m_tabCountBtn->setTextLabel( tr("##") );
    else
    {
        QString numOpenTabs;
        numOpenTabs.setNum( m_views.count() );
        m_tabCountBtn->setTextLabel( numOpenTabs );
    }
    m_tabCountBtn->update();
    if ( m_noToolBar ) // vendor:
        m_tabCountBtn->hide();
/*
    if ( validTabs <= 1 )
    {
        if ( m_closeTab )
            m_closeTab->setEnabled(false);
        if (m_mmCloseView)
            m_mmCloseView->setEnabled( false );
    }
    else
    {
        if ( m_closeTab )
            m_closeTab->setEnabled(true);
        if (m_mmCloseView)
            m_mmCloseView->setEnabled( true );
    }
*/
//    updateTabCloseButton();
}

void MainWindowRoad::closeView( View *view )
{
kdDebug() << "MainWindowRoad::closeView( View *view )" << endl;
    m_fullScreenTimer->stop(); // vendor:
    // prevent the final tab from being closed
    if ( m_views.count() > 1 )
    {
        MainWindowBase::closeView( view );
    }
    updateTabCountDisplay();
}

void MainWindowRoad::showPreferences()
{
   // turn off the action so the dialog can't be started twice
   KAction *prefsAction = actionCollection()->action( "options_configure" );
   bool prefsWasEnabled = false;
   if (prefsAction)
   {
       prefsWasEnabled = prefsAction->isEnabled();
       prefsAction->setEnabled(false);
   }
   // preferences window manipulates the same config file as we do, so clean up before calling it:
   m_roadcfg.sync();
   MainWindowBase::showPreferences();
   m_roadcfg.reparseConfiguration();
   // turn the action back on if necessary
   if (prefsAction)
       prefsAction->setEnabled(prefsWasEnabled);
}

#ifdef NOAH_HOST_PORT
// The window has no title bar: the row of buttons moves it.
void MainWindowRoad::hostTitle()
{
    noah_qws_set_title( this, m_isFullScreen ? QRect() : QRect( 0, 0, width(), 24 ) );
}

void MainWindowRoad::resizeEvent( QResizeEvent *e )
{
    MainWindowBase::resizeEvent( e );
    hostTitle();
}
#endif

// vendor: the window always covers the screen, "full screen" means without the tool bars
void MainWindowRoad::toggleFullScreen( bool isFullScreen )
{
    if ( isFullScreen )
    {
        emit fullscreen();
        if ( !m_noToolBar )
            m_fullscreenOff->show();
        m_popupMainMenuAction->setEnabled( false );
        m_mainToolBar->hide();
        m_modeSelToolBar->hide();
        m_locationCombo->setEnabled( false );
        m_locationCombo->hide();
        m_showSecurity->setEnabled( false );
        m_showSecurity->hide();
        m_urlModeBar->m_loadStatus->setEnabled( false );
        m_urlModeBar->m_loadStatus->hide();
        m_urlModeBar->m_loadLabel->setEnabled( false );
        m_urlModeBar->m_loadLabel->hide();
        m_urlModeBar->hide();
        m_toolBarShown = false;
    }
    else
    {
        m_popupMainMenuAction->setEnabled( true ); // vendor:
        m_mainToolBar->show();
        if ( !m_noToolBar )
        {
            m_fullscreenOff->show();
            m_locationCombo->setEnabled( true );
            m_locationCombo->show();
            m_urlModeBar->show();
            m_urlModeBar->m_loadLabel->setEnabled( true );
            m_urlModeBar->m_loadLabel->show();
        }
        m_toolBarShown = true;
    }
    m_isFullScreen = isFullScreen; // vendor:
#ifdef NOAH_HOST_PORT
    hostTitle();
#endif
}

void MainWindowRoad::fullscreenOff()
{
     m_qfullscreenAction->setOn(false);
}

void MainWindowRoad::setLocationBarURL( const QString &url )
{
    if ( !m_locationCombo )
        return;

    bool exists = false;
    int i = 0;
    if ( m_locationCombo->currentText().isEmpty() )
        m_locationCombo->removeItem( m_locationCombo->currentItem() );
    for (; i < m_locationCombo->count(); ++i )
        if ( m_locationCombo->text( i ) == url )
        {
            exists = true;
            break;
        }

    if ( exists )
        m_locationCombo->setCurrentItem( i );
    else
    {
        URLCombo* filteringBox = dynamic_cast<URLCombo*>(m_locationCombo);
        if (filteringBox)
             filteringBox->addURL( url );
        else
        {
            m_locationCombo->insertItem( url, 0 );
            m_locationCombo->setCurrentItem( 0 );
        }
    }
}

void MainWindowRoad::initMainToolbar( )
{
    QToolBar *tb = new QToolBar( this, "mainToolbar" );
    tb->setFixedHeight( 24 ); // vendor:
    m_mainToolBar = tb;

    m_popupMainMenuAction = new PopupAction( initMainMenu( this ), QString::null,
                          getPng( "menu_road" ), QString::null, 
                          CTRL + Key_Down, this );
    if ( !m_noToolBar )
        m_popupMainMenuAction->addTo( tb );

    // vendor: other order, tool tips, buttons for the whole screen, the bookmarks and the home page
    CreateAction createAction( m_changeable, tb, actionCollection() );
    createAction( getPng( "back" ), 0, "go_back", false, GBK( "前页" ) );
    createAction( getPng( "forward" ), 0, "go_forward", false, GBK( "后页" ) );

    if ( m_zoom )
    {
        m_zoomIn = new QToolButton( getPng( "zoom_in" ), QString::null,
                         QString::null, this, SLOT( zoomIn() ), tb, "zoomIn" );
        QToolTip::add( m_zoomIn, GBK( "放大" ) ); // vendor:
        m_zoomOut = new QToolButton( getPng( "zoom_out" ), QString::null,
                         QString::null, this, SLOT( zoomOut() ), tb, "zoomOut" );
        QToolTip::add( m_zoomOut, GBK( "缩小" ) );
    }
    connect( this, SIGNAL( zoomValueSelected( int ) ),
             this, SLOT( validateZoomButtons( int ) ) );

    m_fullscreenOff = new QToolButton( getPng( "nofullscreen" ), QString::null,
                         QString::null, this, SLOT( setFullScreen() ), tb, "fullscreenOff" );
    QToolTip::add( m_fullscreenOff, GBK( "全屏" ) );

    createAction( getPng( "reload" ), 0, "view_redisplay", false, GBK( "刷新" ) );
    createAction( getPng( "stop" ), 0, "go_stop", false, GBK( "停止" ) );

    m_bookmarkButton = new QToolButton( getPng( "bookmark_edit" ), QString::null,
                         QString::null, this, SLOT( Mangerbookmark() ), tb, "Mangerbookmark" );
    QToolTip::add( m_bookmarkButton, GBK( "书签管理" ) );
    m_bookmarkMenu = new QPopupMenu( this );
    m_bookmarkMenu->clear();
    m_bookmarkMenu->insertItem( GBK( "增加书签" ), 101 );
    m_bookmarkMenu->insertItem( GBK( "书签管理" ), 102 );

    if ( m_noToolBar )
    {
#ifndef __mips__
        if ( m_zoom )                   // Vendor bug: with --zoom-close these are null pointers
#endif
        {
            m_zoomIn->hide();
            m_zoomOut->hide();
        }
        m_fullscreenOff->hide();
        m_bookmarkButton->hide();
    }
    else
        createAction( getPng( "gohome" ), 0, "go_home", false, GBK( "主页" ) );

    tb->setHorizontalStretchable( false );
}

QPopupMenu* MainWindowRoad::initMainMenu( QWidget* parent )
{
    QPopupMenu *mm = new QPopupMenu( parent );
    CreateAction createAction( m_changeable, mm, actionCollection() );

    // vendor: Chinese, without "Close tab", "Fullscreen", "Home Page" and "Add Bookmark", with "Exit"
    createAction( GBK( "新窗口" ), 0, "file_new" );
    mm->insertSeparator();

    if ( m_zoom )
    {
        QAction *qa= new PopupAction( m_zoomMenu, QString::null, QIconSet(),
                            GBK( "网页缩放" ), 0, this );
        qa->addTo( mm );
    }

    createAction( GBK( "下载图片" ), 0, "view_autoload_images", true ); // vendor:

    mm->insertSeparator();

    mm->insertSeparator();

#if defined(ENABLE_BOOKMARKS)
    if ( m_bookmarks )
    {
        createAction( GBK( "书签管理" ), 0, "bookmark_edit" ); // vendor:
        mm->insertSeparator();
    }
#endif

    createAction( GBK( "选项" ), 0, "options_configure" );

    mm->setSizePolicy( QSizePolicy( QSizePolicy::Preferred, QSizePolicy::Maximum ) );

    QAction *quit = new QAction( "Exit Out ", GBK( "退出" ), 0, m_changeable, "file_quit" ); // vendor:
    quit->setToolTip( GBK( "退出" ) );
    quit->addTo( mm );
    connect( quit, SIGNAL( activated () ), this, SLOT( cleanUp() ) );

    return mm;
}

void MainWindowRoad::disableUnusedComponents()
{
    // Disable unused components
    delete m_closeFind;
    m_closeFind = 0;
    disconnect(m_statusBarAutoHideTimer, SIGNAL(timeout()),
               statusBar(), SLOT(hide()));
    statusBar()->hide();
}

// helper for initModeSelector (see below)
namespace
{
int getToolBarIdx( QMainWindow *win, QToolBar *bar )
{
//#if (QT_VERSION < 0x030000)
    QMainWindow::ToolBarDock dock;
//#else
//    Dock dock;
//#endif
    int idx;
    bool nl;
    int extraOffset;
    win->getLocation( bar, dock, idx, nl, extraOffset );
    return idx;
}
}
/* Three widgets have a special group relationship:
    -URL bar (user can type in a URL and open that site in the current tab)
    -search bar (user can type in terms and search for them in one of
      several search engines, or within the current site)
    -tab bar (displays all open sites as tabs and allows switching between and
      closing them)

   One of these widgets is the default, and is always visible.
   Each of the others is associated with a toggle button that hides or shows it.
   When shown, non-default widgets appear as an additional bar below the default widget.
   Non-default widgets may also choose to hide themselves automatically.

   All this is managed by four toolbars: one for the buttons, one for each bar. */
void MainWindowRoad::initModeSelector()
{
    QToolBar *modeSel = new QToolBar( "two", this, Top, true, "modeSelToolbar" ); // vendor: on a line of its own
    m_modeSelToolBar = modeSel;
    // the default toolbar will always be the first of the mode toolbars.
    // Note which toolbar index that is so we can move the default there as required.
    m_defaultModeToolBarIdx = getToolBarIdx( this, modeSel ) + 1;

    initUrlMode( modeSel );
    // vendor: the buttons of the other modes are in the main tool bar, with "close view" and "exit"
    initSearchMode( m_mainToolBar );
    initTabMode( m_mainToolBar );

    CreateAction createAction( m_changeable, m_mainToolBar, actionCollection() );
    if ( !m_noToolBar )
        createAction( getPng( "close_cur" ), 0, "view_close", false, GBK( "关闭视图" ) );

    QToolButton *bank = new QToolButton( m_mainToolBar, "bank" );
    bank->setEnabled( false );
    QPixmap empty( 5, 20 );
    empty.fill( m_mainToolBar->backgroundColor() );
    bank->setOnIconSet( QIconSet( empty ) );
    bank->setOffIconSet( QIconSet( empty ) );

    QToolButton *exitButton = new QToolButton( getPng( "exit" ), QString::null, QString::null,
                                               this, SLOT( cleanUp() ), m_mainToolBar, "BtnExit" );
    QToolTip::add( exitButton, GBK( "退出" ) );

    m_roadcfg.setGroup("Default Bar");
    setDefaultMode( m_roadcfg.readNumEntry( "Index", 0 ) );
}

void MainWindowRoad::initUrlMode( QToolBar *modeSel )
{
    ModeBar *modeBar = addMode( new ToggleToolButton( getPng( "www" ), modeSel ), "URL Entry", "urlTB" );
    m_urlModeBar = modeBar; // vendor:
    m_locationCombo = new URLCombo( modeBar, "locationcombo" );
    m_locationCombo->setSizePolicy( QSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred) );
    m_locationCombo->setFocus(); // ensure that user can type URL immediately
    m_showSecurity = new QToolButton( getPng( "decrypted" ), QString::null,
                         QString::null, this, SLOT( showCertificate() ), modeBar, "showCertificate" );
    // vendor: a button to open the address, one with parts of addresses to choose from
    m_goUrl = new QToolButton( getPng( "goto" ), QString::null,
                         QString::null, this, SLOT( goUrlAddr() ), modeBar, "go" );
    m_strCon = new QToolButton( getPng( "com" ), QString::null,
                         QString::null, this, SLOT( getStrCon() ), modeBar, "con" );
    m_strConMenu = new QPopupMenu( this );
    m_strConMenu->clear();
    m_strConMenu->insertItem( tr( "file:///" ), 100 );
    m_strConMenu->insertItem( tr( "http://" ), 101 );
    m_strConMenu->insertItem( tr( "www." ), 102 );
    m_strConMenu->insertItem( tr( ".com" ), 103 );
    m_strConMenu->insertItem( tr( ".ac" ), 104 );
    m_strConMenu->insertItem( tr( ".co" ), 105 );
    m_strConMenu->insertItem( tr( ".cn" ), 106 );
    m_strConMenu->insertItem( tr( ".edu" ), 107 );
    m_strConMenu->insertItem( tr( ".go" ), 108 );
    m_strConMenu->insertItem( tr( ".gov" ), 109 );
    m_strConMenu->insertItem( tr( ".ne" ), 110 );
    m_strConMenu->insertItem( tr( ".net" ), 111 );
    m_strConMenu->insertItem( tr( ".or" ), 112 );
    m_strConMenu->insertItem( tr( ".org" ), 113 );
    modeBar->finalize();
    connect( this, SIGNAL( clearURLHistoryClicked() ), m_locationCombo, SLOT( clearURLHistory() ) );
    connect( m_locationCombo, SIGNAL( activated( const QString & ) ),
             this, SLOT( focusView() ) );
    connect( m_locationCombo, SIGNAL( activated( const QString & ) ),
             this, SLOT( urlEntered( const QString & ) ) );
    connect( m_locationCombo, SIGNAL( activated( const QString & ) ),
             modeBar, SLOT( autoHide() ) );
    connect( modeBar, SIGNAL( autoHidden() ), 
             this, SLOT( focusView() ) );

    // vendor:
    m_showSecurity->setEnabled( false );
    m_showSecurity->hide();
    if ( m_noToolBar )
    {
        modeBar->hideModeBar( true );
        m_locationCombo->hide();
        m_goUrl->hide();
        m_strCon->hide();
        modeBar->m_loadStatus->setEnabled( false );
        modeBar->m_loadStatus->hide();
        modeBar->m_loadLabel->setEnabled( false );
        modeBar->m_loadLabel->hide();
        modeBar->hide();
    }
}

// vendor: a part of an address, before or after what is there
void MainWindowRoad::getStrCon()
{
    QString s( "" );
    int id = m_strConMenu->exec( m_strCon->mapToGlobal( QPoint( 0, 0 ) ) );
    if ( id == -1 )
        return;
    switch ( id )
    {
        case 100: s = "file:///"; break;
        case 101: s = "http://"; break;
        case 102: s = "www."; break;
        case 103: s = ".com"; break;
        case 104: s = ".ac"; break;
        case 105: s = ".co"; break;
        case 106: s = ".cn"; break;
        case 107: s = ".edu"; break;
        case 108: s = ".go"; break;
        case 109: s = ".gov"; break;
        case 110: s = ".ne"; break;
        case 111: s = ".net"; break;
        case 112: s = ".or"; break;
        case 113: s = ".org"; break;
    }
    m_locationCombo->lineEdit()->del();
    if ( id == 101 || id == 102 )
        m_locationCombo->setEditText( s + m_locationCombo->currentText() );
    else
        m_locationCombo->setEditText( m_locationCombo->currentText() + s );
}

// vendor:
void MainWindowRoad::goUrlAddr()
{
    if ( m_locationCombo )
        urlEntered( m_locationCombo->currentText() );
}

// vendor:
void MainWindowRoad::Mangerbookmark()
{
    QString s( "" );
    int id = m_bookmarkMenu->exec( m_bookmarkButton->mapToGlobal( QPoint( 0, 0 ) ) );
    switch ( id )
    {
    case 101:
        m_bookmarks->addBookmark();
        break;
    case 102:
        m_bookmarks->editBookmarks();
        break;
    }
}

// vendor:
void MainWindowRoad::ShowPageSearchTab()
{
    m_searchModeBar->show();
}

// vendor:
void MainWindowRoad::setFullScreen()
{
    if ( m_fullScreenTimer )
        m_fullScreenTimer->stop();
    toggleFullScreen( true );
    m_isFullScreen = true;
}

// vendor:
bool MainWindowRoad::event( QEvent *e )
{
    if ( e->type() == QEvent::WindowActivate )
        qApp->installEventFilter( this );
    else if ( e->type() == QEvent::WindowDeactivate )
    {
        qApp->removeEventFilter( this );
        m_fullScreenTimer->stop();
    }
    else
        return MainWindowBase::event( e );
    return MainWindowBase::event( e );
}

// vendor: the first tap into an input field selects its text; keys while the address has the focus
bool MainWindowRoad::eventFilter( QObject *o, QEvent *e )
{
    static unsigned char entered = 0;
    if ( !strcmp( o->className(), "QLineEdit" ) && e->type() == QEvent::Enter )
        entered = 1;
    if ( !strcmp( o->className(), "QLineEdit" ) && e->type() == QEvent::MouseButtonRelease && entered == 1 )
    {
        entered = 0;
        m_locationCombo->lineEdit()->selectAll();
        return true;
    }
    if ( !strcmp( o->className(), "URLCombo" ) && e->type() == QEvent::KeyRelease )
    {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_F1 || key == Key_Menu )
        {
            if ( m_fullScreenOnly )
                return true;
            if ( m_isFullScreen )
                toggleFullScreen( false );
            else
                setFullScreen();
            return true;
        }
        else if ( key == Key_Escape )
        {
            if ( m_fullScreenOnly )
            {
                cleanUp();
                return true;
            }
            if ( m_isFullScreen )
                toggleFullScreen( false );
            else
                cleanUp();
            return true;
        }
    }
    return MainWindowBase::eventFilter( o, e );
}

// vendor:
void MainWindowRoad::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_F1 || e->key() == Key_Menu )
    {
        if ( m_fullScreenOnly )
            cleanUp();
        else if ( m_isFullScreen )
            toggleFullScreen( false );
        else
            setFullScreen();
    }
    else if ( e->key() == Key_Escape )
    {
        if ( m_fullScreenOnly )
            cleanUp();
        else if ( m_isFullScreen )
            toggleFullScreen( false );
        else
            cleanUp();
        return;
    }
    MainWindowBase::keyPressEvent( e );
}

void MainWindowRoad::updateTabCloseButton(int index)
{
    View *view = findViewForWidget( index );
    if (!view) 
       return;

    int validTabs=0;
    QPtrListIterator<View> it(m_views);
    for(;it.current();++it)
    {
        if (!static_cast<BrowserView*>(*it)->openedByJS())
            validTabs++;
    }

    bool enable = false;
    if (dynamic_cast<BrowserView*>(view)->openedByJS())
        enable = true;
    else if ( validTabs > 1 )
        enable = true;

    if ( !enable )
    {
        if ( m_closeTab )
            m_closeTab->setEnabled(false);
        if (m_mmCloseView)
            m_mmCloseView->setEnabled( false );
    }
    else
    {
        if ( m_closeTab )
            m_closeTab->setEnabled(true);
        if (m_mmCloseView)
            m_mmCloseView->setEnabled( true );
    }
}

// Search mode, consisting of
//  a text entry field which accepts search terms,
//  and a combo box for selecting the search engine or "search in page".
void MainWindowRoad::initSearchMode( QToolBar *modeSel )
{
    ToggleToolButton* tt = new ToggleToolButton( getPng( "find" ), modeSel, "btnFind" );
    ModeBar *modeBar = addMode( tt, "Search (Web or in Page)", "searchTB" ); // vendor: on top
    QToolTip::add( tt, GBK( "查找" ) );
    m_searchModeBar = modeBar;
    QWidget *searchWidget = new QHBox( modeBar );

    QComboBox *searchModeCombo = new QComboBox( false, searchWidget, "engine_select" );
    searchModeCombo->hide(); // vendor: only in the page
    m_findInput = new QLineEdit( searchWidget, "pageSearch" );
    m_webSearcher = new WebSearcher( modeBar, "webSearcher" );

    m_searchBackward =
        new QToolButton( getPng( "search_backward" ), QString::null,
                         QString::null, 0, 0, modeBar, "searchBackward" );
    QToolTip::add( m_searchBackward, GBK( "向前" ) ); // vendor:
    QToolButton *forward = new QToolButton( getPng( "search_forward" ), QString::null,
                     QString::null, m_findInput, SIGNAL(returnPressed()),
                     modeBar, "searchForward" );
    QToolTip::add( forward, GBK( "向后" ) );

    searchModeCombo->insertItem( getPngPixmap( "filefind" ) ); // file search must come first if activateSearchMode() is to work
    for (uint i = 0; i < m_webSearcher->getNumEngines(); ++i)
    {
        if (m_webSearcher->getEngineData(i))
            searchModeCombo->insertItem( m_webSearcher->getEngineData(i)->pixmap, "text" );
    }

    m_roadcfg.setGroup("Default Search");
    searchModeCombo->setCurrentItem( m_roadcfg.readNumEntry( "Index", 0 ) );
    activateSearchMode( 0 ); // vendor: always in the page
    modeBar->finalize();
    connect( searchModeCombo, SIGNAL( activated( int ) ), this, SLOT( activateSearchMode( int ) ) );
    connect( this, SIGNAL( viewConnected( View * ) ), m_webSearcher, SLOT( connectView( View * ) ) );
    connect( modeBar, SIGNAL( autoHidden() ), this, SLOT( focusView() ) );
    // vendor:
    modeBar->setEnabled( true );
    modeBar->hide();
}

void MainWindowRoad::initTabMode( QToolBar *modeSel )
{
    m_tabCountBtn = new OverlayLabelButton( getPng( "show_tabs" ), modeSel );
    ModeBar *modeBar = addMode( m_tabCountBtn, "Tabbed Browsing", "tabTB" );
    // vendor:
    QToolTip::add( m_tabCountBtn, GBK( "多视图" ) );
    if ( m_noToolBar )
        m_tabCountBtn->hide();
    m_tabModeBar = modeBar;

    QToolButton *newTab = new QToolButton( getPng( "new_tab" ), QString::null, QString::null, 
                                           this, SLOT( newView() ), modeBar );
    newTab->setSizePolicy( QSizePolicy( QSizePolicy::Maximum, QSizePolicy::Maximum ) );
    newTab->hide(); // vendor:
    RoadTabBar* tabBar = new RoadTabBar( QIconSet(), getPng( "loading" ),
                                         modeBar, "tabbar" );
    m_closeTab = new QToolButton( getPng( "close_tab" ), QString::null, QString::null, 
                                  this, SLOT( closeView() ), modeBar );
    m_closeTab->setSizePolicy( QSizePolicy( QSizePolicy::Maximum, QSizePolicy::Maximum ) );
    m_closeTab->setEnabled(false);
    m_closeTab->hide(); // vendor:
    modeBar->finalize();
    // The following connects yoke RoadTabBar and m_widgetStack together.
    // It may make more sense to connect tabBar and m_views instead, but this is awkward
    //  because the indices of the views change whenever one is removed,
    // which isn't true of the stack and the tab bar.
    connect( this, SIGNAL( announceNewView( View * ) ), tabBar, SLOT( newView( View * ) ) );
    connect( tabBar, SIGNAL( selectedNotShow( int ) ), this, SLOT( activateViewWidget( int ) ) );
    connect( m_widgetStack, SIGNAL( aboutToShow( int ) ), tabBar, SLOT( setCurrentTab( int ) ) );
    connect( this, SIGNAL( announceViewWidgetDestroyed( int ) ), tabBar, SLOT( removeTab( int ) ) );
    connect( tabBar, SIGNAL( selectedNotShow( int ) ), modeBar, SLOT( autoHide() ) );
    connect( tabBar, SIGNAL( closed( int ) ), this, SLOT( closeViewWidget( int ) ) );
    connect( tabBar, SIGNAL( requestNewView() ), this, SLOT( newView() ) );
    connect( tabBar, SIGNAL( selected( int ) ), this, SLOT( updateTabCloseButton( int ) ) ); 
    connect( m_widgetStack, SIGNAL( aboutToShow( int ) ), this, SLOT( updateTabCloseButton( int ) ) ); // vendor: "this"
    connect( modeBar, SIGNAL( autoHidden() ), this, SLOT( focusView() ) );
}

ModeBar *MainWindowRoad::addMode( ToggleToolButton *btn, const char *desc,
                                  const char *modeBarName, bool dockBottom )
{
    ModeBar *modeBar = new ModeBar( getPng( "pinup" ), getPng( "pindown" ), this, modeBarName );
    m_modes.append( new RoadMode( modeBar, btn, desc, dockBottom ) );
    connect( this, SIGNAL( fullscreen() ), modeBar, SLOT( autoHide() ) );
    return modeBar;
}

void MainWindowRoad::activateSearchMode( int i )
{
    m_findInput->disconnect( SIGNAL( returnPressed() ) );
    if (0 >= i)
    {
        connectFindInPage( m_currentView );
        if (m_searchBackward)
            m_searchBackward->show();
    }
    else if (m_webSearcher)
    {
        m_webSearcher->activate( m_findInput, static_cast<uint>(i) - 1 );
        if (m_searchBackward)
            m_searchBackward->hide();
    }

    // make sure the current setting remains on next startup
    m_roadcfg.setGroup ("Default Search");
    m_roadcfg.writeEntry( "Index",  i );
}

void MainWindowRoad::activateViewWidget( int idx )
{
    View *v = findViewForWidget( idx );
    if (v)
        setActiveView( v );
}

void MainWindowRoad::closeViewWidget( int idx )
{
    View *v = findViewForWidget( idx );
    if (v)
        closeView( v );
}

View *MainWindowRoad::findViewForWidget( int idx )
{
    // there's no direct connect from widget to view, so
    // we have to do a linear search.  This shouldn't
    // matter, since the number of views is small.
    QWidget *soughtWidget = m_widgetStack->widget( idx );
    if (soughtWidget)
    {
        for ( QPtrListIterator<View> it( m_views ); it.current(); ++it )
        {
            if ( it.current()->part()->widget() == soughtWidget )
            {
                 return *it;
            }
        }
    }
    return 0;
}

// called when the "stop" button is enabled or disabled
// (that is, when a page starts or stops loading)
// To save space, we only show the stop or the refresh button, not both
void MainWindowRoad::stopEnabled( bool b )
{
    setActionVisible( "go_stop", b );
    setActionVisible( "view_redisplay", !b );
    
    m_modes.at(m_defaultModeIdx)->modeBar()->setThrobble(b);
}

void MainWindowRoad::zoomIn()
{
    doZoom( ZOOM_STEP );
}

void MainWindowRoad::zoomOut()
{
    doZoom( -ZOOM_STEP );
}

void MainWindowRoad::doZoom( int step )
{
    if (m_currentView)
    {
        const int newZoom = m_currentView->zoomValue() + step;
        if (canZoomTo( newZoom ))
            emit zoomValueSelected( newZoom );
    }
}

bool MainWindowRoad::canZoomTo( int newZoom ) const
{
    return (MIN_ZOOM <= newZoom && newZoom <= MAX_ZOOM);
}


void MainWindowRoad::validateZoomButtons( int zoomFactor )
{
#ifndef __mips__
    if ( !m_zoomIn )                    // Vendor bug: null pointers with --zoom-close
        return;
#endif
    m_zoomIn->setEnabled( canZoomTo( zoomFactor + ZOOM_STEP ) );
    m_zoomOut->setEnabled( canZoomTo( zoomFactor - ZOOM_STEP ) );
}

QIconSet MainWindowRoad::getPng( const QString &name )
{
    return QIconSet( KGlobal::dirs()->findResource("icon",name+".png") );
}

QPixmap MainWindowRoad::getPngPixmap( const QString &name )
{
    return QPixmap( KGlobal::dirs()->findResource("icon",name+".png") );
}

void MainWindowRoad::message(const QCString &msg, const QByteArray &data)
{
    qDebug("MainWindowRoad::message %s", (const char*)msg);
    QDataStream stream( data, IO_ReadOnly );
    if (msg == "openURL(QString)" )
    {
        stream >> m_urlByMessage;
        qDebug( "Service openURL(QString) requested with URL: %s", m_urlByMessage.latin1() );
        raise();
        QTimer::singleShot( 100, this, SLOT( slotOpenURLByMessage() ) );;
        QPEApplication::setKeepRunning();
    }
    else if (msg == "quit()" )
    {
        qApp->quit();
    }

}

void MainWindowRoad::slotOpenURLByMessage()
{
    urlEntered( m_urlByMessage );
}


#include "mainwindow_road.moc"

#endif // !defined(KONQ_GUI_KIOSK) && !defined(KONQ_GUI_TV)

/*
 * vim:ts=8:et:sw=4
 */
