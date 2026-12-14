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
 ** into a cached PowerStatus (+ a write-only percentRemain cache @44); a
 ** 1 s QTimer checks /proc/jz/udc for a USB "INSERT" — on INSERT the
 ** charge-animation gate (@60) turns on and updateBatteryIcon() cycles
 ** icons 1-4 once per poll (fflush(stdout) each step; Np1000Ac → icon 5);
 ** on removal after an INSERT the vendor re-reads the status 25× via
 ** timerEvent(0) and clears the gate. The bs→icon map (gate off):
 ** High->4, Low->3, VeryLow->2, Critical->1, NotPresent->0,
 ** Np1000Ac(0x40)->5, default->0. The visible battery icon lives in the
 ** UI (Launcher/RunningAppBar) that connects to setBatteryIcon(int).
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

protected slots:
    // np1000 vendor (add82 RE): the vendor's slot access for onlineTimeout
    // is 1 = **Protected** (new_metaaccess(1) writes 1 — decoded
    // @0x485... BatteryMeter::staticMetaObject; the tree had it public →
    // access 2). The string-based connect (SLOT(onlineTimeout())) routes
    // through the moc metacall regardless of access — no caller change.
    // vendor @0x4766dc: the 1 s QTimer target. fopen("/proc/jz/udc","r") +
    //   fscanf("%s") + fclose + strstr(buf,"INSERT"); on INSERT ->
    //   s_np1000UsbInserted=1 + m_cycleGate=1 (charge animation on); on
    //   removal -> if a USB was seen: 25× timerEvent(0), flag clear;
    //   m_cycleGate=0; then updateBatteryIcon() UNCONDITIONALLY.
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

    // np1000 vendor (add76 RE): the five remaining members @44-@60, decoded
    // from the ctor's init order + the three methods' access patterns.
    //   @44 (int): timerEvent caches percentRemain here ([m_status+0xC] →
    //     [this+44], 0x47688c) — WRITE-ONLY in the vendor: no reader
    //     exists anywhere in qpe, and the ctor never initializes it (the
    //     vendor's uninitialized-read quirk — reproduced).
    //   @48 (char): ctor stores 0 (sb zero,48 — 0x476a00, init-list
    //     residue); never touched again — dead field, purpose unrecoverable.
    //   @52 (int): ctor stores 0 at the body TAIL (sw zero,52 — 0x476ad4,
    //     after the connect); never touched again — dead field.
    //   @56 (int): the charge-animation counter — updateBatteryIcon's
    //     cycle branch does ++[this+56] and switches on it (1→icon1,
    //     2→2, 3→3, 4→icon4 + reset 0); ctor zeroes it at the body tail
    //     (0x476ad0, BEFORE the @52 store — the order is reproduced).
    //   @60 (int): the cycle GATE — onlineTimeout sets 1 on USB INSERT /
    //     0 on removal (both removal paths, via the jump delay slot);
    //     updateBatteryIcon branches on ==1; ctor zeroes it in the
    //     init-list (0x476a08).
    int m_percent;           // @44 — write-only percentRemain cache
    char m_unused48;         // @48 — dead (ctor-zeroed byte)
    int m_unused52;          // @52 — dead (ctor-zeroed, body tail)
    int m_iconCycle;         // @56 — charge-animation counter
    int m_cycleGate;         // @60 — charge-animation gate (USB inserted)
};

#endif // BATTERY_METER_H
