/**********************************************************************
** Copyright (C) 2000-2002 Trolltech AS.  All rights reserved.
** Copyright (C) 2003-2005 The Opie Team <opie-devel@handhelds.org>
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**********************************************************************/

#ifndef QTOPIA_INTERNAL_FILEOPERATIONS
#define QTOPIA_INTERNAL_FILEOPERATIONS
#endif
#ifdef QT_QWS_LOGIN
#include "../login/qdmdialogimpl.h"
#endif
#include "calibrate.h"
#include "server.h"
#include "serverapp.h"
#include "stabmon.h"
#include "firstuse.h"
// np1000 vendor (add60): the boot splash — SplashScreen/DirectMovie are
// header-only (the vendor defined both classes inline in a header: every
// method is W in the vendor dynsym, no ctor symbols, `splash`/`killed`
// are COMMON/B).
#include "splashscreen.h"

/* OPIE */
#include <opie2/odebug.h>
#include <opie2/odevice.h>
#include <opie2/oglobal.h>
#include <qtopia/network.h>
#include <qtopia/alarmserver.h>
using namespace Opie::Core;

/* QT */
#include <qdir.h>
#include <qmessagebox.h>
#ifdef QWS
#include <qwindowsystem_qws.h>
#include <qtopia/qcopenvelope_qws.h>
#endif
#ifdef Q_WS_QWS
#include <qkeyboard_qws.h>
#endif

/* STD */
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
// np1000 vendor (add56): Global::OpenLEDLight_Cycle in main()
#include <qtopia/global.h>

// np1000 vendor (add56): the build banner + NOAH logo — the vendor's
// displayLogo (_Z11displayLogoi, T @0x454230) is the FIRST function of
// main.o; main calls it with 31 = the ANSI red color code. The date
// strings are the vendor's build timestamp — verbatim; the art literal
// is .rodata-exact (552 bytes: ESC[<color>;1m, the art, ESC[0m).
void displayLogo( int color )
{
    qDebug( "Program Builded Time: %s %s\n", "Jan 24 2009", "22:39:18" );
    qDebug( "\x1b[%d;1m\n\t           _             _           _      _           _            _     \n\t          ' )    )     /' `\\     _--~/'   /' `\\       /' `\\        /' `\\   \n\t          //   /'    /'     )   ~  /'   /'     `    /'     )     /'     )  \n\t        /'/  /'    /' (___,/'    /'    (____      /'      /'   /'      /'  \n\t      /' / /'    /'            /'           )   /'      /'   /'      /'    \n\t    /'  //'    /'            /'           /'  /'      /'   /'      /'      \n\t(,/'    (_,(,/'            /'    (_____,/'   (_____,/'    (_____,/'        \n\x1b[0m\n", color );
    qDebug( "\x1b[0m" );
}

void create_pidfile();
void remove_pidfile();

static void cleanup()
{
    QDir dir( "/tmp", "qcop-msg-*" );

    QStringList stale = dir.entryList();
    QStringList::Iterator it;
    for ( it = stale.begin(); it != stale.end(); ++it ) {
    dir.remove( *it );
    }
}

void initEnvironment()
{
    Config config("locale");
    config.setGroup( "Location" );
    QString tz = config.readEntry( "Timezone", getenv("TZ") ).stripWhiteSpace();

    // timezone
    if (tz.isNull() || tz.isEmpty()) tz = "America/New_York";
    setenv( "TZ", tz, 1 );
    config.writeEntry( "Timezone", tz);

    // language
    config.setGroup( "Language" );
    QString lang = config.readEntry( "Language", getenv("LANG") ).stripWhiteSpace();
    // np1000 vendor (add65 RE): the default is "zh_CN" — upstream's
    // "en_US" is GONE (vendor .rodata: 0× 'en_US', 1× 'zh_CN' shared with
    // the QPELanguage default below).
    if( lang.isNull() || lang.isEmpty()) lang = "zh_CN";
    setenv( "LANG", lang, 1 );
    config.writeEntry("Language", lang);

    // np1000 vendor (add65 RE): the QPELANG block — same readEntry/strip/
    // default/setenv/writeEntry pattern, SAME "Language" group (no
    // setGroup in between; vendor codegen reuses the group), same zh_CN
    // default (shared string).
    QString ql = config.readEntry( "QPELanguage", getenv("QPELANG") ).stripWhiteSpace();
    if (ql.isNull() || ql.isEmpty()) ql = "zh_CN";
    setenv( "QPELANG", ql, 1 );
    config.writeEntry("QPELanguage", ql);

    config.write();

    // rotation
    int t = ODevice::inst()->rotation();
    odebug << "ODevice reports transformation to be " << t << oendl;
    
    // np1000 vendor (initEnvironment 0x454d50): the test is env.isEmpty() --
    // `lw v1,12(d)` is QStringData::len (+12), not the data pointer.
    // Corrected 2026-12-18: the add104 note read [3]==0 as a NULL getenv()
    // test, so a QWS_DISPLAY set to "" was kept; the vendor overrides it.
    QString env = getenv("QWS_DISPLAY");
    if ( env.isEmpty() )
    {
            int rot = ODevice::inst()->rotation() * 90;
            QString qws_display = QString("Transformed:Rot%1:0").arg(rot);
            odebug << "setting QWS_DISPLAY to '" << qws_display << "'" << oendl;
            setenv("QWS_DISPLAY", (const char*) qws_display, 1);
    }
    else
        odebug << "QWS_DISPLAY already set as '" << env << "' - overriding ODevice transformation" << oendl;

    // np1000 vendor (add65 RE): the Appearance/DesktopTheme block — the
    // vendor picks the /Settings/np1000 picture symlink from the qpe
    // config's Appearance group (decompiled @0x454484; the vendor's
    // initEnvironment is 6088B vs the tree's 2484B upstream body).
    // DesktopTheme: 1100/1200 = blackstorm (np1100.bak link); EVERYTHING
    // ELSE — the -100 readNumEntry default AND unexpected values (the
    // vendor's `!= 1200` check jumps INTO the 1000 block) — = bluestorm
    // (np1000.bak link). Each path: writeEntry(s) + write + system("sync")
    // + system(cmd.ascii()) with
    //   'rm -f /Settings/np1000;ln -s %0/pics/npXXXX.bak /Settings/np1000;sync;'
    //   .arg(QPEApplication::qpeDir()).
    // The 1100 path reads DesktopSubTheme and DISCARDS it (vendor quirk);
    // the 1200 path writes it to 0. Theme strings go through the
    // writeEntry(const QString&, const char*) overload (raw .rodata
    // literals in the vendor call), DesktopTheme/DesktopSubTheme through
    // the int overload.
    // (2026-12-21) cfg2 lives to the end: the vendor calls
    // defaultRotation() before ~Config (no inner block).
    Config cfg2("qpe");
    cfg2.setGroup( "Appearance" );
    int theme = cfg2.readNumEntry( "DesktopTheme", -100 );
    // vendor 0x454edc: the vendor tests -100 (unset) first, then 1100,
    // 1200; unset is mapped to 1000 and jump-threaded straight into the 1000
    // block. Each branch has its own cmd: 1100/1200 default-construct it
    // just before assigning it, the 1000 branch initialises it directly.
    // (2026-12-18, shape matched 2026-12-21.)
    if ( theme == -100 )
        theme = 1000;
    if ( theme == 1100 ) {
        cfg2.writeEntry( "DesktopTheme", 1100 );
        cfg2.writeEntry( "Theme", "blackstorm" );
        cfg2.write();
        system( "sync" );
        cfg2.readNumEntry( "DesktopSubTheme", 0 );  // read & DISCARD -- vendor quirk
        QString cmd;     // vendor: constructed here, then assigned
        cmd = QString( "rm -f /Settings/np1000;ln -s %0/pics/np1100.bak /Settings/np1000;sync;" ).arg( QPEApplication::qpeDir() );
        system( cmd.ascii() );
    } else if ( theme == 1200 ) {
        cfg2.writeEntry( "DesktopTheme", 1200 );
        cfg2.writeEntry( "DesktopSubTheme", 0 );
        cfg2.writeEntry( "Theme", "blackstorm" );
        cfg2.write();
        system( "sync" );
        QString cmd;     // vendor: constructed here, then assigned
        cmd = QString( "rm -f /Settings/np1000;ln -s %0/pics/np1100.bak /Settings/np1000;sync;" ).arg( QPEApplication::qpeDir() );
        system( cmd.ascii() );
    } else {
        cfg2.writeEntry( "DesktopTheme", 1000 );
        cfg2.writeEntry( "Theme", "bluestorm" );
        cfg2.write();
        system( "sync" );
        QString cmd = QString( "rm -f /Settings/np1000;ln -s %0/pics/np1000.bak /Settings/np1000;sync;" ).arg( QPEApplication::qpeDir() );
        system( cmd.ascii() );
    }

    QPEApplication::defaultRotation(); /* to ensure deforient matches reality */   
}

// np1000 vendor (add57 RE, vendor T _Z25np1000_init_mount_usb_mmcv @0x455c4c):
// the USB/MMC mount-command builder — called UNCONDITIONALLY from
// initApplication right before create_pidfile() (vendor codegen
// @0x457080). Decoded shape:
//   - SIGCHLD (IRIX 18) ignored for the duration of the system() call,
//     the old handler restored after.
//   - /proc/jz/udc read with fscanf("%s") and DISCARDED (vendor quirk;
//     the 36-byte buffer is the vendor's unbounded-%s overflow risk).
//   - base command: "  rmmod   g_file_storage;   rmmod   jz4740_udc; "
//   - /proc/jz/mmc strstr "INSERT" -> mmcInserted.
//   - /proc/jz/mmcwp: "RW"/"RO" -> a ' ro=0 '/' ro=1 ' string is
//     computed and DISCARDED (vendor dead code — reproduced).
//   - disk = Global::Np1000_mmc_fat_check() — ASSIGNED OVER a dead
//     "/dev/mmcblk0p1" initialization (vendor quirk: ctor then
//     QString::operator=(QString const&) — [0x4d2ae8]).
//   - if (disk != "" && mmcInserted): the mmc mount chain (operator+
//     compiles to the vendor's fromLatin1 + in-place += + copy shape)
//     plus the single-space UsrDisk tail; else the two-space UsrDisk
//     tail. Every command string is byte-exact from .rodata (the two
//     UsrDisk variants differ ONLY in the trailing space count!).
//   - system(cmd.latin1()) + fflush(stdout).
void np1000_init_mount_usb_mmc()
{
    void (*oldChld)(int) = ::signal( SIGCHLD, SIG_IGN );

    char buf[36];
    FILE* f = ::fopen( "/proc/jz/udc", "r" );
    if ( f ) {
        ::fscanf( f, "%s", buf );
        ::fclose( f );
    }

    QString cmd = "  rmmod   g_file_storage;   rmmod   jz4740_udc; ";

    bool mmcInserted = FALSE;
    f = ::fopen( "/proc/jz/mmc", "r" );
    if ( f ) {
        ::fscanf( f, "%s", buf );
        ::fclose( f );
        if ( ::strstr( buf, "INSERT" ) )   // vendor: a branch (li 1), 2026-12-21
            mmcInserted = TRUE;
    }

    QString wp = " ro=0 ";
    f = ::fopen( "/proc/jz/mmcwp", "r" );
    if ( f ) {
        ::fscanf( f, "%s", buf );
        ::fclose( f );
        if ( ::strstr( buf, "RW" ) == 0 ) {
            if ( ::strstr( buf, "RO" ) != 0 )
                wp = " ro=1 ";
        }
        else
            wp = " ro=0 ";
    }
    // (wp is never used — the vendor computes and discards it)

    QString disk = "/dev/mmcblk0p1";
    disk = Global::Np1000_mmc_fat_check();

    // np1000 vendor (add103 RE, np1000_init_mount_usb_mmc @0x455c4c): the test is
    // the negated operator== (operator== on the empty literal), not operator!=.
    if ( !( disk == "" ) && mmcInserted ) {
        // Vendor order (decomp lines 79-86): head = fromLatin1(...); head += disk;
        // part = head (copy); part += fromLatin1(tail); cmd += part.
        // (2026-12-21) head/part die before the UsrDisk append (vendor
        // @0x456180..0x456228), hence the inner block. Left: stack-slot
        // assignment of the QString locals (36 diff lines, same frame).
        {
            QString head = QString::fromLatin1( " umount -f /mnt/mmc ; mount -t vfat -o codepage=936,iocharset=cp936  ", -1 );
            head += disk;
            QString part = head;
            part += QString::fromLatin1( "  /mnt/mmc; ", -1 );
            cmd += part;
        }
        cmd += " umount -f /mnt/UsrDisk ; mount -t vfat -o codepage=936,iocharset=cp936 /dev/ssfdc1 /mnt/UsrDisk ";
    }
    else {
        cmd += " umount -f /mnt/UsrDisk ; mount -t vfat -o codepage=936,iocharset=cp936 /dev/ssfdc1 /mnt/UsrDisk  ";
    }

    ::system( cmd.latin1() );
    ::fflush( stdout );

    ::signal( SIGCHLD, oldChld );
}

static void initKeyboard()
{
    Config config("qpe");

    config.setGroup( "Keyboard" );

    int ard = config.readNumEntry( "RepeatDelay" );
    int arp = config.readNumEntry( "RepeatPeriod" );
    if ( ard > 0 && arp > 0 )
    qwsSetKeyboardAutoRepeat( ard, arp );

    QString layout = config.readEntry( "Layout", "us101" );
    Server::setKeyboardLayout( layout );
}

static bool firstUse()
{
    bool needFirstUse = FALSE;
    if ( QWSServer::mouseHandler() &&
         QWSServer::mouseHandler() ->inherits("QCalibratedMouseHandler") ) {
        // np1000 vendor (audit 2026-12-15, initApplication @0x45632c): the calibration
        // check uses the ProgFS Settings path, not /etc/pointercal.
        if ( !QFile::exists( "/mnt/ProgFS/QtPalmtop/Settings/pointercal" ) )
            needFirstUse = TRUE;
    }

    {
    Config config( "qpe" );
    config.setGroup( "Startup" );
    needFirstUse |= config.readBoolEntry( "FirstUse", TRUE );
    }

    if ( !needFirstUse )
    return FALSE;

    FirstUse *fu = new FirstUse();
    fu->exec();
    bool rs = fu->restartNeeded();
    delete fu;
    return rs;
}

int initApplication( int argc, char ** argv )
{
    cleanup();
    initEnvironment();

#ifdef QWS
    QWSServer::setDesktopBackground( QImage() );
#endif
    ServerApplication a( argc, argv, QApplication::GuiServer );
    initKeyboard();

    if ( firstUse() )
    {
        a.restart();
        return 0;
    }

    // np1000 vendor (add60 RE): the boot-splash pair, vendor codegen
    // @0x456d7c-0x456e50: Np1000_restartScreenSaver() (no-arg import,
    // slot 0x4d2614), then `splash = new SplashScreen` (operator_new
    // 240 + inlined ctor), then splash() handed qpeDir()+boot.png —
    // which splash() IGNORES (vendor quirk: the parameter is never read;
    // the forked child rebuilds both paths itself). The parent returns
    // from splash() immediately after fork(); the child animates.
    Global::Np1000_restartScreenSaver();
    splash = new SplashScreen;
    splash->splash( QPEApplication::qpeDir() + "/pics/np1000/system/boot.png" );

    {
        QCopEnvelope e("QPE/System", "setBacklight(int)" );
        e << -3; // Forced on
    }

    AlarmServer::initialize();
    Server *s = new Server();
    new SysFileMonitor(s);
#ifdef QWS
    Network::createServer(s);
#endif
    // np1000 vendor (add60 RE): the Server is NOT shown here (upstream's
    // s->show() is GONE in the vendor) — the pointer goes into the splash
    // widget slot (@0x45706c: splash->0xE4 = s, in the CloseLEDLight
    // delay slot) and SplashScreen::timerEvent shows+lowers it once the
    // 3s animation timer fires. Then the LED goes dark (vendor calls
    // Global::CloseLEDLight() @0x457068, slot 0x4d263c).
    splash->m_widget = s;
    Global::CloseLEDLight();

#if 0   
    if ( QDate::currentDate().year() < 2005 )
    {
        if ( QMessageBox::information ( 0, ServerApplication::tr( "Information" ),
             ServerApplication::tr( "<p>The system date doesn't seem to be valid.\n(%1)</p><p>Do you want to correct the clock ?</p>" )
                               .arg( TimeString::dateString( QDate::currentDate())), QMessageBox::Yes, QMessageBox::No ) == QMessageBox::Yes )
            {
                QCopEnvelope e ( "QPE/Application/systemtime", "setDocument(QString)" );
                e << QString ( );
            }
    }
#endif

    // np1000 vendor (add57): the mount-command builder runs
    // unconditionally here (vendor codegen @0x457080, right before
    // create_pidfile).
    np1000_init_mount_usb_mmc();

    create_pidfile();
    odebug << "--> mainloop in" << oendl;
    int rv = a.exec();
    odebug << "<-- mainloop out" << oendl;
    remove_pidfile();          
    odebug << "removing server object..." << oendl;
    delete s;

    odebug << "returning from qpe/initapplication..." << oendl;
    return rv;
}

static const char *pidfile_path = "/var/run/opie.pid";

void create_pidfile()
{
    FILE *f;

    if (( f = ::fopen( pidfile_path, "w" ))) {
        ::fprintf( f, "%d", getpid ( ));
        ::fclose( f );
    }
    else
    {
        odebug << "couldn't create pidfile: " << strerror( errno ) << oendl;
    }
}

void remove_pidfile()
{
    ::unlink( pidfile_path );
}

void handle_sigterm( int sig )
{
    qDebug( "D'oh! QPE Server process got SIGNAL %d. Trying to exit gracefully...", sig );
    ::signal( SIGCHLD, SIG_IGN );
    ::signal( SIGSEGV, SIG_IGN );
    ::signal( SIGBUS, SIG_IGN );
    ::signal( SIGILL, SIG_IGN );
    ::signal( SIGTERM, SIG_IGN );
    ::signal ( SIGINT, SIG_IGN );
    if ( qApp ) qApp->quit();
}

int main( int argc, char ** argv )
{
    // np1000 vendor (add56): the vendor's main opens the LED and draws
    // the build banner/logo BEFORE the signal setup (codegen @0x4573b4:
    // OpenLEDLight_Cycle(1) then displayLogo(31)). The signal set is
    // upstream's — NOTE this toolchain's asm-mips/signal.h uses the IRIX
    // numbering (SIGCHLD=18, SIGBUS=10, SIGUSR1=16, SIGCONT=25), so the
    // vendor's li a0,18 / li a0,10 ARE SIGCHLD / SIGBUS. (add90
    // CORRECTION: add56 here claimed the vendor registers NO SIGINT
    // handler and that a `li a0,2` was a dead leftover — WRONG. The
    // li a0,2 is signal call #6's delay-slot argument; the vendor
    // DOES register SIGINT(2) -> handle_sigterm. See the SIGINT line
    // below.)
    Global::OpenLEDLight_Cycle( 1 );
    displayLogo( 31 );

    ::signal( SIGCHLD, SIG_IGN );
    ::signal( SIGSEGV, handle_sigterm );
    ::signal( SIGBUS, handle_sigterm );
    ::signal( SIGILL, handle_sigterm );
    ::signal( SIGTERM, handle_sigterm );
    // np1000 vendor (add90 RE, CORRECTION to add56): the vendor's main
    // registers a SIXTH handler — SIGINT(2) -> handle_sigterm. add56 read
    // the `li a0,2` as a dead leftover, but it is signal call #6's
    // DELAY-SLOT argument: the vendor @0x457468 is `jalr signal` with
    // a1=handle_sigterm (lw @0x457464) and a0=2 in the delay slot
    // (@0x45746c); the Ghidra decomp shows it explicitly as
    // signal(2, handle_sigterm). asm-mips/signal.h: SIGINT=2 (and
    // SIGILL=4/SIGBUS=10/SIGSEGV=11/SIGTERM=15/SIGCHLD=18 match the
    // vendor's li a0 immediates 4/10/11/15/18). The vendor order is
    // SIGCHLD, SIGSEGV, SIGBUS, SIGILL, SIGTERM, SIGINT.
    ::signal( SIGINT, handle_sigterm );
    ::setsid();
    ::setpgid( 0, 0 );

    ::atexit( remove_pidfile );

    int retVal = initApplication( argc, argv );

    // Have we been asked to restart?
    if ( ServerApplication::doRestart )
    {
        for ( int fd = 3; fd < 100; fd++ ) close( fd );
        execl( (QPEApplication::qpeDir()+"bin/qpe").latin1(), "qpe", 0 );
    }

    // np1000 vendor (add90 RE, main @0x457390, 0x334 vs the tree's 0x304):
    // the vendor's main calls Global::CloseLEDLight() right before
    // `return retVal;` (jalr @0x457684; move v0,s2; epilogue) — main opened
    // the LED with OpenLEDLight_Cycle(1) at the top but the tree NEVER
    // closed it (the LED would stay lit after qpe exits). CloseLEDLight()
    // is reached on the non-restart path (the execl above does not return
    // on success). Global::CloseLEDLight() is static void (global.h:83).
    Global::CloseLEDLight();

    return retVal;
}
