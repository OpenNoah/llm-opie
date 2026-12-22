/**********************************************************************
 ** Launcher — np1000 tab-less core. RECONSTRUCTED from the vendor qpe
 ** binary (np1501 RE, 06-opie.md rounds 27y-27z). See launcher.h for the
 ** class overview. This file reproduces the vendor Launcher: the dlopen'd
 ** NMDesktopBase desktop plugin as the central widget, BatteryMeter +
 ** RunningAppBar, and the np1000 status-icon / wifi / usb / alarm-card /
 ** clock / QCop machinery. The upstream tabbed launcher (LauncherTabWidget /
 ** LauncherView) is gone; the ServerInterface tab/document methods are stubs.
 **
 ** GBK string literals are the vendor's exact bytes (hex-escaped) — the
 ** vendor source was GBK-encoded and the np1000 dialogs/messages run through
 ** QTextCodec::codecForName("GBK").
 **********************************************************************/

#include "launcher.h"
#include "serverinterface.h"
#include "batterymeter.h"
#include "runningappbar.h"
#include "chargewidget.h"    // np1000: ChargeWidget::instance() in the ctor
#include "nm/nmdesktopbase.h"
#include "nm/nmturnondisplay.h"
#include "nm/nmmessagedialog.h"

/* OPIE */
#include <opie2/odebug.h>
#include <qtopia/global.h>
#include <qtopia/qcopenvelope_qws.h>
#include <qtopia/applnk.h>
#include <qtopia/config.h>
#include <qtopia/qpeapplication.h>
#ifdef Q_WS_QWS
#include <qtopia/private/categories.h>
#define QTOPIA_INTERNAL_FSLP
#include <qtopia/lnkproperties.h>
#endif

/* QT */
#include <qapplication.h>
#include <qevent.h>
#include <qtimer.h>
#include <qdatastream.h>
#include <qtextcodec.h>
#include <qmessagebox.h>
#include <qstring.h>
#include <qpicture.h>

/* STD */
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <dlfcn.h>
#include <unistd.h>

//---------------------------------------------------------------------------
// np1000 file-scope state (vendor qpe .bss globals g+0x38d0/0x38d4/0x38d8).
static bool  g_sdPresent   = false;  // g+0x38d4 — last SD-card inserted state
static void *g_desktopLib  = 0;      // g+0x38d8 — dlopen'd libnmdesktop handle
static void *g_imeLib      = 0;      // g+0x38d0 — dlopen'd IME module handle

// GBK -> Unicode (vendor helper @0x444254: QTextCodec::codecForName("GBK")->toUnicode).
static QString gbkMessage( const char *s )
{
    // vendor form (@0x444254 launcher, @0x4649fc serverapp, disassembly
    // 2026-12-21): the result is first built with QString(const char*) in
    // the return slot, then assigned the decoded string. Same result as
    // returning toUnicode() directly.
    QString str = s;
    str = QTextCodec::codecForName( "GBK" )->toUnicode( s );
    return str;
}

// np1000 vendor (add69 RE — supersedes the add5x-era generic looping
// runWifiCmd normalization): the vendor has NO generic command helper.
// The only popen helper is SPECIALIZED @0x44433C (name unrecoverable,
// vendor stripped): fixed get_status script, ONE fgets (first line only,
// no loop), strip-then-toInt on the DECODED copy, and an UNCONDITIONAL
// pclose — on the popen-failure path it calls pclose(NULL) (vendor bug,
// reproduced: the failure path then dies in libc, or falls through to
// the callers' icon(6,0)/start_service logic). The two function-scope
// null QStrings (s,t) explain the entry shared-null refcount pairs +
// exit cleanup in the vendor codegen. Callers (verified via the PIC
// static-call idiom scan): Launcher::procTaskChanged + Launcher::
// resetWifiStatus — both rewritten to the vendor shape below.
static int getWifiStatus()
{
    // vendor (2026-12-21, disassembly @0x44433c): two QStrings are
    // constructed and destroyed but never used; the decode/strip/toInt runs
    // on temporaries (no QString::operator=).
    QString s, t;
    int result = 0;
    printf( "#%s#\n", "/sbin/noah_net_power_manager.sh get_status" );
    FILE *f = popen( "/sbin/noah_net_power_manager.sh get_status", "r" );
    if ( !f ) {
        qDebug( "Could not execute :%s\n", "/sbin/noah_net_power_manager.sh get_status" );
    } else {
        char buf[128];
        if ( fgets( buf, sizeof(buf), f ) ) {
            printf( "#result:%s#\n", buf );
            result = QTextCodec::codecForName( "gbk" )->toUnicode( buf )
                         .stripWhiteSpace().toInt();
        }
    }
    pclose( f );   // vendor bug: NULL on the failure path — reproduced
    return result;
}

// vendor gate3698 @0x443698: is the g_file_storage (USB mass-storage) kernel
// module loaded? (gates the SD/card NMMessageDialog popups.)
static bool gFileStorageLoaded()
{
    // vendor shape (2026-12-21, disassembly): the line buffer is zeroed
    // first (memset 250, before fopen), and each outcome closes the file
    // and returns on its own path. Same result as a single fclose.
    char buf[250] = { 0 };
    FILE *f = fopen( "/proc/modules", "r" );
    if ( !f )
        return false;
    while ( fgets( buf, 250, f ) ) {
        if ( strstr( buf, "g_file_storage" ) ) {
            fclose( f );
            return true;
        }
    }
    fclose( f );
    return false;
}

//---------------------------------------------------------------------------
Launcher::Launcher()
    : QMainWindow( 0, "PDA User Interface", QWidget::WStyle_Customize | QWidget::WGroupLeader ),
      m_desktop( 0 ), m_taskDict( 17 )
{
    // np1000 vendor ctor (0x445d38, 2026-12-18): only m_desktop is zeroed (a
    // mem-initializer: the store precedes the QGDict ctor). m_batteryMeter,
    // m_runningAppBar and m_wifiTimer stay uninitialised until createGUI()
    // sets them (vendor quirk, reproduced).
    // m_taskDict initialized in the init list: QDict(17) -> base
    // QGDict(17, StringKey, caseSensitive=TRUE, copyKeys=FALSE) — the
    // vendor ctor's C2 call args are exactly (17, 0, 1, 0) (np1501 add45).
    Config cfg( "Launcher" );
    cfg.setGroup( "DocTab" );
    m_docTabEnabled = cfg.readBoolEntry( "Enable", true );
    // np1000 vendor (0x445ed8): create the ChargeWidget singleton at
    // startup — after the readBoolEntry sequence, before ~Config (the
    // vendor calls it unconditionally; on np1500 the widget stays hidden
    // and inert — nothing shows it, so no activate/timeout ever fires).
    ChargeWidget::instance();
}

Launcher::~Launcher()
{
    // vendor ~Launcher (0x443904): trivial — the QGDict member + bases
    // self-destruct; m_desktop is a child (cleaned by ~QMainWindow) and/or
    // destroyGUI() (called by the Server on shutdown).
}

//---------------------------------------------------------------------------
// ServerInterface — GUI lifecycle
//---------------------------------------------------------------------------
void Launcher::createGUI()
{
    setCaption( tr( "Launcher" ) );

    // The np1000 desktop is an EXTERNAL plugin (libnmdesktopbase, dlopen'd via
    // createNMDesktop). Retry until it loads (vendor 0x448078 while-loop;
    // if/else with the loop condition re-tested, no break -- 2026-12-18).
    while ( !m_desktop ) {
        m_desktop = newDesktop( this );
        if ( m_desktop ) {
            // vendor spelling of the signatures (moc normalises them at connect time)
            connect( m_desktop, SIGNAL( clickStatusIcon(int, int) ),
                     this, SLOT( procStatusIconClicked(int, int) ) );
        } else {
            fprintf( stderr, "\xce\xde\xb7\xa8\xd4\xd8\xc8\xeb\xd7\xc0\xc3\xe6\xbf\xe2\xa3\xba\x25\x73\x0a",
                     desktopLibFile().local8Bit().data() ); // "无法载入桌面库：%s\n" (GBK)
            // vendor @0x448574: fprintf(a2 = [shd+4]) — the QCString::data()
            // chain (QGArray::data() = shd->data, qgarray.h:67). WITHOUT the
            // .data() the QCString object goes through varargs and ABORTS at
            // runtime (non-POD) — the vendor passes the char*.
            sleep( 2 );
        }
    }

    m_wifiTimer = 0;
    m_taskDict.clear();
    initStatusIcon();
    setCentralWidget( m_desktop );          // vendor vtable[100] = setCentralWidget
    qApp->installEventFilter( this );

    // four QCop channels (vendor createGUI):
    QCopChannel *sys = new QCopChannel( "QPE/System", this );
    connect( sys, SIGNAL( received(const QCString&,const QByteArray&) ),
             this, SLOT( systemMessage(const QCString&,const QByteArray&) ) );
    QTimer::singleShot( 100, this, SLOT( makeVisible() ) );

    QCopChannel *clk = new QCopChannel( "QPE/UpdateClock", this );
    connect( clk, SIGNAL( received(const QCString&,const QByteArray&) ),
             this, SLOT( clockMessage(const QCString&,const QByteArray&) ) );

    QCopChannel *alm = new QCopChannel( "QPE/AlarmClockApplet", this );
    connect( alm, SIGNAL( received(const QCString&,const QByteArray&) ),
             this, SLOT( alarmClockMessage(const QCString&,const QByteArray&) ) );

    checkAlarmClock();

    QCopChannel *card = new QCopChannel( "QPE/Card", this );
    connect( card, SIGNAL( received(const QCString&,const QByteArray&) ),
             this, SLOT( cardMessage(const QCString&,const QByteArray&) ) );

    m_batteryMeter = new BatteryMeter( this );
    connect( m_batteryMeter, SIGNAL( setBatteryIcon(int) ),
             this, SLOT( procBatteryValue(int) ) );

    m_runningAppBar = new RunningAppBar( this );
    connect( m_runningAppBar, SIGNAL( taskChanged(const AppLnk& ,int) ),
             this, SLOT( procTaskChanged(const AppLnk& ,int) ) );
}

void Launcher::destroyGUI()
{
    // vendor 0x443490: delete the desktop plugin object (via its vtable D0).
    if ( m_desktop ) {
        delete m_desktop;
        m_desktop = 0;
    }
}

// np1000 vendor (2026-12-21, disassembly): the empty stubs in upstream's
// order. aboutToAddBegin/End are out of line here (vendor GLOBAL @0x443548/
// @0x443550; their thunks are weak), followed by upstream's showLoadingDocs()
// and showDocTab(), emptied by the vendor (@0x443558/@0x443560, no callers,
// so not exported).
void Launcher::storageChanged( const QList<FileSystem> & )     { /* vendor stub */ }

//---------------------------------------------------------------------------
// np1000 IME plugin (vendor createIMEGUI 0x449908 / destroyIMEGUI stub)
//---------------------------------------------------------------------------
void Launcher::createIMEGUI()
{
    // np1000 vendor (0x449908, 2026-12-18). VENDOR BUG, reproduced: dlsym
    // runs only on the call that does the dlopen. When g_imeLib is already
    // set (a second createIMEGUI(); destroyIMEGUI() is empty and never
    // clears it), `entry` is used uninitialised -- in the vendor binary
    // `jalr t9` with t9 still holding createIMEGUI's own address, i.e.
    // unbounded recursion.
    void (*entry)( Launcher * );
    if ( !g_imeLib ) {
        g_imeLib = dlopen( imeLibFile().local8Bit(), RTLD_LAZY );
        if ( !g_imeLib
             || !( entry = (void (*)(Launcher*)) dlsym( g_imeLib, "createIME" ) ) ) {
            fprintf( stderr, "%s\n", dlerror() );
            return;
        }
    }
    entry( this );
}

//---------------------------------------------------------------------------
// ServerInterface — application/document updates (tab-less: stubs + desktop
// forwards; the real work lives in the desktop plugin + np1000 handlers).
//---------------------------------------------------------------------------
void Launcher::typeAdded( const QString& type, const QString& name,
                          const QPixmap&, const QPixmap&, const QPixmap& icon )
{
    // vendor 0x4434e8: desktop->newView(type, icon, name)  (vtable[100]).
    // np1000 vendor (add102 RE): UNGUARDED tail call on m_desktop.
    m_desktop->newView( type, icon, name );
}

void Launcher::typeRemoved( const QString& )
{
    // vendor 0x443508: empty stub.
}

void Launcher::applicationAdded( const QString& type, const AppLnk& app )
{
    // vendor 0x443510: forward to the desktop plugin (NMDesktopBase::applicationAdded, vtable[101]).
    // np1000 vendor (add102 RE): unguarded tail call.
    m_desktop->applicationAdded( type, app );
}

void Launcher::applicationRemoved( const QString&, const AppLnk& )
{
    // vendor: empty stub (the desktop plugin handles removal).
}

void Launcher::allApplicationsRemoved()
{
    // vendor 0x443538: empty stub.
}

void Launcher::applicationStateChanged( const QString& name, ApplicationState state )
{
    // vendor 0x443794: Launching/Terminated -> RunningAppBar::applicationLaunched/Terminated.
    // np1000 vendor (add102 RE): no m_runningAppBar null check — the vendor
    // dispatches through this+0xac directly (tail calls).
    if ( state == Launching )
        m_runningAppBar->applicationLaunched( name );
    else if ( state == Terminated )
        m_runningAppBar->applicationTerminated( name );
}

void Launcher::documentAdded( const DocLnk& )          { /* vendor stub */ }
void Launcher::aboutToAddBegin()                       { /* vendor stub */ }
void Launcher::aboutToAddEnd()                         { /* vendor stub */ }
void Launcher::showLoadingDocs()                       { /* vendor stub */ }
void Launcher::showDocTab()                            { /* vendor stub */ }
void Launcher::documentRemoved( const DocLnk& )        { /* vendor stub */ }
void Launcher::documentChanged( const DocLnk&, const DocLnk& ) { /* vendor stub */ }
void Launcher::allDocumentsRemoved()                   { /* vendor stub */ }
void Launcher::applicationScanningProgress( int )      { /* vendor stub */ }
void Launcher::documentScanningProgress( int )         { /* vendor stub */ }

void Launcher::destroyIMEGUI()
{
    // vendor 0x4435b8: empty stub.
}

bool Launcher::requiresDocuments() const
{
    Config cfg( "Launcher" );
    cfg.setGroup( "DocTab" );
    return cfg.readBoolEntry( "Enable", true );
}

//---------------------------------------------------------------------------
// np1000 desktop plugin loader (vendor newDesktop 0x447eec)
//---------------------------------------------------------------------------

// np1000 vendor (np1501 RE, 06-opie round 27z-add46): the dlopen'd desktop
// plugin (libnmdesktop.so / libnmdesktopbase.so) IMPORTS this 1-byte BSS
// global from the executable — a cross-reference of the plugin's undefined
// syms against every library shows it is the ONLY symbol the plugins need
// from qpe itself (objectDict/InitPlayWAV/DestroyPlayWAVfast/
// IsPlayWAVOnIdle all resolve from libqpe/libopiecore2). The vendor qpe
// defines it (B @0x4d3960, size 1); its ONLY in-qpe references are GOT
// address-loads inside **ServerApplication::powerChange** (RE-FINE add54:
// powerChange IS reconstructed now — the suspend loop's sound-stop gate
// reads the flag and CLEARS it after DestroyPlayWAVfast +
// "echo 0 > /proc/jz/amp"; the set side belongs to the desktop-sound
// subsystem), which is what gets it into the vendor's .dynsym.
// gDesktopSoundFlag keeps the address-taken reference so the linker
// exports the symbol (a plain definition stays symtab-only and the
// plugin's data relocations would fail at dlopen — RTLD_LAZY still
// resolves data symbols eagerly).
bool B_IS_SXC_DESKTOP_SOUND_OPENG;   // bool: vendor lbu + xori 1 (np1000_dspBlocked, 2026-12-21)
void *gDesktopSoundFlag = &B_IS_SXC_DESKTOP_SOUND_OPENG;

NMDesktopBase *Launcher::newDesktop( QWidget *parent )
{
    if ( !g_desktopLib )
        g_desktopLib = dlopen( desktopLibFile().local8Bit(), RTLD_LAZY );
    if ( g_desktopLib ) {
        NMDesktopBase * (*entry)( QWidget * ) =
            (NMDesktopBase * (*)(QWidget*)) dlsym( g_desktopLib, "createNMDesktop" );
        if ( entry )
            return entry( parent );
        fprintf( stderr, "%s\n", dlerror() );
    }
    return 0;
}

// vendor desktopLibFile 0x447b14: qpeDir() + "plugins/nmdesktop/" +
//   Config("qpe").Appearance.readEntry("Desktop", "libnmdesktop.so")
QString Launcher::desktopLibFile()
{
    QString lib = QPEApplication::qpeDir() + "plugins/nmdesktop/";
    Config cfg( "qpe" );
    cfg.setGroup( "Appearance" );
    lib += cfg.readEntry( "Desktop", "libnmdesktop.so" );
    return lib;
}

// vendor imeLibFile 0x449530: qpeDir() + "plugins/nminputmethod/" +
//   Config("qpe").Appearance.readEntry("NMIME", "libimemodule.so")
QString Launcher::imeLibFile()
{
    QString lib = QPEApplication::qpeDir() + "plugins/nminputmethod/";
    Config cfg( "qpe" );
    cfg.setGroup( "Appearance" );
    lib += cfg.readEntry( "NMIME", "libimemodule.so" );
    return lib;
}

//---------------------------------------------------------------------------
// np1000 status-icon bar (vendor initStatusIcon 0x445f34, 1980B)
//---------------------------------------------------------------------------
void Launcher::initStatusIcon()
{
    Config cfg( "qpe" );
    cfg.setGroup( "StatusIcon" );
    int k, v;
    k = cfg.readNumEntry( "Status0_key",   0 );  v = cfg.readNumEntry( "Status0_value",   1 );
    if ( k != -1 && v != -1 ) m_desktop->setStatusIcon( k, v );
    k = cfg.readNumEntry( "Status1_key",   1 );  v = cfg.readNumEntry( "Status1_value",   1 );
    if ( k != -1 && v != -1 ) m_desktop->setStatusIcon( k, v );
    resetWifiStatus();
    k = cfg.readNumEntry( "Status3_key",  -1 );  v = cfg.readNumEntry( "Status3_value",  -1 );
    if ( k != -1 && v != -1 ) m_desktop->setStatusIcon( k, v );
    k = cfg.readNumEntry( "Status4_key",  -1 );  v = cfg.readNumEntry( "Status4_value",  -1 );
    if ( k != -1 && v != -1 ) m_desktop->setStatusIcon( k, v );
    k = cfg.readNumEntry( "Status5_key",  -1 );  v = cfg.readNumEntry( "Status5_value",  -1 );
    if ( k != -1 && v != -1 ) m_desktop->setStatusIcon( k, v );
}

//---------------------------------------------------------------------------
// np1000 status-icon / battery / wifi / usb / task handlers
//---------------------------------------------------------------------------
void Launcher::procBatteryValue( int value )
{
    // vendor 0x443598: desktop->setStatusIcon(7, value)  (type 7 = battery).
    // np1000 vendor (add102 RE): UNGUARDED — the vendor tail-calls the vtable
    // slot on m_desktop (lw a0,164(a0); lw v0,0(a0); lw t9,408(v0); jr t9).
    m_desktop->setStatusIcon( 7, value );
}

void Launcher::resetWifiStatus()
{
    // np1000 vendor (add69 RE, decompiled @0x444650, 1000B): the vendor
    // INLINES the noah_net_valid popen loop (the tree's normalized
    // runWifiCmd call is gone — the vendor has no generic helper), reads
    // EVERY line (last parsed integer wins), and calls the specialized
    // getWifiStatus() for the second script. NO m_desktop guard (the tree's
    // `if (!m_desktop) return;` was a normalization — the vendor
    // dereferences m_desktop@0xa4 unconditionally; virtual slot 98 =
    // setStatusIcon). The failure path qDebugs + pclose(NULL) (vendor bug)
    // and STILL falls through to icon(6,0). The two function-scope null
    // QStrings = the entry shared-null refcount pair in the vendor codegen.
    QString s, t;
    int result = 0;
    printf( "#%s#\n", "/sbin/noah_net_power_manager.sh noah_net_valid" );
    FILE *f = popen( "/sbin/noah_net_power_manager.sh noah_net_valid", "r" );
    if ( !f ) {
        qDebug( "Could not execute :%s\n", "/sbin/noah_net_power_manager.sh noah_net_valid" );
        pclose( f );    // vendor bug: NULL — reproduced
    } else {
        char buf[128];
        while ( fgets( buf, sizeof(buf), f ) ) {
            printf( "#result:%s#\n", buf );
            // np1000 vendor (add103 RE): per-line TEMPORARIES (toUnicode ->
            // stripWhiteSpace -> toInt), not assignments into s/t — the vendor
            // builds two fresh QStrings each iteration.
            QString u = QTextCodec::codecForName( "gbk" )->toUnicode( buf );
            result = u.stripWhiteSpace().toInt();
        }
        pclose( f );
        if ( result != 0 ) {
            if ( getWifiStatus() == 0 )
                m_desktop->setStatusIcon( 6, 1 );    // type 6 = wifi
            else
                m_desktop->setStatusIcon( 6, 2 );
            return;
        }
    }
    // np1000 vendor (add103 RE, decomp @0x444650): the zero-result AND the
    // popen-failure paths both fall through to the final setStatusIcon(6,0)
    // (the failure path does NOT return early — the vendor calls icon(6,0)
    // after its qDebug + pclose(NULL)).
    m_desktop->setStatusIcon( 6, 0 );
}

void Launcher::procWifiTimeout()
{
    // vendor 0x443eb0: if no wifi task is registered, stop the wifi service
    // and re-check in 1s. The test is m_taskDict.count() (QGDict numItems at
    // this+196; 2026-12-18: it was a separate m_wifiFlag that nothing set).
    if ( m_taskDict.count() == 0 ) {
        QString cmd( "/sbin/noah_net_power_manager.sh stop_service " );
        printf( "##%s#\n", cmd.ascii() );
        system( cmd.ascii() );
        QTimer::singleShot( 1000, this, SLOT( resetWifiStatus() ) );
    }
}

void Launcher::wifiWillStop()
{
    // vendor 0x4435c0: (re)arm the 180 s single-shot wifi-stop timer.
    if ( !m_wifiTimer ) {
        m_wifiTimer = new QTimer( 0, 0 );
        connect( m_wifiTimer, SIGNAL( timeout() ), this, SLOT( procWifiTimeout() ) );
        m_wifiTimer->start( 180000, true );
    } else {
        m_wifiTimer->start( 180000, true );
    }
}

void Launcher::procFirstStartUsb()
{
    // vendor 0x4466f0: /proc/jz/udc INSERT_CABLE -> QCop usb(QString) "cable-add".
    FILE *f = fopen( "/proc/jz/udc", "r" );
    if ( !f )
        return;
    char buf[32];
    fscanf( f, "%s", buf );
    fclose( f );
    if ( strstr( buf, "INSERT_CABLE" ) ) {
        QCopEnvelope env( "QPE/System", "usb(QString)" );
        env << QString( "cable-add" );
    }
}

void Launcher::procTaskChanged( const AppLnk &app, int state )
{
    // vendor 0x444a38: wifi-app task tracking + forward to the desktop (setTask).
    if ( state == 1 )
        QCopChannel::send( "QPE/IME", "imeEnableShow()" );   // vendor: the 2-arg send, no envelope

    if ( app.property( "WifiCheck" ).toInt() == 1 ) {   // vendor: temporaries, no named local
        printf( "##wifi:%s,%d###\n", app.exec().ascii(), state );
        if ( state == 1 ) {
            // vendor: `if (m_wifiTimer && m_wifiTimer->id > -1) m_wifiTimer->stop();`
            // (QTimer::id is private; isActive() == (id >= 0) is the public equivalent).
            if ( m_wifiTimer && m_wifiTimer->isActive() )
                m_wifiTimer->stop();
            if ( m_taskDict.count() == 0 ) {     // vendor 0x444dc8: no wifi task yet
                // np1000 vendor (add69 RE): the specialized single-line
                // get_status helper (vendor @0x44433c), not a generic loop.
                if ( getWifiStatus() == 0 ) {
                    QString cmd = QString( "/sbin/noah_net_power_manager.sh start_service %1 " ).arg( app.exec() );
                    printf( "#%s#\n", cmd.ascii() );
                    system( cmd.ascii() );
                }
                QTimer::singleShot( 1000, this, SLOT( resetWifiStatus() ) );
            }
            // track the running wifi task by its exec. RE-FINE RESOLVED
            // (np1501 add45): the vendor calls QDict<QString>::replace —
            // look_string(key, value, 2) with value = a HEAP QString copy of
            // app.exec() (the decomp shows operator_new(4) + the virtual
            // AppLnk::exec() — vtable[2] — writing into it).
            m_taskDict.replace( app.exec(), new QString( app.exec() ) );
        } else if ( state == 0 ) {
            m_taskDict.remove( app.exec() );
            if ( m_taskDict.count() == 0 )      // vendor 0x444cf0: the last wifi task ended
                wifiWillStop();
        }
    }

    // np1000 vendor (audit 2026-12-15, procTaskChanged @0x444a38): the vendor guards
    // this call on m_desktop (0xa4) != NULL; vtable[103] = setTask.
    if ( m_desktop )
        m_desktop->setTask( app, state );
}

void Launcher::procStatusIconClicked( int type, int value )
{
    // vendor 0x4450a8: debug printf + a 9-entry jump table (types 0,1,4,6,8 launch
    // an app via Global::execute; 2,3,5,7 are no-ops).
    // the vendor's __LINE__ here is 1203 (its launcher.cpp); literal
    // (2026-12-21).
    printf( "#########%d#%s##s:%d#v:%d########\n",
            1203, __PRETTY_FUNCTION__, type, value );
    switch ( type ) {
    case 0: Global::execute( "VolumeControl" );  break;
    case 1: Global::execute( "desktopsearch" );  break;
    case 2: break;
    case 3: break;
    case 4: Global::execute( "alarmsetting" );   break;
    case 5: break;
    case 6: Global::execute( "WifiControl" );    break;
    case 7: break;
    case 8: Global::execute( "timesettings" );   break;
    }
}

//---------------------------------------------------------------------------
// np1000 SD-card status (vendor checkSdStatus 0x4468e8)
//---------------------------------------------------------------------------
void Launcher::checkSdStatus( int )
{
    // np1000 vendor (add71 RE, decompiled @0x4468e8, 1244B): three deltas
    // over the add5x normalization:
    //  1. NO m_desktop guard — the vendor dereferences m_desktop@0xa4
    //     unconditionally (the tree's `if (!m_desktop) return;` was a
    //     normalization; setStatusIcon = virtual slot 98/0x198).
    //  2. The state-changed block builds a DEAD QString pair first:
    //     statusText = QString::null += tr("Ejected: SD/MMC" / "New card:
    //     SD/MMC") and buttonText = QString::null, then buttonText =
    //     "off"/"on" (QString::operator=(const char*)) — NEITHER is ever
    //     read (vestigial, likely an older NMMessageDialog overload that
    //     took title/button args; the vendor codegen builds + destroys
    //     them around the popup). Reproduced verbatim.
    //  3. The gFileStorageLoaded() gate is INSIDE each branch and skips
    //     the LED call too (vendor goto LAB_00446a40 = QString cleanup +
    //     return): with g_file_storage loaded there is NO popup AND NO
    //     LED — the tree had the LED outside the gate. The removed branch
    //     also carries a DEAD `if (inserted) skip` check (inserted ⇒
    //     g_sdPresent, so unreachable here — vendor quirk, reproduced).
    bool prev    = g_sdPresent;
    bool inserted = false;
    g_sdPresent  = false;

    FILE *f = fopen( "/proc/jz/mmc", "r" );
    if ( !f ) {
        m_desktop->setStatusIcon( 2, 0 );          // type 2 = SD/MMC
    } else {
        char buf[32];
        fscanf( f, "%s", buf );
        fclose( f );
        if ( !strstr( buf, "INSERT" ) ) {
            system( "/etc/udev/scripts/mmc_test.sh remove" );
            m_desktop->setStatusIcon( 2, 0 );
        } else {
            system( "/etc/udev/scripts/mmc_test.sh add" );
            g_sdPresent = true;
            inserted    = true;
            m_desktop->setStatusIcon( 2, 1 );
        }
    }

    if ( g_sdPresent != prev ) {
        QString statusText = QString::null;
        QString buttonText = QString::null;
        if ( !g_sdPresent ) {
            if ( inserted )
                goto sdDone;                       // dead check (vendor quirk)
            statusText += tr( "Ejected: SD/MMC" );
            buttonText   = "off";
            if ( gFileStorageLoaded() )
                goto sdDone;                       // vendor: no LED either
            NMMessageDialog::information( 0, gbkMessage( "\x54\x46\xbf\xa8\xb0\xce\xb3\xf6\x21" ), 3000, 220, 124 );  // TF卡拔出!
        } else {
            statusText += tr( "New card: SD/MMC" );
            buttonText   = "on";
            if ( gFileStorageLoaded() )
                goto sdDone;
            NMMessageDialog::information( 0, gbkMessage( "\x54\x46\xbf\xa8\xb2\xe5\xc8\xeb\x21" ), 3000, 220, 124 );  // TF卡插入!
        }
        Global::OpenLEDLight_One( -1 );
sdDone:
        ;
    }
}

//---------------------------------------------------------------------------
// np1000 alarm clock (vendor checkAlarmClock 0x447864 / alarmClockMessage 0x447a9c)
//---------------------------------------------------------------------------
void Launcher::checkAlarmClock()
{
    // np1000 vendor (add102 RE, checkAlarmClock @0x447864, 0x238 vs the
    // tree's 0x218): the `if (!m_desktop) return;` guard is REMOVED (the
    // vendor dereferences m_desktop unconditionally, as in clockMessage,
    // add91), and the status value is dispatched with TWO setStatusIcon
    // call sites (iVar1==0 -> (4,0), else -> (4,1)) rather than one call
    // with a ternary.
    Config cfg( "qpe" );
    cfg.setGroup( "AlarmClock" );
    bool visible = cfg.readBoolEntry( "Visible", 0 );
    if ( visible )
        m_desktop->setStatusIcon( 4, 1 );   // type 4 = alarm
    else
        m_desktop->setStatusIcon( 4, 0 );
}

void Launcher::alarmClockMessage( const QCString &msg, const QByteArray& )
{
    if ( msg == "checkAlarmClock()" )
        checkAlarmClock();
}

//---------------------------------------------------------------------------
// np1000 clock (vendor clockMessage 0x443b20)
//---------------------------------------------------------------------------
void Launcher::clockMessage( const QCString &msg, const QByteArray& )
{
    if ( "updateClock()" == msg ) {      // vendor operand order (strcmp(lit, msg))
        // vendor 0x443b20: a temporary envelope -- ~QCopEnvelope (the send)
        // runs at the end of this statement, BEFORE the setStatusIcon/
        // resetQpeLaunchTime calls (2026-12-18; it was a named local).
        QCopEnvelope( "QPE/System", "setScreenSaverInterval(int)" ) << -1;
        // np1000 vendor (add91 RE, clockMessage @0x443b20, 0x19c vs the
        // tree's 0x174): (1) the `if (m_desktop)` guard is REMOVED — the
        // vendor dereferences m_desktop UNCONDITIONALLY (lw a0,164(s3);
        // lw v0,0(a0); lw t9,408(v0) = setStatusIcon vtable slot 98; jalr
        // — no beqz null-check, unlike the tree's `beqz v0` @0x44f450).
        // (2) ChargeWidget::instance()->resetQpeLaunchTime() is ADDED
        // (vendor jalr instance() @0x443c68 + resetQpeLaunchTime @0x443c80)
        // — ChargeWidget IS reconstructed now (chargewidget.h, increment
        // MM), so the old "omitted / not yet reconstructed" note was stale.
        m_desktop->setStatusIcon( 8, 1 );        // type 8 = clock
        ChargeWidget::instance()->resetQpeLaunchTime();
    }
}

//---------------------------------------------------------------------------
// np1000 card / mount notifications (vendor cardMessage 0x446dc4, 2720B)
//---------------------------------------------------------------------------
void Launcher::cardMessage( const QCString &msg, const QByteArray &data )
{
    // np1000 vendor (add70 RE, decompiled @0x446dc4, 2720B): the structure
    // differs from the add5x normalization in three ways:
    //  1. The comparisons are `s.lower().compare("on") == 0` — lower() is
    //     called SEPARATELY per comparison (two external calls per branch
    //     in the vendor codegen), and QString::compare(QString const&)
    //     (slot 0x4d2a24) with the implicit char*→QString literal, NOT
    //     operator== on a pre-lowered s.
    //  2. There is ONE LED call in the codegen (vendor joined_r0x00447710:
    //     conditional gbkMessage-temp cleanup → OpenLEDLight_One(-1) → s
    //     cleanup → ~stream). It runs before s dies, so in the source it is
    //     per-branch and gcc cross-jumps the tails (corrected 2026-12-21;
    //     a single call after the chain gives a different layout).
    //  3. All three mount branches skip the LED on a mismatch: setMouseMount
    //     too (vendor +0x5d8 branches past the call at +0x2a8 on the result
    //     of the "off" compare; corrected 2026-12-22, the branch line was
    //     hidden from the old fdiff.sh, an earlier note had it falling
    //     through). The sd branch returns right after checkSdStatus(0)
    //     (LAB_00446e64), unknown messages never reach the LED.
    QDataStream stream( data, IO_ReadOnly );
    if ( msg == "sd_device_changed()" ) {
        checkSdStatus( 0 );
        return;
    }
    if ( msg == "setMouseMount(QString)" ) {
        QString s; stream >> s;
        if ( s.lower().compare( "on" ) == 0 ) {
            NMMessageDialog::information( 0, gbkMessage( "\xca\xf3\xb1\xea\xd2\xd1\xbd\xd3\xc8\xeb\x21" ), 3000, 220, 124 );  // 鼠标已接入!
        } else if ( s.lower().compare( "off" ) == 0 ) {
            NMMessageDialog::information( 0, gbkMessage( "\xca\xf3\xb1\xea\xd2\xd1\xb0\xce\xb3\xf6\x21" ), 3000, 220, 124 );  // 鼠标已拔出!
        } else {
            return;
        }
        Global::OpenLEDLight_One( -1 );
    } else if ( msg == "setKeyboardMount(QString)" ) {
        QString s; stream >> s;
        if ( s.lower().compare( "on" ) == 0 ) {
            NMMessageDialog::information( 0, gbkMessage( "\xbc\xfc\xc5\xcc\xd2\xd1\xbd\xd3\xc8\xeb\x21" ), 3000, 220, 124 );  // 键盘已接入!
        } else if ( s.lower().compare( "off" ) == 0 ) {
            NMMessageDialog::information( 0, gbkMessage( "\xbc\xfc\xc5\xcc\xd2\xd1\xb0\xce\xb3\xf6\x21" ), 3000, 220, 124 );  // 键盘已拔出!
        } else {
            return;
        }
        Global::OpenLEDLight_One( -1 );
    } else if ( msg == "setNetMount(QString,QString)" ) {
        QString s; stream >> s;
        if ( s.lower().compare( "add" ) == 0 ) {
            NMMessageDialog::information( 0, gbkMessage( "\xcd\xf8\xbf\xa8\xd2\xd1\xbd\xd3\xc8\xeb\x21" ), 3000, 220, 124 );  // 网卡已接入!
        } else if ( s.lower().compare( "remove" ) == 0 ) {
            NMMessageDialog::information( 0, gbkMessage( "\xcd\xf8\xbf\xa8\xd2\xd1\xd2\xc6\xb3\xfd\x21" ), 3000, 220, 124 );  // 网卡已移除!
        } else {
            return;
        }
        Global::OpenLEDLight_One( -1 );
    }
    // (2026-12-21) the LED call sits at the end of each branch, before
    // its QString dies (vendor @0x44706c: one call, the three branch
    // tails cross-jumped by gcc).
}

//---------------------------------------------------------------------------
// np1000 flashCurrentIcon (vendor 0x443590: empty stub)
//---------------------------------------------------------------------------
void Launcher::flashCurrentIcon()
{
}

//---------------------------------------------------------------------------
// vestigial tab-UI slots (present in the vendor, UNWIRED — tab UI gone)
//---------------------------------------------------------------------------
void Launcher::viewSelected( const QString& s )
{
    setCaption( s + tr( " - Launcher" ) );
}

void Launcher::showTab( const QString& )
{
    raise();
}

void Launcher::select( const AppLnk *appLnk )
{
    if ( appLnk->type() == "Folder" ) {          // No tr — not supported (flat is simpler)
    } else {
        if ( appLnk->exec().isNull() ) {
            int i = QMessageBox::information( this, tr( "No application" ),
                    tr( "<p>No application is defined for this document.<p>Type is %1." ).arg( appLnk->type() ),
                    tr( "OK" ), tr( "View as text" ), 0, 0, 1 );
            if ( i == 1 )
                Global::execute( "textedit", appLnk->file() );
            return;
        }
        emit executing( appLnk );
        appLnk->execute();
    }
}

void Launcher::properties( AppLnk *appLnk )
{
    if ( !( appLnk->type() == "Folder" ) ) {     // No tr (vendor: operator==)
        // vendor np1000: the properties dialog (execDialog) was dropped — the
        // LnkProperties object is constructed + destroyed (vestigial, 0x445300).
        LnkProperties prop( appLnk, 0 );
        (void) prop;
    }
}

//---------------------------------------------------------------------------
// np1000 power-on sequence (vendor makeVisible 0x4437e8, 284B)
//---------------------------------------------------------------------------
void Launcher::makeVisible()
{
    qApp->processEvents();
    showMaximized();
    qApp->processEvents();
    if ( m_desktop )
        m_desktop->raise();
    qApp->processEvents();
    NMTurnonDisplay::instance( FALSE )->exec();
    qApp->processEvents();
    QTimer::singleShot( 3000, this, SLOT( procFirstStartUsb() ) );
    qApp->processEvents();
}

//---------------------------------------------------------------------------
// eventFilter (vendor 0x443cbc): on window activation, show the task bar (if
// the active window is not a dialog) + hide the input method.
//---------------------------------------------------------------------------
bool Launcher::eventFilter( QObject *, QEvent *ev )
{
    if ( ev->type() == QEvent::WindowActivate ) {
        // vendor 0x443d24: NO null check on activeWindow() (reproduced,
        // 2026-12-18 -- a null active window would crash here).
        if ( !qApp->activeWindow()->inherits( "QDialog" ) )
            QCopEnvelope( "QPE/TaskBar", "showTaskBar()" );
        QCopEnvelope( "QPE/IME", "hideInputMethod()" );
    }
    return false;
}

//---------------------------------------------------------------------------
// np1000 QCop system hub (vendor systemMessage 0x448618, 3864B)
//---------------------------------------------------------------------------
void Launcher::systemMessage( const QCString &msg, const QByteArray &data )
{
    QDataStream stream( data, IO_ReadOnly );
    // vendor 0x449490/0x4494c8/0x449464: m_desktop is dereferenced with NO
    // null check in busy()/allNotBusy()/desktopBgChanged() (2026-12-18).
    if ( msg == "busy()" ) {
        m_desktop->setAllTask( 2 );
    } else if ( msg == "busy(QString)" ) {
        QString app; stream >> app;
        // vendor form (2026-12-18): findExec on the set the ternary selects
        // (two findExec calls on a hit), as in RunningAppBar.
        const AppLnk *a = ( ServerInterface::appLnks().findExec( app )
                            ? ServerInterface::appLnks()
                            : ServerInterface::app2Lnks() ).findExec( app );
        if ( a ) procTaskChanged( *a, 2 );
    } else if ( msg == "notBusy(QString)" ) {
        QString app; stream >> app;
        // vendor form (2026-12-18): findExec on the set the ternary selects
        // (two findExec calls on a hit), as in RunningAppBar.
        const AppLnk *a = ( ServerInterface::appLnks().findExec( app )
                            ? ServerInterface::appLnks()
                            : ServerInterface::app2Lnks() ).findExec( app );
        if ( a ) procTaskChanged( *a, 3 );
    } else if ( msg == "allNotBusy()" ) {
        m_desktop->setAllTask( 3 );
    } else if ( msg == "notApp(QString)" ) {
        QString app; stream >> app;
        // vendor form (2026-12-18): findExec on the set the ternary selects
        // (two findExec calls on a hit), as in RunningAppBar.
        const AppLnk *a = ( ServerInterface::appLnks().findExec( app )
                            ? ServerInterface::appLnks()
                            : ServerInterface::app2Lnks() ).findExec( app );
        if ( a ) procTaskChanged( *a, 4 );
        NMMessageDialog::information( this,
            tr( "<qt>Could not locate application <b>%1</b></qt>" ).arg( app ),
            gbkMessage( "\xc8\xb7\xb6\xa8" ),          // "确定" (OK)
            QString::null, QString::null );
    } else if ( msg == "desktopBgChanged()" ) {
        m_desktop->resetDesktopBg();
    } else if ( msg == "applyStyle()" ) {
        // vendor: empty (the tab UI's relayout is gone).
    } else if ( msg == "nmExecuteAppByFileName(QString)" ) {
        // vendor np1000: launch an app by file name — resolve the exec via the
        // resourcemanager config (OPIEDIR/apps/resourcemanager.app, group MineType),
        // terminate any existing instance, then xxExecute the new one (GBK msg).
        // (2026-12-18: the "%1######%2" args are lnk.exec() and app, and the
        // val test is !isNull() && !isEmpty() -- vendor 0x448f5c/0x449180.)
        QString app; stream >> app;
        QString s = app;
        s.remove( 0, s.findRev( '.', -1, 1 ) + 1 );
        QString env = getenv( "OPIEDIR" );
        // np1000 vendor (add67 RE): the Domain argument is EXPLICIT File (the
        // vendor's Config ctor call passes a2=0; the tree's default User=1 was
        // wrong — an absolute path config is read verbatim). And the
        // readEntryDirect call takes ONE argument: the const overload is the
        // only one with a default for deflt (config.h:71 vs :80), so a
        // one-arg call binds to the CONST version — matching the vendor's
        // _ZNK6Config15readEntryDirect import (the tree's two-arg call bound
        // the non-const "for compatibility" wrapper at config.cpp:597).
        Config cfg( env + "/apps/resourcemanager.app", Config::File );   // vendor: a temporary path
        cfg.setGroup( "MineType" );
        QString val = cfg.readEntryDirect( s.lower() );
        if ( !val.isNull() && !val.isEmpty() ) {
            AppLnk lnk( QPEApplication::qpeDir() + val );   // vendor: a temporary path
            // vendor (2026-12-22): gated on lnk.isValid() (mLinkFile null
            // test @0x449144); an invalid link just destroys lnk
            if ( lnk.isValid() ) {
                Global::terminate( &lnk );
                QString m = QString( "%1######%2" ).arg( lnk.exec() ).arg( app );
                Global::xxExecute( QTextCodec::codecForName( "gbk" )->toUnicode( m.local8Bit().data() ),
                                   QString::null );   // vendor: one full-expression
            }
        }
    } else if ( msg == "resetWifiStatus()" ) {
        QTimer::singleShot( 1000, this, SLOT( resetWifiStatus() ) );
        wifiWillStop();
    } else if ( msg == "stopWifiNow()" ) {
        procWifiTimeout();
    }
}
