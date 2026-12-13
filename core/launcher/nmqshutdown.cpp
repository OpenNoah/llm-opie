/**********************************************************************
 ** NMQShutDown — np1000 auto-shutdown widget. RECONSTRUCTED from the
 ** vendor qpe binary (06-opie.md round 27y). WIP: ctor image-load +
 ** hide + eventFilter decoded from the disassembly; the 1380B timeout()
 ** countdown/color logic and the ctor timer/countdown init are marked
 ** RE-FINE (need full disassembly). Not yet byte-faithful.
 **********************************************************************/
#include "nmqshutdown.h"

#include <qimage.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qevent.h>
#include <qcolor.h>
#include <qstring.h>
#include <qtopia/qcopenvelope_qws.h>
#include <qpe/resource.h>

NMQShutDown::NMQShutDown( QWidget *parent, const char *name, uint flags )
    : QWidget( parent, name, flags ), m_countdown( 0 ), m_timer( 0 )
{
    // vendor ctor @0x475300: load auto_turnoff.png, smoothScale(320,240),
    // convertFromImage(mode 0), installEventFilter(this).
    QImage img = Resource::loadImage( "np1000/systemsettings/auto_turnoff.png" );
    m_pixmap.convertFromImage( img.smoothScale( 320, 240 ), 0 );
    installEventFilter( this );
    // RE-FINE: ctor tail (0x4753e8+) — timer creation/interval + countdown
    // init (vendor timeout reads the countdown member; starts at 10).
}

NMQShutDown::~NMQShutDown()
{
}

void NMQShutDown::hide()
{
    // vendor hide @0x474bb0: QCopEnvelope("QPE/System","NP1000_shutdown(int)")
    // + QTimer::stop().
    QCopEnvelope e( "QPE/System", "NP1000_shutdown(int)" );
    // RE-FINE: the int argument (countdown? reason?) — verify vs disasm.
    e << m_countdown;
    if ( m_timer )
        m_timer->stop();
    QWidget::hide();
}

void NMQShutDown::timeout()
{
    // vendor @0x474d04 (1380B). Decoded control flow:
    //  - reads the countdown member (obj+160); if <= 0 -> EXPIRY path.
    //  - EXPIRY (0x475268): p = member@156; if p[36] >= 0 -> call fn@0x4752d8;
    //    else -> member@164 (byte flag) = 1; virtual call vtable+204(this, 0).
    //  - else: a 9-LEVEL countdown switch — each level (beq a0,v0) jumps back
    //    to a distinct render path (0x474e24/0x4750dc/0x474fbc/0x475004/
    //    0x47504c/0x475094/0x47521c/0x47517c) that builds the HTML countdown
    //    with a level-specific colour, then QString::arg + QColor::name:
    //      "<qt><table ><tr>"
    //      "<td align=center>&nbsp;%1</td>"
    //      "<td bgcolor=\"%1\" align=\"center\" ><font color=\"%2\" >&nbsp;%3</font></td>"
    //      "</tr></table></qt>"
    //    countdown base = 10 (li s2,10).
    // RE-FINE (not yet byte-faithful): the exact level->colour thresholds +
    // the 8 render paths; the member@156 object type + p[36] test; the
    // vtable+204 virtual target; the countdown decrement/timer re-arm.
    if ( m_countdown <= 0 ) {
        // EXPIRY: m_done = TRUE; <virtual call vtable+204(this,0)>; return.
        // (RE-FINE member@156/p[36]/vtable+204 — see notes 06 27y.)
        return;
    }
    // RENDER: coloured HTML countdown table for the current level (RE-FINE
    // the 9 level render paths + colour thresholds).
}

bool NMQShutDown::eventFilter( QObject *o, QEvent *e )
{
    // vendor eventFilter @0x474b38: intercepts event types 2..7
    // (MouseButtonPress, MouseButtonRelease, MouseButtonDblClick, MouseMove,
    //  KeyPress, KeyRelease) -> a virtual call (vtable+160) + return TRUE
    // (event eaten); other types -> FALSE.
    int type = e->type();
    if ( type >= 2 && type <= 7 ) {
        // RE-FINE: the vtable+160 virtual call the vendor makes here.
        return TRUE;
    }
    return FALSE;
}
