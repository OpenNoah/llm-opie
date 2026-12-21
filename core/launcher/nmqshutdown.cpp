/**********************************************************************
 ** NMQShutDown — np1000 auto-shutdown widget. RECONSTRUCTED from the
 ** vendor qpe binary (06-opie.md round 27y). Ctor FULLY decoded and byte-faithful (add71: 1284B vs
 ** vendor 1276B); hide decoded; add78: timeout/eventFilter/dtors FULLY
 ** decoded (the old "1380B timeout RE-FINE" note was a stale sweep).
 **********************************************************************/
#include "nmqshutdown.h"

#include <qimage.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <qevent.h>
#include <qcolor.h>
#include <qstring.h>
#include <qtextcodec.h>
#include <qlabel.h>
#include <qpalette.h>
#include <qtopia/qcopenvelope_qws.h>
#include <qpe/resource.h>
// np1000 vendor (add78): ODevice::inst()->playAlarmSound() in timeout()
#include <opie2/odevice.h>

using namespace Opie::Core;   // serverapp.cpp:62 convention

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
    // vendor (2026-12-18): a named path string declared before the pixmap
    // (destroyed last); the loaded image is a temporary.
    QString path( "np1000/systemsettings/auto_turnoff.png" );
    QPixmap pixmap;
    pixmap.convertFromImage( Resource::loadImage( path ).smoothScale( 320, 240 ), QPixmap::Auto );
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
    m_label->setAlignment( Qt::AlignCenter );   // vtable[110], vendor li a1,36 = 0x24 (HCenter|VCenter); was AlignTop|AlignHCenter = 12 (fixed 2026-12-18)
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
    // np1000 vendor (add78 RE): the vendor deletes BOTH pointer members —
    // D1 @0x474908 (164B) / D0 @0x474850 (184B) vs the tree's empty
    // 40B/88B: m_label (@0xa8) first via its virtual D0 call (vtable slot
    // 1), then null, then m_timer (@0x9c) + null. The nulls are explicit
    // source stores (gcc wouldn't invent them; they interleave with the
    // deletes — scheduling). Both members are new'd with `this` as parent
    // in the ctor, so the deletes also unlink them from the children list
    // before ~QWidget runs (no double-free).
    delete m_label;
    m_label = 0;
    delete m_timer;
    m_timer = 0;
}

// np1000 vendor @0x474a50 (2026-12-21, disassembly): a third copy of the GBK
// helper (the same body as launcher.cpp's and serverapp.cpp's gbkMessage),
// with no callers. It has external linkage here: gcc drops an unused static
// function, and the vendor kept this one; it is not exported because nothing
// references it. The name is lost.
QString gbkMessage( const char *s )
{
    QString str = s;
    str = QTextCodec::codecForName( "GBK" )->toUnicode( s );
    return str;
}

void NMQShutDown::hide()
{
    // np1000 vendor (add102 RE, decomp @0x474bb0): the timer is stopped when
    // active (inline QTimer::isActive, id >= 0 — unguarded member deref), and
    // the NP1000_shutdown(int) QCop message is sent ONLY on the expiry path:
    // if m_done is set it is cleared and the message carries the constant 1
    // (not the countdown). Then QWidget::hide().
    if ( m_timer->isActive() )
        m_timer->stop();
    if ( m_done ) {
        m_done = 0;
        QCopEnvelope e( "QPE/System", "NP1000_shutdown(int)" );
        e << 1;
    }
    QWidget::hide();
}

void NMQShutDown::timeout()
{
    // vendor @0x474d04 (1532B — add78 RE, FULLY decoded; the old 1380B
    // note was a stale sweep): a countdown scale. Each tick: if countdown
    // <= 0 -> EXPIRY; else rebuild an HTML table of cells numbered 1..9
    // (vendor loop s0=1, exits at s0==s2(10)); the cell equal to m_countdown
    // is highlighted with the widget colourGroup colours, the rest plain.
    // Show on m_label (member@168, virtual vtable+452 = setText), notify
    // ODevice, then decrement m_countdown (0x4751dc: member@160--).
    //
    // add78 EXPIRY (0x475268, reached by blez @0x474d48): if
    // m_timer->isActive() — the INLINE id>=0 test (bgez on [m_timer+0x24];
    // QTimer::id is the first member after QObject @0x24, isActive() inline
    // at qtimer.h) — then m_timer->stop(); then m_done = 1 (sb — char) +
    // close() — the NON-VIRTUAL inline close() (qwidget.h:771 `return
    // close( FALSE );`) expanding to the VIRTUAL close(bool alsoDelete)
    // (qwidget.h:358) = vtable slot 51 with a1=0.
    //
    // add78 COUNTDOWN: the loop variable is LONG — both .arg() cells bind
    // QString::arg(long,int,int) (argElii), not arg(int,...) (argEiii);
    // the highlighted cell INVERTS: %1 = colorGroup().foreground().name()
    // and %2 = colorGroup().background().name() — br[0]/br[10] of the
    // QColorGroup {QBrush* br@0, d@4} (ColorRole: Foreground=0,
    // Background=10 — qpalette.h:72), each name() behind its OWN
    // colorGroup() call (two calls in the codegen). setText has NO null
    // guard (the ctor always news the label with parent `this`). Then
    // **ODevice::inst()->playAlarmSound()** — vtable slot 25 (100/4),
    // resolved via libopiecore2's .rel.dyn @0xa3114 — the vendor BEEPS on
    // EVERY countdown tick.
    if ( m_countdown <= 0 ) {
        if ( m_timer->isActive() )
            m_timer->stop();
        m_done = 1;
        close();
        return;
    }
    QString html = "<qt><table ><tr>";
    for ( long i = 1; i < 10; i++ ) {   // vendor s0=1..9 (exit s0==10)
        if ( i == m_countdown )
            html += QString(
                "<td bgcolor=\"%1\" align=\"center\" ><font color=\"%2\" >&nbsp;%3</font></td>" )
                .arg( colorGroup().foreground().name() )
                .arg( colorGroup().background().name() )
                .arg( i );
        else
            html += QString( "<td align=center>&nbsp;%1</td>" ).arg( i );
    }
    html += "</tr></table></qt>";
    m_label->setText( html );   // member@168 (vtable+452 = QLabel::setText)
    ODevice::inst()->playAlarmSound();
    m_countdown--;
}

bool NMQShutDown::eventFilter( QObject *o, QEvent *e )
{
    // np1000 vendor (add78 RE, @0x474b38, 120B vs the tree's 20B stub):
    // mouse (2-5) AND key (6-7) events → hide() — the VIRTUAL slot-40
    // dispatch (vptr+0xa0) hitting NMQShutDown's own hide override (the
    // NP1000_shutdown QCop + timer stop) — + swallow (TRUE); other types
    // → FALSE. Any interaction dismisses the shutdown dialog.
    // SOURCE SHAPE (add78): SIX SEPARATE ifs — an || CHAIN, a SWITCH, an
    // IF-ELSE CHAIN (identical bodies!) or `if (type != 7) return FALSE`
    // all make gcc 4.1.2 fold the test into the sub+sltiu range idiom
    // (addiu -2; sltiu 6 — measured, 84B; the !=7 form gets canonicalized
    // back to beq×7). The six separate ifs survive as the `li v0,N; beq`
    // chain with the six identical bodies TAIL-MERGED into the single
    // hide block. REMAINING +12B (132 vs the vendor's 120): the vendor's
    // gcc inverted the LAST compare (bne type,7 over the hide block,
    // a1=0 in the delay slot) and shared ONE epilogue returning via a1
    // (li a1,1 / move v0,a1); the tree's gcc keeps beq×6 + two epilogues
    // (move v0,zero / li v0,1). Epilogue-merge + branch-polarity are
    // scheduling heuristics with no source-level control found — the
    // logic, chain shape, and merged hide block all match.
    int type = e->type();
    if ( type == QEvent::MouseButtonPress ) { hide(); return TRUE; }
    if ( type == QEvent::MouseButtonRelease ) { hide(); return TRUE; }
    if ( type == QEvent::MouseButtonDblClick ) { hide(); return TRUE; }
    if ( type == QEvent::MouseMove ) { hide(); return TRUE; }
    if ( type == QEvent::KeyPress ) { hide(); return TRUE; }
    if ( type == QEvent::KeyRelease ) { hide(); return TRUE; }
    return FALSE;
}
