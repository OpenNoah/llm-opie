/*  This file is part of the KDE project
    Copyright (C) 2000-2002 Simon Hausmann <hausmann@kde.org>
    Copyright (C) 2002,2003 Paul Chitescu <paulc-devel@null.ro>
    Copyright (C) 2003 Luciano Montanaro <mikelima@cirulla.net>
    Copyright (C) 2004 Fastweb SpA
    Copyright (C) 2006 basysKom GmbH <info@basyskom.de>
    Copyright (C) 2006 ROAD GmbH <info@road-gmbh.de>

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

// !! The history code is (c) David Faure <faure@kde.org> !!

#ifndef __mainwindowbase_h__
#define __mainwindowbase_h__

#include <qmainwindow.h>
#include <nmqmainwindow.h> // vendor:
#include <qaction.h>

#include <kurl.h>
#include <kparts/browserextension.h>
#include <kparts/factory.h>
#include <kaction.h>

class QComboBox;
class QLineEdit;
class QTimer;
class QWidgetStack;
class QRect;
class View;
class BrowserView;
class KHTMLPart;
class QToolButton;
class BookmarkManager;

#include "bookmarks.h"

namespace KIO
{
    class Job;
};

/** @short Base class for the various MainWindow instances
 *
 * @see mainwindow_kiosk.h mainwindow_tv.h mainwindow_x11.h mainwindow_road.h
 */
class MainWindowBase : public NMQMainWindow // vendor: with a title bar of its own
{
    Q_OBJECT
public:
    enum {
	STYLE_QTDEFAULT=0,
	STYLE_WINDOWED=1,
	STYLE_MAXIMIZED=2,
	STYLE_FULLSCREEN=3
    };
    enum {
	SHOW_TOOLBAR=0x0001,
	SHOW_LOCATION=0x0002,
	SHOW_STATUS=0x0004,
	SHOW_SIDEBAR=0x0008,
	SHOW_ALL=0x000f,
	SHOW_NOSAVE=0x8000,
	SHOW_UTILITY=0xff00
    };
    virtual ~MainWindowBase();

    View *currentView() const { return m_currentView; }

    static MainWindowBase *instantiate( QStringList args ); // vendor: the command line

    QObject *child( const QString &name, const char *type = 0 )
	{ return NMQMainWindow::child( name.latin1(), type ); }

    virtual KURL startupURL() const; // return the default URL to show when the browser is started

public slots:
    BrowserView * createNewView( const KURL &url, const KParts::URLArgs &args = KParts::URLArgs() );
    BrowserView * createNewView( const KURL &url, const KParts::URLArgs &args,
                        const KParts::WindowArgs &windowArgs, KParts::ReadOnlyPart *&part );
    void createNewWindow( const KURL &url, const KParts::URLArgs &args = KParts::URLArgs() );
    void createNewWindow( const KURL &url, const KParts::URLArgs &args,
                        const KParts::WindowArgs &windowArgs, KParts::ReadOnlyPart *&part );

    void createPartView( const KURL &url, KParts::Factory *factory, bool rw );
    void urlEntered( const QString & );

    void cleanUp();

protected:
    MainWindowBase( QWidget *parent, const char *name, WFlags flags );

    virtual void closeEvent( QCloseEvent *e );
    virtual void paintEvent( QPaintEvent *e ); // vendor:

    virtual void init();

    virtual void defaultLook();

    bool connectAction( QAction *action, View *view = 0 );

    void debugInit();

protected slots:
    virtual void statusJustText( const QString &msg, bool visible );

    virtual void statusMessage( const QString &msg, bool visible );

    void prepareWindowListMenu();

    void activateWindowFromPopup( int id );

    virtual void viewDestroyed();

    virtual void viewWidgetDestroyed();

    void nextView();

    void closeView();

    void openURL( View *view, const KURL &url, const KParts::URLArgs &args );

    void popupMenu( KHTMLPart *part, const QString &linkURL );

    void newView();

    virtual void showPreferences();

    virtual void setLocationBarURL( const QString &url );

//    void setEncoding( const QString &encoding );

    void toggleAutoloadImages( bool autoloadImages );

    void showLoadImages( bool );

    virtual void toggleFullScreen( bool isFullScreen );

    void zoomMenuAboutToShow();

    void goSpecialURL();

    void toggleSideBar( bool showSideBar );

    void actionChanged( const char *name );

    void debugFunc();

    void enOrDisableBookmarkAdd();

    void focusLocationBar();

    void focusView();

    void findNext();
    void findPrev();
    void findBlinkOn();
    void findBlinkOff();

signals:
    void zoomValueSelected( int );

    void loadImages();

protected:
    virtual BrowserView *createNewViewInternal( const KURL &url, const KParts::URLArgs &args, bool withStatus = true );

    bool goSpecialInternal( QString goUrl, const QString &referrer = QString::null );

    virtual void addNewView( View *view );

    virtual void setActiveView( View *view );

    virtual void disconnectView( View *view );

    virtual void connectView( View *view );

    virtual void setupView( View *view );

    virtual void closeView( View *view );

    bool autoReopen();

    KAction *findAction( const char *name, View *view = 0 );

    BrowserView *findChildView( const QString &name, KParts::BrowserHostExtension **hostExtension );

    void initActions();

    virtual void initGUI() = 0;

    virtual QIconSet loadPixmap(  const char * const xpm[] );

    QToolBar *toolBar( const char *name );

    void reparseConfiguration();

    void setupZoomMenu();

    void setActionVisible( const char* name, bool visible );

    KActionCollection m_collection;

    KAction *m_loadImages;
    KToggleAction *m_autoloadImages;

    QAction *m_closeFind;
    QAction *m_windows;

    QLineEdit *m_findInput;

    QComboBox *m_locationCombo;

#if defined(ENABLE_SIDEBAR)
    KToggleAction *m_toggleSideBar;
    BrowserView *m_sideBar;
#endif

    QWidget *m_changeable;

    QPopupMenu *m_windowList;
    QPopupMenu *m_zoomMenu;

//    QPopupMenu *m_encodingMenu;
//    QAction *m_encoding;

    QString m_downloadURL;

    BookmarkManager *m_bookmarks;

    QTimer *m_statusBarAutoHideTimer;

    QWidgetStack *m_widgetStack;
    QPtrList<View> m_views;
    QGuardedPtr<View> m_currentView;
    int m_widgetId;
    bool m_isFullScreen; // vendor:

    void connectFindInPage( View *view );

    static const int ZOOM_STEP;
    static const int MIN_ZOOM;
    static const int MAX_ZOOM;
public:
    static int s_statusDelay;
    static uint s_winStyle;
    static bool s_bigPixmaps;
    static bool s_warnClose;
    static QRect *s_initGeometry;

    KActionCollection *actionCollection() { return &m_collection; }
};

#endif
