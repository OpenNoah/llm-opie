/**********************************************************************
** np1000 vendor reconstruction (np1501 RE, 06-opie round 27z-add52):
** the ChargeWidget implementation — see chargewidget.h for the full
** RE summary.
**********************************************************************/

#include "chargewidget.h"

#include <qtimer.h>
#include <qdatetime.h>
#include <qevent.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qtopia/qcopenvelope_qws.h>
#include <qtopia/resource.h>
#include <qtopia/power.h>
#include <stdio.h>
#include <stdlib.h>   // system()
#include <string.h>

ChargeWidget *ChargeWidget::self = 0;

// The vendor tests the timer with the inline QTimer::isActive() (id >= 0;
// id is at +0x24 = 36, the vendor's `lw v0,36(a0)` at 0x46f018/0x46edfc).
// Corrected 2026-12-18: a helper here claimed isActive() was not available
// and read +24 decimal instead, which is the wrong field; isActive() is
// inline in qtimer.h:79.

ChargeWidget::ChargeWidget( QWidget *parent, const char *name, uint flags )
    : QDialog( parent, name, TRUE,
               (WFlags)( flags | WType_TopLevel | WStyle_Customize
                         | WStyle_StaysOnTop | WRepaintNoErase ) ),
      m_state( 1 ), m_timer( 0 )
{
    // Vendor ctor @0x46e90c (+C2 copy @0x46ea74): base call with a3=1
    // (modal TRUE) and the spilled 5th arg = flags|0x00801011 (o32: the
    // 4th explicit arg goes on the stack). 0x00801011 = WType_TopLevel |
    // WStyle_Customize | WStyle_StaysOnTop | WRepaintNoErase (`lui 0x80`;
    // corrected 2026-12-18 -- it was read as a 0x80000000 "vendor-only bit").
    // Then setFixedSize(320,240) (@0x46e964+), setBackgroundColor(Qt::black)
    // (@0x46e9b0 — the vendor's GOT slot for it is ZERO in the shipped
    // binary; dead path), resetQpeLaunchTime() as the tail call.
    // m_udc is deliberately NOT initialized (the vendor never writes 0xb4
    // in the ctor — reproduced).
    setFixedSize( 320, 240 );
    setBackgroundColor( Qt::black );
    resetQpeLaunchTime();
}

ChargeWidget::~ChargeWidget()
{
    // Vendor D1 @0x46e7e4 / D0 @0x46e73c (+ third copy @0x46e878):
    // m_timer->stop() (@0x46e828 via the stop slot), then the virtual D0
    // of m_timer (vptr[1] call @0x46e850) = delete m_timer, then the
    // base-destructor tail call. (The vendor's tail slot is corrupted —
    // it points at AppLauncher::metaObject; a natural ~QDialog tail call
    // is what the source always produced.)
    if ( m_timer ) {
        m_timer->stop();
        delete m_timer;
    }
}

ChargeWidget *ChargeWidget::instance()
{
    // Vendor @0x46e9e0: operator_new(0xd0) + ctor(0,0,0) + self store + return.
    if ( !self )
        self = new ChargeWidget( 0, 0, 0 );
    return self;
}

void ChargeWidget::resetQpeLaunchTime()
{
    // Vendor @0x46e450: TWO separate currentDateTime() calls stamping both
    // QDateTime members (payload-only stores — the vptrs are already set
    // by the ctor's member initialization).
    m_launchTime = QDateTime::currentDateTime();
    m_activateTime = QDateTime::currentDateTime();
}

void ChargeWidget::updateStatus()
{
    // Vendor's global counter @0x4d3954 (BSS, right after self).
    static int s_udcTicks = 0;

    // UDC probe throttle (vendor @0x46e4e0): fopen only when the counter
    // is 0 or >= 11 (reset to 0 first) — i.e. every 11th tick (~5.5s at
    // the 500ms timer period).
    if ( s_udcTicks >= 11 )
        s_udcTicks = 0;
    if ( s_udcTicks == 0 ) {
        FILE *f = fopen( "/proc/jz/udc", "r" );
        if ( f ) {
            char buf[ 32 ];
            fscanf( f, "%s", buf );
            fclose( f );
            if ( strstr( buf, "INSERT" ) )
                m_udc = 1;
            else
                m_udc = 0;
        }
    }
    s_udcTicks++;

    // PowerStatusManager::readStatus() -> PowerStatus& ; [ret+4] = bs
    // (ac@0, bs@4 — power.h member order).
    int bs = PowerStatusManager::readStatus().batteryStatus();

    if ( m_udc == 1 ) {
        // DOCKED (UDC INSERT seen).
        if ( bs == 0x40 ) {
            // np1000 extension status (power.h): AC present + battery full.
            m_state = 4;
            if ( m_launchTime.daysTo( QDateTime::currentDateTime() ) < 3 )
                return;
            // np1000 vendor (add103 RE, updateStatus @0x46e4c8): the idle
            // threshold is 0x385 = 901 seconds (cmp with 0x385), not 897.
            if ( m_activateTime.secsTo( QDateTime::currentDateTime() ) < 901 )   // idle < 901 s (~15 min)
                return;
            // Watchdog fires: docked + full + >= 3 days since launch +
            // idle >= 897s -> reboot. GBK string (vendor @0x48D190, 52
            // bytes): "#######即将重启，因为你使用本机已超过3天。##########"
            puts( "\x23\x23\x23\x23\x23\x23\x23\xbc\xb4\xbd\xab\xd6\xd8\xc6\xf4"
                  "\xa3\xac\xd2\xf2\xce\xaa\xc4\xe3\xca\xb9\xd3\xc3\xb1\xbe\xbb"
                  "\xfa\xd2\xd1\xb3\xac\xb9\xfd\x33\xcc\xec\xa1\xa3\x23\x23\x23"
                  "\x23\x23\x23\x23\x23\x23\x23" );   // 10 trailing '#' (was 11)
            system( "reboot" );
            return;
        }
        // Docked, not full: cycle the icon state 0..4 (anything outside
        // 0..4 after the increment restarts at 0; the vendor's test is an
        // unsigned < 5).
        m_state = m_state + 1;
        if ( m_state < 0 || m_state > 4 )
            m_state = 0;
    } else {
        // Not docked: bs -> state mapping (vendor @0x46e5c0: a switch, its
        // case tree split at VeryLow; NotPresent is its own case -> 0).
        switch ( bs ) {
        case PowerStatus::VeryLow:    m_state = 1; break;   // 0x04
        case PowerStatus::High:       m_state = 3; break;   // 0x01
        case PowerStatus::Low:        m_state = 2; break;   // 0x02
        case PowerStatus::NotPresent: m_state = 0; break;   // 0x20
        case 0x40:                    m_state = 4; break;   // np1000 full
        default:                      m_state = 0; break;
        }
    }
}

void ChargeWidget::showBattery()
{
    // Vendor @0x46ed5c. The QCopEnvelope destructor sends the message
    // (qcop idiom — cf. appicons.cpp), so the screensaver-disable lands
    // at scope exit, after updateStatus/timer/repaint (vendor dtor order).
    QCopEnvelope env( "QPE/System", "setScreenSaverInterval(int)" );
    env << (Q_INT32)-1;
    updateStatus();
    if ( !m_timer ) {
        m_timer = new QTimer( this, 0 );
        // The vendor's connect strings are literally "2timeout()"
        // (0x48AB20) and "1showBattery()" (0x48D1E4) — reproduced verbatim.
        QObject::connect( m_timer, "2timeout()", this, "1showBattery()" );
    }
    if ( !m_timer->isActive() ) {
        m_timer->start( 500, FALSE );
        printf( "########timer->start(500);##%s########\n",
                "void ChargeWidget::showBattery()" );
    }
    // repaint(0,0,crect.x2-crect.x1+1,crect.y2-y1+1,FALSE) — width()/height()
    // are the inline crect wrappers (qwidget.h:692).
    repaint( 0, 0, width(), height(), FALSE );
}

bool ChargeWidget::event( QEvent *e )
{
    // Vendor @0x46ef70. WindowActivate (24) stamps m_activateTime (the
    // vendor stores only the payload — vptr DSE'd) + showBattery();
    // WindowDeactivate (25) stops the timer if active (inline
    // QTimer::isActive(): id >= 0, vendor @0x46f008);
    // ESC on KeyPress(6)/KeyRelease(7) is SWALLOWED — the vendor returns
    // FALSE without calling the base (raw disasm 0x46efe4: lhu key, li
    // 0x1000, bne -> base; fallthrough: v0=zero, jr ra).
    if ( e->type() == QEvent::WindowActivate ) {
        m_activateTime = QDateTime::currentDateTime();
        showBattery();
    }
    if ( e->type() == QEvent::WindowDeactivate && m_timer && m_timer->isActive() )
        m_timer->stop();
    if ( ( e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease ) &&
         ( (QKeyEvent*)e )->key() == Qt::Key_Escape )
        return FALSE;
    // Residual (2026-12-21, disassembly): the vendor tail-calls
    // QWidget::event (jr t9); ours calls and returns. Our gcc promotes the
    // bool return slot to int, and the (int) conversion blocks the tail
    // call (tree tailc dump); no source form tried (single return, no
    // temporary, inverted test) gave a tail call. Same behaviour.
    return QWidget::event( e );
}

void ChargeWidget::paintEvent( QPaintEvent * )
{
    // Vendor @0x46eb48: "np1000/charge/charge%1.png".arg(m_state, 0, 10)
    // (the format string @0x48D1C8), Resource::loadPixmap, centered
    // drawPixmap with the whole-pixmap source rect (0,0,-1,-1 = the
    // defaults), explicit p.end() before the dtors (pix, then p —
    // reverse construction order).
    QString f = QString( "np1000/charge/charge%1.png" ).arg( m_state, 0, 10 );
    QPainter p( this );
    QPixmap pix = Resource::loadPixmap( f );
    p.drawPixmap( ( width()  - pix.width() ) / 2,
                  ( height() - pix.height() ) / 2,
                  pix, 0, 0, -1, -1 );
    p.end();
}

// np1000 vendor @0x46f08c (2026-12-21, disassembly): a setter with no
// callers (so not exported; the name is lost, setChargeState is ours). It
// writes both ints at 0xa8 and 0xac, then tail-calls showBattery().
void ChargeWidget::setChargeState( int state )
{
    m_np1000Reserved = state;
    m_state = state;
    showBattery();
}
