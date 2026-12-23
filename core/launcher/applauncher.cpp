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

#ifndef QTOPIA_INTERNAL_PRELOADACCESS
#define QTOPIA_INTERNAL_PRELOADACCESS
#endif
#ifndef QTOPIA_INTERNAL_FILEOPERATIONS
#define QTOPIA_INTERNAL_FILEOPERATIONS
#endif
#ifndef QTOPIA_PROGRAM_MONITOR
#define QTOPIA_PROGRAM_MONITOR
#endif

#include "applauncher.h"
#include "documentlist.h"

/* OPIE */
#include <opie2/odebug.h>
#include <opie2/oglobal.h>
#include <qtopia/qcopenvelope_qws.h>
#include <qtopia/qpeapplication.h>
using namespace Opie::Core;
#ifdef NOAH_QPE_CLIENT
#include "noahqpe.h"
#include <qsocketnotifier.h>
#include <fcntl.h>
extern "C" pid_t __getpgid( pid_t );
#endif

/* QT */
#include <qtimer.h>
#include <qwindowsystem_qws.h>
#include <qmessagebox.h>
#include <qfileinfo.h>
#include <qtextcodec.h>   // np1000 vendor (add63): QTextCodec "gbk" in xx/exappExecute

/* STD */
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/file.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <stdlib.h>
#include <stdio.h>       // np1000 vendor (add63): printf entry markers

const int AppLauncher::RAISE_TIMEOUT_MS = 5000;

//---------------------------------------------------------------------------

static AppLauncher* appLauncherPtr;
#ifdef NOAH_QPE_CLIENT
static int noahChildPipe[2] = { -1, -1 };

// The task manager's Kill (libnmdesktop), for the vendor's killall -9 <name>:
// only what this launcher started.
extern "C" void noahQpeKill( const char *app )
{
    if ( !appLauncherPtr )
	return;
    const QMap<int,QString> &apps = appLauncherPtr->runningApplications();
    for ( QMap<int,QString>::ConstIterator it = apps.begin(); it != apps.end(); ++it )
	if ( it.data() == app && it.key() > 1 && it.key() != ::getpid() )
	    ::kill( it.key(), SIGKILL );
}
#endif



const int appStopEventID = 1290;

class AppStoppedEvent : public QCustomEvent
{
public:
    AppStoppedEvent(int pid, int status)
	: QCustomEvent( appStopEventID ), mPid(pid), mStatus(status) { }

    int pid() { return mPid; }
    int status() { return mStatus; }

private:
    int mPid, mStatus;
};

// Used only by Win32
void AppLauncher::processExited()
{
#ifdef NOAH_QPE_CLIENT
    char buf[64];
    while ( ::read( noahChildPipe[0], buf, sizeof(buf) ) > 0 )
	;
    int status;
    pid_t pid;
    while ( ( pid = ::waitpid( -1, &status, WNOHANG ) ) > 0 )
	sigStopped( pid, status );
#endif
#ifdef Q_OS_WIN32
    odebug << "AppLauncher::processExited()" << oendl;
    bool found = FALSE;
    QProcess *proc = (QProcess *) sender();
    if (!proc){
    odebug << "Interanl error NULL proc" << oendl;
	return;
    }

    QString appName = proc->arguments()[0];
    odebug << "Removing application " << appName << "" << oendl;
    runningAppsProc.remove(proc);

    QMap<QString,int>::Iterator hbit = waitingHeartbeat.find(appName);
    if ( hbit != waitingHeartbeat.end() ) {
	killTimer( *hbit );
	waitingHeartbeat.remove( hbit );
    }
    if ( appName == appKillerName ) {
	appKillerName = QString::null;
	delete appKillerBox;
	appKillerBox = 0;
    }

    // Search for the app to find its PID
    QMap<int, QString>::Iterator it;
    for (it = runningApps.begin(); it!= runningApps.end(); ++it){
	if (it.data() == appName){
	    found = TRUE;
	    break;
	}
    }

    if (found){
	emit terminated(it.key(), it.data());
	runningApps.remove(it.key());
    }else{
    odebug << "Internal error application " << appName << " not listed as running" << oendl;
    }

#endif
}

AppLauncher::~AppLauncher()
{
    appLauncherPtr = 0;
#ifndef Q_OS_WIN32
    signal(SIGCHLD, SIG_DFL);
#endif
    if ( qlPid ) {
	int status;
	::kill( qlPid, SIGTERM );
	waitpid( qlPid, &status, 0 );
    }
}

/*  We use the QCopChannel of the app as an indicator of when it has been launched
    so that we can disable the busy indicators */
void AppLauncher::newQcopChannel(const QString& channelName)
{
//  odebug << "channel " << channelName.data() << " added" << oendl;
    QString prefix("QPE/Application/");
    if (channelName.startsWith(prefix)) {
#ifndef NOAH_QPE_CLIENT
	{
	    QCopEnvelope e("QPE/System", "newChannel(QString)");
	    e << channelName;
	}
#endif
	QString appName = channelName.mid(prefix.length());
	if ( appName != "quicklauncher" ) {
	    emit connected( appName );
	    QCopEnvelope e("QPE/System", "notBusy(QString)");
	    e << appName;
	}
    } else if (channelName.startsWith("QPE/QuickLauncher-")) {
    odebug << "Registered " << channelName << "" << oendl;
	int pid = channelName.mid(18).toInt();
	if (pid == qlPid)
	    qlReady = TRUE;
    }
}

void AppLauncher::removedQcopChannel(const QString& channelName)
{
    if (channelName.startsWith("QPE/Application/")) {
	QCopEnvelope e("QPE/System", "removedChannel(QString)");
	e << channelName;
    }
}

AppLauncher::AppLauncher(QObject *parent, const char *name)
    : QObject(parent, name), qlPid(0), qlReady(FALSE),
      appKillerBox(0)
{
#ifndef NOAH_QPE_CLIENT    // the server's newChannel(QString) message, received()
    connect(qwsServer, SIGNAL(newChannel(const QString&)), this, SLOT(newQcopChannel(const QString&)));
    connect(qwsServer, SIGNAL(removedChannel(const QString&)), this, SLOT(removedQcopChannel(const QString&)));
#endif
    QCopChannel* channel = new QCopChannel( "QPE/System", this );
    connect( channel, SIGNAL(received(const QCString&,const QByteArray&)),
	     this, SLOT(received(const QCString&,const QByteArray&)) );

    channel = new QCopChannel( "QPE/Server", this );
    connect( channel, SIGNAL(received(const QCString&,const QByteArray&)),
	     this, SLOT(received(const QCString&,const QByteArray&)) );

#ifdef NOAH_QPE_CLIENT
    // the handler only wakes the event loop: processExited()
    if ( ::pipe( noahChildPipe ) == 0 ) {
	for ( int i = 0; i < 2; i++ ) {
	    ::fcntl( noahChildPipe[i], F_SETFL, O_NONBLOCK );
	    ::fcntl( noahChildPipe[i], F_SETFD, FD_CLOEXEC );
	}
	QSocketNotifier *sn = new QSocketNotifier( noahChildPipe[0], QSocketNotifier::Read, this );
	connect( sn, SIGNAL(activated(int)), this, SLOT(processExited()) );
    }
#endif
#ifndef Q_OS_WIN32
    signal(SIGCHLD, signalHandler);
#else
    runningAppsProc.setAutoDelete( TRUE );
#endif
    QString tmp = qApp->argv()[0];
    int pos = tmp.findRev('/');
    if ( pos > -1 )
	tmp = tmp.mid(++pos);
    runningApps[::getpid()] = tmp;

    appLauncherPtr = this;

#ifndef NOAH_QPE_CLIENT
    QTimer::singleShot( 1000, this, SLOT(createQuickLauncher()) );
#endif
}

void AppLauncher::received(const QCString& msg, const QByteArray& data)
{
    QDataStream stream( data, IO_ReadOnly );
#ifdef NOAH_QPE_CLIENT
    if ( msg == "newChannel(QString)" ) {
	QString t;
	stream >> t;
	newQcopChannel( t );
	return;
    }
#endif
    if ( msg == "execute(QString)" ) {
	QString t;
	stream >> t;
	if ( !executeBuiltin( t, QString::null ) )
	    execute(t, QString::null);
    } else if ( msg == "xxExecute(QString)" ) {
	// np1000 vendor (add63 RE): the "######"-delimited GBK variant —
	// Global::xxExecute sends this one-arg message (Launcher::systemMessage's
	// nmExecuteAppByFileName case builds "%1######%2" and fires it). Vendor
	// case order: immediately after "execute(QString)". The vendor merged
	// the three execute-family call sites into one tail (pcVar23) — the
	// source is three separate calls.
	QString t;
	stream >> t;
	if ( !executeBuiltin( t, QString::null ) )
	    xxExecute( t, QString::null );
    } else if ( msg == "exappExecute(QString)" ) {
	// np1000 vendor (add63 RE): the extendapps/program/bin variant —
	// Global::exappExecute sends this one-arg message.
	QString t;
	stream >> t;
	if ( !executeBuiltin( t, QString::null ) )
	    exappExecute( t, QString::null );
    } else if ( msg == "execute(QString,QString)" ) {
	QString t,d;
	stream >> t >> d;
	if ( !executeBuiltin( t, d ) )
	    execute( t, d );
    } else if ( msg == "processQCop(QString)" ) { // from QPE/Server
	QString t;
	stream >> t;
	if ( !executeBuiltin( t, QString::null ) )
	    execute( t, QString::null, TRUE);
    } else if ( msg == "raise(QString)" ) {
	QString appName;
	stream >> appName;

	if ( !executeBuiltin( appName, QString::null ) ) {
	    if ( !waitingHeartbeat.contains( appName ) && appKillerName != appName ) {
        //odebug << "Raising: " << appName << "" << oendl;
		QCString channel = "QPE/Application/";
		channel += appName.latin1();

		// Need to lock it to avoid race conditions with QPEApplication::processQCopFile
		QFile f("/tmp/qcop-msg-" + appName);
		if ( f.open(IO_WriteOnly | IO_Append) ) {
#ifndef Q_OS_WIN32
		    flock(f.handle(), LOCK_EX);
#endif
		    QDataStream ds(&f);
		    QByteArray b;
		    QDataStream bstream(b, IO_WriteOnly);
		    ds << channel << QCString("raise()") << b;
		    f.flush();
#ifndef Q_OS_WIN32
		    flock(f.handle(), LOCK_UN);
#endif
		    f.close();
		}
		bool alreadyRunning = isRunning( appName );
		if ( execute(appName, QString::null) ) {
		    // Upstream's precedence slip, kept by the vendor (@0x43c75c tests
		    // the sum RAISE_TIMEOUT_MS + alreadyRunning): always 2000 ms.
		    int id = startTimer(RAISE_TIMEOUT_MS + alreadyRunning?2000:0);
		    waitingHeartbeat.insert( appName, id );
		}
	    }
	}
    } else if ( msg == "sendRunningApps()" ) {
	QStringList apps;
	QMap<int,QString>::Iterator it;
        for( it = runningApps.begin(); it != runningApps.end(); ++it )
	    apps.append( *it );
	QCopEnvelope e( "QPE/Desktop", "runningApps(QStringList)" );
	e << apps;
    } else if ( msg == "appRaised(QString)" ) {
	QString appName;
	stream >> appName;
    odebug << "Got a heartbeat from " << appName << "" << oendl;
	QMap<QString,int>::Iterator it = waitingHeartbeat.find(appName);
	if ( it != waitingHeartbeat.end() ) {
	    killTimer( *it );
	    waitingHeartbeat.remove(it);
	}
	// Check to make sure we're not waiting on user input...
	if ( appKillerBox && appName == appKillerName ) {
	    // If we are, we kill the dialog box, and the code waiting on the result
	    // will clean us up (basically the user said "no").
	    delete appKillerBox;
	    appKillerBox = 0;
	    appKillerName = QString::null;
	}
    }
}

// np1000 vendor (add63 RE): xxExecute @0x43a9dc — a byte-copy of
// execute() with three deltas (call/string set diffs vs the vendor
// execute decomp @0x438c98):
//  1. the GBK entry marker printf("xxExecute: ##%s#\n", ...) (.rodata
//     @0x8a89f) replacing the owarn line;
//  2. the command line splits on "######" instead of "  *" — the
//     Launcher::systemMessage nmExecuteAppByFileName case builds the
//     "%1######%2" command (tr) and Global::xxExecute QCops it here;
//  3. the argv conversion: codecForName("gbk")->fromUnicode(list[j])
//     INSTEAD OF list[j].utf8() — args reach execv as GBK bytes, not
//     UTF-8. (codecForName is re-run per iteration in the vendor codegen
//     — the source form below reproduces that.)
// Dispatched by AppLauncher::received for "xxExecute(QString)".
bool AppLauncher::xxExecute(const QString &c, const QString &docParam, bool noRaise)
{
    // np1000 vendor (add63 RE): the GBK entry marker (first emitted
    // statement @0x43a9f0; see exappExecute for the owarn note).
    printf( "xxExecute: ##%s#\n",
            QTextCodec::codecForName( "gbk" )->fromUnicode( c ).data() );
    // Convert the command line in to a list of arguments
    QStringList list = QStringList::split(QRegExp("######"),c);
    QStringList arglist = QStringList::split(QRegExp("  *"),docParam);
    for ( QStringList::Iterator it = arglist.begin(); it != arglist.end(); ++it )
        list.append( *it );

    QString appName = list[0];
#ifdef NOAH_QPE_CLIENT
    // with a file: the caller has told a running one to quit
    if ( list.count() == 1 && isRunning(appName) ) {
#else
    if ( isRunning(appName) ) {
#endif
	QCString channel = "QPE/Application/";
	channel += appName.latin1();

	// Need to lock it to avoid race conditions with QPEApplication::processQCopFile
        QFile f(QString::fromLatin1("/tmp/qcop-msg-") + appName);
	if ( !noRaise && f.open(IO_WriteOnly | IO_Append) ) {
#ifndef Q_OS_WIN32
	    flock(f.handle(), LOCK_EX);
#endif

	    QDataStream ds(&f);
	    QByteArray b;
	    QDataStream bstream(b, IO_WriteOnly);
	    if ( !f.size() ) {
		ds << channel << QCString("raise()") << b;
		if ( !waitingHeartbeat.contains( appName ) && appKillerName != appName ) {
		    int id = startTimer(RAISE_TIMEOUT_MS);
		    waitingHeartbeat.insert( appName, id );
		}
	    }
	    if ( !docParam.isEmpty() ) {
		bstream << docParam;
		ds << channel << QCString("setDocument(QString)") << b;
	    }

	    f.flush();
#ifndef Q_OS_WIN32
	    flock(f.handle(), LOCK_UN);
#endif
	    f.close();
	}
	if ( QCopChannel::isRegistered(channel) ) // avoid unnecessary warnings
	    QCopChannel::send(channel,"QPEProcessQCop()");

	return TRUE;
    }

#ifdef QT_NO_QWS_MULTIPROCESS
    QMessageBox::warning( 0, tr("Error"), tr("<qt>Could not find the application %1</qt>").arg(c),
	tr("OK"), 0, 0, 0, 1 );
#else

#ifdef NOAH_QPE_CLIENT
    const QCString noahProg = noahQpeProgram( list, docParam, "bin/" );
    if ( noahProg.isEmpty() )
	return TRUE;
#endif
    QStrList slist;
    unsigned j;
    for ( j = 0; j < list.count(); j++ )
		slist.append( QTextCodec::codecForName( "gbk" )->fromUnicode( list[j] ) );

    const char **args = new const char *[slist.count() + 1];
    for ( j = 0; j < slist.count(); j++ )
	args[j] = slist.at(j);
    args[j] = NULL;

#ifndef Q_OS_WIN32
#ifdef Q_OS_MACX
    if ( qlPid && qlReady && QFile::exists( QPEApplication::qpeDir()+"plugins/application/lib"+args[0] + ".dylib" ) ) {
#else
    if ( qlPid && qlReady && QFile::exists( QPEApplication::qpeDir()+"plugins/application/lib"+args[0] + ".so" ) ) {
#endif /* Q_OS_MACX */
    odebug << "Quick launching: " << args[0] << "" << oendl;
	if ( getuid() == 0 )
	    setpriority( PRIO_PROCESS, qlPid, 0 );
	QCString qlch("QPE/QuickLauncher-");
	qlch += QString::number(qlPid);
	QCopEnvelope env( qlch, "execute(QStrList)" );
	env << slist;
	runningApps[qlPid] = QString(args[0]);
	emit launched(qlPid, QString(args[0]));
	// np1000 vendor (audit 2026-12-15): the launch sends busy(QString) with the
	// application name (args[0]), not the unnamed busy().
	QCopEnvelope e("QPE/System", "busy(QString)");
	e << QString( args[0] );
	qlPid = 0;
	qlReady = FALSE;
	QTimer::singleShot( getuid() == 0 ? 800 : 1500, this, SLOT(createQuickLauncher()) );
    } else {
#ifdef _WIN32
	int pid = ::noah_spawn( noahProg.data(), (char * const *)args );
#else
	int pid = ::vfork();
#endif
	if ( !pid ) {
	    for ( int fd = 3; fd < 100; fd++ )
		::close( fd );
	    ::setpgid( ::getpid(), ::getppid() );
	    // Try bindir first, so that foo/bar works too
#ifdef NOAH_QPE_CLIENT
	    ::execv( noahProg.data(), (char * const *)args );
#else
	    ::execv( QPEApplication::qpeDir()+"bin/"+args[0], (char * const *)args );
	    ::execvp( args[0], (char * const *)args );
#endif
	    _exit( -1 );
	}

	runningApps[pid] = QString(args[0]);
	emit launched(pid, QString(args[0]));
	// np1000 vendor (audit 2026-12-15): the launch sends busy(QString) with the
	// application name (args[0]), not the unnamed busy().
	QCopEnvelope e("QPE/System", "busy(QString)");
	e << QString( args[0] );
    }
#else
    QProcess *proc = new QProcess(this);
    if (proc){
	for (int i=0; i < slist.count(); i++)
	    proc->addArgument(args[i]);
	connect(proc, SIGNAL(processExited()), this, SLOT(processExited()));
	if (!proc->start()){
        odebug << "Unable to start application " << args[0] << "" << oendl;
	}else{
	    PROCESS_INFORMATION *procInfo = (PROCESS_INFORMATION *)proc->processIdentifier();
	    if (procInfo){
		DWORD pid = procInfo->dwProcessId;
		runningApps[pid] = QString(args[0]);
		runningAppsProc.append(proc);
		emit launched(pid, QString(args[0]));
		// np1000 vendor (audit 2026-12-15): the launch sends busy(QString) with the
	// application name (args[0]), not the unnamed busy().
	QCopEnvelope e("QPE/System", "busy(QString)");
	e << QString( args[0] );
	    }else{
        odebug << "Unable to read process inforation #1 for " << args[0] << "" << oendl;
	    }
	}
    }else{
    odebug << "Unable to create process for application " << args[0] << "" << oendl;
	return FALSE;
    }
#endif
#endif //QT_NO_QWS_MULTIPROCESS

    delete [] args;
    return TRUE;
}

void AppLauncher::signalHandler(int)
{
#ifdef NOAH_QPE_CLIENT
    const int e = errno;
    if ( ::write( noahChildPipe[1], "", 1 ) < 0 ) {
	// full: the event loop has yet to come to it
    }
    errno = e;
    return;
#endif
#ifndef Q_OS_WIN32
    int status;
    pid_t pid = waitpid(-1, &status, WNOHANG);
/*    if (pid == 0 || &status == 0 ) {
    odebug << "hmm, could not get return value from signal" << oendl;
    }
*/
    QApplication::postEvent(appLauncherPtr, new AppStoppedEvent(pid, status) );
#else
    odebug << "Unhandled signal see by AppLauncher::signalHandler(int)" << oendl;
#endif
}

bool AppLauncher::event(QEvent *e)
{
    if ( e->type() == appStopEventID ) {
	AppStoppedEvent *ae = (AppStoppedEvent *) e;
	sigStopped(ae->pid(), ae->status() );
	return TRUE;
    }

    return QObject::event(e);
}

bool AppLauncher::executeBuiltin(const QString &c, const QString &document)
{
    Global::Command* builtin = OGlobal::builtinCommands();
    QGuardedPtr<QWidget> *running = OGlobal::builtinRunning();

    // np1000 vendor (add92 RE, executeBuiltin @0x433384, 0x648 vs the
    // tree's 0x5f8): the vendor calls Global::terminateBuiltin("calibrate")
    // UNCONDITIONALLY at the top — after the two accessors, before the
    // builtin loop (decomp: QString("calibrate") @0x... + terminateBuiltin
    // + ~QString, the +3 calls / +80 bytes the tree lacked). The string
    // "calibrate" is the vendor's -0x675c rodata literal. Global::
    // terminateBuiltin (global.h:67, imported U in qpe; OGlobal has no
    // terminateBuiltin) — the same call server.cpp:248 + serverapp.cpp:
    // 1408 make.
    Global::terminateBuiltin("calibrate"); // No tr

    // Attempt to execute the app using a builtin class for the app
    if (builtin) {
	for (int i = 0; builtin[i].file; i++) {
	    if ( builtin[i].file == c ) {
		if ( running[i] ) {
		    if ( !document.isNull() && builtin[i].documentary )
			Global::setDocument(running[i], document);
		    running[i]->raise();
		    running[i]->show();
		} else {
		    running[i] = builtin[i].func( builtin[i].maximized );
		}
		// np1000 vendor: a builtin that was just started is activated too.
		running[i]->setActiveWindow();
#ifndef QT_NO_COP
		QCopEnvelope e("QPE/System", "notBusy(QString)" );
		e << c; // that was quick ;-)
#endif
		return TRUE;
	    }
	}
    }

    // Convert the command line in to a list of arguments
    QStringList list = QStringList::split(QRegExp("  *"),c);
    QString ap=list[0];

#ifndef NOAH_QPE_CLIENT
    if ( ap == "suspend" ) { // No tr
	QWSServer::processKeyEvent( 0xffff, Qt::Key_F34, FALSE, TRUE, FALSE );
	return TRUE;
    }
#endif

    return FALSE;
}

void AppLauncher::timerEvent( QTimerEvent *e )
{
    int id = e->timerId();
    QMap<QString,int>::Iterator it;
    for ( it = waitingHeartbeat.begin(); it != waitingHeartbeat.end(); ++it ) {
	if ( *it == id ) {
	    if ( appKillerBox ) // we're already dealing with one
		return;

	    appKillerName = it.key();
	    killTimer( id );
	    waitingHeartbeat.remove( it );

        // odebug << "Checking in on " << appKillerName << "" << oendl;

	    // np1000 vendor (add95 RE, timerEvent @0x43ef70): the
	    // "Application Problem" QMessageBox + its exec()==Yes gate are
	    // REMOVED — the vendor kills the app directly on heartbeat
	    // timeout (decomp: appKillerName=key -> killTimer -> remove ->
	    // pidForName -> if(pid>0) kill -> appKillerName=null ->
	    // delete appKillerBox -> appKillerBox=0). The dialog strings are
	    // absent from the vendor .rodata. The appKillerBox guard above
	    // is KEPT (the vendor still tests it); appKillerBox is now never
	    // set, so the guard and the delete below are dead (vendor quirk).
#ifndef NOAH_QPE_CLIENT    // a slow app is left alone on the host
	    int pid = pidForName(appKillerName);
	    if ( pid > 0 )
		kill( pid );
#endif
	    appKillerName = QString::null;
	    delete appKillerBox;
	    appKillerBox = 0;
	    return;
	}
    }

    QObject::timerEvent( e );
}

#ifndef Q_OS_WIN32
void AppLauncher::sigStopped(int sigPid, int sigStatus)
{
    int exitStatus = 0;

    bool crashed = WIFSIGNALED(sigStatus);
    if ( !crashed ) {
	if ( WIFEXITED(sigStatus) )
	    exitStatus = WEXITSTATUS(sigStatus);
    } else {
	exitStatus  = WTERMSIG(sigStatus);
    }

    QMap<int,QString>::Iterator it = runningApps.find( sigPid );
    if ( it == runningApps.end() ) {
	if ( sigPid == qlPid ) {
        odebug << "quicklauncher stopped" << oendl;
	    qlPid = 0;
	    qlReady = FALSE;
	    QFile::remove("/tmp/qcop-msg-quicklauncher" );
	    QTimer::singleShot( 2000, this, SLOT(createQuickLauncher()) );
	}
/*
	if ( sigPid == -1 )
        odebug << "non-qtopia application exited (disregarded)" << oendl;
	else
        odebug << "==== no pid matching " << sigPid << " in list, definite bug" << oendl;
*/
	return;
    }
    QString appName = *it;
    runningApps.remove(it);

    QMap<QString,int>::Iterator hbit = waitingHeartbeat.find(appName);
    if ( hbit != waitingHeartbeat.end() ) {
	killTimer( *hbit );
	waitingHeartbeat.remove( hbit );
    }
    if ( appName == appKillerName ) {
	appKillerName = QString::null;
	delete appKillerBox;
	appKillerBox = 0;
    }

    /* we must disable preload for an app that crashes as the system logic relies on preloaded apps
       actually being loaded.  If eg. the crash happened in the constructor, we can't automatically reload
       the app (withouth some timeout value for eg. 3 tries (which I think is a bad solution)
    */
    bool preloadDisabled = FALSE;
    if ( !DocumentList::appLnkSet ) return;
    // vendor form (2026-12-18): a ternary, so findExec runs twice on a hit.
    const AppLnk* app = DocumentList::appLnkSet->findExec( appName )
        ? DocumentList::appLnkSet->findExec( appName )
#ifdef __mips__
        : DocumentList::app2LnkSet->findExec( appName );
#else
        : DocumentList::app2LnkSet ? DocumentList::app2LnkSet->findExec( appName ) : 0;
#endif
    // np1000 vendor (add62 RE): the findExec FALLBACK into the second app
    // set — vendor sigStopped @0x4353ec loads DocumentList::app2LnkSet
    // (GOT slot 0x4d1fe8) and calls findExec directly, with NO null check
    // on app2LnkSet itself (vendor quirk: crashes if the first reload never
    // ran). Both-fail skips the whole block to the plain return — same as
    // the tree's early return below.
    if ( !app ) return; // QCop messages processed to slow?
    if ( crashed && app->isPreloaded() ) {
	Config cfg("Launcher");
	cfg.setGroup("Preload");
	QStringList apps = cfg.readListEntry("Apps",',');
	QString exe = app->exec();
	apps.remove(exe);
	cfg.writeEntry("Apps",apps,',');
	preloadDisabled = TRUE;
    }

    // np1000 vendor (add64 RE): the upstream "clean up" block
    //     if ( exitStatus ) { QCopEnvelope e("QPE/System",
    //     "notBusy(QString)"); e << app->exec(); }
    // is GONE in the vendor — the vendor sigStopped (@0x434294) has ZERO
    // references to the "notBusy(QString)" string (its other two qpe
    // users — newQcopChannel @0x4332f4 and executeBuiltin @0x433578 —
    // are intact). Removed.
/*
    // debug info
    for (it = runningApps.begin(); it != runningApps.end(); ++it) {
    odebug << "running according to internal list: " << (*it).data() << ", with pid " << it.key() << "" << oendl;
    }
*/

#ifdef QTOPIA_PROGRAM_MONITOR
    if ( crashed ) {
	QString sig;
	switch( exitStatus ) {
	    case SIGABRT: sig = "SIGABRT"; break;
	    case SIGALRM: sig = "SIGALRM"; break;
	    case SIGBUS: sig = "SIGBUS"; break;
	    case SIGFPE: sig = "SIGFPE"; break;
	    case SIGHUP: sig = "SIGHUP"; break;
	    case SIGILL: sig = "SIGILL"; break;
	    case SIGKILL: sig = "SIGKILL"; break;
	    case SIGPIPE: sig = "SIGPIPE"; break;
	    case SIGQUIT: sig = "SIGQUIT"; break;
	    case SIGSEGV: sig = "SIGSEGV"; break;
	    case SIGTERM: sig = "SIGTERM"; break;
	    case SIGTRAP: sig = "SIGTRAP"; break;
	    default: sig = QString("Unkown %1").arg(exitStatus);
	}
	if ( preloadDisabled )
	    sig += tr("<qt><p>Fast loading has been disabled for this application.  Tap and hold the application icon to reenable it.</qt>");

	// np1000 vendor (add64 RE): the message build + QMessageBox are GONE —
	// the vendor still BUILDS `sig` (16-way jump table @0x435380 over
	// exitStatus < 0x10 = the IRIX-numbered SIGxxx cases, the
	// "Unkown %1".arg(exitStatus) default, the preloadDisabled suffix tr
	// @-0x58ac) and then DISCARDS it (~QString) — dead computation,
	// reproduced as-is. The strings 'Application terminated' +
	// '<qt><b>%1</b> was terminated due to signal code %2</qt>' are
	// absent from the vendor .rodata.
//	QString str = tr("<qt><b>%1</b> was terminated due to signal code %2</qt>").arg( app->name() ).arg( sig );
//	QMessageBox::information(0, tr("Application terminated"), str );
    } else {
	if ( exitStatus == 255 ) {  //could not find app (because global returns -1)
	    // np1000 vendor (add64 RE): the QMessageBox ("Application not
	    // found" title — string GONE from the vendor .rodata — plus the
	    // "<qt>Could not locate application <b>%1</b></qt>" message, which
	    // survives ORPHANED @0x8b298 with zero code refs) is REPLACED by a
	    // QCop notification. AppLnk::exec() is virtual vtable[2]
	    // (applnk.h:56) — the vendor's vtable call matches.
	    QCopEnvelope e( "QPE/System", "notApp(QString)" );
	    e << app->exec();
	} else  {
	    QFileInfo fi(QString::fromLatin1("/tmp/qcop-msg-") + appName);
	    if ( fi.exists() && fi.size() ) {
		emit terminated(sigPid, appName);
		// np1000 vendor (add88 RE): the `owarn << "Re executing
		// obmitted for "` debug line is REMOVED — the vendor's
		// sigStopped (@0x434294) goes emit-terminated -> ~QFileInfo ->
		// return with NO odWarning call between (decomp @0x434e80-ish:
		// terminated() then goto LAB_00434e9c), and the string
		// "Re executing obmitted for" is ABSENT from the vendor .rodata.
		// owarn = odWarning() is UNGATED (odebug.h:64).
		odebug << "Re executing obmitted for " << appName << "" << oendl;
//		execute( appName, QString::null );
		return;
	    }
	}
    }

#endif

    emit terminated(sigPid, appName);
}
#else
void AppLauncher::sigStopped(int sigPid, int sigStatus)
{
    odebug << "Unhandled signal : AppLauncher::sigStopped(int sigPid, int sigStatus)" << oendl;
}
#endif // Q_OS_WIN32

bool AppLauncher::isRunning(const QString &app)
{
    for (QMap<int,QString>::Iterator it = runningApps.begin(); it != runningApps.end(); ++it) {
	if ( *it == app ) {
	    // np1000 vendor (add66 RE): upstream's #ifdef Q_OS_UNIX guard is
	    // GONE — Qt 2.3.10's qglobal.h defines no Q_OS_UNIX anywhere, so
	    // the guard compiled the whole liveness check out on this platform
	    // (the pre-add66 tree binary had ZERO __getpgid references and a
	    // 872B body), while the vendor imports __getpgid and runs the
	    // check (2196B). The guard is dropped here to reproduce the
	    // vendor's live code. The loop uses the NON-const Iterator (as the
	    // vendor's other runningApps loop in this file does): begin()/end()
	    // on the non-const member hit the non-const QMap overloads, which
	    // detach() (qmap.h:522-523,575) — the vendor's inlined begin-detach
	    // prologue + its two detach calls (loop-entry and per-iteration
	    // end()) all come from that; remove(const Key&) adds two more
	    // detaches of its own (qmap.h:552-557 — the second via the
	    // non-const end() in `it != end()`), which is why the inlined
	    // detach-copy blocks (new×3/operator=/copy×2 each) appear three
	    // times. Tree codegen rotates the loop (one inlined end-detach site
	    // serves loop-entry + per-iteration) and calls remove()'s end()
	    // detach instead — 2184B vs 2196B, same call multiset modulo that
	    // scheduling choice; ConstIterator measured 2172B.
	    pid_t t = ::__getpgid( it.key() );
	    if ( t == -1 ) {
		// np1000 vendor (add66 RE): the vendor writes app.latin1()
		// here, not upstream's app.data() — under OPIE_NO_DEBUG (gen.pro
		// DEFINES; -DOPIE_NO_DEBUG in CXXFLAGS) odebug == ondDebug, an
		// inline no-op stream: the stream machinery and the string
		// literals dead-code-eliminate, but latin1() is an external
		// libqte call gcc cannot remove — the vendor's lone
		// QString::latin1() call in this branch is exactly that
		// artifact (data() is inline and would leave no trace).
	        odebug << "appLauncher bug, " << app.latin1() << " believed running, but pid " << it.key() << " is not existing" << oendl;
		runningApps.remove( it.key() );
		// np1000 vendor (add66 RE): added vs upstream — the stale-pid
		// reap notifies Server::applicationTerminated via the moc
		// signal (cross-TU call through the GOT, matching the vendor).
		emit terminated( it.key(), app );
		return FALSE;
	    }
	    return TRUE;
	}
    }

    return FALSE;
}

bool AppLauncher::execute(const QString &c, const QString &docParam, bool noRaise)
{
    // np1000 vendor (add88 RE, execute @0x438c98, 0x1d44 vs the tree's
    // 0x2214): the entry `owarn << "AppLauncher::execute ..." << oendl;`
    // debug line is REMOVED — the vendor's execute goes straight into the
    // two QStringList::split(QRegExp("  *"), ...) calls (QString-literal +
    // QRegExp-ctor + split + QRegExp-dtor, x2). owarn = odWarning() is
    // UNGATED (odebug.h:64, no OPIE_NO_DEBUG #ifdef) and the vendor still
    // IMPORTS odWarning/odbgstream (used by other TUs), so this is a
    // source-level removal, not a build-flag strip.
    // Convert the command line in to a list of arguments
    QStringList list = QStringList::split(QRegExp("  *"),c);
    QStringList arglist = QStringList::split(QRegExp("  *"),docParam);
    for ( QStringList::Iterator it = arglist.begin(); it != arglist.end(); ++it )
        list.append( *it );

    QString appName = list[0];
    if ( isRunning(appName) ) {
	QCString channel = "QPE/Application/";
	channel += appName.latin1();

	// Need to lock it to avoid race conditions with QPEApplication::processQCopFile
        QFile f(QString::fromLatin1("/tmp/qcop-msg-") + appName);
	if ( !noRaise && f.open(IO_WriteOnly | IO_Append) ) {
#ifndef Q_OS_WIN32
	    flock(f.handle(), LOCK_EX);
#endif

	    QDataStream ds(&f);
	    QByteArray b;
	    QDataStream bstream(b, IO_WriteOnly);
	    if ( !f.size() ) {
		ds << channel << QCString("raise()") << b;
		if ( !waitingHeartbeat.contains( appName ) && appKillerName != appName ) {
		    int id = startTimer(RAISE_TIMEOUT_MS);
		    waitingHeartbeat.insert( appName, id );
		}
	    }
	    if ( !docParam.isEmpty() ) {
		bstream << docParam;
		ds << channel << QCString("setDocument(QString)") << b;
	    }

	    f.flush();
#ifndef Q_OS_WIN32
	    flock(f.handle(), LOCK_UN);
#endif
	    f.close();
	}
	if ( QCopChannel::isRegistered(channel) ) // avoid unnecessary warnings
	    QCopChannel::send(channel,"QPEProcessQCop()");

	return TRUE;
    }

#ifdef QT_NO_QWS_MULTIPROCESS
    QMessageBox::warning( 0, tr("Error"), tr("<qt>Could not find the application %1</qt>").arg(c),
	tr("OK"), 0, 0, 0, 1 );
#else

#ifdef NOAH_QPE_CLIENT
    const QCString noahProg = noahQpeProgram( list, docParam, "bin/" );
    if ( noahProg.isEmpty() )
	return TRUE;
#endif
    QStrList slist;
    unsigned j;
    for ( j = 0; j < list.count(); j++ )
	slist.append( list[j].utf8() );

    const char **args = new const char *[slist.count() + 1];
    for ( j = 0; j < slist.count(); j++ )
	args[j] = slist.at(j);
    args[j] = NULL;

#ifndef Q_OS_WIN32
#ifdef Q_OS_MACX
    if ( qlPid && qlReady && QFile::exists( QPEApplication::qpeDir()+"plugins/application/lib"+args[0] + ".dylib" ) ) {
#else
    if ( qlPid && qlReady && QFile::exists( QPEApplication::qpeDir()+"plugins/application/lib"+args[0] + ".so" ) ) {
#endif /* Q_OS_MACX */
    odebug << "Quick launching: " << args[0] << "" << oendl;
	if ( getuid() == 0 )
	    setpriority( PRIO_PROCESS, qlPid, 0 );
	QCString qlch("QPE/QuickLauncher-");
	qlch += QString::number(qlPid);
	QCopEnvelope env( qlch, "execute(QStrList)" );
	env << slist;
	runningApps[qlPid] = QString(args[0]);
	emit launched(qlPid, QString(args[0]));
	// np1000 vendor (audit 2026-12-15): the launch sends busy(QString) with the
	// application name (args[0]), not the unnamed busy().
	QCopEnvelope e("QPE/System", "busy(QString)");
	e << QString( args[0] );
	qlPid = 0;
	qlReady = FALSE;
	QTimer::singleShot( getuid() == 0 ? 800 : 1500, this, SLOT(createQuickLauncher()) );
    } else {
#ifdef _WIN32
	int pid = ::noah_spawn( noahProg.data(), (char * const *)args );
#else
	int pid = ::vfork();
#endif
	if ( !pid ) {
	    for ( int fd = 3; fd < 100; fd++ )
		::close( fd );
	    ::setpgid( ::getpid(), ::getppid() );
	    // Try bindir first, so that foo/bar works too
#ifdef NOAH_QPE_CLIENT
	    ::execv( noahProg.data(), (char * const *)args );
#else
	    ::execv( QPEApplication::qpeDir()+"bin/"+args[0], (char * const *)args );
	    ::execvp( args[0], (char * const *)args );
#endif
	    _exit( -1 );
	}

	runningApps[pid] = QString(args[0]);
	emit launched(pid, QString(args[0]));
	// np1000 vendor (audit 2026-12-15): the launch sends busy(QString) with the
	// application name (args[0]), not the unnamed busy().
	QCopEnvelope e("QPE/System", "busy(QString)");
	e << QString( args[0] );
    }
#else
    QProcess *proc = new QProcess(this);
    if (proc){
	for (int i=0; i < slist.count(); i++)
	    proc->addArgument(args[i]);
	connect(proc, SIGNAL(processExited()), this, SLOT(processExited()));
	if (!proc->start()){
        odebug << "Unable to start application " << args[0] << "" << oendl;
	}else{
	    PROCESS_INFORMATION *procInfo = (PROCESS_INFORMATION *)proc->processIdentifier();
	    if (procInfo){
		DWORD pid = procInfo->dwProcessId;
		runningApps[pid] = QString(args[0]);
		runningAppsProc.append(proc);
		emit launched(pid, QString(args[0]));
		// np1000 vendor (audit 2026-12-15): the launch sends busy(QString) with the
	// application name (args[0]), not the unnamed busy().
	QCopEnvelope e("QPE/System", "busy(QString)");
	e << QString( args[0] );
	    }else{
        odebug << "Unable to read process inforation #1 for " << args[0] << "" << oendl;
	    }
	}
    }else{
    odebug << "Unable to create process for application " << args[0] << "" << oendl;
	return FALSE;
    }
#endif
#endif //QT_NO_QWS_MULTIPROCESS

    delete [] args;
    return TRUE;
}
// np1000 vendor (add53): me() @0x432b68 — the singleton accessor
// (vendor reads the BSS global at g+0x38b0 = appLauncherPtr).
AppLauncher *AppLauncher::me()
{
    return appLauncherPtr;
}

// np1000 vendor (add63 RE): exappExecute @0x436ef0 — a byte-copy of
// execute() with two deltas (call/string set diffs vs the vendor execute
// decomp @0x438c98):
//  1. the GBK entry marker printf("exappExecute: ##%s#\n", ...) (.rodata
//     @0x8a7fa) replacing the owarn line;
//  2. the child execv path uses "extendapps/program/bin/" INSTEAD OF
//     "bin/" — the "exapp" = extended-apps folder. Everything else (the
//     "  *" splits, the utf8() argv conversion, quicklaunch, vfork child)
//     is identical.
// Dispatched by AppLauncher::received for "exappExecute(QString)".
bool AppLauncher::exappExecute(const QString &c, const QString &docParam, bool noRaise)
{
    // np1000 vendor (add63 RE): the GBK entry marker — codecForName +
    // fromUnicode + printf is the FIRST emitted statement (@0x436f14);
    // execute()'s owarn line compiles to nothing in this build (debug
    // off), so whether the vendor kept it is undeterminable. No null
    // check on the codec (vendor quirk).
    printf( "exappExecute: ##%s#\n",
            QTextCodec::codecForName( "gbk" )->fromUnicode( c ).data() );
    // Convert the command line in to a list of arguments
    QStringList list = QStringList::split(QRegExp("  *"),c);
    QStringList arglist = QStringList::split(QRegExp("  *"),docParam);
    for ( QStringList::Iterator it = arglist.begin(); it != arglist.end(); ++it )
        list.append( *it );

    QString appName = list[0];
    if ( isRunning(appName) ) {
	QCString channel = "QPE/Application/";
	channel += appName.latin1();

	// Need to lock it to avoid race conditions with QPEApplication::processQCopFile
        QFile f(QString::fromLatin1("/tmp/qcop-msg-") + appName);
	if ( !noRaise && f.open(IO_WriteOnly | IO_Append) ) {
#ifndef Q_OS_WIN32
	    flock(f.handle(), LOCK_EX);
#endif

	    QDataStream ds(&f);
	    QByteArray b;
	    QDataStream bstream(b, IO_WriteOnly);
	    if ( !f.size() ) {
		ds << channel << QCString("raise()") << b;
		if ( !waitingHeartbeat.contains( appName ) && appKillerName != appName ) {
		    int id = startTimer(RAISE_TIMEOUT_MS);
		    waitingHeartbeat.insert( appName, id );
		}
	    }
	    if ( !docParam.isEmpty() ) {
		bstream << docParam;
		ds << channel << QCString("setDocument(QString)") << b;
	    }

	    f.flush();
#ifndef Q_OS_WIN32
	    flock(f.handle(), LOCK_UN);
#endif
	    f.close();
	}
	if ( QCopChannel::isRegistered(channel) ) // avoid unnecessary warnings
	    QCopChannel::send(channel,"QPEProcessQCop()");

	return TRUE;
    }

#ifdef QT_NO_QWS_MULTIPROCESS
    QMessageBox::warning( 0, tr("Error"), tr("<qt>Could not find the application %1</qt>").arg(c),
	tr("OK"), 0, 0, 0, 1 );
#else

#ifdef NOAH_QPE_CLIENT
    const QCString noahProg = noahQpeProgram( list, docParam, "extendapps/program/bin/" );
    if ( noahProg.isEmpty() )
	return TRUE;
#endif
    QStrList slist;
    unsigned j;
    for ( j = 0; j < list.count(); j++ )
	slist.append( list[j].utf8() );

    const char **args = new const char *[slist.count() + 1];
    for ( j = 0; j < slist.count(); j++ )
	args[j] = slist.at(j);
    args[j] = NULL;

#ifndef Q_OS_WIN32
#ifdef Q_OS_MACX
    if ( qlPid && qlReady && QFile::exists( QPEApplication::qpeDir()+"plugins/application/lib"+args[0] + ".dylib" ) ) {
#else
    if ( qlPid && qlReady && QFile::exists( QPEApplication::qpeDir()+"plugins/application/lib"+args[0] + ".so" ) ) {
#endif /* Q_OS_MACX */
    odebug << "Quick launching: " << args[0] << "" << oendl;
	if ( getuid() == 0 )
	    setpriority( PRIO_PROCESS, qlPid, 0 );
	QCString qlch("QPE/QuickLauncher-");
	qlch += QString::number(qlPid);
	QCopEnvelope env( qlch, "execute(QStrList)" );
	env << slist;
	runningApps[qlPid] = QString(args[0]);
	emit launched(qlPid, QString(args[0]));
	// np1000 vendor (audit 2026-12-15): the launch sends busy(QString) with the
	// application name (args[0]), not the unnamed busy().
	QCopEnvelope e("QPE/System", "busy(QString)");
	e << QString( args[0] );
	qlPid = 0;
	qlReady = FALSE;
	QTimer::singleShot( getuid() == 0 ? 800 : 1500, this, SLOT(createQuickLauncher()) );
    } else {
#ifdef _WIN32
	int pid = ::noah_spawn( noahProg.data(), (char * const *)args );
#else
	int pid = ::vfork();
#endif
	if ( !pid ) {
	    for ( int fd = 3; fd < 100; fd++ )
		::close( fd );
	    ::setpgid( ::getpid(), ::getppid() );
	    // Try bindir first, so that foo/bar works too
#ifdef NOAH_QPE_CLIENT
	    ::execv( noahProg.data(), (char * const *)args );
#else
	    ::execv( QPEApplication::qpeDir()+"extendapps/program/bin/"+args[0], (char * const *)args );
	    ::execvp( args[0], (char * const *)args );
#endif
	    _exit( -1 );
	}

	runningApps[pid] = QString(args[0]);
	emit launched(pid, QString(args[0]));
	// np1000 vendor (audit 2026-12-15): the launch sends busy(QString) with the
	// application name (args[0]), not the unnamed busy().
	QCopEnvelope e("QPE/System", "busy(QString)");
	e << QString( args[0] );
    }
#else
    QProcess *proc = new QProcess(this);
    if (proc){
	for (int i=0; i < slist.count(); i++)
	    proc->addArgument(args[i]);
	connect(proc, SIGNAL(processExited()), this, SLOT(processExited()));
	if (!proc->start()){
        odebug << "Unable to start application " << args[0] << "" << oendl;
	}else{
	    PROCESS_INFORMATION *procInfo = (PROCESS_INFORMATION *)proc->processIdentifier();
	    if (procInfo){
		DWORD pid = procInfo->dwProcessId;
		runningApps[pid] = QString(args[0]);
		runningAppsProc.append(proc);
		emit launched(pid, QString(args[0]));
		// np1000 vendor (audit 2026-12-15): the launch sends busy(QString) with the
	// application name (args[0]), not the unnamed busy().
	QCopEnvelope e("QPE/System", "busy(QString)");
	e << QString( args[0] );
	    }else{
        odebug << "Unable to read process inforation #1 for " << args[0] << "" << oendl;
	    }
	}
    }else{
    odebug << "Unable to create process for application " << args[0] << "" << oendl;
	return FALSE;
    }
#endif
#endif //QT_NO_QWS_MULTIPROCESS

    delete [] args;
    return TRUE;
}

void AppLauncher::kill( int pid )
{
#ifndef Q_OS_WIN32
    ::kill( pid, SIGTERM );
#else
    for ( QProcess *proc = runningAppsProc.first(); proc; proc = runningAppsProc.next() ) {
	if ( proc->processIdentifier() == pid ) {
	    proc->kill();
	    break;
	}
    }
#endif
}

int AppLauncher::pidForName( const QString &appName )
{
    QMap<int, QString>::Iterator it;
    for (it = runningApps.begin(); it!= runningApps.end(); ++it) {
	if (*it == appName)
	    return it.key();
    }

    return -1;
}


void AppLauncher::createQuickLauncher()
{
    static bool disabled = FALSE;
    if (disabled)
        return;

    qlReady = FALSE;
    qlPid = ::vfork();
    if ( !qlPid ) {
	char **args = new char *[2];
	args[0] = "quicklauncher";
	args[1] = 0;
	for ( int fd = 3; fd < 100; fd++ )
	    ::close( fd );
	::setpgid( ::getpid(), ::getppid() );
	// Try bindir first, so that foo/bar works too
        /*
         * LD_BIND_NOW will change the behaviour of ld.so and dlopen
         * RTLD_LAZY will be made RTLD_NOW which leads to problem
         * with miscompiled libraries... if LD_BIND_NOW is set.. there
         * is no way back.. We will wait for numbers from TT to see
         * if using LD_BIND_NOW is worth it - zecke
         */
//	setenv( "LD_BIND_NOW", "1", 1 );
	::execv( QPEApplication::qpeDir()+"bin/quicklauncher", args );
	::execvp( "quicklauncher", args );
        delete []args;
        disabled = TRUE;
	_exit( -1 );
    } else if ( qlPid == -1 ) {
	qlPid = 0;
    } else {
	if ( getuid() == 0 )
	    setpriority( PRIO_PROCESS, qlPid, 19 );
    }
}

