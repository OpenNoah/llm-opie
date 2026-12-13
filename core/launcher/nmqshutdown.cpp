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
    // RE-FINE: vendor timeout @0x474d04 is 1380B. Decoded structure:
    //   reads countdown member (obj offset 160); if <= 0 -> end (0x475268).
    //   countdown base = 10 (li s2,10). Renders a colored HTML countdown:
    //     "<qt><table ><tr>"
    //     "<td align=center>&nbsp;%1</td>"
    //     "<td bgcolor=\"%1\" align=\"center\" ><font color=\"%2\" >&nbsp;%3</font></td>"
    //   using QColor::name() (bg + font color, thresholded by countdown level)
    //   and QString::arg() for the countdown text. Exact thresholds/loop need
    //   full RE before this is byte-faithful.
    if ( m_countdown <= 0 )
        return;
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
