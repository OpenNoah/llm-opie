/* noahqpe.cpp - see noahqpe.h.  In place of these of the device's qpe:
 *   main.cpp, server.cpp, serverapp.cpp   the window server, its screen
 *       saver, keyboard and power keys, USB and SD card mounts, the sync
 *       server, first use and calibration.  noah-qws serves the windows
 *   batterymeter.cpp   always on external power
 *   chargewidget.cpp, libnmturnon   the charging and power-on screens
 * What draws the desktop is the vendor's: launcher.cpp and the desktop
 * plugin (noah-libs/libnmdesktop), with runningappbar.cpp, documentlist.cpp
 * and applauncher.cpp. */
#include "noahqpe.h"
#include "launcher.h"
#include "applauncher.h"
#include "documentlist.h"
#include "batterymeter.h"

#include <opie2/oglobal.h>
#include <qpe/alarmserver.h>
#include <qtopia/mimetype.h>
#include <qtopia/noahfileops.h>
#include <qtopia/noahstage.h>
#include <qtopia/qpeapplication.h>
#include <qtopia/qcopenvelope_qws.h>
#include <qdir.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qtimer.h>

// The desktop plugin imports this from the executable; the device's qpe defines it
// in screensaver.cpp, which is not built here.
bool B_IS_SXC_DESKTOP_SOUND_OPENG;

using namespace Opie::Core;

/* --- of libopiecore2 (no builtin commands: calibrate, shutdown) --- */

Global::Command *OGlobal::builtinCommands()
{
    return 0;
}

QGuardedPtr<QWidget> *OGlobal::builtinRunning()
{
    return 0;
}

bool OGlobal::isAppLnkFileName( const QString &str )
{
    if ( str.isEmpty() || str.at( str.length() - 1 ) == QDir::separator() )
	return false;
    return str.startsWith( MimeType::appsFolderName() + QDir::separator() );
}

/* --- the battery --- */

BatteryMeter::BatteryMeter( QObject *parent )
    : QObject( parent ), m_status( 0 ), m_timer( 0 )
{
    QTimer::singleShot( 0, this, SLOT( onlineTimeout() ) );    // once connected
}

BatteryMeter::~BatteryMeter()
{
}

void BatteryMeter::onlineTimeout()
{
    updateBatteryIcon();
}

void BatteryMeter::timerEvent( QTimerEvent * )
{
}

void BatteryMeter::updateBatteryIcon()
{
    emit setBatteryIcon( 5 );    // PowerStatus::Np1000Ac's
}

/* --- NoahQpe --- */

/* As Server::Server(). */
NoahQpe::NoahQpe()
{
    m_gui = new Launcher;
    m_gui->createGUI();
    /* the desktop has one layout: a larger window shows it larger */
    NOAH_VIEW_SCALED( m_gui )
    /* the status bar between the task button and the clock */
    noah_qws_set_title( m_gui, QRect( 22, 0, 100, 24 ) );
    m_docList = new DocumentList( m_gui );
    m_appLauncher = new AppLauncher( this );
    connect( m_appLauncher, SIGNAL( launched(int,const QString&) ),
	     this, SLOT( applicationLaunched(int,const QString&) ) );
    connect( m_appLauncher, SIGNAL( terminated(int,const QString&) ),
	     this, SLOT( applicationTerminated(int,const QString&) ) );
    connect( m_appLauncher, SIGNAL( connected(const QString&) ),
	     this, SLOT( applicationConnected(const QString&) ) );
}

NoahQpe::~NoahQpe()
{
    m_gui->destroyGUI();
    delete m_docList;
    delete m_gui;
}

void NoahQpe::applicationLaunched( int, const QString &app )
{
    m_gui->applicationStateChanged( app, ServerInterface::Launching );
}

void NoahQpe::applicationTerminated( int, const QString &app )
{
    m_gui->applicationStateChanged( app, ServerInterface::Terminated );
}

void NoahQpe::applicationConnected( const QString &app )
{
    m_gui->applicationStateChanged( app, ServerInterface::Running );
}

static QString gbk( const char *s )
{
    return QTextCodec::codecForName( "GBK" )->toUnicode( s );
}

QCString noahQpeProgram( const QStringList &args, const QString &doc, const QString &dir )
{
    const QString name = args.isEmpty() ? QString() : args[0];
    const QCString prog = noahNativeProgram( name, dir );
    if ( prog.isEmpty() ) {
	static bool shown = FALSE;
	if ( !shown ) {
	    shown = TRUE;
	    qDebug( "qpe: no native build of '%s'", name.latin1() );
	    QMessageBox::warning( qApp->mainWidget(), gbk( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" ),   // 提示信息
		gbk( "\xc4\xbf\xc7\xb0\xd4\xdd\xb2\xbb\xd6\xa7\xb3\xd6\xb4\xcb\xb9\xa6\xc4\xdc\x21" ), // 目前暂不支持此功能!
		gbk( "\xc8\xb7\xb6\xa8" ) );                                                     // 确定
	    shown = FALSE;
	}
	return QCString();
    }
    const QCString channel = "QPE/Application/" + QCString( name.latin1() );
    if ( QCopChannel::isRegistered( channel ) ) {
	{ QCopEnvelope e( channel, "raise()" ); }
	if ( !doc.isEmpty() ) {
	    QCopEnvelope e( channel, "setDocument(QString)" );
	    e << doc;
	}
	return QCString();
    }
    return prog;
}

int main( int argc, char **argv )
{
    QPEApplication a( argc, argv );
    /* the desktop and the launch animation in one host window */
    NOAH_STAGE( 320, 240 )
    NoahQpe *q = new NoahQpe;
    AlarmServer::initialize();      // the reminders of 日程
    a.setMainWidget( q->gui() );
    const int rv = a.exec();
    delete q;
    return rv;
}
