/**********************************************************************
 ** BatteryMeter — np1000 battery/USB-status monitor. RECONSTRUCTED from
 ** the vendor qpe binary (stripped; np1501 RE, 06-opie.md round 27z).
 **
 ** IMPORTANT: the vendor BatteryMeter is QObject-based — NOT the in-tree
 ** batteryapplet's BatteryMeter : QWidget (battery.h). The vendor REWROTE
 ** it as a non-visual controller (vtable 22 slots, no QWidget virtuals,
 ** no secondary base). The tree source is NOT a reference for this class.
 **
 ** Behaviour: a 10 s startTimer polls PowerStatusManager::readStatus()
 ** into a cached PowerStatus; a 1 s QTimer checks /proc/jz/udc for a USB
 ** "INSERT" and, when present, refreshes the battery icon by emitting the
 ** setBatteryIcon(int) signal (bs->icon chain: High->4, Low->3,
 ** VeryLow->2, Critical->1, NotPresent->0, Np1000Ac(0x40)->5). The visible
 ** battery icon lives in the UI (Launcher/RunningAppBar) that connects to
 ** setBatteryIcon(int).
 **********************************************************************/
#ifndef BATTERY_METER_H
#define BATTERY_METER_H

#include <qobject.h>
#include <qpe/power.h>   // PowerStatus, PowerStatusManager (symlink -> library/power.h)

class QTimer;
class QTimerEvent;

class BatteryMeter : public QObject
{
    Q_OBJECT
public:
    // vendor mangled: _ZN12BatteryMeterC1EP7QObject  (QObject* parent)
    BatteryMeter( QObject *parent = 0 );
    virtual ~BatteryMeter();

signals:
    // vendor: setBatteryIcon(int) IS a signal (its body is
    //   QObject::activate_signal(this, "setBatteryIcon(int)", level)). The UI
    //   connects to it to render battery<N>.png.
    void setBatteryIcon( int );

public slots:
    // vendor @0x4766dc: the 1 s QTimer target. fopen("/proc/jz/udc","r") +
    //   fscanf("%s") + fclose + strstr(buf,"INSERT"); on INSERT ->
    //   updateBatteryIcon().
    void onlineTimeout();

protected:
    // vendor @0x476814: the startTimer(10000) target. Copies
    //   PowerStatusManager::readStatus() into the cached PowerStatus.
    virtual void timerEvent( QTimerEvent * );
    // vendor @0x476530: map the cached PowerStatus's batteryStatus() to an
    //   icon level and emit setBatteryIcon(int).
    void updateBatteryIcon();

private:
    PowerStatus *m_status;   // vendor @36: cached PowerStatus (new PowerStatus(),
                             //   default state ac=Offline,bs=bbs=NotPresent,
                             //   percentRemain=secsRemain=-1 — matches the ctor's
                             //   operator new(24) field init {0,32,32,-1,-1})
    QTimer      *m_timer;    // vendor @40: new QTimer(this), start(1000,FALSE)

    // RE-FINE (np1501 06-opie round 27z): the vendor object also has members
    //   at @44 (timerEvent stores a value there), @48 (a byte, init 0) and
    //   @60 (init 0) — purpose unidentified; not yet reproduced. The exact
    //   updateBatteryIcon case set (vendor has ~11 setBatteryIcon call sites
    //   vs the 6 documented bs states — likely charging / percent-band cases)
    //   and onlineTimeout's non-INSERT branch are also RE-FINE.
};

#endif // BATTERY_METER_H
