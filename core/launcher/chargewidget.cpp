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

// The vendor inlines QTimer's PRIVATE `id` test (id @ +0x24 — the QObject
// part size, matching the QWidget MI QPaintDevice offset; INV_TIMER == -1
// when stopped, qtimer.cpp:98). QTimer::isActive() is declared in qtimer.h
// but NOT implemented in this Qt build (absent from libqte — a call would
// not link); the vendor's Qt tree must have had isActive() inline. The
// offset is confirmed by the vendor's own `lw v0,36(a0)` tests (0x46f018 /
// 0x46edfc). Reproduce the exact test via the member offset.
static inline bool chargeTimerRunning( const QTimer *t )
{ return *( const int * )( ( const char * )t + 24 ) >= 0; }

ChargeWidget::ChargeWidget( QWidget *parent, const char *name, uint flags )
    : QDialog( parent, name, TRUE,
               (WFlags)( flags | WType_TopLevel | WStyle_Customize
                         | WStyle_StaysOnTop | 0x80000000 ) ),
      m_state( 1 ), m_timer( 0 )
{
    // Vendor ctor @0x46e90c (+C2 copy @0x46ea74): base call with a3=1
    // (modal TRUE) and the spilled 5th arg = flags|0x80001011 (o32: the
    // 4th explicit arg goes on the stack). 0x80001011 = WType_TopLevel |
    // WStyle_Customize | WStyle_StaysOnTop | 0x80000000 (vendor-only bit).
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
            m_udc = ( strstr( buf, "INSERT" ) != 0 );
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
            QDateTime now = QDateTime::currentDateTime();
            if ( m_launchTime.daysTo( now ) < 3 )
                return;
            QDateTime now2 = QDateTime::currentDateTime();
            // np1000 vendor (add103 RE, updateStatus @0x46e4c8): the idle
            // threshold is 0x385 = 901 seconds (cmp with 0x385), not 897.
            if ( m_activateTime.secsTo( now2 ) < 901 )   // idle < 901 s (~15 min)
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
        // Docked, not full: cycle the icon state 1->2->3->4->5(->0).
        m_state = m_state + 1;
        if ( m_state < 5 )
            return;
    } else {
        // Not docked: bs -> state mapping (vendor @0x46e594+).
        if ( bs == PowerStatus::VeryLow ) { m_state = 1; return; }  // 0x04
        if ( bs == PowerStatus::High )    { m_state = 3; return; }  // 0x01
        if ( bs == PowerStatus::Low )     { m_state = 2; return; }  // 0x02
        if ( bs == 0x40 )                 { m_state = 4; return; }  // np1000 full
    }
    m_state = 0;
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
    if ( !chargeTimerRunning( m_timer ) ) {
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
    // WindowDeactivate (25) stops the timer (the vendor guards with
    // id >= 0, but QTimer::stop() no-ops when idle — equivalent);
    // ESC on KeyPress(6)/KeyRelease(7) is SWALLOWED — the vendor returns
    // FALSE without calling the base (raw disasm 0x46efe4: lhu key, li
    // 0x1000, bne -> base; fallthrough: v0=zero, jr ra).
    if ( e->type() == QEvent::WindowActivate ) {
        m_activateTime = QDateTime::currentDateTime();
        showBattery();
    }
    if ( e->type() == QEvent::WindowDeactivate && m_timer )
        m_timer->stop();
    if ( ( e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease ) &&
         ( (QKeyEvent*)e )->key() == Qt::Key_Escape )
        return FALSE;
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
