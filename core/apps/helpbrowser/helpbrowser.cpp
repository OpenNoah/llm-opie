/**********************************************************************
** Copyright (C) 2000-2002 Trolltech AS.  All rights reserved.
**
** This file is part of the Qtopia Environment.
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
** See http://www.trolltech.com/gpl/ for GPL licensing information.
**
** Contact info@trolltech.com if any conditions of this licensing are
** not clear to you.
**
**********************************************************************/

#define QTOPIA_INTERNAL_LANGLIST

#include "helpbrowser.h"
#include "magictextbrowser.h"

/* OPIE */
#include <opie2/odebug.h>
#include <qpe/qpeapplication.h>
#include <qpe/resource.h>
using namespace Opie::Core;

/* QT */
#include <qmenubar.h>
#include <qtoolbar.h>
#include <qpe/qcopenvelope_qws.h>
#include <qfileinfo.h>
#include <qaction.h>

HelpBrowser::HelpBrowser( QWidget* parent, const char *name, WFlags f )
    : QMainWindow( parent, name, f ),
      selectedURL()
{
    init( "index.html" );
}



void HelpBrowser::init( const QString& _home )
{
    setIcon( Resource::loadPixmap( "HelpBrowser" ) );
    setBackgroundMode( PaletteButton );

    browser = new MagicTextBrowser( this );
    // np1501 vendor: no horizontal scroll bar.
    browser->setHScrollBarMode( QScrollView::AlwaysOff );
    browser->setFrameStyle( QFrame::Panel | QFrame::Sunken );
    connect( browser, SIGNAL( textChanged() ),
         this, SLOT( textChanged() ) );

    setCentralWidget( browser );
    // np1501 vendor: no setToolBarsMovable( FALSE ) (there are no tool bars).

    if ( !_home.isEmpty() )
    browser->setSource( _home );

    // np1501 vendor: the tool bar, the menu bar (Go, Bookmarks), the Backward, Forward
    // and Home actions and the bookmarks menu are gone; the window has only the text
    // browser (the title bar's buttons and Escape close it).

    resize( 240, 300 );
    browser->setFocus();
    browser->setFrameStyle( QFrame::NoFrame );

#if !defined(QT_NO_COP)
        QCopChannel *addressChannel = new QCopChannel("QPE/HelpBrowser" , this );
        connect (addressChannel, SIGNAL( received(const QCString&,const QByteArray&)),
                 this, SLOT ( appMessage(const QCString&,const QByteArray&) ) );
#endif

    connect( qApp, SIGNAL(appMessage(const QCString&,const QByteArray&)),
         this, SLOT(appMessage(const QCString&,const QByteArray&)) );
}

void HelpBrowser::appMessage(const QCString& msg, const QByteArray& data)
{
    if ( msg == "showFile(QString)" ) {
    QDataStream ds(data,IO_ReadOnly);
    QString fn;
    ds >> fn;
    setDocument( fn );

        QPEApplication::setKeepRunning();

    showMaximized();
    setActiveWindow();
    raise();
    }
}

void HelpBrowser::setDocument( const QString &doc )
{
    if ( !doc.isEmpty() )
    browser->setSource( doc );
    // np1501 vendor: hide the input method (0xffaa, as QPEApplication does for a
    // window without an input-method hint). Its own block: the stream and the array
    // are destroyed before raise().
    {
        QByteArray data;
        QDataStream ds( data, IO_WriteOnly );
        ds << 0xffaa;
        QCopChannel::send( "QPE/TaskBar", "hideInputMethod(unsigned short)", data );
    }
    raise();
}


void HelpBrowser::textChanged()
{
    if ( browser->documentTitle().isNull() )
    setCaption( tr("Help Browser") );
    else
    setCaption( browser->documentTitle() ) ;

    selectedURL = caption();
}

HelpBrowser::~HelpBrowser()
{
    // np1501 vendor: no bookmarks to save.
}

void HelpBrowser::pathSelected( const QString &_path )
{
    browser->setSource( _path );
}

// np1501 vendor: Escape closes the help window; every other key is dropped (not passed
// on to QMainWindow::keyPressEvent).
void HelpBrowser::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
    close();
}
