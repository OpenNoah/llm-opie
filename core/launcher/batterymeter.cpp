/**********************************************************************
 ** BatteryMeter — np1000 battery/USB-status monitor (QObject controller).
 ** RECONSTRUCTED from the vendor qpe binary (06-opie.md round 27z). WIP:
 ** ctor / timerEvent / onlineTimeout / updateBatteryIcon decoded; the
 ** updateBatteryIcon case set, the @44/@48/@60 members and onlineTimeout's
 ** non-INSERT branch are marked RE-FINE. Not yet byte-faithful.
 **********************************************************************/
#include "batterymeter.h"

#include <qtimer.h>
#include <qevent.h>
#include <stdio.h>
#include <string.h>

BatteryMeter::BatteryMeter( QObject *parent )
    : QObject( parent ), m_status( 0 ), m_timer( 0 )
{
    // vendor ctor @0x4769b8:
    m_status = new PowerStatus();      // @36: operator new(24); PowerStatus()
                                       //   default = {ac=Offline, bs=bbs=NotPresent,
                                       //   percentRemain=-1, secsRemain=-1} (matches
                                       //   the vendor field init {0,32,32,-1,-1})
    // RE-FINE: vendor also sets this[48]=0 (byte) and this[60]=0 here.
    startTimer( 10000 );               // @0x476a24 li a1,10000 -> 10 s battery poll
    m_timer = new QTimer( this );      // @40: operator new(44)=sizeof(QTimer) + QTimer(this,0)
    m_timer->start( 1000, FALSE );     // @0x476a84 li a1,1000 -> 1 s, singleShot=FALSE
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( onlineTimeout() ) );
}

BatteryMeter::~BatteryMeter()
{
    // vendor deleting-dtor @0x4768c0: operator delete(m_status) + ~QObject.
    //   (m_timer is a child QObject, auto-deleted by ~QObject.)
    delete m_status;
}

void BatteryMeter::timerEvent( QTimerEvent * )
{
    // vendor @0x476814: PowerStatusManager::readStatus() (the np1000 battery
    //   source, in libqpe) -> copy into the cached m_status. RE-FINE: the
    //   vendor also stores a value at this[44] here, and whether it compares
    //   before updating / calls updateBatteryIcon (the icon refresh actually
    //   happens in onlineTimeout on USB INSERT).
    *m_status = PowerStatusManager::readStatus();
}

void BatteryMeter::updateBatteryIcon()
{
    // vendor @0x476530: map the cached battery status to an icon level and
    //   emit setBatteryIcon(int). bs->icon chain (prior RE, 06-opie round 27,
    //   from power.h Np1000Ac note): High(1)->4, Low(2)->3, VeryLow(4)->2,
    //   Critical(8)->1, NotPresent(32)->0, Np1000Ac(64)->5 (battery5.png).
    //   RE-FINE: the vendor has ~11 setBatteryIcon call sites — likely
    //   charging / percent-band cases beyond these 6 bs states.
    int icon;
    switch ( m_status->batteryStatus() ) {
    case PowerStatus::High:       icon = 4; break;
    case PowerStatus::Low:        icon = 3; break;
    case PowerStatus::VeryLow:    icon = 2; break;
    case PowerStatus::Critical:   icon = 1; break;
    case PowerStatus::NotPresent: icon = 0; break;
    case PowerStatus::Np1000Ac:   icon = 5; break;
    default:                      icon = 0; break;   // RE-FINE
    }
    setBatteryIcon( icon );
}

void BatteryMeter::onlineTimeout()
{
    // vendor @0x4766dc: the 1 s QTimer target. Read /proc/jz/udc (the np1000
    //   USB OTG/host detect node); when it reports "INSERT" (a USB device is
    //   attached -> charging state changes), refresh the battery icon.
    //   RE-FINE: the fscanf format / non-INSERT branch / what else it updates.
    FILE *f = fopen( "/proc/jz/udc", "r" );
    if ( f ) {
        char buf[64];
        if ( fscanf( f, "%s", buf ) == 1 ) {
            if ( strstr( buf, "INSERT" ) )
                updateBatteryIcon();
        }
        fclose( f );
    }
}
