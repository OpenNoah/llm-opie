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
#include <qlabel.h>
#include <qpalette.h>
#include <qtopia/qcopenvelope_qws.h>
#include <qpe/resource.h>

NMQShutDown::NMQShutDown( QWidget *parent, const char *name, uint flags )
    : QWidget( parent, name, flags ), m_timer( 0 ), m_countdown( 0 ),
      m_done( 0 ), m_label( 0 )
{
    // vendor ctor order: installEventFilter FIRST (0x475354), then image load.
    installEventFilter( this );
    QImage img = Resource::loadImage( "np1000/systemsettings/auto_turnoff.png" );
    // vendor: the image is loaded + scaled + converted but DISCARDED —
    // the vendor's NMQShutDown has NO pixmap member (sizeof 172) and no
    // setBackgroundPixmap in the ctor (verified scan 0x475300-0x475d00).
    QPixmap pixmap;
    pixmap.convertFromImage( img.smoothScale( 320, 240 ), 0 );
    // ctor tail (0x475440+): QLabel child (m_label@168) + QTimer + countdown.
    m_label = new QLabel( this, 0, 0 );        // vendor new QLabel(this) @0x47545c
    m_label->setTextFormat( Qt::RichText );    // vendor setTextFormat @0x4754f4
    m_timer = new QTimer( this );              // vendor QTimer ctor @0x4756b0
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( timeout() ) ); // @0x4756f0
    m_countdown = 10;                          // vendor li s0,10 @0x475524
    m_done = 0;                                // vendor sb zero,164 @0x4756a4
    // RE-FINE: m_timer->start(interval) @0x4756cc (interval unknown), QLabel
    // geometry (vendor li 20/180/280 @0x4754bc), initial countdown HTML setText,
    // the colourGroup setup (@0x475478+), exact member offsets.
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
    // vendor @0x474d04 (1380B): a countdown scale. Each tick: if countdown
    // <= 0 -> EXPIRY; else rebuild an HTML table of cells numbered 1..9
    // (vendor loop s0=1, exits at s0==s2(10)); the cell equal to m_countdown
    // is highlighted with the widget colourGroup colours, the rest plain.
    // Show on m_label (member@168, virtual vtable+452 = setText), notify
    // ODevice, then decrement m_countdown (0x4751dc: member@160--).
    if ( m_countdown <= 0 ) {
        // EXPIRY (0x475268): RE-FINE — member@156 p[36] test; else
        // m_done (member@164) = 1 + virtual call vtable+204(this, 0).
        return;
    }
    QString html = "<qt><table ><tr>";
    for ( int i = 1; i < 10; i++ ) {   // vendor s0=1..9 (exit s0==10); RE-FINE bounds
        if ( i == m_countdown )
            // RE-FINE: exact colourGroup roles (vendor reads cg data offsets
            // 0 + 40 -> bgcolor / font colour); placeholders below.
            html += QString(
                "<td bgcolor=\"%1\" align=\"center\" ><font color=\"%2\" >&nbsp;%3</font></td>" )
                .arg( colorGroup().background().name() )
                .arg( colorGroup().highlight().name() )
                .arg( i );
        else
            html += QString( "<td align=center>&nbsp;%1</td>" ).arg( i );
    }
    html += "</tr></table></qt>";
    if ( m_label )
        m_label->setText( html );   // member@168 (RE-FINE: created in ctor tail)
    // RE-FINE: ODevice::inst()-><vtable+100>() device notification.
    m_countdown--;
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
