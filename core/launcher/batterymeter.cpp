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
    : QObject( parent ), m_unused48( 0 ), m_cycleGate( 0 )
{
    // vendor ctor @0x4769b8:
    m_status = new PowerStatus();      // @36: operator new(24); PowerStatus()
                                       //   default = {ac=Offline, bs=bbs=NotPresent,
                                       //   percentRemain=-1, secsRemain=-1} (matches
                                       //   the vendor field init {0,32,32,-1,-1})
    startTimer( 10000 );               // @0x476a24 li a1,10000 -> 10 s battery poll
    m_timer = new QTimer( this );      // @40: operator new(44)=sizeof(QTimer) + QTimer(this,0)
    m_timer->start( 1000, FALSE );     // @0x476a84 li a1,1000 -> 1 s, singleShot=FALSE
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( onlineTimeout() ) );
    // np1000 vendor (add76 RE): the INITIAL battery refresh — the vendor
    // calls timerEvent(0) right after the connect (0x476ab8-0x476ac8:
    // [move a0,s1; lw t9,[0x4d2c84]; jalr; move a1,zero] — the GOT slot
    // prefills timerEvent's direct address 0x476814, the add73 internal
    // mechanism; timerEvent ignores its arg, NULL is safe). The UI gets
    // a status immediately instead of waiting for the first 10 s poll.
    // The C2 clone @0x476aec carries the same call (slot ref @0x476bf0).
    // THEN the tail member inits: [56]=0 (0x476ad0) then [52]=0
    // (0x476ad4) — in THAT order. The init list holds ONLY m_unused48/
    // m_cycleGate: the vendor's [48]=0b/[60]=0 stores sit right after
    // the base init (0x476a00/0x476a08) = the init-list residue; an
    // m_status(0)/m_timer(0) pair would leave dead zero stores at
    // [36]/[40] that gcc 4.1.2 KEEPS across the operator new (+8B vs
    // the vendor — measured, hence removed). m_percent (@44) is
    // deliberately never initialized (the vendor's uninitialized-read
    // quirk; nothing reads it anyway).
    timerEvent( 0 );
    m_iconCycle = 0;
    m_unused52 = 0;
}

BatteryMeter::~BatteryMeter()
{
    // vendor deleting-dtor @0x4768c0: operator delete(m_status) + ~QObject.
    //   (m_timer is a child QObject, auto-deleted by ~QObject.)
    delete m_status;
}

void BatteryMeter::timerEvent( QTimerEvent * )
{
    // vendor @0x476814 (144B): PowerStatusManager::readStatus() (the np1000
    //   battery source, in libqpe) -> memberwise copy into the cached
    //   m_status (5 words + 1 byte = the 24B PowerStatus). The event arg
    //   is IGNORED — onlineTimeout's removal path calls timerEvent(0) 25×
    //   (NULL is safe). The icon refresh does NOT happen here (it happens
    //   in onlineTimeout/updateBatteryIcon).
    *m_status = PowerStatusManager::readStatus();
    // np1000 vendor (add76 RE): the @44 cache — percentRemain
    //   ([m_status+0xC] → [this+44], 0x47688c). WRITE-ONLY in the vendor
    //   (no reader anywhere in qpe) and never ctor-initialized (quirk).
    m_percent = m_status->batteryPercentRemaining();
}

// np1000 vendor (add76 RE): the vendor BSS byte @0x4d3970 — the "USB was
// inserted" memory: set to 1 on INSERT, checked+cleared on removal (it
// gates the 25× refresh loop). The vendor's test-load is lbu (0x4767d0);
// bool (not unsigned char) also lets the INSERT stores share one constant
// register as in the vendor (2026-12-21, identical codegen). Name
// unrecoverable (vendor stripped).
static bool s_np1000UsbInserted;

void BatteryMeter::onlineTimeout()
{
    // vendor @0x4766dc (312B vs the tree's 228B): the 1 s QTimer target.
    //   Read /proc/jz/udc (the np1000 USB OTG/host detect node); fscanf's
    //   return is NOT checked (the tree's ==1 gate was a RE-FINE artifact)
    //   and fclose precedes the strstr. INSERT → s_np1000UsbInserted=1 +
    //   m_cycleGate=1 (the updateBatteryIcon charge-animation branch
    //   activates). Removal → if a USB had been seen: the vendor's 25×
    //   timerEvent(0) refresh loop (rotated for-loop: body-first, bottom
    //   test bne, the calls are the VIRTUAL slot-10 dispatch @vtable+0x28
    //   — timerEvent ignores its arg), then the flag clears. m_cycleGate=0
    //   runs on BOTH removal paths (it sits in the merge jump's delay slot
    //   @0x476810). updateBatteryIcon() is called UNCONDITIONALLY (the
    //   tree's strstr-gated call was wrong — the vendor refreshes the icon
    //   on every 1 s poll, not just on INSERT).
    FILE *f = fopen( "/proc/jz/udc", "r" );
    if ( f ) {
        char buf[32];
        fscanf( f, "%s", buf );
        fclose( f );
        if ( strstr( buf, "INSERT" ) ) {
            // this order shares one constant register as in the vendor
            // (2026-12-21); the stores are scheduled sb first either way
            m_cycleGate = 1;
            s_np1000UsbInserted = 1;
        } else {
            if ( s_np1000UsbInserted ) {
                for ( int i = 0; i < 25; ++i )
                    timerEvent( 0 );
                s_np1000UsbInserted = 0;
            }
            m_cycleGate = 0;
        }
        updateBatteryIcon();
    }
}

void BatteryMeter::updateBatteryIcon()
{
    // vendor @0x476530 (428B vs the tree's 156B): map the cached battery
    //   status to an icon and emit setBatteryIcon(int) — with the np1000
    //   CHARGE-ANIMATION branch the tree lacked. 11 separate setBatteryIcon
    //   call sites (each case emits its own `lw t9,[slot]` + arg setup;
    //   several converge on the shared tail-jr @0x47663c, which is why
    //   Ghidra's decompile shows a phi'd "uVar2" — the raw code has 11
    //   slot loads + 1 fflush @0x4765e0).
    //   GATE branch (m_cycleGate==1, i.e. USB inserted): Np1000Ac → icon 5
    //   (the call site @0x476668 is SHARED with the bs-map case); else
    //   fflush(stdout) + the counter chain on ++m_iconCycle (the store
    //   sits in the first beq's delay slot — always taken): 1→icon1,
    //   2→icon2, 3→icon3, 4→icon4 + reset m_iconCycle=0 (NOT a tail call —
    //   the reset store follows), anything else → bare return (unreachable:
    //   the counter only ever holds 0-3 → ++ ∈ 1-4). The 1-2-3-4 icon
    //   cycle = the charging animation, one step per 1 s poll.
    //   SOURCE SHAPE (add76): the counter is an IF-ELSE CHAIN, not a
    //   switch — the vendor's codegen is the linear `li v0,N; beq` chain
    //   (1 checked first against the entry-setup s1=1), while a switch
    //   makes gcc 4.1.2 build a BINARY tree (case 2 first, slti<3 split)
    //   = +12B. The bs-map below IS a switch (its comparison tree — bs==4
    //   first, then the slti bs<5 band with 1/2/else, then 0x20/0x40/8/
    //   default — matches the vendor's exactly).
    int bs = m_status->batteryStatus();

    if ( m_cycleGate == 1 ) {
        if ( bs == PowerStatus::Np1000Ac ) {
            setBatteryIcon( 5 );
            return;
        }
        fflush( stdout );
        int c = ++m_iconCycle;
        if ( c == 1 )
            setBatteryIcon( 1 );
        else if ( c == 2 )
            setBatteryIcon( 2 );
        else if ( c == 3 )
            setBatteryIcon( 3 );
        else if ( c == 4 ) {
            setBatteryIcon( 4 );
            m_iconCycle = 0;
        }
        return;
    }

    switch ( bs ) {
    case PowerStatus::High:       setBatteryIcon( 4 ); break;
    case PowerStatus::Low:        setBatteryIcon( 3 ); break;
    case PowerStatus::VeryLow:    setBatteryIcon( 2 ); break;
    case PowerStatus::Critical:   setBatteryIcon( 1 ); break;
    case PowerStatus::NotPresent: setBatteryIcon( 0 ); break;
    case PowerStatus::Np1000Ac:   setBatteryIcon( 5 ); break;
    default:                      setBatteryIcon( 0 ); break;
    }
}
