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
***********************************************************************/

#define QTOPIA_INTERNAL_PRELOADACCESS

#include "runningappbar.h"
#include "serverinterface.h"

/* OPIE */
#include <opie2/odebug.h>
#include <qtopia/qcopenvelope_qws.h>
using namespace Opie::Core;

/* QT */
#include <qdatastream.h>

// np1000 vendor reconstruction (np1501 RE, 06-opie round 27z-add46): every
// method below is reconstructed from the vendor decompilation (addresses in
// the comments). The class is a QObject task tracker (see runningappbar.h).

RunningAppBar::RunningAppBar(QObject* parent)
  : QObject(parent), selectedAppIndex(-1)
{
    // vendor ctor @ 0x432950: QObject base + selectedAppIndex=-1 (@0x24) +
    // the vestigial QPixmap member (@0x2c) + its OWN QCopChannel("QPE/System")
    // wired received() -> received(). (The tree's `spacing =
    // AppLnk::smallIconSize()+3` is gone — no spacing member in the vendor.)
    QCopChannel* channel = new QCopChannel( "QPE/System", this );
    connect( channel, SIGNAL(received(const QCString&,const QByteArray&)),
 	     this, SLOT(received(const QCString&,const QByteArray&)) );
}

RunningAppBar::~RunningAppBar()
{
}

void RunningAppBar::received(const QCString& msg, const QByteArray& data) {
    // vendor received @ 0x432618: fastAppShowing(QString) -> addTask /
    // fastAppHiding(QString) -> removeTask (strings byte-verified @
    // 0x48AA20/0x48AA38), each with the app2Lnks() findExec fallback (the
    // tree lacked the fallback here; the vendor's ternary double-call
    // is reproduced literally below).
    // Since fast apps appear and disappear without disconnecting from their
    // channel we need to watch for the showing/hiding events and update according.
    QDataStream stream( data, IO_ReadOnly );
    if ( msg == "fastAppShowing(QString)") {
	QString appName;
	stream >> appName;
	// vendor form: findExec on appLnks(), then findExec again on the set
	// the ternary selects (two findExec calls on a hit).
	const AppLnk* f = ( ServerInterface::appLnks().findExec(appName)
				? ServerInterface::appLnks()
				: ServerInterface::app2Lnks() ).findExec(appName);
	if ( f ) addTask(*f);
    } else if ( msg == "fastAppHiding(QString)") {
	QString appName;
	stream >> appName;
	// vendor form: findExec on appLnks(), then findExec again on the set
	// the ternary selects (two findExec calls on a hit).
	const AppLnk* f = ( ServerInterface::appLnks().findExec(appName)
				? ServerInterface::appLnks()
				: ServerInterface::app2Lnks() ).findExec(appName);
	if ( f ) removeTask(*f);
    }
}

void RunningAppBar::addTask(const AppLnk& appLnk) {
    // vendor addTask @ 0x4323e4: JUST emit taskChanged(app, 1) — no appList
    // bookkeeping, no odebug, no update() (the visual-bar machinery is gone;
    // the Launcher::procTaskChanged connection handles the task state and
    // forwards to the NMDesktopBase desktop).
    emit taskChanged(appLnk, 1);
}

void RunningAppBar::removeTask(const AppLnk& appLnk) {
    // vendor removeTask @ 00432300: JUST emit taskChanged(app, 0).
    emit taskChanged(appLnk, 0);
}

void RunningAppBar::applicationLaunched(const QString &appName)
{
    // vendor @ 0x432514: appLnks() findExec with the app2Lnks() fallback +
    // the isPreloaded() gate (preloaded fast apps are not tracked).
    // np1000 vendor (add102 RE): the leading QString::latin1() call is the
    // operand of a debug statement — odebug (ondDebug no-op under
    // OPIE_NO_DEBUG) discards the stream but the operand is still evaluated.
    odebug << appName.latin1() << oendl;
    // vendor form: findExec on appLnks(), then findExec again on the set
	// the ternary selects (two findExec calls on a hit).
	const AppLnk* newGuy = ( ServerInterface::appLnks().findExec(appName)
				? ServerInterface::appLnks()
				: ServerInterface::app2Lnks() ).findExec(appName);
    if ( newGuy && !newGuy->isPreloaded() ) {
	addTask( *newGuy );
    }
}

void RunningAppBar::applicationTerminated(const QString &app)
{
    // vendor @ 0x43231c: appLnks() findExec with the app2Lnks() fallback.
    // vendor form: findExec on appLnks(), then findExec again on the set
	// the ternary selects (two findExec calls on a hit).
	const AppLnk* gone = ( ServerInterface::appLnks().findExec(app)
				? ServerInterface::appLnks()
				: ServerInterface::app2Lnks() ).findExec(app);
    if ( gone ) {
	removeTask(*gone);
    }
}