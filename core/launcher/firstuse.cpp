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

// I need access to some things you don't normally get access to.

#ifndef _MSC_VER
  //### revise to allow removal of translators under MSVC
#define private public
#define protected public
#endif
#include "firstuse.h"
#include "applauncher.h"
#include "serverapp.h"
#include "calibrate.h"
#include "documentlist.h"

/* OPIE */
#include <opie2/odebug.h>
#include <qtopia/resource.h>
#include <qtopia/qcopenvelope_qws.h>
#include <qtopia/config.h>
#include <qtopia/fontmanager.h>
using namespace Opie::Core;

/* QT */
#include <qfile.h>
#include <qpainter.h>
#include <qsimplerichtext.h>
#include <qpushbutton.h>
#include <qlabel.h>
#include <qtimer.h>
#include <qtextcodec.h>

#if defined( Q_WS_QWS )
#include <qwsdisplay_qws.h>
#include <qgfx_qws.h>
#endif

/* STD */
#include <stdlib.h>
#include <sys/time.h>
#include <sys/types.h>
#include <qtopia/timeconversion.h>
#if defined(Q_OS_LINUX) || defined(_OS_LINUX_)
#include <unistd.h>
#endif


struct settingsTable_t {
    bool enabled : 1;
    const char *app;
    const char *start;
    const char *stop;
    const char *desc;
};

// np1501 vendor (2026-12-19): the table is all zeros. The vendor's
// settingsTable sits in .bss at 0x4d3900 (40 bytes before the next object
// at 0x4d3930, i.e. two zero entries); the ctor reads table[0].app
// (0x4d3904), finds 0 and enables nothing, so the first-use wizard
// launches no setup application. The vanilla entries are kept disabled.
static settingsTable_t settingsTable [] =
{
#if 0
    { FALSE, "language", "raise()", "accept()", // No tr
	QT_TR_NOOP("Language") },
    { FALSE, "doctab", "raise()", "accept()", // No tr
	QT_TR_NOOP("DocTab") },
#ifndef Q_OS_WIN32
    { FALSE, "systemtime", "raise()", "accept()", // No tr
	QT_TR_NOOP("Time and Date") },
#endif
    { FALSE, "addressbook", "editPersonalAndClose()", "accept()", // No tr
	QT_TR_NOOP("Personal Information") },
#endif
    { FALSE, 0, 0, 0, 0 },
    { FALSE, 0, 0, 0, 0 }
};


FirstUse::FirstUse(QWidget* parent, const char * name, WFlags wf) :
    QDialog( parent, name, TRUE, wf),
    transApp(0), transLib(0), needCalibrate(FALSE), currApp(-1),
    waitForExit(-1), waitingForLaunch(FALSE), needRestart(FALSE)
{
    // np1000 vendor (add96 RE): the vendor applies the blue-storm style
    // first thing in the ctor (before the Config reads).
    Global::setDefaultBlueStormStyle();

    // np1000 vendor (add97 RE, decomp 0x45dbc0 lines 106-228): first-boot
    // turn-on picture/music defaults. Only when TurnonSetting/TYPE is still
    // the -100 sentinel: setGroup("Setting"), PICTURE and MUSIC = qpeDir()
    // + the GBK-encoded path (the literals are GBK "内置一.gif" and
    // "音效一.mp3" — see the \x escapes), TYPE=1, write().
    // The vendor keeps tcfg for the whole constructor (destroyed at the end) and
    // looks the codec up once per write.
    Config tcfg( "TurnonSetting" );
    if ( tcfg.readNumEntry( "TYPE", -100 ) == -100 ) {
        tcfg.setGroup( "Setting" );
        tcfg.writeEntry( "PICTURE", QPEApplication::qpeDir() +
            QTextCodec::codecForName( "gbk" )->toUnicode( "data/system/turnon/picture/01\xc4\xda\xd6\xc3\xd2\xbb.gif" ) );
        tcfg.writeEntry( "MUSIC", QPEApplication::qpeDir() +
            QTextCodec::codecForName( "gbk" )->toUnicode( "data/system/turnon/music/01\xd2\xf4\xd0\xa7\xd2\xbb.mp3" ) );
        tcfg.writeEntry( "TYPE", 1 );
        tcfg.write();
    }

    ServerApplication::allowRestart = FALSE;
    // we force our height beyound the maximum (which we set anyway)
    QRect desk = qApp->desktop()->geometry();
    setGeometry( 0, 0, desk.width(), desk.height() );

    connect(qwsServer, SIGNAL(newChannel(const QString&)),
	this, SLOT(newQcopChannel(const QString&)));

    // Create a DocumentList so appLauncher has appLnkSet to search
    docList = new DocumentList( 0, FALSE );
    appLauncher = new AppLauncher( this );
    connect( appLauncher, SIGNAL(terminated(int,const QString&)),
	    this, SLOT(terminated(int,const QString&)) );

    // more hackery
    // I will be run as either the main server or as part of the main server
    QWSServer::setScreenSaverIntervals(0);
    loadPixmaps();

    //check if there is a language program
#ifndef Q_OS_WIN32
    QString exeSuffix;
#else
    QString exeSuffix(".exe");
#endif

    for ( int i = 0; settingsTable[i].app; i++ ) {
	QString file = QPEApplication::qpeDir() + "bin/";
	file += settingsTable[i].app;
	file += exeSuffix;
	if ( QFile::exists(file) )
	    settingsTable[i].enabled = TRUE;
    }

    setFocusPolicy(NoFocus);

    /* np1000 vendor (FirstUse::FirstUse @0x45dbc0; 2026-12-18 string/call sweep):
       the vendor creates NO task bar and NO back/next buttons -- no QWidget or
       QPushButton construction, no previousDialog/nextDialog connects (the
       "<< Back"/"Next >>" strings are used only by updateButtons). taskBar, back
       and next are never written, so they are left uninitialised, as in the
       vendor; updateButtons(), terminated() and
       newQcopChannel() dereference them (vendor quirk, reproduced). The vendor
       destructor does not delete taskBar either. */

#if defined(Q_WS_QWS) && !defined(QT_NO_COP)
    odebug << "Setting up QCop to QPE/System" << oendl;
    QCopChannel* sysChannel = new QCopChannel( "QPE/System", this );
    connect(sysChannel, SIGNAL(received(const QCString&,const QByteArray&)),
	    this, SLOT(message(const QCString&,const QByteArray&)) );
#endif
    calcMaxWindowRect();

    m_calHandler = ( QWSServer::mouseHandler() && QWSServer::mouseHandler()->inherits("QCalibratedMouseHandler") ) ? true : false;

    if ( m_calHandler) {
        // np1000 vendor (audit 2026-12-15, FirstUse::FirstUse @0x45dbc0): the same
        // ProgFS Settings path as initApplication.
        if ( !QFile::exists("/mnt/ProgFS/QtPalmtop/Settings/pointercal") ) {
            needCalibrate = TRUE;
            grabMouse();
        }
    }

    // np1000 vendor (add96 RE, FirstUse::FirstUse @0x45dbc0): the date/time
    // step. The vendor builds QDate(2008,10,1) + QTime(0,0,0,0) +
    // QDateTime(d,t), and when that cutoff is valid and the current time
    // is BEFORE it (secsTo > 0), it sets the system clock to the cutoff
    // (toUTC -> settimeofday, only when toUTC != -1) and runs
    // `/sbin/hwclock --systohc --utc`. (cutoff.isValid() is the inline
    // QDate::isValid() && QTime::isValid(): the vendor's QTime test at
    // sp+280 is the cutoff's own time part, since the QDate in this Qt has
    // a vtable and is 8 bytes. An older note called that slot
    // uninitialised.)
    {
        QDate cutoffDate( 2008, 10, 1 );
        QTime cutoffTime( 0, 0, 0, 0 );
        QDateTime cutoff( cutoffDate, cutoffTime );
        if ( cutoff.isValid() ) {
            QDateTime now = QDateTime::currentDateTime();
            if ( now.secsTo( cutoff ) > 0 ) {
                time_t t = TimeConversion::toUTC( cutoff );
                if ( t != (time_t)-1 ) {
                    struct timeval tv;
                    tv.tv_sec = t;
                    tv.tv_usec = 0;
                    ::settimeofday( &tv, 0 );
                }
                ::system( "/sbin/hwclock --systohc --utc" );
            }
        }
    }

    {
        // The vendor destroys this Config right after the read.
        Config config("locale");
        config.setGroup( "Language");
        lang = config.readEntry( "Language", "en");
    }

    // np1000 vendor (add97 RE, decomp lines 414-696): the first-boot default
    // writes that follow the language read. Each block is one Config object
    // (group, key, value, write()). Note the vendor's quirks, reproduced:
    // MONDAY is written while still in the "Time" group (no setGroup between
    // AMPM and MONDAY), and ClockApplet/ShortOrder/LongOrder land in "Date".
    {
        Config qcfg( "qpe" );
        qcfg.setGroup( "Volume" );
        qcfg.writeEntry( "VolumePercent", 0x3c );
        qcfg.setGroup( "Time" );
        qcfg.writeEntry( "AMPM", 0 );
        qcfg.writeEntry( "MONDAY", 1 );
        qcfg.setGroup( "Date" );
        qcfg.writeEntry( "Separator", "/" );
        qcfg.writeEntry( "ShortOrder", 0x111 );
        qcfg.writeEntry( "LongOrder", 0x111 );
        qcfg.writeEntry( "ClockApplet", 0 );
        qcfg.write();
    }
    {
        Config lcfg( "locale" );
        lcfg.setGroup( "Location" );
        lcfg.writeEntry( "Timezone", "America/New_York" );
        lcfg.write();
    }
    {
        Config tts( "tts" );
        tts.setGroup( "config" );
        tts.writeEntry( "Volume", 0x4ccc );
        tts.writeEntry( "VoiceSpeed", 5 );
        tts.writeEntry( "VoiceTone", 0 );
        tts.writeEntry( "Language", 1 );
        tts.writeEntry( "Role", 0 );
        tts.write();
    }
    {
        Config apm( "apm" );
        apm.setGroup( "Battery" );
        apm.writeEntry( "Brightness", 0x1e );
        apm.setGroup( "AC" );
        apm.writeEntry( "Brightness", 0x1e );
        apm.write();
    }

    defaultFont = font();

    // np1000 vendor (add97 RE, FirstUse::FirstUse): the CJK font hack
    // (FontManager::unicodeFont + qApp->setFont for ja/zh_CN/zh_TW/ko) is
    // REMOVED — the vendor ctor only copies the widget font into defaultFont
    // (decomp: QFont(this+0x68) -> operator= into the member at +0x100) and
    // never calls setFont or FontManager. Same decision as reloadLanguages (AAA).
}

FirstUse::~FirstUse()
{
    delete appLauncher;
    delete docList;
    // np1000 vendor: no delete taskBar (the vendor never creates it).
    ServerApplication::allowRestart = TRUE;
}

void FirstUse::calcMaxWindowRect()
{
#ifdef Q_WS_QWS
    QRect wr;
    int displayWidth  = qApp->desktop()->width();
    // np1000 vendor (add86 RE, @0x4586ac, 0x100 vs the tree's 0x180):
    // the inputMethods->inputRect()/isValid() branch is REMOVED — the
    // else-form is unconditional, and controlHeight is reset to 0
    // first (sw zero,212(s1) @0x4586fc, RELOADED @0x458718 after the
    // second desktop() call — a vendor bug/quirk, reproduced exactly;
    // gcc must reload the member across the desktop() call).
    controlHeight = 0;
    wr.setCoords( 0, 0, displayWidth-1,
		qApp->desktop()->height() - controlHeight - 1);

#if QT_VERSION < 0x030000
    QWSServer::setMaxWindowRect( qt_screen->mapToDevice(wr,
		QSize(qt_screen->width(),qt_screen->height()))
			       );
#else
    QWSServer::setMaxWindowRect( wr );
#endif
#endif
}

/* cancel current dialog, and bring up next */
void FirstUse::nextDialog()
{
    int prevApp = currApp;
    do {
	currApp++;
    odebug << "currApp = " << currApp << "" << oendl;
	if ( settingsTable[currApp].app == 0 ) {
	    if ( prevApp >= 0 && appLauncher->isRunning(settingsTable[prevApp].app) ) {
		// The last application is still running.
		// Tell it to stop, and when its done we'll come back
		// to nextDialog and exit.
        odebug << "Waiting for " << settingsTable[prevApp].app << " to exit" << oendl;
		QCopEnvelope e(QCString("QPE/Application/") + settingsTable[prevApp].app,
			settingsTable[prevApp].stop );
		currApp = prevApp;
	    } else {
        odebug << "Done!" << oendl;
		Config config( "qpe" );
		config.setGroup( "Startup" );
		config.writeEntry( "FirstUse", FALSE );
		// np1000 vendor (add102 RE, nextDialog @0x45b2a8): the Config is
		// flushed with write() right after the FirstUse=0 entry (the vendor's
		// write(QString const& = null) call); the tree's Config dtor alone
		// did not persist it in time for the reboot path.
		config.write();
		QPixmap pix = Resource::loadPixmap("bigwait");
		QLabel *lblWait = new QLabel(0, "wait hack!", // No tr
			QWidget::WStyle_Customize | QWidget::WDestructiveClose |
			QWidget::WStyle_NoBorder | QWidget::WStyle_Tool |
			QWidget::WStyle_StaysOnTop);
		lblWait->setPixmap( pix );
		lblWait->setAlignment( QWidget::AlignCenter );
		lblWait->setGeometry( qApp->desktop()->geometry() );
		lblWait->show();
		qApp->processEvents();
		QTimer::singleShot( 1000, lblWait, SLOT(close()) );
		repaint();
		close();
		ServerApplication::allowRestart = TRUE;
	    }
	    return;
	}
    } while ( !settingsTable[currApp].enabled );

    if ( prevApp >= 0 && appLauncher->isRunning(settingsTable[prevApp].app) ) {
    odebug << "Shutdown: " << settingsTable[prevApp].app << "" << oendl;
	QCopEnvelope e(QCString("QPE/Application/") + settingsTable[prevApp].app,
			settingsTable[prevApp].stop );
	waitForExit = prevApp;
    } else {
    odebug << "Startup: " << settingsTable[currApp].app << "" << oendl;
	QCopEnvelope e(QCString("QPE/Application/") + settingsTable[currApp].app,
		settingsTable[currApp].start );
	waitingForLaunch = TRUE;
    }

    updateButtons();
}

/* accept current dialog and bring up previous */
void FirstUse::previousDialog()
{
    int prevApp = currApp;
    do {
	currApp--;
	if ( currApp < 0 ) {
	    currApp = prevApp;
	    return;
	}
    } while ( !settingsTable[currApp].enabled );

    if ( prevApp >= 0 ) {
    odebug << "Shutdown: " << settingsTable[prevApp].app << "" << oendl;
	QCopEnvelope e(QCString("QPE/Application/") + settingsTable[prevApp].app,
			settingsTable[prevApp].stop );
/*
	if (settingsTable[prevApp].app == QString("systemtime"))
	    QCopEnvelope e("QPE/Application/citytime", "close()");
*/
	waitForExit = prevApp;
    } else {
    odebug << "Startup: " << settingsTable[currApp].app << "" << oendl;
	QCopEnvelope e(QCString("QPE/Application/") + settingsTable[currApp].app,
		settingsTable[currApp].start );
	waitingForLaunch = TRUE;
    }

    updateButtons();
}

void FirstUse::message(const QCString &msg, const QByteArray &data)
{
    QDataStream stream( data, IO_ReadOnly );
    if ( msg == "timeChange(QString)" ) {
	QString t;
	stream >> t;
	if ( t.isNull() )
	    unsetenv("TZ");
	else
	    setenv( "TZ", t.latin1(), 1 );
    }
}

void FirstUse::terminated( int, const QString &app )
{
    odebug << "--- terminated: " << app << "" << oendl;
    if ( waitForExit != -1 && settingsTable[waitForExit].app == app ) {
    odebug << "Startup: " << settingsTable[currApp].app << "" << oendl;
	if ( settingsTable[waitForExit].app == "language" ) { // No tr
	    Config config("locale");
	    config.setGroup( "Language");
	    QString l = config.readEntry( "Language", "en");
	    if ( l != lang ) {
		reloadLanguages();
		needRestart = TRUE;
		lang = l;
	    }
	}
	QCopEnvelope e(QCString("QPE/Application/") + settingsTable[currApp].app,
		settingsTable[currApp].start );
	waitingForLaunch = TRUE;
	updateButtons();
	repaint();
	waitForExit = -1;
    } else if ( settingsTable[currApp].app == app ) {
	nextDialog();
    } else {
	back->setEnabled(TRUE);
	next->setEnabled(TRUE);
    }
}

void FirstUse::newQcopChannel(const QString& channelName)
{
    odebug << "channel " << channelName.data() << " added" << oendl;
    QString prefix("QPE/Application/");
    if (channelName.startsWith(prefix)) {
	QString appName = channelName.mid(prefix.length());
	if ( currApp >= 0 && appName == settingsTable[currApp].app ) {
        odebug << "Application: " << settingsTable[currApp].app << " started" << oendl;
	    waitingForLaunch = FALSE;
	    updateButtons();
	    repaint();
	} else if (appName != "quicklauncher") {
	    back->setEnabled(FALSE);
	    next->setEnabled(FALSE);
	}
    }
}

void FirstUse::reloadLanguages()
{
    // read language from config file.  Waiting on QCop takes too long.
    Config config("locale");
    config.setGroup( "Language");
    QString l = config.readEntry( "Language", "en");
    QString cl = getenv("LANG");
    owarn << "language message - " + l << oendl;
    // setting anyway...
    if (l.isNull() )
	unsetenv( "LANG" );
    else {
    owarn << "and its not null" << oendl;
	setenv( "LANG", l.latin1(), 1 );
    }
#ifndef QT_NO_TRANSLATION
    // clear old translators
#ifndef _MSC_VER
  //### revise to allow removal of translators under MSVC
  if(qApp->translators) {
        qApp->translators->setAutoDelete(TRUE);
        delete (qApp->translators);
        qApp->translators = 0;
    }
#endif

    // load translation tables
    transApp = new QTranslator(qApp);
    QString tfn = QPEApplication::qpeDir() + "i18n/"+l+"/qpe.qm";
    owarn << "loading " + tfn << oendl;
    if ( transApp->load(tfn) ) {
    owarn << "installing translator" << oendl;
	qApp->installTranslator( transApp );
    } else  {
	delete transApp;
	transApp = 0;
    }

    transLib = new QTranslator(qApp);
    tfn = QPEApplication::qpeDir() + "i18n/"+l+"/libqpe.qm";
    owarn << "loading " + tfn << oendl;
    if ( transLib->load(tfn) ) {
    owarn << "installing translator library" << oendl;
	qApp->installTranslator( transLib );
    } else  {
	delete transLib;
	transLib = 0;
    }
    loadPixmaps();
    // np1000 vendor (add94 RE, reloadLanguages @0x45c738, 0xee4 vs the
    // tree's 0xfd0): the "language/font hack" is REMOVED — the vendor's
    // reloadLanguages has NO FontManager::unicodeFont / qApp->setFont
    // calls and NO ja/zh_CN/zh_TW/ko comparisons (the call diff shows the
    // tree's two setFont blocks — the CJK-branch unicodeFont+setFont and
    // the else-branch defaultFont setFont — as tree-only; the vendor has
    // NEITHER). loadPixmaps() above stays (both have it). The remaining
    // #endif closes the #ifndef QT_NO_TRANSLATION at the top of this
    // block. (add93 had mislabeled reloadLanguages as part of the
    // deferred FirstUse cluster — it is INDEPENDENT: no InputMethods, no
    // date/time/bluestorm refs; the strings "language message"/"installing
    // translator" are in BOTH binaries, so it is not an owarn removal.)
#endif
}

void FirstUse::paintEvent( QPaintEvent * )
{
    QPainter p( this );

    p.drawPixmap(0,0, splash);

    QFont f = p.font();
    f.setPointSize(15);
    f.setItalic(FALSE);
    f.setBold(FALSE);
    p.setFont(f);

    if ( currApp < 0 ) {
	drawText(p, tr( "Tap anywhere on the screen to continue." ));
    } else if ( settingsTable[currApp].app ) {
	if ( waitingForLaunch )
	    drawText(p, tr("Please wait, loading %1 settings.").arg(tr(settingsTable[currApp].desc)) );
    } else {
	drawText(p, tr("Please wait..."));
    }
}

void FirstUse::loadPixmaps()
{
    // np1000 vendor @0x458dbc: the calibration splash, not launcher/firstuse.
    splash.convertFromImage( Resource::loadImage("np1000/system/calibrate")
                             .smoothScale( width(), height() ) );

    setBackgroundPixmap(splash);
}

void FirstUse::drawText(QPainter &p, const QString &text)
{
    QString altered = "<CENTER>" + text + "</CENTER>";

    QSimpleRichText rt(altered, p.font());
    rt.setWidth(width() - 20);

    int h = (height() * 3) / 10; // start at 30%
    if (rt.height() < height() / 2)
	h += ((height() / 2) - rt.height()) / 2;
    rt.draw(&p, 10, h, QRegion(0,0, width()-20, height()), palette());
}

void FirstUse::updateButtons()
{
    if ( currApp >= 0 ) {
	taskBar->show();
    }

    int i = currApp-1;
    while ( i >= 0 && !settingsTable[i].enabled )
	i--;
    back->setText(tr("<< Back"));
    back->setEnabled( i >= 0 && !waitingForLaunch );

    i = currApp+1;
    while ( settingsTable[i].app && !settingsTable[i].enabled )
	i++;
    if ( !settingsTable[i].app )
	next->setText(tr("Finish"));
    else
	next->setText(tr("Next >>"));

    next->setEnabled( !waitingForLaunch );
}

void FirstUse::keyPressEvent( QKeyEvent *e )
{
    // Allow cancelling at first dialog, in case display is broken.
    if ( e->key() == Key_Escape && currApp < 0 )
	QDialog::keyPressEvent(e);
}

void FirstUse::mouseReleaseEvent( QMouseEvent * )
{
    if ( currApp < 0 ) {
	if ( m_calHandler && needCalibrate ) {
	    releaseMouse();
	    Calibrate *cal = new Calibrate;
	    cal->exec();
	    delete cal;
	}
	nextDialog();
    }
}
