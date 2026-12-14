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
#include <opie2/oprocess.h>
#include <qtextcodec.h>
#include <stdio.h>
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

    // np1000 vendor (add50): alert() REMOVED — the vendor's
    // DesktopPowerAlerter has no alert symbol (the class is dead: the vendor
    // ctor nulls the dialog members instead of constructing it, and the
    // rewritten apmTimeout uses NMMessageDialog directly).
    void hideEvent( QHideEvent * );
private:
    int currentPriority;
    int alertCount;
};

// np1000 vendor (add50): DesktopPowerAlerter::alert() definition REMOVED
// (no vendor symbol — the class is dead; see the declaration comment).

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
    if ( keycode == Key_F32 ) {
#ifndef QT_NO_COP
        if ( press ) QCopEnvelope e( "QPE/Desktop", "startSync()" );
#endif
        return TRUE;
    }
    if ( keycode == Key_F31 ) {
        if ( press ) emit symbol();
        QWSServer::screenSaverActivate(FALSE);
        return TRUE;
    }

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
    ms_is_starting = true;

    // We know we'll have lots of cached pixmaps due to App/DocLnks
    QPixmapCache::setCacheLimit(512);

    m_ps = new PowerStatus;
    m_ps_last = new PowerStatus;
    // np1000 vendor (add50): the vendor ctor NULLS the two NMQUSBMsgBox
    // dialog members (@0x64/@0x68 — raw-disasm verified: sw zero,100/104)
    // and sets bit 3 of the bitfield int (0x9c |= 8). The tree's
    // `pa = new DesktopPowerAlerter(0)` is REMOVED — the vendor never
    // constructs the alerter (dead class).
    m_usbDlg1 = 0;
    m_usbMsgBox = 0;
    m_np1000Flag3 = 1;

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
static int s_np1100ChargedDone   = 0;   // vendor g+0x3940
static int s_np1100ChargedTicks  = 0;   // vendor g+0x3944
static int s_np1100VeryLowTicks  = 0;   // vendor g+0x3948
static int s_np1100CriticalTicks = 0;   // vendor g+0x394c

// GBK -> Unicode (the same codec pattern as launcher.cpp's gbkMessage —
// the vendor constructs the dialog QStrings from the GBK bytes via
// QTextCodec::toUnicode).
static QString gbkMessage( const char *s )
{
    return QTextCodec::codecForName( "GBK" )->toUnicode( s );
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
        int C = s_np1100CriticalTicks;
        s_np1100CriticalTicks = C + 1;
        s_np1100ChargedTicks = 0;
        if ( C + 1 > 12 || s_np1100VeryLowTicks > 10 ) {
            s_np1100CriticalTicks = 0;
            NMMessageDialog::information( 0,
                gbkMessage( "\xb5\xe7\xb3\xd8\xb5\xe7\xc1\xbf\xb5\xcd\x2c"
                           "\xc7\xeb\xbc\xb0\xca\xb1\xb3\xe4\xb5\xe7\x21" ),
                3000, 0xdc, 0x7c );
            Global::OpenLEDLight_One( -1 );
        }
        if ( bat <= m_powerCritical ) {
            s_np1100ChargedTicks = 0;
            int V = s_np1100VeryLowTicks;
            s_np1100VeryLowTicks = V + 1;
            if ( V + 1 > 12 ) {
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
        int x = s_np1100ChargedTicks;
        s_np1100VeryLowTicks = 0;
        s_np1100CriticalTicks = 0;
        s_np1100ChargedTicks = x + 1;
        if ( 1 < x + 1 ) {
            s_np1100ChargedTicks = 0;
            if ( s_np1100ChargedDone == 0 ) {
                // the vendor shows "充电完成!" only when neplayer is NOT
                // running (OProcess::processPID < 1 — libopiecore2).
                if ( Opie::Core::OProcess::processPID( "neplayer" ) < 1 ) {
                    // The vendor gate: skip while EITHER NMQUSBMsgBox dialog
                    // has widget_state bit 2 (testWState(4)). NMQUSBMsgBox is
                    // forward-declared only until the usbChange front — the
                    // void* casts are the incomplete-type workaround (the
                    // chain NMQUSBMsgBox : QDialog : QWidget is single,
                    // offset 0 — the cast is address-preserving).
                    QWidget *w1 = reinterpret_cast<QWidget*>(
                        reinterpret_cast<void*>( m_usbMsgBox ) );
                    QWidget *w2 = reinterpret_cast<QWidget*>(
                        reinterpret_cast<void*>( m_usbDlg1 ) );
                    if ( !( w1 && w1->testWState( 4 ) ) &&
                         !( w2 && w2->testWState( 4 ) ) ) {
                        NMMessageDialog::information( 0,
                            gbkMessage( "\xb3\xe4\xb5\xe7\xcd\xea\xb3\xc9\x21" ),
                            3000, 0xdc, 0x7c );
                        Global::OpenLEDLight_One( -1 );
                        s_np1100ChargedDone = 1;
                        return;
                    }
                }
            }
            s_np1100ChargedDone = 1;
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
    else if ( msg == "setListenModel(int)" ) {
        int m;
        stream >> m;
        setListenModel( m == 1 );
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
}

void ServerApplication::reloadPowerWarnSettings ( )
{
    Config cfg ( "apm" );
    cfg. setGroup ( "Warnings" );

    int iv = cfg. readNumEntry ( "checkinterval", 10000 );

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

    QKeyEvent *ke = static_cast<QKeyEvent*>( e );
    if ( kf->checkButtonAction( true, ke->key(),
                                e->type() == QEvent::KeyPress,
                                ke-> isAutoRepeat() ))
        return true;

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

    m_screentap_sound = cfg. readBoolEntry ( "TouchSound" );
    m_keyclick_sound  = cfg. readBoolEntry ( "KeySound" );
    m_alarm_sound     = cfg. readBoolEntry ( "AlarmSound" );
}


// np1000 vendor (add45c): ServerApplication::checkMemory() + recoverMemory()
// REMOVED — no vendor symbols (the memory-alert machinery was QPE_HAVE_MEMALERTER
// guarded and never compiled; the vendor dropped it entirely). isStarting()
// removed too (no vendor symbol; the ms_is_starting STATIC stays — the vendor
// keeps it as D @0x4d1f21 and exec() still sets it).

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

int ServerApplication::exec()
{
    ms_is_starting = true;
    odebug << "Serverapp - exec" << oendl;
    return QPEApplication::exec();
}

#include "serverapp.moc"
