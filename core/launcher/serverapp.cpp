/**********************************************************************
** Copyright (C) 2000-2003 Trolltech AS.  All rights reserved.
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

#include "serverapp.h"
#include "screensaver.h"

/* OPIE */
#include <opie2/odebug.h>
#include <opie2/odevice.h>
#include <opie2/odevice_genuineintel.h>
// np1000 vendor (add45): #include <opie2/multiauthpassword.h> removed — the
// Security authentication calls are gone (no libopiesecurity2 link).

#include <qtopia/config.h>
#include <qtopia/power.h>

#ifdef Q_WS_QWS
#include <qtopia/qcopenvelope_qws.h>
#endif
#include <qtopia/global.h>
// np1000 vendor (np1501 RE, 06-opie round 27z-add50): the apmTimeout rewrite
// needs NMMessageDialog (libnm), OProcess::processPID (libopiecore2), the
// GBK codec and puts().
#include "nm/nmmessagedialog.h"
// np1000 vendor (add51): NMQUSBMsgBox (the usbChange dialog #1) — complete
// type for the apmTimeout/powerChange gate casts.
#include "nmqusbmsgbox.h"
// np1000 vendor (add53): usbChange needs ChargeWidget + AppLauncher::me().
#include "chargewidget.h"
#include "applauncher.h"
// np1000 vendor (add54): powerChange needs NMTurnonDisplay + NMQPowerOff.
#include "nm/nmturnondisplay.h"
#include "nmqpoweroff.h"
// np1000 vendor (add54): qt_screen/QGfx (unconditional — like firstuse.cpp
// /server.cpp) + open/ioctl (the tree's copies sit under QPE_HAVE_TOGGLELIGHT).
#include <qgfx_qws.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <opie2/oprocess.h>
#include <qtextcodec.h>
#include <stdio.h>
// np1000 vendor (add53): mntent (deviceMounted) + strcmp/strstr.
#include <mntent.h>
#include <string.h>
using namespace Opie::Core;

/* QT */
#ifdef Q_WS_QWS
#include <qgfx_qws.h>
#endif
#include <qmessagebox.h>
#include <qtimer.h>
#include <qpainter.h>
#include <qfile.h>
#include <qpixmapcache.h>

/* STD */
#ifdef Q_OS_WIN32
#include <io.h>
#include <process.h>
#else
#include <unistd.h>
#endif
#include <stdlib.h>
#include <stdio.h>

// np1000 vendor: NMQPowerOff is compiled inside this unit, ahead of every
// other definition. Evidence (disassembly, 2026-12-21): execAutoStart's
// anonymous namespace is keyed _GLOBAL__N__ZN11NMQPowerOffC2EP7QWidgetPKcbj
// (gcc names it after the first global function defined in the unit); one
// printf+system helper (@0x46253c) serves NMQPowerOff::timeout and
// powerChange/usbChange/np1300_mount_check; the vendor's NMQPowerOff
// functions sit between the ServerApplication ones in .text; and this
// unit's static initializer unregisters both DesktopPowerAlerter and
// NMQPowerOff (the moc code is included at the end of this file).
#include "nmqpoweroff.cpp"

/* np1000 "listen model" (battery power-save) temp config values — vendor
   serverapp.cpp file-scope statics (.data, init -1). */
static int iTmpDim      = -1;
static int iTmpLightOff = -1;

static ServerApplication *serverApp = 0;
static int loggedin=0;

QCopKeyRegister::QCopKeyRegister()
    : m_keyCode( 0 )
{

}

QCopKeyRegister::QCopKeyRegister( int k, const QCString& c, const QCString& m )
    :m_keyCode( k ), m_channel( c ), m_message( m )
{

}

int QCopKeyRegister::keyCode() const
{
    return m_keyCode;
}

QCString QCopKeyRegister::channel() const
{
    return m_channel;
}

QCString QCopKeyRegister::message() const
{
    return m_message;
}

bool QCopKeyRegister::send()
{
    if (m_channel.isNull() )
        return false;

    QCopEnvelope e( m_channel, m_message );

    return true;
}

//---------------------------------------------------------------------------

/*
  Priority is number of alerts that are needed to pop up
  alert.
 */
class DesktopPowerAlerter : public QMessageBox
{
    Q_OBJECT
public:
    DesktopPowerAlerter( QWidget *parent, const char *name = 0 )
    : QMessageBox( tr("Battery Status"), tr("Low Battery"),
               QMessageBox::Critical,
               QMessageBox::Ok | QMessageBox::Default,
               QMessageBox::NoButton, QMessageBox::NoButton,
               parent, name, FALSE )
    {
    currentPriority = INT_MAX;
    alertCount = 0;
    }

    // np1000 vendor (add68 RE — RETRACTS add50's removal): alert() IS in
    // the vendor, as DEAD CODE. add50 deleted it because the vendor dynsym
    // lacks the symbol — but old-ld exports only REFERENCED globals, and
    // alert() is defined-but-uncalled in the vendor's serverapp.o (the
    // rewritten apmTimeout uses NMMessageDialog directly), so it stays
    // symtab-only and is invisible in the stripped vendor. It surfaces
    // through its IMPORTS instead: the dead function @0x46292c in
    // serverapp.o is alert()'s machine code verbatim (alertCount++ via the
    // bnez delay slot, both priority guards, QMessageBox::setText, tail
    // call vtable slot 39 = the virtual show()), and the vendor-only
    // QMessageBox::setText dynsym import exists for exactly this reason.
    void alert( const QString &text, int priority );
    void hideEvent( QHideEvent * );
private:
    int currentPriority;
    int alertCount;
};

// np1000 vendor (add68 RE — retracts add50): restored VERBATIM from the
// Qtopia 1.7 import (c2a5fee94). Dead in the vendor (no caller — the power
// alerts go through NMMessageDialog now) but present in serverapp.o as
// unreferenced strong text; the vendor's QMessageBox::setText import and
// the dead function @0x46292c (alertCount@0xBC / currentPriority@0xB8 —
// members confirmed by the identical guard shape) are its fingerprints.
// Unreferenced strong definitions are NOT exported by old-ld, so the tree
// gains no export for it (verified: tree-only DEFINED unchanged); the
// vendor-only UNDEF QMessageBox::setText disappears instead.

void DesktopPowerAlerter::alert( const QString &text, int priority )
{
    alertCount++;
    if ( alertCount < priority )
        return;
    if ( priority > currentPriority )
        return;
    currentPriority = priority;
    setText( text );
    show();
}

void DesktopPowerAlerter::hideEvent( QHideEvent *e )
{
    QMessageBox::hideEvent( e );
    alertCount = 0;
    currentPriority = INT_MAX;
}

//---------------------------------------------------------------------------

KeyFilter::KeyFilter(QObject* parent) : QObject(parent), held_tid(0), heldButton(0),firedHeldButton(0)
{
    /* We don't do this cause it would interfere with ODevice */
#if 0
    qwsServer->setKeyboardFilter(this);
#endif
}

void KeyFilter::timerEvent(QTimerEvent* e)
{
    if ( e->timerId() == held_tid ) {
    killTimer(held_tid);
    // button held
    if ( heldButton ) {
        emit activate(heldButton, TRUE);
        firedHeldButton = heldButton;
        heldButton = 0;
    }
    held_tid = 0;
    }
}

void KeyFilter::registerKey( const QCopKeyRegister& key )
{

    m_keys.insert( key.keyCode(), key );
}

void KeyFilter::unregisterKey( const QCopKeyRegister& key )
{
    m_keys.remove( key.keyCode() );
}

bool KeyFilter::keyRegistered( int key )
{
    /*
     * Check if we've a key registered
     */
    if ( !m_keys[key].send())
        return false;
    else
        return true;
}

bool KeyFilter::checkButtonAction(bool db, int keycode,  int press, int autoRepeat)
{
    if ( !loggedin
        // Permitted keys
        && keycode != Key_F34 // power
        && keycode != Key_F30 // select
        && keycode != Key_Enter
        && keycode != Key_Return
        && keycode != Key_Space
        && keycode != Key_Left
        && keycode != Key_Right
        && keycode != Key_Up
        && keycode != Key_Down )
    return TRUE;

//    odebug << " KeyFilter::checkButtonAction("<<db<<","<<keycode<<","<<press<<","<<autoRepeat<<")"<<oendl;
        /* check if it was registered */
    if (!db ) {
        if (keycode != 0 &&press && !autoRepeat && keyRegistered(keycode) )
            return true;
    } else {
        // First check to see if DeviceButtonManager knows something about this button:
        const ODeviceButton* button = ODevice::inst()->buttonForKeycode(keycode);
        if (button && !autoRepeat) {
            if (firedHeldButton) {
                if (held_tid) {
                    killTimer(held_tid);
                    held_tid = 0;
                }
                if (!press && button == firedHeldButton) {
                    firedHeldButton = 0;
                    return TRUE;
                }
            } else if ( held_tid && heldButton != button) {
                killTimer(held_tid);
                held_tid = 0;
            }
            if ( button->heldAction().isNull() ) {
                if ( press )
                    emit activate(button, FALSE);
            } else if ( press ) {
                if (heldButton != button) {
                   heldButton = button;
                   held_tid = startTimer( ODevice::inst ()->buttonHoldTime () );
                }
            } else if ( heldButton ) {
                heldButton = 0;
                emit activate(button, FALSE);
            }
            QWSServer::screenSaverActivate(FALSE);
            return TRUE;
        }
        return false;
    }
    if ( keycode == HardKey_Suspend ) {
        if ( press ) emit power();
        return TRUE;
    }
    if ( keycode == HardKey_Backlight ) {
        if ( press ) emit backlight();
        return TRUE;
    }
    // np1000 vendor (add84 RE, checkButtonAction @0x4640c0, 0x42c vs the
    // tree's 0x50c): the Key_F32 startSync + Key_F31 symbol blocks are
    // REMOVED — the vendor's !db path goes HardKey_Suspend(F34)/
    // HardKey_Backlight(F35) straight to Key_NumLock/Key_CapsLock/keyClick
    // (decompiled: keycode 0x1051 -> power(), 0x1052 -> backlight(),
    // 0x1025 -> numLockStateToggle(), 0x1024 -> capsLockStateToggle(),
    // then the shared keyClick tail — no 0x104f/0x104e checks). F32
    // (0x104f) now arrives via the add74 eventFilter broadcast
    // (deviceButton -> launcherMessage -> db path); F31 falls through to
    // keyClick. The db branch's keycode & 0xffff mask = the implicit
    // ushort conversion of buttonForKeycode(ushort) — the tree's andi
    // 0xffff already matches; the loggedin global (@0x4d3930) + the
    // serverApp->keyClick tail (@0x4d393c) match unchanged.

    if ( keycode == Key_NumLock )
        if ( press ) emit numLockStateToggle();

    if ( keycode == Key_CapsLock )
        if ( press ) emit capsLockStateToggle();

    if ( serverApp )
        serverApp->keyClick(keycode,press,autoRepeat);

    return FALSE;
}

// np1000 vendor (add45c): the MemState enum + memstate static are removed
// with ServerApplication::checkMemory() (no vendor symbol; QPE_HAVE_MEMALERTER
// was never defined anyway).

#if defined(QPE_HAVE_MEMALERTER)
QPE_MEMALERTER_IMPL
#endif



//---------------------------------------------------------------------------

bool ServerApplication::doRestart = FALSE;
bool ServerApplication::allowRestart = TRUE;
bool ServerApplication::ms_is_starting  = TRUE;

void ServerApplication::switchLCD( bool on )
{
    if ( !qApp )
        return;

    ServerApplication *dapp = ServerApplication::me() ;

    if ( !dapp-> m_screensaver )
        return;

    if ( on ) {
        dapp-> m_screensaver-> setDisplayState ( true );
        dapp-> m_screensaver-> setBacklight ( -3 );
    } else
        dapp-> m_screensaver-> setDisplayState ( false );


}

ServerApplication::ServerApplication( int& argc, char **argv, Type t )
    : Opie::Core::OApplication( argc, argv, t )
{
    // vendor order (2026-12-22): sb zero,0x6c and ms_is_starting first,
    // then the flag and the two usb dialog pointers (ctor now identical)
    m_np1000Slot6c = 0;
    ms_is_starting = true;
    m_np1000Flag3 = 1;
    m_usbDlg1 = 0;
    m_usbMsgBox = 0;

    // We know we'll have lots of cached pixmaps due to App/DocLnks
    QPixmapCache::setCacheLimit(512);

    m_ps = new PowerStatus;
    m_ps_last = new PowerStatus;
    // np1000 vendor (add50): the vendor ctor NULLS the two NMQUSBMsgBox
    // dialog members (@0x64/@0x68 — raw-disasm verified: sw zero,100/104)
    // and sets bit 3 of the bitfield int (0x9c |= 8). The tree's
    // `pa = new DesktopPowerAlerter(0)` is REMOVED — the vendor never
    // constructs the alerter (dead class).

    m_apm_timer = new QTimer( this );
    connect(m_apm_timer, SIGNAL( timeout() ),
            this, SLOT( apmTimeout() ) );

    reloadPowerWarnSettings();

    reloadNp1000_light();

    QCopChannel *channel = new QCopChannel( "QPE/System", this );
    connect(channel, SIGNAL(received(const QCString&,const QByteArray&) ),
            this, SLOT(systemMessage(const QCString&,const QByteArray&) ) );

    channel = new QCopChannel("QPE/Launcher", this );
    connect(channel, SIGNAL(received(const QCString&,const QByteArray&) ),
            this, SLOT(launcherMessage(const QCString&,const QByteArray&) ) );

    m_screensaver = new OpieScreenSaver();
    m_screensaver->setInterval( -1 );
    QWSServer::setScreenSaver( m_screensaver );

    connect( qApp, SIGNAL( volumeChanged(bool) ),
             this, SLOT( rereadVolumes() ) );


    /* ### PluginLoader libqtopia SafeMode */
#if 0
    if ( PluginLoader::inSafeMode() )
    QTimer::singleShot(500, this, SLOT(showSafeMode()) );
    QTimer::singleShot(20*1000, this, SLOT(clearSafeMode()) );
#endif

    kf = new KeyFilter(this);

    connect( kf, SIGNAL(launch()), this, SIGNAL(launch()) );
    connect( kf, SIGNAL(power()), this, SIGNAL(power()) );
    connect( kf, SIGNAL(backlight()), this, SIGNAL(backlight()) );
    connect( kf, SIGNAL(symbol()), this, SIGNAL(symbol()));
    connect( kf, SIGNAL(numLockStateToggle()), this,SIGNAL(numLockStateToggle()));
    connect( kf, SIGNAL(capsLockStateToggle()), this,SIGNAL(capsLockStateToggle()));
    connect( kf, SIGNAL(activate(const Opie::Core::ODeviceButton*,bool)),
             this,SIGNAL(activate(const Opie::Core::ODeviceButton*,bool)));


    connect( kf, SIGNAL(backlight()), this, SLOT(toggleLight()) );

    connect( this, SIGNAL(power() ),
             SLOT(togglePower() ) );

    rereadVolumes();

    serverApp = this;

    apmTimeout();
    grabKeyboard();

    /* make sure the event filter is installed */  /* std::limits<short>::max() when you've stdc++ */
    const ODeviceButton* but = ODevice::inst()->buttonForKeycode( SHRT_MAX );
    Q_CONST_UNUSED( but )
}


ServerApplication::~ServerApplication()
{
    ungrabKeyboard();

    // np1000 vendor (add50): `delete pa;` removed — the pa member is gone
    // (the vendor never constructs the DesktopPowerAlerter).
    delete m_ps;
    delete m_ps_last;
}

// np1000 vendor (np1501 RE, 06-opie rounds 27z-add49/50): apmTimeout's
// battery-warning state machine + its 4 counter statics. The vendor's are
// .bss globals at g+0x3940/0x3944/0x3948/0x394c (names mine — the vendor is
// stripped). The GBK dialog strings are the vendor's exact bytes
// (电池电量低,请及时充电! / 充电完成! — ASCII comma/exclamation, GBK Han).
// .bss layout (2026-12-21): our gcc emits these .comm statics in first-use
// order of the emitted code (Critical, VeryLow, Charged, Done, then
// serverApp); the vendor has serverApp first and the four in the reverse
// order (addresses below). Neither definition order nor function-local
// statics reproduce it; the code is otherwise identical, so only raw
// .bss offsets differ in apmTimeout.
static unsigned char s_np1100ChargedDone = 0;   // vendor g+0x3940 (byte flag: sb/lbu)
static int s_np1100ChargedTicks  = 0;   // vendor g+0x3944
static int s_np1100VeryLowTicks  = 0;   // vendor g+0x3948
static int s_np1100CriticalTicks = 0;   // vendor g+0x394c

// GBK -> Unicode (the same codec pattern as launcher.cpp's gbkMessage —
// the vendor constructs the dialog QStrings from the GBK bytes via
// QTextCodec::toUnicode).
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

void ServerApplication::apmTimeout()
{
    // np1000 vendor (decomp @ 0x466690): the battery-warning state machine.
    // The tree's QMessageBox/pa->alert flow is REPLACED by the vendor's
    // rate-limited NMMessageDialog GBK warnings + np1100_Shutdown auto-
    // shutdown + the bat==100 "充电完成!" charge-complete flow.
    *m_ps_last = *m_ps;
    *m_ps = PowerStatusManager::readStatus();

    if ( m_ps->acStatus() != m_ps_last->acStatus() )
        m_screensaver->powerStatusChanged( *m_ps );

    if ( m_ps->acStatus() == PowerStatus::Online ) {
        // the vendor does NOT return here — it resets the two low-battery
        // counters and falls through (bat is ~100 when charging -> the
        // bat==100 path handles it).
        s_np1100CriticalTicks = 0;
        s_np1100VeryLowTicks = 0;
    }

    int bat = m_ps->batteryPercentRemaining();

    if ( bat <= m_powerVeryLow ) {
        // vendor @0x4667c4: increment, then test the new value (slti 13)
        s_np1100CriticalTicks++;
        s_np1100ChargedTicks = 0;
        if ( s_np1100CriticalTicks > 12 || s_np1100VeryLowTicks > 10 ) {
            s_np1100CriticalTicks = 0;
            NMMessageDialog::information( 0,
                gbkMessage( "\xb5\xe7\xb3\xd8\xb5\xe7\xc1\xbf\xb5\xcd\x2c"
                           "\xc7\xeb\xbc\xb0\xca\xb1\xb3\xe4\xb5\xe7\x21" ),
                3000, 0xdc, 0x7c );
            Global::OpenLEDLight_One( -1 );
        }
        if ( bat <= m_powerCritical ) {
            s_np1100ChargedTicks = 0;
            s_np1100VeryLowTicks++;
            if ( s_np1100VeryLowTicks > 12 ) {
                NMMessageDialog::information( 0,
                    gbkMessage( "\xb5\xe7\xb3\xd8\xb5\xe7\xc1\xbf\xb5\xcd\x2c"
                               "\xc7\xeb\xbc\xb0\xca\xb1\xb3\xe4\xb5\xe7\x21" ),
                    3000, 0xdc, 0x7c );
                Global::OpenLEDLight_One( -1 );
                puts( " =========== shutdown ============ " );
                s_np1100VeryLowTicks = 0;
                QTimer::singleShot( 3000, this, SLOT( np1100_Shutdown() ) );
            }
        }
        s_np1100ChargedDone = 0;
        return;
    }
    if ( m_powerCritical < bat && bat < 100 ) {
        // normal range — reset ALL the counters.
        s_np1100VeryLowTicks = 0;
        s_np1100CriticalTicks = 0;
        s_np1100ChargedDone = 0;
        s_np1100ChargedTicks = 0;
        return;
    }
    if ( bat == 100 ) {
        s_np1100VeryLowTicks = 0;
        s_np1100CriticalTicks = 0;
        s_np1100ChargedTicks++;          // vendor @0x466a9c: slti 2 on the new value
        if ( s_np1100ChargedTicks > 1 ) {
            s_np1100ChargedTicks = 0;
            // vendor shape (2026-12-21, disassembly @0x466abc): return at once
            // if the warning was already shown; every later exit sets the flag.
            if ( s_np1100ChargedDone )
                return;
            // the vendor shows "充电完成!" only when neplayer is NOT
            // running (OProcess::processPID < 1 — libopiecore2).
            if ( Opie::Core::OProcess::processPID( "neplayer" ) > 0 ) {
                s_np1100ChargedDone = 1;
                return;
            }
            // The vendor gate: skip while EITHER dialog has widget_state
            // bit 2 (testWState(4)). Both are complete types here
            // (nmqusbmsgbox.h / nmmessagedialog.h) — single inheritance
            // chains up to QWidget. vendor 0x466b54: both pointers are read
            // through qApp (== this at runtime), not this (2026-12-18); the
            // second one only after the first test.
            ServerApplication *sa = static_cast<ServerApplication*>( qApp );
            if ( sa->m_usbMsgBox &&
                 static_cast<QWidget*>( sa->m_usbMsgBox )->testWState( 4 ) ) {
                s_np1100ChargedDone = 1;
                return;
            }
            if ( sa->m_usbDlg1 &&
                 static_cast<QWidget*>( sa->m_usbDlg1 )->testWState( 4 ) ) {
                s_np1100ChargedDone = 1;
                return;
            }
            NMMessageDialog::information( 0,
                gbkMessage( "\xb3\xe4\xb5\xe7\xcd\xea\xb3\xc9\x21" ),
                3000, 0xdc, 0x7c );
            Global::OpenLEDLight_One( -1 );
            s_np1100ChargedDone = 1;
            return;
        }
    }
    else {
        s_np1100CriticalTicks = 0;
        s_np1100VeryLowTicks = 0;
        s_np1100ChargedTicks = 0;
    }
}

/* np1000: broadcast the auto-shutdown event. NMQShutDown receives
   QPE/System NP1000_shutdown(int) and shows the shutdown countdown; its
   hide() re-emits the same message. apmTimeout's critical-battery path
   fires this via QTimer::singleShot(3000, this, "np1100_Shutdown()"). */
void ServerApplication::np1100_Shutdown()
{
    QCopEnvelope e( "QPE/System", "NP1000_shutdown(int)" );
    e << 1;
}

/* np1000: reload the LCD "light" settings from the "apm" config. Light/
   Brightness + Light/Contrast are applied to the panel through GenuineIntel's
   raw /dev/fb ioctls; the Battery/AC Dim + LightOff defaults are ensured.
   Decoded from vendor qpe @0x467d20 (Ghidra decomp). */
void ServerApplication::reloadNp1000_light()
{
    Config cfgLight( "apm", Config::User );
    cfgLight.setGroup( "Light" );
    int brightness = cfgLight.readNumEntry( "Brightness", 64 );
    int contrast   = cfgLight.readNumEntry( "Contrast", 53 );
    Opie::Core::Internal::GenuineIntel *gi =
        static_cast<Opie::Core::Internal::GenuineIntel *>( ODevice::inst() );
    gi->setNp1000Contrast( contrast );
    gi->setNp1000Brightness( brightness );

    Config cfg( "apm", Config::User );
    cfg.setGroup( "Battery" );
    int dim      = cfg.readNumEntry( "Dim", -1 );
    int lightOff = cfg.readNumEntry( "LightOff", -1 );
    if ( dim < 0 )      cfg.writeEntry( "Dim", 600 );
    if ( lightOff < 0 ) cfg.writeEntry( "LightOff", 150 );
    cfg.write();
    cfg.setGroup( "AC" );
    dim      = cfg.readNumEntry( "Dim", -1 );
    lightOff = cfg.readNumEntry( "LightOff", -1 );
    if ( dim < 0 )      cfg.writeEntry( "Dim", 600 );
    if ( lightOff < 0 ) cfg.writeEntry( "LightOff", 150 );
    cfg.write();
}

/**********************************************************************
** np1000 vendor reconstruction (np1501 RE, 06-opie round 27z-add53):
**
** usbChange — the np1000 USB cable/mode handler (CABLE-ADD/REMOVE,
** POWER-ADD/REMOVE). Decoded from the vendor decompilation @0x46a494
** (509 lines) + raw disassembly; every script/string below is the
** vendor's EXACT bytes (verified). Three vendor static helpers live in
** the same vendor serverapp.cpp region (all local functions — no dynsym):
**
**   sysScript @0x46253C (right after ServerApplication::shutdown):
**     printf("#%s#\n", cmd); system(cmd);  — the debug+execute wrapper
**     every script goes through.
**   deviceMounted @0x469010: setmntent("/proc/mounts","r") + getmntent
**     loop; matches QFile::decodeName(QCString(ent->mnt_fsname)).left(11)
**     .contains(dev, TRUE). NOTE: left(11) truncates "/dev/mmcblk0"
**     (12 chars) so that probe NEVER matches — a vendor bug, reproduced
**     exactly. The vendor leaks the mount table on a hit (no endmntent
**     before `return 1`); reproduced (2026-12-21; earlier we closed it).
**   np1300_mount_check @0x4671D8: parses /proc/mounts (sscanf format
**     " %s %s %s %s %d %d" — six conversions required) and for every
**     /dev/loop0..8 mount runs sysScript("umount <mnt>;losetup -d
**     /dev/loopN") — loop mounts block the USB mass-storage export, so
**     this runs after entering U-disk mode.
**
** Flow (msg.upper() — five separate upper() calls in the vendor):
**   CABLE-ADD: gate on ChargeWidget->testWState(4); kill flash if
**     AppLauncher::me()->isRunning("flash"); mount probes + udc probe;
**     kill -23 script; then the GBK 您想进入U盘模式? NMMessageDialog
**     (Button0=是/Button1=否, IconInformation) with the screensaver
**     backlight off (m_screensaver->setBacklight(-1)). exec()==0
**     (confirmed): flag=1 + kill -25 script + m_usbMsgBox=0. exec()!=0:
**     flag=0 + mmcwp RW/RO -> ro option + kill -9/umount/modprobe
**     g_file_storage script + NMQUSBMsgBox(0,"",TRUE,0x1003) + exec +
**     np1300_mount_check().
**   CABLE-REMOVE (flag==0): ChargeWidget->reject(); udc/mmcwp probes +
**     the (DEAD — computed, never used) ro-option string;
**     Np1000_mmc_fat_check() disk; rmmod g_file_storage + mount/remount
**     scripts; delete m_usbDlg1.
**   POWER-ADD: nothing (the vendor branch is EMPTY). POWER-REMOVE:
**     ChargeWidget->reject() + delete m_usbDlg1.
**   Tail (every message): CABLE-REMOVE again — reject() + close any
**     lingering m_usbMsgBox (testWState(4)) + flag=0.
**
** The flag @0x6c (m_np1000Slot6c) is an unsigned BYTE (sb/lbu); the
** vendor ctor clears it (sb zero,108 @0x468b4c). CHECK_PTR fires at the vendor's
** serverapp.cpp line 1503 (0x5df).
**********************************************************************/

// np1000 vendor (add53): the debug+execute wrapper @0x46253C is
// sysScript() in nmqpoweroff.cpp (included at the top of this unit; the
// vendor has one copy, shared with NMQPowerOff::timeout).

// np1000 vendor (add54): the desktop-plugin-exported sound flag — defined
// in launcher.cpp (add46); powerChange reads AND clears it (the add46
// comment's "never writes" predates the powerChange decode).
extern bool B_IS_SXC_DESKTOP_SOUND_OPENG;

// np1000 vendor (add54): librecorder's C symbol (unmangled T in
// librecorder.so.1.0.0) — stops the desktop WAV playback.
extern "C" void DestroyPlayWAVfast();

// np1000 vendor (add54): the vendor BSS globals — blackwidget @0x4d3938
// (QWidget*) + the suspend-flow re-entry flag @0x4d3935 (char, sb/lbu).
static QWidget *s_blackWidget = 0;
static char     s_np1000SuspendFlag = 0;

// np1000 vendor (add54): udcInserted @0x462488 — the /proc/jz/udc probe
// (same strings as ChargeWidget::updateStatus): fopen "r" + fscanf "%s" +
// strstr "INSERT" -> bool (sltu). NOTE: the vendor strstr's the buffer
// even when fopen FAILED (uninitialized stack — vendor bug, reproduced).
static bool udcInserted()
{
    char buf[32];
    FILE *f = fopen( "/proc/jz/udc", "r" );
    if ( f ) {
        fscanf( f, "%s", buf );
        fclose( f );
    }
    return strstr( buf, "INSERT" ) != 0;
}

// np1000 vendor (add53): deviceMounted @0x469010 — see the section header
// (the left(11) truncation bug is reproduced; the vendor's hit-path mount-
// table leak is fixed here).
static bool deviceMounted( const char *dev )
{
    FILE *f = setmntent( "/proc/mounts", "r" );
    if ( !f )
        return false;
    struct mntent *ent;
    while ( ( ent = getmntent( f ) ) != 0 ) {
        QString fs = QFile::decodeName( QCString( ent->mnt_fsname ) );
        // vendor quirk (disassembly @0x469204): a hit returns without
        // endmntent(), leaking the mount-table FILE. Kept literal.
        if ( fs.left( 11 ).contains( dev, TRUE ) )
            return true;
    }
    endmntent( f );
    return false;
}

// np1000 vendor (add53): np1300_mount_check @0x4671D8 — see the section
// header. Buffers/formats verbatim (the 3rd %s targets the vendor's
// zero-initialized 12-byte slot region; `mnt` is NOT zeroed by the vendor).
// np1000 vendor (add68 RE): the vendor copies mnt into a FRESH 30-byte
// stack buffer per branch via strcpy (9 distinct buffers at 0x1E stride:
// auStack_130/112/f4/d6/b8/9a/7c/5e/40 — the vendor-only strcpy import!)
// and builds the QString from THAT buffer; the add53 normalization
// (arg(mnt,0) implicit) had dropped the strcpy. Also the command goes
// out via QString::ascii() (vendor slot 0x4d35c4), not latin1(). The
// larger vendor-shaped body also keeps the function OUT-OF-LINE (the
// add53 body got inlined into usbChange — the 9508B-vs-5880B sweep
// delta); no-match falls straight to the next fgets (verified: the
// final strcmp's bnez targets the fgets loop head, no ascii/sysScript).
// np1000 vendor (add95 RE): the vendor keeps np1300_mount_check OUT OF
// LINE (usbChange calls it through a direct internal GOT address, @0x4671D8
// in the vendor). gcc -O2 inlines this single-caller static into
// usbChange (tree usbChange 0x25dc vs vendor 0x16f8). noinline reproduces
// the vendor's call boundary.
static void __attribute__((noinline)) np1300_mount_check()
{
    printf( "#######%s#######\n", "void np1300_mount_check()" );
    // vendor (2026-12-21, disassembly @0x4671d8): the arrays are zeroed
    // whole (memset 250/100/30; type is 10 bytes, zeroed inline), and each
    // branch builds its command as an initialised local and runs it there.
    // The vendor frame (848 bytes) holds nine distinct 30-byte copies of the
    // mount point, one per branch, so they are declared together here (with
    // per-branch scoped arrays gcc shares one slot: frame 608). Left: the
    // vendor places the nine above line/opts in the frame, ours below (22
    // diff lines, stack offsets only).
    char line[250] = { 0 };
    char opts[100] = { 0 };
    char dev[30] = { 0 };
    char mnt[30];            // vendor acStack_2ac (not zeroed)
    char type[10] = { 0 };
    char mp0[30], mp1[30], mp2[30], mp3[30], mp4[30], mp5[30], mp6[30], mp7[30], mp8[30];
    int d1 = 0, d2 = 0;
    FILE *f = fopen( "/proc/mounts", "r" );
    if ( !f )
        return;
    while ( fgets( line, 250, f ) ) {
        if ( sscanf( line, " %s %s %s %s %d %d",
                     dev, mnt, type, opts, &d1, &d2 ) != 6 )
            continue;
        if ( !strcmp( dev, "/dev/loop0" ) ) {
            strcpy( mp0, mnt );
            QString cmd = QString( "umount %1;losetup -d /dev/loop0" ).arg( QString( mp0 ), 0 );
            sysScript( cmd.ascii() );
        } else if ( !strcmp( dev, "/dev/loop1" ) ) {
            strcpy( mp1, mnt );
            QString cmd = QString( "umount %1;losetup -d /dev/loop1" ).arg( QString( mp1 ), 0 );
            sysScript( cmd.ascii() );
        } else if ( !strcmp( dev, "/dev/loop2" ) ) {
            strcpy( mp2, mnt );
            QString cmd = QString( "umount %1;losetup -d /dev/loop2" ).arg( QString( mp2 ), 0 );
            sysScript( cmd.ascii() );
        } else if ( !strcmp( dev, "/dev/loop3" ) ) {
            strcpy( mp3, mnt );
            QString cmd = QString( "umount %1;losetup -d /dev/loop3" ).arg( QString( mp3 ), 0 );
            sysScript( cmd.ascii() );
        } else if ( !strcmp( dev, "/dev/loop4" ) ) {
            strcpy( mp4, mnt );
            QString cmd = QString( "umount %1;losetup -d /dev/loop4" ).arg( QString( mp4 ), 0 );
            sysScript( cmd.ascii() );
        } else if ( !strcmp( dev, "/dev/loop5" ) ) {
            strcpy( mp5, mnt );
            QString cmd = QString( "umount %1;losetup -d /dev/loop5" ).arg( QString( mp5 ), 0 );
            sysScript( cmd.ascii() );
        } else if ( !strcmp( dev, "/dev/loop6" ) ) {
            strcpy( mp6, mnt );
            QString cmd = QString( "umount %1;losetup -d /dev/loop6" ).arg( QString( mp6 ), 0 );
            sysScript( cmd.ascii() );
        } else if ( !strcmp( dev, "/dev/loop7" ) ) {
            strcpy( mp7, mnt );
            QString cmd = QString( "umount %1;losetup -d /dev/loop7" ).arg( QString( mp7 ), 0 );
            sysScript( cmd.ascii() );
        } else if ( !strcmp( dev, "/dev/loop8" ) ) {
            strcpy( mp8, mnt );
            QString cmd = QString( "umount %1;losetup -d /dev/loop8" ).arg( QString( mp8 ), 0 );
            sysScript( cmd.ascii() );
        }
    }
    fclose( f );
}

void ServerApplication::usbChange( const QString &msg )
{
    // Vendor @0x46a494: the banner prints the raw message + the vendor's
    // own signature (their debug style — same as showBattery/etc.).
    printf( "#####%s####%s#######\n", msg.ascii(),
            "void ServerApplication::usbChange(const QString&)" );

    QString cmd = " ";    // vendor local_84 — the script accumulator

    // np1000 vendor (add95): the vendor tests `upper() == "CABLE-ADD"` and
    // branches on the negation (operator== @ the entry compare); the
    // `!=` spelling would call operator!=, which Qt 2.3 has only out of
    // line — the == form reproduces the vendor's single compare.
    if ( !( msg.upper() == "CABLE-ADD" ) ) {
        // ---------- CABLE-REMOVE / POWER-* ----------
        if ( msg.upper() == "CABLE-REMOVE" && m_np1000Slot6c == 0 ) {
            ChargeWidget::instance()->reject();

            char udcBuf[30];              // vendor acStack_78
            FILE *f = fopen( "/proc/jz/mmc", "r" );
            if ( f ) { fscanf( f, "%s", udcBuf ); fclose( f ); }

            // The vendor builds a read-only option string here but NEVER
            // uses it downstream in this branch (dead code — reproduced).
            QString roOpt = " ";          // vendor local_80
            char wpBuf[34];               // vendor acStack_5a
            f = fopen( "/proc/jz/mmcwp", "r" );
            if ( !f ) {
                roOpt = "  ";
            } else {
                fscanf( f, "%s", wpBuf );
                fclose( f );
                if ( strstr( wpBuf, "RW" ) )
                    roOpt = "  ";
                else if ( strstr( wpBuf, "RO" ) )
                    roOpt = " -r ";
            }

            QString disk = Global::Np1000_mmc_fat_check();

            if ( !strstr( udcBuf, "INSERT" ) ) {
                sysScript( "rmmod g_file_storage; \t\t\t   rmmod jz4740_udc " );
                if ( !deviceMounted( "/dev/ssfdc1" ) )
                    sysScript( " mount -t vfat -o codepage=936,iocharset=cp936 /dev/ssfdc1 /mnt/UsrDisk " );
                else
                    sysScript( " mount -o remount /mnt/UsrDisk  " );
            } else {
                sysScript( "rmmod g_file_storage; \t\t\t   rmmod jz4740_udc  " );
                if ( !deviceMounted( "/dev/mmcblk0" ) ) {
                    if ( disk != "" ) {
                        QString s = QString::fromLatin1(
                            " mount -t vfat -o codepage=936,iocharset=cp936 ", -1 );
                        s += disk;
                        QString s2 = s;
                        s2 += QString::fromLatin1( " /mnt/mmc ", -1 );
                        sysScript( s2.latin1() );
                    }
                } else {
                    sysScript( " mount -o remount /mnt/mmc  " );
                }
                if ( !deviceMounted( "/dev/ssfdc1" ) )
                    sysScript( " mount -t vfat -o codepage=936,iocharset=cp936 /dev/ssfdc1 /mnt/UsrDisk " );
                else
                    sysScript( " mount -o remount /mnt/UsrDisk  " );
            }
            if ( m_usbDlg1 ) { delete m_usbDlg1; m_usbDlg1 = 0; }
        }
        else if ( msg.upper() == "POWER-ADD" ) {
            // The vendor branch is EMPTY — nothing happens.
        }
        else if ( msg.upper() == "POWER-REMOVE" ) {
            ChargeWidget::instance()->reject();
            if ( m_usbDlg1 ) { delete m_usbDlg1; m_usbDlg1 = 0; }
        }
    }
    else {
        // ---------- CABLE-ADD ----------
        // Gate: skip everything while the ChargeWidget dialog is visible
        // (widget_state bit 2 — the apmTimeout/powerChange pattern).
        if ( ChargeWidget::instance()->testWState( 4 ) )
            return;

        if ( AppLauncher::me()->isRunning( "flash" ) )
            sysScript( " killall flash " );

        bool ssfdc1  = deviceMounted( "/dev/ssfdc1" );
        bool mmcblk0 = deviceMounted( "/dev/mmcblk0" );

        char udcBuf[34];              // vendor acStack_5a
        FILE *f = fopen( "/proc/jz/mmc", "r" );
        if ( f ) { fscanf( f, "%s", udcBuf ); fclose( f ); }

        if ( ssfdc1 )
            cmd = "kill -23   `fuser  -m /mnt/UsrDisk`; ";
        cmd += " killall -23  nflash  flash dc dv  sfcplayer gbcplayer nesplayer driller bomberclone mame;";
        if ( strstr( udcBuf, "INSERT" ) && mmcblk0 )
            cmd += " kill -23  `fuser -m /mnt/mmc` ";
        sysScript( cmd.latin1() );

        if ( m_usbMsgBox ) { delete m_usbMsgBox; m_usbMsgBox = 0; }
        m_usbMsgBox = new NMMessageDialog( qApp->activeWindow(), TRUE, "", 0x1003 );
        // CHECK_PTR( m_usbMsgBox ) expanded by hand: the vendor's __LINE__
        // is 1503 (0x5df) in its serverapp.cpp, ours differs (2026-12-21).
        qt_check_pointer( m_usbMsgBox == 0, __FILE__, 1503 );
        m_usbMsgBox->setText( gbkMessage(
            "\xc4\xfa\xcf\xeb\xbd\xf8\xc8\xeb\x55\xc5\xcc\xc4\xa3\xca\xbd\x3f" ) );
        m_usbMsgBox->setButton( NMMessageDialog::Button0,
                                gbkMessage( "\xca\xc7" ), 0, 0 );   // 是
        m_usbMsgBox->setButton( NMMessageDialog::Button1,
                                gbkMessage( "\xb7\xf1" ), 0, 0 );   // 否
        m_usbMsgBox->setIcon( NMMessageDialog::IconInformation );
        m_screensaver->setBacklight( -1 );

        if ( m_usbMsgBox->exec() == 0 ) {
            // ----- U-disk mode CONFIRMED -----
            m_np1000Slot6c = 1;
            delete m_usbMsgBox;     // the vendor does NOT null it here
            cmd = " ";
            if ( ssfdc1 )   // vendor 0x46b5ec: ASSIGNMENT (replaces the " "), like the -23 case
                cmd = "kill -25  `fuser -m /mnt/UsrDisk` ; ";
            cmd += " killall  -25  nflash flash dv dc  sfcplayer gbcplayer nesplayer driller bomberclone mame; ";
            if ( strstr( udcBuf, "INSERT" ) && mmcblk0 )
                cmd += " kill -25 `fuser  -m /mnt/mmc` ";
            sysScript( cmd.latin1() );
            m_usbMsgBox = 0;
            // vendor (2026-12-21, emu.py trace): the confirmed path returns
            // here, skipping the CABLE-REMOVE tail below
            return;
        }
        else {
            // ----- declined / closed -----
            m_np1000Slot6c = 0;
            bool mmcblk0b = deviceMounted( "/dev/mmcblk0" );  // vendor re-checks
            QString roOpt = " ";
            char wpBuf[30];           // vendor acStack_78
            f = fopen( "/proc/jz/mmcwp", "r" );
            if ( !f ) {
                roOpt = " ro=0,0 ";
            } else {
                fscanf( f, "%s", wpBuf );
                fclose( f );
                if ( strstr( wpBuf, "RW" ) )
                    roOpt = " ro=0,0 ";
                else if ( strstr( wpBuf, "RO" ) )
                    roOpt = " ro=0,1 ";
            }
            char udcBuf2[34];         // vendor re-reads /proc/jz/mmc
            f = fopen( "/proc/jz/mmc", "r" );
            if ( f ) { fscanf( f, "%s", udcBuf2 ); fclose( f ); }
            /* vendor: cmd = " " is assigned in each arm after the INSERT
               test (the found&&mmcblk0b arm loads " " in a bnez delay slot) */
            if ( !strstr( udcBuf2, "INSERT" ) || !mmcblk0b ) {
                cmd = " ";
                if ( ssfdc1 )
                    cmd += "kill -9 `fuser -m  /mnt/UsrDisk ` ; ";
                cmd += " killall -9  nflash dc dv  sfcplayer  gbcplayer nesplayer  driller  bomberclone mame;  \t\t\t   umount -f /mnt/UsrDisk; \t\t\t   modprobe jz4740_udc udc_debug=0; \t\t\t   modprobe g_file_storage file=/dev/ssfdc1 ";
            } else {
                cmd = " ";
                cmd += " kill -9 `fuser  -m /mnt/mmc `; ";
                if ( ssfdc1 )
                    cmd += " kill -9 `fuser  -m /mnt/UsrDisk`; ";
                QString big = QString::fromLatin1(
                    "killall -9  nflash dc dv  sfcplayer gbcplayer nesplayer driller  bomberclone  mame;  \t\t\t   umount -f /mnt/mmc;  \t\t\t   umount -f /mnt/UsrDisk;  \t\t\t   modprobe jz4740_udc udc_debug=0;  \t\t\t   modprobe g_file_storage file=/dev/ssfdc1,/dev/mmcblk0 ", -1 );
                big += roOpt;
                cmd += big;
            }
            sysScript( cmd.latin1() );
            if ( !m_usbDlg1 ) {
                m_usbDlg1 = new Opie::Ui::NMQUSBMsgBox( 0, "", TRUE, 0x1003 );
                m_usbDlg1->exec();
                np1300_mount_check();
            }
        }
    }

    // Tail: CABLE-REMOVE closes a lingering USB dialog. Reached by the
    // non-ADD messages and by the declined CABLE-ADD path; the confirmed
    // path and the ChargeWidget gate return before it, as in the vendor.
    if ( msg.upper() == "CABLE-REMOVE" ) {
        ChargeWidget::instance()->reject();
        if ( m_usbMsgBox && m_usbMsgBox->testWState( 4 ) ) {
            m_usbMsgBox->close();
            m_np1000Slot6c = 0;
        }
    }
}

/**********************************************************************
** np1000 vendor reconstruction (np1501 RE, 06-opie round 27z-add54):
**
** powerChange — the np1000 power handler ("poweroff"/"suspend"/"resume";
** vendor @0x469270, 355-line decomp — add49 + this round's full decode).
** Every script string is the vendor's EXACT bytes.
**
**   banner printf("#####%s####%s#######", msg.ascii(), signature)
**   gates: m_usbMsgBox/m_usbDlg1 visible (testWState(4)) -> return
**          (the vendor reads qApp+0x68/0x64 — this==qApp)
**   cmd = " " — the vendor's DEAD accumulator (freed at exit, never used)
**   m_np1000Flag3 = TRUE (this+0x9c |= 8 — the suspend tail checks it)
**
**   "poweroff": !udcInserted -> new NMQPowerOff(0,"qpf",TRUE,0) +
**     Global::OpenLEDLight_Cycle(1) + exec; else RECURSE powerChange
**     ("suspend").
**   "resume": puts("...hotplug -> resume...") only.
**   "suspend": the orchestrator —
**     ChargeWidget visible -> accept() (vtable[101]) + return;
**     NMTurnonDisplay::instance(FALSE) busy-flag (m_np1000Busy @0x24 —
**     the vendor derefs WITHOUT a null check) or the re-entry flag set
**     -> return;
**     setListenModel(false); re-entry flag = 1;
**     sysScript(noah_net_power_manager.sh stop_service);
**     if (!udcInserted): the BIG loop — per iteration: stop the desktop
**       WAV (B_IS_SXC flag + DestroyPlayWAVfast + echo 0>/proc/jz/amp +
**       clear), QCop "allNotBusy()" (envelope dtor sends), np1kill ap,
**       usleep(300000), rm /tmp files, opiealarm, fflush(stdout),
**       Config("TurnonSetting",User)/setGroup("Setting")/readNumEntry
**       ("TYPE",0) — TYPE!=0: clear the screen via qt_screen->screenGfx()
**       -> fillRect(0,0,w,h) -> DELETE the gfx (vendor quirk) + recreate
**       the blackwidget (320x240, QColor(0,0,0), showFullScreen);
**       echo 0>/proc/jz/rtc; NMTurnonDisplay::instance(TRUE);
**       m_screensaver->setInterval(-1); /bin/sync; umount /mnt/mmc;
**       first pass only: noah_net_power_manager.sh suspend; blackwidget
**       showFullScreen again; qApp->processEvents(); !udcInserted ->
**       echo 1>/proc/sys/pm/suspend; puts("resume start!!!");
**       setInterval(-1) again; /proc/jz/rtc "rw" fscanf %s + strstr
**       ENABLE -> re-echo rtc + rtcEnabled; open("/dev/rtc",2) +
**       ioctl(0x20007002) + close; !udcInserted -> break the loop;
**       blackwidget->hide(); np1kill ap; rmmod g_file_storage/jz4740_udc;
**       ChargeWidget exec()==1 -> break; firstPass=false.
**     else (cable present): the simple path — same WAV stop + np1kill ap
**       + rmmod; ChargeWidget exec()==1 -> done; else RE-ENTER the big
**       loop.
**     tailCheck: m_np1000Flag3 -> NMTurnonDisplay::instance(FALSE)->exec
**       (its own exec @0x4d357c); !done -> sysScript(noah_net_power_
**       manager.sh resume) — the big loop with rtcEnabled jumps past the
**       tailCheck straight to the common tail after its own resume script.
**     commonTail: QCopEnvelope("QPE/System","resetWifiStatus()") (dtor
**       sends); sysScript(noah_net_service_manager.sh start_net_service
**       telnetd); puts("resume end!!!"); delete the blackwidget; clear
**       the re-entry flag.
**********************************************************************/

void ServerApplication::powerChange( const QString &msg )
{
    printf( "#####%s####%s#######\n", msg.ascii(),
            "void ServerApplication::powerChange(const QString&)" );

    // Gates — the vendor reads qApp+0x68/0x64 (this==qApp: the two usb
    // dialog members); skip while either dialog is visible. Read through
    // qApp as the vendor does (2026-12-18; was this->).
    ServerApplication *sa = static_cast<ServerApplication*>( qApp );
    if ( sa->m_usbMsgBox && sa->m_usbMsgBox->testWState( 4 ) )
        return;
    if ( sa->m_usbDlg1 && sa->m_usbDlg1->testWState( 4 ) )
        return;

    QString cmd = " ";   // vendor local_100 — dead accumulator (never appended)

    m_np1000Flag3 = TRUE;    // vendor: this+0x9c |= 8 — the tail checks it

    if ( msg.lower() == "poweroff" ) {
        if ( !udcInserted() ) {
            NMQPowerOff *w = new NMQPowerOff( 0, "qpf", TRUE, 0 );
            Global::OpenLEDLight_Cycle( 1 );
            w->exec();
        } else {
            powerChange( "suspend" );   // the vendor recurses with "suspend"
        }
        return;
    }

    if ( msg.lower() == "suspend" ) {
        if ( ChargeWidget::instance()->testWState( 4 ) ) {
            // vtable[101] = QDialog::accept (friend); instance() is called
            // again here, as in the vendor (0x469478).
            ChargeWidget::instance()->accept();
            return;
        }
        NMTurnonDisplay *tnd = NMTurnonDisplay::instance( FALSE );
        // The vendor derefs without a null check — reproduced.
        if ( tnd->m_np1000Busy || s_np1000SuspendFlag )
            return;
        setListenModel( false );
        s_np1000SuspendFlag = 1;
        sysScript( QString( "/sbin/noah_net_power_manager.sh stop_service " ).ascii() );   // vendor: via a QString temporary

        bool rtcEnabled = false;     // vendor local_48
        bool done = false;           // vendor bVar1
        bool firstPass = true;       // vendor local_44
        bool simple = udcInserted(); // vendor: check() picks the path
        for ( ;; ) {
            if ( simple ) {
                // ---------- simple path (cable present at entry) ----------
                if ( B_IS_SXC_DESKTOP_SOUND_OPENG ) {
                    DestroyPlayWAVfast();
                    sysScript( "echo 0 > /proc/jz/amp" );
                    B_IS_SXC_DESKTOP_SOUND_OPENG = 0;
                }
                sysScript( "np1kill ap" );
                sysScript( "rmmod g_file_storage;rmmod jz4740_udc" );
                if ( ChargeWidget::instance()->exec() == 1 ) {
                    done = true;
                    break;           // -> tailCheck
                }
                simple = false;      // vendor: goto the big loop
                continue;
            }
            // ---------- the big suspend/resume loop ----------
            if ( B_IS_SXC_DESKTOP_SOUND_OPENG ) {
                DestroyPlayWAVfast();
                sysScript( "echo 0 > /proc/jz/amp" );
                B_IS_SXC_DESKTOP_SOUND_OPENG = 0;
            }
            // The vendor's env+Config live to the iteration end (~Config
            // @296 then ~env @298; break paths destroy them at 300/301) —
            // loop-body scope reproduces that (reverse destruction order).
            QCopEnvelope env( "QPE/System", "allNotBusy()" );   // dtor sends
            sysScript( " np1kill  ap  " );
            usleep( 300000 );
            sysScript( " rm -rf  /tmp/subtitle~  /tmp/playlist~  /tmp/*.wav  /tmp/*.png " );
            sysScript( " /opt/QtPalmtop/bin/opiealarm  " );
            fflush( stdout );
            Config config( "TurnonSetting", Config::User );
            config.setGroup( "Setting" );
            int n = config.readNumEntry( "TYPE", 0 );
            if ( n != 0 ) {
                // Clear the screen via the QScreen backend — screenGfx(),
                // fillRect(0,0,w,h), then DELETE the gfx (vendor quirk —
                // reproduced; w/h = qt_screen->width()/height() = the
                // vendor's [qt_screen+0x41c]/[qt_screen+0x424] reads).
                if ( qt_screen ) {
                    QGfx *g = qt_screen->screenGfx();
                    g->fillRect( 0, 0, qt_screen->width(), qt_screen->height() );
                    delete g;
                }
                if ( s_blackWidget ) { delete s_blackWidget; s_blackWidget = 0; }
                s_blackWidget = new QWidget( 0, "blackwidget", 0 );
                s_blackWidget->resize( 320, 240 );
                s_blackWidget->setBackgroundColor( QColor( 0, 0, 0 ) );
                s_blackWidget->showFullScreen();
            }
            sysScript( "echo  0 > /proc/jz/rtc " );
            NMTurnonDisplay::instance( TRUE );
            m_screensaver->setInterval( -1 );
            sysScript( " /bin/sync " );
            sysScript( "umount /mnt/mmc" );
            if ( firstPass )
                sysScript( "/sbin/noah_net_power_manager.sh suspend" );
            if ( s_blackWidget )
                s_blackWidget->showFullScreen();
            qApp->processEvents();
            if ( !udcInserted() )
                sysScript( " echo 1 > /proc/sys/pm/suspend  " );
            puts( "======================== resume start!!! =========== " );
            m_screensaver->setInterval( -1 );
            char rtcBuf[30] = { 0 };    // vendor: 30 bytes zeroed inline (7 sw + sh), then fscanf %s
            FILE *f = fopen( "/proc/jz/rtc", "rw" );
            if ( f ) {
                fscanf( f, "%s", rtcBuf );
                /* vendor: strstr first, then fclose in each arm */
                if ( strstr( rtcBuf, "ENABLE" ) ) {
                    fclose( f );
                    sysScript( "echo  0 > /proc/jz/rtc " );
                    rtcEnabled = true;
                } else {
                    fclose( f );
                    rtcEnabled = false;
                }
            }
            int fd = open( "/dev/rtc", 2 );   // O_RDWR — the vendor's raw 2
            if ( fd > -1 ) {
                ioctl( fd, 0x20007002 );
                close( fd );
            }
            if ( !udcInserted() )
                break;
            if ( s_blackWidget )
                s_blackWidget->hide();
            sysScript( "np1kill ap" );
            sysScript( "rmmod g_file_storage;rmmod jz4740_udc" );
            if ( ChargeWidget::instance()->exec() == 1 )
                break;
            firstPass = false;
        }   // ~config, ~env here (vendor: 296/298 continue, 300/301 exit)
        if ( rtcEnabled ) {
            sysScript( "/sbin/noah_net_power_manager.sh resume " );
            goto commonTail;    // the vendor falls past the tailCheck
        }
        // else: done stays false -> tailCheck
        // tailCheck (vendor LAB_0046a160):
        if ( m_np1000Flag3 )
            NMTurnonDisplay::instance( FALSE )->exec();
        if ( !done )
            sysScript( "/sbin/noah_net_power_manager.sh resume " );
    commonTail:
        QCopEnvelope( "QPE/System", "resetWifiStatus()" );   // dtor sends
        sysScript( "/sbin/noah_net_service_manager.sh  start_net_service telnetd" );
        puts( "======================== resume end!!! =========== " );
        if ( s_blackWidget ) { delete s_blackWidget; s_blackWidget = 0; }
        s_np1000SuspendFlag = 0;
    }
    else if ( msg.lower() == "resume" ) {
        puts( "======================= hotplug -> resume ==== " );
    }
}

/* np1000 "listen model" = battery power-save mode. ON: backlight off
   (setBacklight 0), read Battery LightOff/Dim into the temps; if they were
   set, clear them (Battery + AC groups) and broadcast setScreenSaverInterval
   (-1). OFF: restore backlight (setBacklight -3); if the temps are set, write
   them back (Battery + AC), broadcast setScreenSaverInterval(-1), then clear
   the temps. Decoded from vendor qpe @0x464ae4 (Ghidra decomp). */
void ServerApplication::setListenModel(bool on)
{
    if ( on ) {
        QCopEnvelope e( "QPE/System", "setBacklight(int)" );
        e << 0;
        Config cfg( "apm", Config::User );
        cfg.setGroup( "Battery" );
        iTmpLightOff = cfg.readNumEntry( "LightOff", 150 );
        iTmpDim      = cfg.readNumEntry( "Dim", 600 );
        printf( "-------iTmpLightOff=%d---------------\n", iTmpLightOff );
        printf( "-------iTmpDim=%d---------------\n", iTmpDim );
        if ( iTmpLightOff >= 1 || iTmpDim >= 1 ) {
            cfg.writeEntry( "LightOff", 0 );
            cfg.writeEntry( "Dim", 0 );
            cfg.setGroup( "AC" );
            cfg.writeEntry( "LightOff", 0 );
            cfg.writeEntry( "Dim", 0 );
            cfg.write();
            QCopEnvelope e2( "QPE/System", "setScreenSaverInterval(int)" );
            e2 << -1;
        }
    } else {
        QCopEnvelope e( "QPE/System", "setBacklight(int)" );
        e << -3;
        Config cfg( "apm", Config::User );
        cfg.setGroup( "Battery" );
        if ( iTmpLightOff > 0 || iTmpDim > 0 ) {
            cfg.writeEntry( "LightOff", iTmpLightOff );
            cfg.writeEntry( "Dim", iTmpDim );
            cfg.setGroup( "AC" );
            cfg.writeEntry( "LightOff", iTmpLightOff );
            cfg.writeEntry( "Dim", iTmpDim );
            cfg.write();
            printf( "-------SaveBatteryConfig=%d-----%d-----------\n",
                    iTmpLightOff, iTmpDim );
            QCopEnvelope e2( "QPE/System", "setScreenSaverInterval(int)" );
            e2 << -1;
        }
        iTmpDim      = -1;
        iTmpLightOff = -1;
    }
}

void ServerApplication::systemMessage( const QCString& msg,
                                       const QByteArray& data )
{
    QDataStream stream ( data, IO_ReadOnly );

    if ( msg == "setScreenSaverInterval(int)" ) {
        int time;
        stream >> time;
        m_screensaver-> setInterval( time );
    }
    else if ( msg == "setScreenSaverIntervals(int,int,int)" ) {
        int t1, t2, t3;
        stream >> t1 >> t2 >> t3;
        m_screensaver-> setIntervals( t1, t2, t3 );
    }
    else if ( msg == "setBacklight(int)" ) {
        int bright;
        stream >> bright;
        m_screensaver-> setBacklight( bright );
    }
    else if ( msg == "setScreenSaverMode(int)" ) {
        int mode;
        stream >> mode;
        m_screensaver-> setMode ( mode );
    }
    else if ( msg == "reloadPowerWarnSettings()" ) {
        reloadPowerWarnSettings();
    }
    else if ( msg == "reloadNp1000_light()" ) {
        reloadNp1000_light();
    }
    else if ( msg == "setDisplayState(int)" ) {
        int state;
        stream >> state;
        m_screensaver-> setDisplayState ( state != 0 );
    }
    else if ( msg == "suspend()" ) {
        emit power();
    }
    else if ( msg == "sendBusinessCard()" ) {
        QString card = ::getenv ( "HOME" );
        card += "/Applications/addressbook/businesscard.vcf";

        if ( QFile::exists( card ) ) {
            QCopEnvelope e ( "QPE/Obex", "send(QString,QString,QString)" );
            QString mimetype = "text/x-vCard";
            e << tr( "business card" ) << card << mimetype;
        }
    }
    // np1000 vendor (add55 RE): the dispatch tail below is vendor-only —
    // upstream Opie stops at sendBusinessCard(). Branch order = the
    // vendor's strcmp chain (systemMessage decomp @0x46bb8c; every
    // message string verified in .rodata). The vendor ALSO moved
    // setListenModel(int) from its upstream position (after
    // reloadNp1000_light()) into this block — RE add55.
    else if ( msg == "setMouseMount(QString)" ) {
        QString s;
        stream >> s;
        if ( s.lower().compare( "on" ) == 0 ) {
            QCopEnvelope e( "QPE/Card", "setMouseMount(QString)" );
            e << QString( "on" );
        }
        else if ( s.lower().compare( "off" ) == 0 ) {
            QCopEnvelope e( "QPE/Card", "setMouseMount(QString)" );
            e << QString( "off" );
        }
    }
    else if ( msg == "setKeyboardMount(QString)" ) {
        QString s;
        stream >> s;
        if ( s.lower().compare( "on" ) == 0 ) {
            QCopEnvelope e( "QPE/Card", "setKeyboardMount(QString)" );
            e << QString( "on" );
        }
        else if ( s.lower().compare( "off" ) == 0 ) {
            QCopEnvelope e( "QPE/Card", "setKeyboardMount(QString)" );
            e << QString( "off" );
        }
    }
    else if ( msg == "usb(QString)" ) {
        QString s;
        stream >> s;
        usbChange( s );
    }
    else if ( msg == "net(QString,QString)" ) {
        QString s1, s2;
        stream >> s1 >> s2;
        QCopEnvelope e( "QPE/Card", "setNetMount(QString,QString)" );
        e << s1 << s2;
    }
    else if ( msg == "setJoystick(QString)" ) {
        // the vendor reads the payload and drops it — no action
        QString s;
        stream >> s;
    }
    else if ( msg == "NP1000_shutdown(int)" ) {
        int i;
        stream >> i;
        puts( "**********************  suspend !!!!! " );
        powerChange( "suspend" );
    }
    else if ( msg == "power(QString)" ) {
        QString s;
        stream >> s;
        powerChange( s );
    }
    else if ( msg == "setListenModel(int)" ) {
        int m;
        stream >> m;
        // np1000 vendor (add102 RE, systemMessage @0x46bb8c): two call sites —
        // m == 1 -> setListenModel(true), else -> setListenModel(false) —
        // rather than one call with the comparison as the argument.
        if ( m == 1 )
            setListenModel( true );
        else
            setListenModel( false );
    }
    else if ( msg == "test()" ) {
        // the vendor's test dialog: a HEAP QMessageBox that is never
        // deleted (the leak is reproduced); caption = the GBK bytes of
        // "测试", text = 17 x 'A'; f = WStyle_StaysOnTop | WType_Modal |
        // WType_TopLevel = 0x1003; buttons Yes|Default / No|Escape with
        // their texts re-set to "Yes"/"No".
        QMessageBox* box = new QMessageBox( "\xb2\xe2\xca\xd4",
                                            "AAAAAAAAAAAAAAAAA",
                                            QMessageBox::NoIcon,
                                            QMessageBox::Yes | QMessageBox::Default,
                                            QMessageBox::No | QMessageBox::Escape,
                                            0, qApp->activeWindow(), "pmb", TRUE,
                                            WStyle_StaysOnTop | WType_Modal | WType_TopLevel );
        box->setButtonText( QMessageBox::Yes, "Yes" );
        box->setButtonText( QMessageBox::No, "No" );
        box->exec();
    }
    else if ( msg == "exitCharge()" ) {
        m_np1000Flag3 = FALSE;
        ChargeWidget::instance()->accept();
        m_screensaver->setInterval( -1 );
    }
    else if ( msg == "test2()" ) {
        ChargeWidget::instance()->accept();
    }
    else if ( msg == "test3()" ) {
        ChargeWidget::instance()->reject();
    }
}

void ServerApplication::reloadPowerWarnSettings ( )
{
    Config cfg ( "apm" );
    cfg. setGroup ( "Warnings" );

    // np1000 vendor (audit 2026-12-15, reloadPowerWarnSettings @0x466364): the
    // checkinterval default is 5000 ms, not 10 s. This is the source of the
    // vendor's 5 s apmTimeout reads (the battery poll seen in the scenario traces).
    int iv = cfg. readNumEntry ( "checkinterval", 5000 );

    m_apm_timer-> stop ( );
    if ( iv )
        m_apm_timer-> start ( iv );

    m_powerVeryLow  = cfg. readNumEntry ( "powerverylow", 10 );
    m_powerCritical = cfg. readNumEntry ( "powervcritical", 5 );
}

void ServerApplication::launcherMessage( const QCString & msg, const QByteArray & data )
{
    QDataStream stream ( data, IO_ReadOnly );

    if ( msg == "deviceButton(int,int,int)" ) {
        int keycode, press, autoRepeat;
        stream >> keycode >> press >> autoRepeat;

        kf->checkButtonAction ( true, keycode, press, autoRepeat );
    }
    else if ( msg == "keyRegister(int,QCString,QCString)" ) {
        int k;
        QCString c, m;
        stream >> k >> c >> m;

        kf -> registerKey( QCopKeyRegister(k, c, m) );
    }
}


bool ServerApplication::screenLocked()
{
    return loggedin == 0;
}

void ServerApplication::login(bool at_poweron)
{
    // np1000 vendor (add45 RE, decomp @ 0x465fe8): the MultiauthPassword
    // authentication is REMOVED (the vendor qpe links no libopiesecurity2 and
    // has no Security symbols). The vendor login = loggedin check +
    // terminateBuiltin("calibrate") + loggedin=1 + QPE/Desktop unlocked()
    // envelope — strings byte-verified. at_poweron is unused (as in the
    // vendor: the decompiled login never reads the parameter).
    if ( !loggedin ) {
        Global::terminateBuiltin("calibrate"); // No tr
        loggedin=1;
#ifndef QT_NO_COP
        QCopEnvelope e( "QPE/Desktop", "unlocked()" );
#endif
    }
}

#if defined(QPE_HAVE_TOGGLELIGHT)
#include <qtopia/config.h>

#include <sys/ioctl.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <linux/ioctl.h>
#include <time.h>
#endif

namespace {
    void execAutoStart(const QDateTime& suspendTime ) {
        QString appName;
        int delay;
        QDateTime now = QDateTime::currentDateTime();

        Config cfg( "autostart" );
        cfg.setGroup( "AutoStart" );
        appName = cfg.readEntry( "Apps", "" );
        delay = cfg.readNumEntry( "Delay", 0  );

        // If the time between suspend and resume was longer then the
        // value saved as delay, start the app
        if ( suspendTime.secsTo( now ) >= ( delay * 60 ) && !appName.isEmpty() ) {
            QCopEnvelope e( "QPE/System", "execute(QString)" );
            e << QString( appName );
        }
    }
}


void ServerApplication::togglePower()
{
    static bool excllock = false;

    if ( excllock )
        return ;

    excllock = true;

    bool wasloggedin = loggedin;
    loggedin = 0;
    m_suspendTime = QDateTime::currentDateTime();

    // np1000 vendor (add45 RE): the MultiauthPassword::needToAuthenticate
    // blackout block is REMOVED (no libopiesecurity2 / no Security symbols in
    // the vendor qpe).

    ODevice::inst ( )-> suspend ( );

    ServerApplication::switchLCD ( true ); // force LCD on without slow qcop call
    QWSServer::screenSaverActivate ( false );

    {
        QCopEnvelope( "QPE/Card", "mtabChanged()" ); // might have changed while asleep
    }

    if ( wasloggedin )
        login ( true );

    execAutoStart(m_suspendTime);
    //qcopBridge->closeOpenConnections();

    excllock = false;
}

void ServerApplication::toggleLight()
{
#ifndef QT_NO_COP
    QCopEnvelope e("QPE/System", "setBacklight(int)");
    e << -2; // toggle
#endif
}


/*
 * We still listen to key events but handle them in
 * a special class
 */

bool ServerApplication::eventFilter( QObject *o, QEvent *e) {
    if ( e->type() != QEvent::KeyPress &&
         e->type() != QEvent::KeyRelease )
        return QPEApplication::eventFilter( o, e );

    // np1000 vendor (add74 RE, decompiled @0x464708, 504B vs upstream
    // 216B): the upstream kf->checkButtonAction() direct call is GONE —
    // the vendor routes FUNCTION KEY events through the deviceButton
    // QCop pipeline instead. Keys Key_F1..Key_F20 (0x1030-0x1043) and
    // Key_F32 (0x104f) are SWALLOWED (return true for both press and
    // release); on KeyPress the vendor re-broadcasts them as
    // deviceButton(int,int,int) << k << 1 << 0 on QPE/Desktop — the same
    // message the libqpe QWS key path sends (qpeapplication.cpp:1187/
    // 1219: keycode, is_press, is_auto_repeat). The receivers are
    // Server::desktopMessage's deviceButton handler (server.cpp:851,
    // increment X) and ServerApplication::launcherMessage
    // (serverapp.cpp:1376 — which feeds kf->checkButtonAction, so the
    // button-action machinery still sees the keys, via the QCop
    // loopback). The release broadcast is deliberately absent — the
    // (1, 0) = is_press/is_auto_repeat pair is hardcoded for presses.
    // Branch shape verified against the raw codegen: k==F32 (beq 0x104f)
    // short-circuits to the type check first, then slti k,0x1030 → base,
    // then slti k,0x1044 (the k>F20 test) → broadcast/swallow, else
    // base. The vendor re-reads [e+0x10] (lhu a1,16(s4)) for the <<
    // argument — the source re-evaluates ke->key() at the call (the
    // upstream QKeyEvent *ke line kept), NOT a local int k: a first
    // attempt with `int k = ke->key()` gave 496B (-8B) because gcc 4.1.2
    // (a) kept k live in s4 across the ctor calls (no argument reload)
    // and (b) folded `k<F1 || k>F20` into the sub+sliu range-test idiom
    // (addiu k,-0x1030; sltiu k,20). The repeated ke->key() calls defeat
    // both: two separate slti comparisons (the vendor's idiom) + the
    // argument reload → 504B EXACT. The positive test (F32 or F1..F20
    // -> swallow block, else base call at the end) gives the vendor's
    // block order: identical (2026-12-21). The base call is QPEApplication::eventFilter (GOT slot
    // 0x4d270c). The QCopEnvelope block is the upstream sender pattern
    // verbatim (QCopEnvelope(QCString const&, QCString const&) ctor +
    // three QDataStream::operator<<(int) @0x4d2c30 + the SENDING dtor
    // @0x4d2090); the two QCString temporaries ("QPE/Desktop" @0x489814,
    // "deviceButton(int,int,int)" @0x4898B0) die via QGArray::~QGArray
    // @0x4d24a0 after the ctor.
    QKeyEvent *ke = static_cast<QKeyEvent*>( e );
    if ( ke->key() == Qt::Key_F32 ||
         ( ke->key() >= Qt::Key_F1 && ke->key() <= Qt::Key_F20 ) ) {
        if ( e->type() == QEvent::KeyPress ) {
            QCopEnvelope e2( "QPE/Desktop", "deviceButton(int,int,int)" );
            e2 << ke->key() << 1 << 0;
        }
        return true;
    }
    return QPEApplication::eventFilter( o, e );
}

#ifdef Q_WS_QWS
bool ServerApplication::qwsEventFilter( QWSEvent *e )
{
    // np1000 vendor (add45c): the checkMemory() call is removed with the
    // method (the vendor qwsEventFilter == the tree's minus this line —
    // Mouse/Key/base-call verified against the decomp @ 0x4644ec).

    if ( e->type == QWSEvent::Mouse ) {
        QWSMouseEvent *me = (QWSMouseEvent *)e;
        static bool up = TRUE;
        if ( me->simpleData.state&LeftButton ) {
            if ( up ) {
              up = FALSE;
              screenClick(TRUE);
            }
        } else if ( !up ) {
            up = TRUE;
            screenClick(FALSE);
        }
    } else
    if ( e->type == QWSEvent::Key ) {
        QWSKeyEvent * ke = static_cast<QWSKeyEvent*>( e );
        if ( kf->checkButtonAction( false,
                                    ke-> simpleData.keycode,
                                    ke-> simpleData.is_press,
                                    ke-> simpleData.is_auto_repeat ) )
            return true;
    }

    return QPEApplication::qwsEventFilter( e );
}
#endif


/* ### FIXME libqtopia Plugin Safe Mode */

void ServerApplication::showSafeMode()
{
#if 0
    if ( QMessageBox::warning(0, tr("Safe Mode"), tr("<P>A system startup error occurred, "
        "and the system is now in Safe Mode. "
        "Plugins are not loaded in Safe Mode. "
        "You can use the Plugin Manager to "
        "disable plugins that cause system error."), tr("OK"), tr("Plugin Manager..."), 0) == 1 )
    {
        Global::execute( "pluginmanager" );
    }
#endif
}

void ServerApplication::clearSafeMode()
{
#if 0
    // If we've been running OK for a while then we won't bother going into
    // safe mode immediately on the next crash.
    Config cfg( "PluginLoader" );
    cfg.setGroup( "Global" );
    QString mode = cfg.readEntry( "Mode", "Normal" );
    if ( mode == "MaybeSafe" ) {
        cfg.writeEntry( "Mode", "Normal" );
    }
#endif
}


void ServerApplication::shutdown()
{
    if ( type() != GuiServer )
        return;
    ShutdownImpl *sd = new ShutdownImpl( 0, 0, WDestructiveClose );
    connect( sd, SIGNAL(shutdown(ShutdownImpl::Type)),
         this, SLOT(shutdown(ShutdownImpl::Type)) );
    QPEApplication::showWidget( sd );
}

void ServerApplication::shutdown( ShutdownImpl::Type t )
{
    char *opt = 0;

    switch ( t ) {
    case ShutdownImpl::ShutdownSystem:
        opt = "-h";
        // fall through
    case ShutdownImpl::RebootSystem:
        if ( opt == 0 )
            opt = "-r";

        if ( execl( "/sbin/shutdown", "shutdown", opt, "now", ( void* ) 0) < 0 )
            perror("shutdown");
//                      ::syslog ( LOG_ERR, "Erroring execing shutdown\n" );

        break;
    case ShutdownImpl::RestartDesktop:
        restart();
        break;
    case ShutdownImpl::TerminateDesktop:
        prepareForTermination( FALSE );

        // This is a workaround for a Qt bug
        // clipboard applet has to stop its poll timer, or Qt/E
        // will hang on quit() right before it emits aboutToQuit()
        emit aboutToQuit ( );

        quit();
        break;
    }
}

void ServerApplication::restart()
{
    if ( allowRestart ) {

        /*
         * Applets and restart is a problem. Some applets delete
         * their widgets even if ownership gets transfered to the
         * parent (Systray ) but deleting the applet may be unsafe
         * as well ( double deletion ). Some have topLevel widgets
         * and when we dlclose and then delete the widget we will
         * crash and an crash during restart is not nice
         */
#ifdef ALL_APPLETS_ON_THIS_WORLD_ARE_FIXED
        /* same as above */
        emit aboutToQuit();
        prepareForTermination(TRUE);
        doRestart = TRUE;
        quit();
#else
        prepareForTermination( true );
        for ( int fd = 3; fd < 100; fd++ )
        close( fd );
        execl( ( qpeDir() + "/bin/qpe" ).local8Bit(), "qpe", NULL );
        exit( 1 );
#endif
    }
}

void ServerApplication::rereadVolumes()
{
    Config cfg( "qpe" );
    cfg. setGroup ( "Volume" );

    // vendor 0x4658b0/0x465948/0x4659dc (2026-12-18): the defaults are TRUE
    // (li a2,1); ours had the stock FALSE, i.e. silent without a qpe.conf
    // Volume group.
    m_screentap_sound = cfg. readBoolEntry ( "TouchSound", TRUE );
    m_keyclick_sound  = cfg. readBoolEntry ( "KeySound", TRUE );
    m_alarm_sound     = cfg. readBoolEntry ( "AlarmSound", TRUE );
}


// np1000 vendor: checkMemory() and recoverMemory() are compiled (unexported,
// no callers: vendor @0x461c7c `jr ra; nop` and @0x461c84 `jr ra; move
// v0,zero`). QPE_HAVE_MEMALERTER is not defined, so checkMemory() is empty.
// (add45c removed them as "no vendor symbol"; the stripped vendor exports
// only referenced functions.)
void ServerApplication::checkMemory()
{
#if defined(QPE_HAVE_MEMALERTER)
    static bool ignoreNormal=TRUE;
    static bool existingMessage=FALSE;

    if(existingMessage)
    return; // don't show a second message while still on first

    existingMessage = TRUE;
    switch ( memstate ) {
    case MemUnknown:
        break;
    case MemLow:
        memstate = MemUnknown;
        if ( !recoverMemory() ) {
        QMessageBox::warning( 0 , tr("Memory Status"),
            tr("Memory Low\nPlease save data.") );
        ignoreNormal = FALSE;
        }
        break;
    case MemNormal:
        memstate = MemUnknown;
        if ( !ignoreNormal ) {
        ignoreNormal = TRUE;
        QMessageBox::information ( 0 , tr("Memory Status"),
            "Memory OK" );
        }
        break;
    case MemVeryLow:
        memstate = MemUnknown;
        QMessageBox::critical( 0 , tr("Memory Status"),
        tr("Critical Memory Shortage\n"
        "Please end this application\n"
        "immediately.") );
        recoverMemory();
    }
    existingMessage = FALSE;
#endif
}

bool ServerApplication::recoverMemory()
{
    return FALSE;
}


void ServerApplication::keyClick(int , bool press, bool )
{
    if ( press && m_keyclick_sound )
        ODevice::inst() -> playKeySound();

}

void ServerApplication::screenClick(bool press)
{
    if ( press && m_screentap_sound )
        ODevice::inst() -> playTouchSound();
}

void ServerApplication::soundAlarm() {
    if ( me ()->m_alarm_sound )
        ODevice::inst()->playAlarmSound();
}

ServerApplication *ServerApplication::me ( )
{
    return static_cast<ServerApplication*>( qApp );
}

// np1000 vendor: compiled, no callers (vendor @0x461cac: lbu of
// ms_is_starting).
bool ServerApplication::isStarting()
{
    return ms_is_starting;
}

int ServerApplication::exec()
{
    ms_is_starting = true;
    odebug << "Serverapp - exec" << oendl;
    return QPEApplication::exec();
}

#include "serverapp.moc"
// np1000 vendor: NMQPowerOff's moc code is part of this unit (after
// DesktopPowerAlerter's, in the vendor static initializer order).
#include "moc_nmqpoweroff.cpp"
