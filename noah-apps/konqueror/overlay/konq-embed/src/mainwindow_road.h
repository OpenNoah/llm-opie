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

#ifndef __mainwindow_road_h__
#define __mainwindow_road_h__

#include <config.h>

#if !defined(KONQ_GUI_KIOSK)

#include "mainwindowbase.h"

class RoadMode;
class ModeBar;
class WebSearcher;
class OverlayLabelButton;
class ToggleToolButton;

class MainWindowRoad : public MainWindowBase
{
    Q_OBJECT
public:
    MainWindowRoad( QStringList args ); // vendor: the command line
    ~MainWindowRoad();
    virtual KURL startupURL() const;
    QPtrListIterator<RoadMode> getModeIterator();
    int getDefaultMode() const;
signals:
    void announceNewView( View * );
    void announceViewWidgetDestroyed( int viewIdx );
    void viewConnected( View * );
    void fullscreen();
    void clearURLHistoryClicked();
public slots:
    void setDefaultMode( int modeIdx );
    void setDocument( const QString &s );
    void createNewWindow( const KURL &url, const KParts::URLArgs &args,
                        const KParts::WindowArgs &windowArgs, KParts::ReadOnlyPart *&part );

    /** receives and handles QCop messages */
    void message(const QCString &msg, const QByteArray &data);

    void slotOpenURLByMessage();

    // vendor:
    void setFullScreen();
    void goUrlAddr();
    void getStrCon();
    void Mangerbookmark();

protected:
    virtual BrowserView *createNewViewInternal( const KURL &url, 
		    const KParts::URLArgs &args, bool withStatus = true );

    virtual void defaultLook();
    virtual void initGUI();
    virtual void addNewView( View *view );
    virtual void disconnectView( View *view );
    virtual void connectView( View *view );
    virtual void setupView( View *view );
    virtual void closeView( View *view );

    // vendor:
    virtual bool event( QEvent *e );
    virtual bool eventFilter( QObject *o, QEvent *e );
    virtual void keyPressEvent( QKeyEvent *e );
#ifdef NOAH_HOST_PORT
    virtual void resizeEvent( QResizeEvent *e );
    void hostTitle();
#endif

protected slots:
    virtual void ShowPageSearchTab(); // vendor:
    virtual void statusMessage( const QString &msg, bool visible );
    virtual void viewWidgetDestroyed();
    virtual void showPreferences();
    virtual void toggleFullScreen( bool isFullScreen );
    virtual void fullscreenOff();
    virtual void setLocationBarURL( const QString &url );
private slots:
    void activateViewWidget( int idx );
    void stopEnabled( bool b );
    void activateSearchMode( int i );
    void closeViewWidget( int i );
    void showSecurity( int securityLevel );
    void showCertificate();
    void zoomIn();
    void zoomOut();
    void validateZoomButtons( int zoomFactor );
    void updateTabCloseButton( int index );
private:
    void initMainToolbar();
    void disableUnusedComponents();
    QPopupMenu *initMainMenu( QWidget *parent );
    void initModeSelector();
    ModeBar *addMode( ToggleToolButton *btn, const char *desc,
                      const char *modeBarName = 0, bool dockBottom = false );
    void initUrlMode( QToolBar *modeSel );
    void initSearchMode( QToolBar *modeSel );
    void initTabMode( QToolBar *modeSel );
    // convert a widget index into a view index
    View *findViewForWidget( int idx );
    void doZoom( int step );
    bool canZoomTo( int newZoomFactor ) const;
    void updateTabCountDisplay();
    QIconSet getPng( const QString &name );
    QPixmap getPngPixmap( const QString &name );

    // One of the following toolbars is the default, and is shown as part
    // of the main toolbar.  The others are hidden by default, and each can
    // appear temporarily in its own row below the main toolbar.  We must 
    // store them so we can dynamically change which is the default.
    // vendor: the options of the command line
    bool m_fullScreenOnly;  // --fullscreen: the window has no other form
    bool m_zoom;            // not --zoom-close
    bool m_noToolBar;       // --toolbar: without the tool bars
    bool m_toolBarShown;
    QPtrList<RoadMode> m_modes;
    int m_defaultModeToolBarIdx;
    int m_defaultModeIdx;
    WebSearcher *m_webSearcher;
    QToolButton *m_searchBackward;
    QToolButton *m_fullscreenOff;
    QToolButton *m_zoomIn;
    QToolButton *m_zoomOut;
    // vendor:
    QToolButton *m_unused;
    QToolButton *m_goUrl;
    QToolButton *m_strCon;
    QToolButton *m_bookmarkButton;
    QToolButton *m_showSecurity;
    KConfig m_roadcfg;
    QToolButton *m_closeTab;
    OverlayLabelButton *m_tabCountBtn;
    KAction *m_mmCloseView;
    QAction *m_qfullscreenAction;
    QAction *m_popupMainMenuAction;
    // vendor:
    QToolBar *m_mainToolBar;
    QToolBar *m_modeSelToolBar;
    ModeBar *m_urlModeBar;
    ModeBar *m_tabModeBar;
    ModeBar *m_searchModeBar;
    QPopupMenu *m_strConMenu;
    QPopupMenu *m_bookmarkMenu;
    QTimer *m_fullScreenTimer;

    // SecurityLevels correspond to the (unfortunately protected) KHTMLPart enum
    enum SecurityLevels {
        NotCrypted,
        Encrypted,
        Mixed,
        NumSecurityLevels
    };
    QPixmap m_securityIcons[NumSecurityLevels];

    QString m_urlByMessage;
    QStringList m_args; // vendor:
};

// Just a helper function object to minimize redundant code
class CreateAction
{
public:
    CreateAction( QWidget *parent, QWidget *addToWidget, KActionCollection *actionCollection);
    // vendor: with a tool tip
    KAction *operator() ( const QString &text, int accel, const char *name, bool toggle = false, QString tip = "" );
    KAction *operator() ( const QIconSet &icon, int accel, const char *name, bool toggle = false, QString tip = "" );

    KAction *activate( QAction *, QString tip );
private:
    QWidget *m_parent;
    QWidget *m_addToWidget;
    KActionCollection *m_actionCollection;
};


#endif

#endif // __mainwindow_road_h__
