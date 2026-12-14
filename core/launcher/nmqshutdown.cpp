/**********************************************************************
 ** NMQShutDown — np1000 auto-shutdown widget. RECONSTRUCTED from the
 ** vendor qpe binary (06-opie.md round 27y). Ctor FULLY decoded and byte-faithful (add71: 1284B vs
 ** vendor 1276B); hide + eventFilter decoded; the 1380B timeout()
 ** countdown/color logic is still partially RE-FINE (add5x-era reading).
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
    : QWidget( parent, name, flags )
{
    // np1000 vendor (add71 RE — ctor @0x475300, 1276B, FULLY decoded; every
    // add5x RE-FINE item resolved). Corrections to the add5x notes:
    //  - the image is NOT discarded — setBackgroundPixmap(pixmap) follows
    //    the convertFromImage (the old "verified scan" missed the call);
    //  - no member zero-init list (the vendor ctor stores members directly);
    //  - m_countdown starts at 9 (the cells are 1..9 — the add5x "li s0,10"
    //    note misread the loop counter).
    // vendor order: installEventFilter FIRST, image+background, QLabel child,
    // geometry/alignment/format, countdown HTML, members, timer+connect.
    installEventFilter( this );                        // self-filter @0x475354
    QImage img = Resource::loadImage( "np1000/systemsettings/auto_turnoff.png" );
    QPixmap pixmap;
    pixmap.convertFromImage( img.smoothScale( 320, 240 ), 0 );
    setBackgroundPixmap( pixmap );
    m_label = new QLabel( this, 0, 0 );                // new(228) @0x47545c
    // @0x475478+: vtable[20] = QWidget::setBackgroundColor(QColor const&),
    // arg computed inline as *(br+0x28)+8 — i.e.
    // m_label->colorGroup().background(): QColorGroup{QBrush* br@0, d@4} →
    // br[Background=10] @+0x28 → QBrushData{count@0(QShared), style@4,
    // color@8} via the inline QBrush::color() — a self-referential
    // background set (vendor quirk, reproduced verbatim).
    m_label->setBackgroundColor( m_label->colorGroup().background() );
    m_label->setGeometry( 20, 180, 280, 20 );          // vtable[49] (li 20/180/280 + stack 20)
    m_label->setAlignment( Qt::AlignTop | Qt::AlignHCenter );  // vtable[110], arg 36 = 0x24
    m_label->setTextFormat( Qt::RichText );            // @0x4754f4
    // initial countdown HTML: template + nine numbered cells + close —
    // the same table timeout() rebuilds each tick.
    QString html( "<qt><table ><tr>" );                // "<qt><table ><tr>"
    for ( int i = 1; i < 10; i++ )
        html += QString( "<td align=center>&nbsp;%1</td>" ).arg( i, 0, 10 );
    html += QString( "</tr></table></qt>" );
    m_label->setText( html );                          // vtable[113]
    m_countdown = 9;
    m_done = 0;                                        // sb zero,164 @0x4756a4
    m_timer = new QTimer( this );                      // new(44) @0x4756b0
    m_timer->start( 1000, 0 );                         // @0x4756cc: 1000ms, singleShot=0
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( timeout() ) ); // @0x4756f0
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
