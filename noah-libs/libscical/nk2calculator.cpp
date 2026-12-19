/*
 * NK2Calculator -- the SciCal main window (libscical.so).
 *
 * Reconstructed from the vendor disassembly and the decompile (ctor 0x1062c, page switches
 * 0x1ff28 / 0x200f8 / 0x100f8, ButtonClicked 0x102ac, GetButtonImage 0x10730).
 *
 * RE (approximate, marked where used):
 *  - ButtonClicked(5): the vendor posts a QPaintEvent for the title-bar strip to
 *    topData()->qwsManager (round-8 fix, audit 2026-12-15 F1; was update()).
 *  - GetButtonImage: round 8 verified the whole branch tree against the disassembly
 *    (0x10730..0x129f4): the button dispatch (5/6/4, else empty), the pressed/alt bits
 *    (state&1, (state>>1)&1 when pressed), the bSciMode checks (this+0xd8), the
 *    speaker check (*(pSimplePage+0xc8) == 1, pSimplePage at this+0xd0) and every file
 *    name. One error found and fixed: button 4 in scientific mode with iCalSort != 1
 *    uses pic_degree_btn_.png for both alt states (see the branch comment).
 *    The vendor reads pSimplePage without a NULL check; so does ours (2026-12-18).
 *    RE FULLY RE-VERIFIED 2026-12-15 (fix pass round 2d) against the vendor 8900 B
 *    (ours 1008 B — the vendor inlines qpeDir()+dir+name+QImage per branch, 14 path
 *    blocks; we build the path once): dispatch beq 5/6/4 else empty QImage (0x10770..
 *    0x1079c); the entry `srl v0,s1,0x1` (0x1077c) is the DELAY SLOT of `bnez v0,107c0`
 *    and feeds `andi a3,v0,0x1` at 0x107c0 — so the pressed path's alt marker IS
 *    (state>>1)&1, the unpressed path a3=0 (0x10788), matching `alt = pressed ?
 *    ((state>>1)&1) : 0`; button 5: bSciMode (lbu this+0xd8) -> 0x10f34 jinzhi
 *    (alt ? jinzhi2 : jinzhi), else iSpeakerOn (*(pSimplePage+0xc8)==1, pSimplePage
 *    this+0xd0) -> 0x11f24 speakeron else speakeroff; button 6: !bSciMode -> empty
 *    (0x10a8c beqz -> 0x107a4), else to_simplecal (alt ? btn2 : btn); button 4:
 *    !bSciMode -> to_scical (alt ? btn2 : btn), bSciMode -> the iCalSort import read
 *    (lw &iCalSort via GOT -30688 @0x11184, lw, beq 1 -> 0x1216c: alt ? degree_btn2 :
 *    degree_btn), iCalSort != 1 -> pic_degree_btn_.png for BOTH alts (0x1119c bnez a3
 *    -> 0x11ce4 and the 0x111a4 fallthrough — the two degree_btn_ literal refs
 *    0x11274/0x11db4). All 13 unique name literals + 14 dir literals match ours.
 *  - +0xd4 (pAccel) is the Escape QAccel made in the ctor (vendor 0x105dc stores it); the
 *    destructor deletes it.
 */
#include "nk2calculator.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qapplication.h>
#include <qevent.h>
#include <qaccel.h>
#include <qtimer.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qmainwindow.h>

// libsciparser: iCalSort (the number-base sort of the scientific page).
#include "../libsciparser/sciparser.h"

// Path of the title-bar button pictures (vendor string, prefixed with qpeDir()).
static const char kBtnDir[] = "/pics/np1000/calc/btl_button/";

NK2Calculator::NK2Calculator( QWidget *parent, const char *name, WFlags f, bool hasTaskBar )
    : NMQMainWindow( parent, name, f | WType_TopLevel | WStyle_ContextHelp, hasTaskBar )  /* vendor: f | 0x4001 */
{
    /* vendor 0x10594..0x105a8: both page pointers and both flags are cleared
     * before the first page switch. Without this pSimplePage was garbage, the
     * "== 0" test skipped the new, and setCentralWidget crashed (VM). */
    clearWFlags( 0x200 );
    pSciPage = 0;
    pSimplePage = 0;
    bSciMode = false;
    bSciCreated = false;
    NK2CalculatorToSimpleCal();

    QAccel *accel = new QAccel( this, (const char *)0 );
    pAccel = accel;                             // +0xd4, deleted in the dtor
    int id = accel->insertItem( 0x1000 );       // Key_Escape
    accel->connectItem( id, this, SLOT( pressQuitWindow() ) );
}

NK2Calculator::~NK2Calculator()
{
    if ( pSciPage ) {
        delete pSciPage;
        pSciPage = 0;
    }
    if ( pSimplePage ) {
        delete pSimplePage;
        pSimplePage = 0;
    }
    if ( pAccel )
        delete pAccel;
}

void NK2Calculator::pressQuitWindow()
{
    close( FALSE );
}

// Drops the simple page (the vendor deletes it through its virtual destructor).
void NK2Calculator::deleteAP()
{
    delete pSimplePage;
    pSimplePage = 0;
}

void NK2Calculator::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == 0x1000 )
        close( FALSE );
}

void NK2Calculator::paintEvent( QPaintEvent *e )
{
    setFixedSize( 320, 240 );
    QMainWindow::paintEvent( e );
}

void NK2Calculator::closeEvent( QCloseEvent *e )
{
    if ( pSimplePage != 0 )
        pSimplePage->calcStopMp3();
    QMainWindow::closeEvent( e );
}

// Title-bar buttons: 5 speaker (simple page) or number-base menu (scientific page);
// 6 switch to the simple page; 4 switch to the scientific page or the angle menu.
void NK2Calculator::ButtonClicked( WindowDecorationInterface::Button b )
{
    int button = (int)b;
    if ( button == 5 ) {
        if ( !bSciMode ) {
            if ( pSimplePage != 0 )
                pSimplePage->speakerBtnProcess();
        } else {
            if ( pSciPage != 0 )
                pSciPage->jinzhiPopupMenu();
        }
        /* Audit 2026-12-15 (F1): the vendor does not update() here. It posts a
         * QPaintEvent covering the title-bar strip (the rows above the client
         * area) to the window-system manager so the decoration (the speaker
         * icon) is repainted. Vendor 0x10328..0x103d4 (speaker) and
         * 0x10474..0x10504 (jinzhi): ev = new QPaintEvent; ev->type = Paint;
         * rec = (0,-24, crect.x2-crect.x1, -1) -- i.e. QRect(0,-24,width(),24),
         * whose stored corners are x1=0, y1=-24, x2=width()-1 = crect.x2-
         * crect.x1, y2=-1; reg = QRegion(rec, Rectangle); erase = FALSE; then
         * QApplication::postEvent(topData()->qwsManager, ev). The vendor has no
         * NULL check on topData()/qwsManager; both are non-null for this
         * realized top-level window. */
        QApplication::postEvent( topData()->qwsManager,
                                 new QPaintEvent( QRect( 0, -24, width(), 24 ), FALSE ) );
        return;
    }
    if ( button == 6 ) {
        if ( bSciMode )
            NK2CalculatorToSimpleCal();
        return;
    }
    if ( button == 4 ) {
        if ( !bSciMode )
            NK2CalculatorToSciCal();
        else if ( bSciCreated && pSciPage != 0 )
            pSciPage->anglePopupMenu();
    }
}

// Button width: 39 except button 5 in the simple mode (the base width).
int NK2Calculator::GetButtonWidth( WindowDecorationInterface::Button b )
{
    if ( (int)b == 5 && !bSciMode )
        return NMTitleButtonsInterface::GetButtonWidth( b );
    return 0x27;
}

int NK2Calculator::GetButtonIntervalWidth( WindowDecorationInterface::Button )
{
    return 1;
}

void NK2Calculator::hideTaskBarProgram()
{
}

// Title-bar icon for the button and the state (bit 0 pressed, bit 1 the alternate picture).
// Vendor 0x10730 (8900 B): one QImage (the return value), and each of the 14
// leaves assigns it from qpeDir() + kBtnDir + name, built inline. The vendor
// reads pSimplePage->iSpeakerOn without a NULL check.
#define NK2_BTN_IMAGE( name ) \
    img = QImage( QPEApplication::qpeDir() + kBtnDir + name )

QImage NK2Calculator::GetButtonImage( WindowDecorationInterface::Button button, int state ) const
{
    QImage img;
    bool alt = FALSE;
    if ( state & 1 )
        alt = ( (uint)state >> 1 ) & 1;

    if ( button == 5 ) {
        if ( bSciMode ) {
            if ( alt )
                NK2_BTN_IMAGE( "pic_jinzhi_btn2.png" );
            else
                NK2_BTN_IMAGE( "pic_jinzhi_btn.png" );
        } else if ( pSimplePage->iSpeakerOn == 1 ) {
            if ( alt )
                NK2_BTN_IMAGE( "pic_speakeron2.png" );
            else
                NK2_BTN_IMAGE( "pic_speakeron.png" );
        } else {
            if ( alt )
                NK2_BTN_IMAGE( "pic_speakeroff2.png" );
            else
                NK2_BTN_IMAGE( "pic_speakeroff.png" );
        }
    } else if ( button == 6 ) {
        if ( bSciMode ) {
            if ( alt )
                NK2_BTN_IMAGE( "pic_to_simplecal_btn2.png" );
            else
                NK2_BTN_IMAGE( "pic_to_simplecal_btn.png" );
        }
    } else if ( button == 4 ) {
        if ( !bSciMode ) {
            if ( alt )
                NK2_BTN_IMAGE( "pic_to_scical_btn2.png" );
            else
                NK2_BTN_IMAGE( "pic_to_scical_btn.png" );
        } else if ( iCalSort == 1 ) {
            if ( alt )
                NK2_BTN_IMAGE( "pic_degree_btn2.png" );
            else
                NK2_BTN_IMAGE( "pic_degree_btn.png" );
        } else {
            // RE round 8: pic_degree_btn_.png for both alt states (two identical
            // blocks at 0x111a4/0x11ce4).
            if ( alt )
                NK2_BTN_IMAGE( "pic_degree_btn_.png" );
            else
                NK2_BTN_IMAGE( "pic_degree_btn_.png" );
        }
    }
    return img;
}

#undef NK2_BTN_IMAGE

// Switches to the scientific page (creating it on the first use).
void NK2Calculator::NK2CalculatorToSciCal()
{
    bSciMode = true;
    SetCustomButtons( 3 );
    iCalSort = 1;
    if ( pSciPage == 0 ) {
        pSciPage = new NK2ScicalImpl( this, 0, 0x4000, 0 );
        bSciCreated = true;
    }
    setName( "SciCalWindow" );
    setCentralWidget( pSciPage );
    setCaption( tr( "\xbf\xc6\xd1\xa7\xbc\xc6\xcb\xe3\xc6\xf7" ) );  // 科学计算器
    QPEApplication::setInputMethodHint( this, QPEApplication::AlwaysOff );
    Global::hideInputMethod();
    if ( pSimplePage != 0 ) {
        pSimplePage->calcStopMp3();
        QTimer::singleShot( 10, this, SLOT( deleteAP() ) );
    }
}

// Switches to the simple page (creating it on the first use).
void NK2Calculator::NK2CalculatorToSimpleCal()
{
    bSciMode = false;
    if ( pSimplePage == 0 )
        pSimplePage = new NK2SimpleCalImpl( this, 0, 0, 0 );
    setName( "SimpleWindow" );
    setCaption( tr( "\xbc\xf2\xb5\xa5\xbc\xc6\xcb\xe3\xc6\xf7" ) );  // 简单计算器
    setCentralWidget( pSimplePage );
    SetCustomButtons( 2 );
    QPEApplication::setInputMethodHint( this, QPEApplication::AlwaysOff );
    Global::hideInputMethod();
    if ( pSciPage != 0 ) {
        delete pSciPage;
        pSciPage = 0;
    }
}

#include "nk2calculator.moc"
