/*
 * NK2Scical -- the scientific-calculator page of SciCal (libscical.so).
 *
 * Reconstructed from the vendor disassembly (ctor 0x19da4, createAllPushButton 0x41858,
 * the mode functions 0x41564 .. 0x2daf8, the popup menus 0x18c7c / 0x19858, the picture
 * setters 0x37f40 / 0x2e608 / 0x241d8 / 0x1abb4). Button texts, geometry and the four picture
 * tables are the vendor values (see the tables below).
 *
 * RE (approximate, marked where used):
 *  - degreeScical and gradScical: the icon literal is taken from displayDegreeIcon (the same
 *    icon per trig mode); the vendor literal for these two was not read directly.
 *  - Picture tables: per mode, the normal and the clicked picture of each button (vendor
 *    pixmap calls in the order normal loop, update loop, clicked loop).
 */
#include "nk2scical.h"

#include <qpe/qpeapplication.h>
#include <qfont.h>
#include <qpixmap.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#include <qpopupmenu.h>
#include <qpoint.h>
#include <qsizepolicy.h>
#include <qmultilineedit.h>

// libsciparser globals: trig mode (iCalTm) and the number-base sort (iCalSort).
#include "../libsciparser/sciparser.h"

// createAllPushButton (vendor 0x41858) writes the 44 keys out in member
// order (+0xc8..+0x174): new NMTagButton(label, this), then setGeometry.
// The two tr() labels are \xa1\xcc / "2\xa1\xcc" (square root / 2nd root).

// Menu item texts (GBK, as the vendor).
static const char kMenuBin[] = "\xb6\xfe \xbd\xf8 \xd6\xc6";      // binary
static const char kMenuOct[] = "\xb0\xcb \xbd\xf8 \xd6\xc6";      // octal
static const char kMenuDec[] = "\xca\xae \xbd\xf8 \xd6\xc6";      // decimal
static const char kMenuHex[] = "\xca\xae\xc1\xf9\xbd\xf8\xd6\xc6"; // hexadecimal
static const char kMenuDeg[] = "\xbd\xc7\xb6\xc8";                // angle (degree)
static const char kMenuRad[] = "\xbb\xa1\xb6\xc8";                // radian
static const char kMenuGrad[] = "\xcc\xdd\xb6\xc8";               // gradian

NK2Scical::NK2Scical( QWidget *parent, const char *name, WFlags f, bool hasTaskBar )
    : NMQWidget( parent, name, f, hasTaskBar )
{
    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/SCICAL_DECBACKGROUND_PIC.png", 0, QPixmap::Auto ) );
    connect( this, SIGNAL( singalCreatePushButton() ), this, SLOT( createAllPushButton() ) );
    singalCreatePushButton();
#ifdef NOAH_HOST_RESIZE
    noahStretch = new NoahStretch( this, QSize( 320, 214 ), QSize( 320, 240 ) );
    // Nothing scales: the display's panel grows (its inside repeated, the
    // display with it); the skinned key grid keeps its size, at the bottom,
    // centred, the frame's inside repeated beside it.
    noahStretch->stretch( display );
    noahStretch->repeatRow( 60 );
    noahStretch->repeatColumn( 0, 68, 160 );
    noahStretch->repeatColumn( 68, 214, 2 );
    noahStretch->repeatColumn( 68, 214, 317 );
#endif
}

#ifdef NOAH_HOST_RESIZE
// Host resize: as NK2SimpleCal's.
void NK2Scical::resizeEvent( QResizeEvent * )
{
    noahStretch->apply();
}
#endif

NK2Scical::~NK2Scical()
{
    /* Audit 2026-12-15 F3: the vendor dtor (0x18b14/0x18b8c/0x18bec) calls
     * wm_delete_process() after the vptr init and before ~NMQWidget, freeing
     * the display/temp buffers (pCalDspBuf/pCalBufTmp) that
     * scical_wm_create_without_clrMr mallocs on each create. Without it those
     * buffers leak on every page switch. */
    wm_delete_process();
}

// Creates the mode labels, the display and the 44 keys, then the decimal picture set.
void NK2Scical::createAllPushButton()
{
    iMode = 0;

    lblDec = new QLabel( QString( "dec" ), this, 0, 0 );
    lblDec->setGeometry( 4, 1, 30, 13 );
    lblDec->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_decicon.png" ) );
    lblDec->setSizePolicy( QSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed ) );

    lblDeg = new QLabel( QString( "deg" ), this, 0, 0 );
    lblDeg->setGeometry( 4, 15, 30, 13 );
    lblDeg->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_degicon.png" ) );
    lblDeg->setSizePolicy( QSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed ) );

    lbl2nd = new QLabel( QString( "2nd" ), this, 0, 0 );
    lbl2nd->setGeometry( 4, 29, 30, 13 );
    lbl2nd->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2ndicon.png" ) );
    lbl2nd->setSizePolicy( QSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed ) );
    lbl2nd->hide();   // vendor 0x41fbc: the 2nd indicator starts hidden

    lblHyp = new QLabel( QString( "hyp" ), this, 0, 0 );
    lblHyp->setGeometry( 4, 43, 30, 13 );
    lblHyp->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_hypicon.png" ) );
    lblHyp->setSizePolicy( QSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed ) );
    lblHyp->hide();

    lblMem = new QLabel( QString( "mem" ), this, 0, 0 );
    lblMem->setGeometry( 4, 57, 30, 13 );
    lblMem->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_memicon.png" ) );
    lblMem->setSizePolicy( QSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed ) );
    lblMem->hide();

    // Display: multi-line edit, read-only, word wrap (vendor values).
    display = new NK2MultiLineEdit( this, 0 );
    display->setGeometry( 42, 4, 268, 62 );
    display->setFocus();
    display->setFrameStyle( 0 );
    display->setMaxLength( 1024 );
    display->setWordWrap( (QMultiLineEdit::WordWrap)1 );
    display->setWrapPolicy( (QMultiLineEdit::WrapPolicy)1 );
    display->setFont( QFont( QString( "Helvetica" ), 18, 75, FALSE ) );
    display->setEdited( FALSE );
    display->setMaxLineLength( 35 );
    display->setWordWrap( (QMultiLineEdit::WordWrap)1 );
    display->setReadOnly( TRUE );

    // The 44 keys, in member order.
    btn[0] = new NMTagButton( QString( "N!" ), this, 0 );
    btn[0]->setGeometry( 20, 74, 30, 23 );
    btn[1] = new NMTagButton( QString( "MR" ), this, 0 );
    btn[1]->setGeometry( 20, 102, 30, 23 );
    btn[2] = new NMTagButton( QString( "MC" ), this, 0 );
    btn[2]->setGeometry( 20, 130, 30, 23 );
    btn[3] = new NMTagButton( QString( "M-" ), this, 0 );
    btn[3]->setGeometry( 20, 158, 30, 23 );
    btn[4] = new NMTagButton( QString( "M+" ), this, 0 );
    btn[4]->setGeometry( 20, 186, 30, 23 );
    btn[5] = new NMTagButton( QString( "rnd" ), this, 0 );
    btn[5]->setGeometry( 54, 74, 30, 23 );
    btn[6] = new NMTagButton( QString( "10^x" ), this, 0 );
    btn[6]->setGeometry( 54, 102, 30, 23 );
    btn[7] = new NMTagButton( QString( "e^x" ), this, 0 );
    btn[7]->setGeometry( 54, 130, 30, 23 );
    btn[8] = new NMTagButton( QString( "x^y" ), this, 0 );
    btn[8]->setGeometry( 54, 158, 30, 23 );
    btn[9] = new NMTagButton( QString( "x^2" ), this, 0 );
    btn[9]->setGeometry( 54, 186, 30, 23 );
    btn[10] = new NMTagButton( QString( "2nd" ), this, 0 );
    btn[10]->setGeometry( 86, 74, 30, 23 );
    btn[11] = new NMTagButton( QString( "log" ), this, 0 );
    btn[11]->setGeometry( 86, 102, 30, 23 );
    btn[12] = new NMTagButton( QString( "ln" ), this, 0 );
    btn[12]->setGeometry( 86, 130, 30, 23 );
    btn[13] = new NMTagButton( tr( "\xa1\xcc" ), this, 0 );
    btn[13]->setGeometry( 86, 158, 30, 23 );
    btn[14] = new NMTagButton( tr( "2\xa1\xcc" ), this, 0 );
    btn[14]->setGeometry( 86, 186, 30, 23 );
    btn[15] = new NMTagButton( QString( "EE" ), this, 0 );
    btn[15]->setGeometry( 118, 74, 30, 23 );
    btn[16] = new NMTagButton( QString( "Hyp" ), this, 0 );
    btn[16]->setGeometry( 118, 102, 30, 23 );
    btn[17] = new NMTagButton( QString( "sin" ), this, 0 );
    btn[17]->setGeometry( 118, 130, 30, 23 );
    btn[18] = new NMTagButton( QString( "cos" ), this, 0 );
    btn[18]->setGeometry( 118, 158, 30, 23 );
    btn[19] = new NMTagButton( QString( "tan" ), this, 0 );
    btn[19]->setGeometry( 118, 186, 30, 23 );
    btn[20] = new NMTagButton( QString( "pi" ), this, 0 );
    btn[20]->setGeometry( 149, 74, 30, 23 );
    btn[21] = new NMTagButton( QString( "7" ), this, 0 );
    btn[21]->setGeometry( 149, 102, 30, 23 );
    btn[22] = new NMTagButton( QString( "4" ), this, 0 );
    btn[22]->setGeometry( 149, 130, 30, 23 );
    btn[23] = new NMTagButton( QString( "1" ), this, 0 );
    btn[23]->setGeometry( 149, 158, 30, 23 );
    btn[24] = new NMTagButton( QString( "0" ), this, 0 );
    btn[24]->setGeometry( 149, 186, 30, 23 );
    btn[25] = new NMTagButton( QString( "(" ), this, 0 );
    btn[25]->setGeometry( 181, 74, 30, 23 );
    btn[26] = new NMTagButton( QString( "8" ), this, 0 );
    btn[26]->setGeometry( 181, 102, 30, 23 );
    btn[27] = new NMTagButton( QString( "5" ), this, 0 );
    btn[27]->setGeometry( 181, 130, 30, 23 );
    btn[28] = new NMTagButton( QString( "2" ), this, 0 );
    btn[28]->setGeometry( 181, 158, 30, 23 );
    btn[29] = new NMTagButton( QString( "." ), this, 0 );
    btn[29]->setGeometry( 181, 186, 30, 23 );
    btn[30] = new NMTagButton( QString( ")" ), this, 0 );
    btn[30]->setGeometry( 213, 74, 30, 23 );
    btn[31] = new NMTagButton( QString( "9" ), this, 0 );
    btn[31]->setGeometry( 213, 102, 30, 23 );
    btn[32] = new NMTagButton( QString( "6" ), this, 0 );
    btn[32]->setGeometry( 213, 130, 30, 23 );
    btn[33] = new NMTagButton( QString( "3" ), this, 0 );
    btn[33]->setGeometry( 213, 158, 30, 23 );
    btn[34] = new NMTagButton( QString( "+/-" ), this, 0 );
    btn[34]->setGeometry( 213, 186, 30, 23 );
    btn[35] = new NMTagButton( QString( "+" ), this, 0 );
    btn[35]->setGeometry( 246, 74, 30, 23 );
    btn[36] = new NMTagButton( QString( "-" ), this, 0 );
    btn[36]->setGeometry( 246, 102, 30, 23 );
    btn[37] = new NMTagButton( QString( "*" ), this, 0 );
    btn[37]->setGeometry( 246, 130, 30, 23 );
    btn[38] = new NMTagButton( QString( "/" ), this, 0 );
    btn[38]->setGeometry( 246, 158, 30, 23 );
    btn[39] = new NMTagButton( QString( "%" ), this, 0 );
    btn[39]->setGeometry( 246, 186, 30, 23 );
    btn[40] = new NMTagButton( QString( "<-" ), this, 0 );
    btn[40]->setGeometry( 278, 74, 30, 23 );
    btn[41] = new NMTagButton( QString( "AC" ), this, 0 );
    btn[41]->setGeometry( 278, 102, 30, 23 );
    btn[42] = new NMTagButton( QString( "CE" ), this, 0 );
    btn[42]->setGeometry( 278, 130, 30, 23 );
    btn[43] = new NMTagButton( QString( "=" ), this, 0 );
    btn[43]->setGeometry( 278, 158, 30, 51 );

    setDecButtonPicDisplay();
    scical_wm_create_init();
    iCalTm = 0;
    scical_set_TrigMode();
}

// Enable/disable groups (vendor button sets, by member offset).
void NK2Scical::hexOctEnableBtn()
{
    btn[26]->setEnabled( TRUE );  // +0x130
    btn[31]->setEnabled( TRUE );  // +0x144
    btn[19]->setEnabled( TRUE );  // +0x114
    btn[18]->setEnabled( TRUE );  // +0x110
    btn[17]->setEnabled( TRUE );  // +0x10c
    btn[16]->setEnabled( TRUE );  // +0x108
    btn[15]->setEnabled( TRUE );  // +0x104
    btn[20]->setEnabled( TRUE );  // +0x118
}

void NK2Scical::octBinEnableBtn()
{
    btn[28]->setEnabled( TRUE );  // +0x138
    btn[33]->setEnabled( TRUE );  // +0x14c
    btn[22]->setEnabled( TRUE );  // +0x120
    btn[27]->setEnabled( TRUE );  // +0x134
    btn[32]->setEnabled( TRUE );  // +0x148
    btn[21]->setEnabled( TRUE );  // +0x11c
}

void NK2Scical::hexOctDisableBtn()
{
    btn[26]->setDisabled( TRUE );
    btn[31]->setDisabled( TRUE );
    btn[19]->setDisabled( TRUE );
    btn[18]->setDisabled( TRUE );
    btn[17]->setDisabled( TRUE );
    btn[16]->setDisabled( TRUE );
    btn[15]->setDisabled( TRUE );
    btn[20]->setDisabled( TRUE );
}

void NK2Scical::octBinDisableBtn()
{
    btn[28]->setDisabled( TRUE );
    btn[33]->setDisabled( TRUE );
    btn[22]->setDisabled( TRUE );
    btn[27]->setDisabled( TRUE );
    btn[32]->setDisabled( TRUE );
    btn[21]->setDisabled( TRUE );
}

// Hex letters (A..F) and the decimal function names share the same six keys.
void NK2Scical::decHexEnableBtn()
{
    btn[6]->setEnabled( TRUE );   // +0xe0
    btn[7]->setEnabled( TRUE );   // +0xe4
    btn[29]->setEnabled( TRUE );  // +0x13c
    btn[10]->setEnabled( TRUE );  // +0xf0
    btn[15]->setText( QString( "EE" ) );
    btn[16]->setText( QString( "Hyp" ) );
    btn[17]->setText( QString( "sin" ) );
    btn[18]->setText( QString( "cos" ) );
    btn[19]->setText( QString( "tan" ) );
    btn[20]->setText( QString( "n" ) );
}

void NK2Scical::decHexDisableBtn()
{
    btn[6]->setDisabled( TRUE );
    btn[7]->setDisabled( TRUE );
    btn[29]->setDisabled( TRUE );
    btn[10]->setDisabled( TRUE );
    btn[15]->setText( QString( "E" ) );
    btn[16]->setText( QString( "D" ) );
    btn[17]->setText( QString( "C" ) );
    btn[18]->setText( QString( "B" ) );
    btn[19]->setText( QString( "A" ) );
    btn[20]->setText( QString( "F" ) );
}

// Number-base modes. iMode: 0 decimal, 1 hex, 2 binary, 3 octal.
void NK2Scical::decimalScical()
{
    if ( iMode == 3 ) {
        hexOctEnableBtn();
        decHexEnableBtn();
    } else if ( iMode == 1 ) {
        decHexEnableBtn();
    } else if ( iMode == 0 ) {
    } else if ( iMode == 2 ) {
        octBinEnableBtn();
        hexOctEnableBtn();
        decHexEnableBtn();
    }
    iMode = 0;
    lblDec->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_decicon.png", 0, QPixmap::Auto ) );
    lblDec->show();
    lblDeg->show();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM( 1 );
    setDecButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

void NK2Scical::hexScical()
{
    if ( iMode == 3 ) {
        hexOctEnableBtn();
    } else if ( iMode == 1 ) {
    } else if ( iMode == 0 ) {
        decHexDisableBtn();
    } else if ( iMode == 2 ) {
        octBinEnableBtn();
        hexOctEnableBtn();
    }
    iMode = 1;
    lblDec->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_hexicon.png", 0, QPixmap::Auto ) );
    scical_key_process_program( 0x58 );
    lblDec->show();
    lblDeg->hide();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM( 0 );
    setHexButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

void NK2Scical::binaryScical()
{
    if ( iMode == 3 ) {
        octBinDisableBtn();
    } else if ( iMode == 1 ) {
        hexOctDisableBtn();
        octBinDisableBtn();
    } else if ( iMode == 0 ) {
        decHexDisableBtn();
        hexOctDisableBtn();
        octBinDisableBtn();
    }
    iMode = 2;
    lblDec->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_binicon.png", 0, QPixmap::Auto ) );
    lblDec->show();
    lblDeg->hide();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM( 3 );
    setBinButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

void NK2Scical::octavoScical()
{
    if ( iMode == 3 ) {
    } else if ( iMode == 1 ) {
        hexOctDisableBtn();
    } else if ( iMode == 0 ) {
        decHexDisableBtn();
        hexOctDisableBtn();
    } else if ( iMode == 2 ) {
        octBinEnableBtn();
    }
    iMode = 3;
    lblDec->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_octicon.png", 0, QPixmap::Auto ) );
    lblDec->show();
    lblDeg->hide();
    scical_WM_NOTIFY_PARM_ID_MENU_NUM( 2 );
    setOctButtonPicDisplay();
    emit ScicalImpl_scical_display_pCalDspBuf();
}

// Angle modes: the trig mode iCalTm (0 degree, 1 radian, 2 gradian) and its icon.
void NK2Scical::degreeScical()
{
    iCalTm = 0;
    lblDeg->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_degicon.png", 0, QPixmap::Auto ) );
    scical_set_TrigMode();
}

void NK2Scical::radianScical()
{
    iCalTm = 1;
    lblDeg->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_radicon.png", 0, QPixmap::Auto ) );
    scical_set_TrigMode();
}

void NK2Scical::gradScical()
{
    iCalTm = 2;
    lblDeg->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_gradicon.png", 0, QPixmap::Auto ) );
    scical_set_TrigMode();
}

// Icon of the trig mode in the angle label (0 degree, 1 radian, 2 gradian, 3 hidden).
// Not identical: registers, and which of the equal ~QString tails are shared.
void NK2Scical::displayDegreeIcon()
{
    if ( iCalTm == 1 ) {
        lblDeg->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_radicon.png", 0, QPixmap::Auto ) );
        lblDeg->show();
    } else if ( iCalTm == 0 ) {
        lblDeg->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_degicon.png", 0, QPixmap::Auto ) );
        lblDeg->show();
    } else if ( iCalTm == 2 ) {
        lblDeg->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_gradicon.png", 0, QPixmap::Auto ) );
        lblDeg->show();
    } else if ( iCalTm == 3 ) {
        lblDeg->hide();
    }
}

// Menu item of the number base for the sort iCalSort (vendor mapping).
void NK2Scical::setjinzhiPopMenuItemno()
{
    switch ( iCalSort ) {
    case 1: iJinziItemNo = 2; break;
    case 0: iJinziItemNo = 3; break;
    case 2: iJinziItemNo = 1; break;
    case 3: iJinziItemNo = 0; break;
    default: break;
    }
}

// Menu item of the angle for the trig mode iCalTm (3 maps to 0, as the vendor).
void NK2Scical::setDegreePopMenuItemno()
{
    if ( iCalTm == 1 )
        iDegreeItemNo = 1;
    else if ( iCalTm == 0 )
        iDegreeItemNo = 0;
    else if ( iCalTm == 2 )
        iDegreeItemNo = 2;
    else if ( iCalTm == 3 )
        iDegreeItemNo = 0;
}

// Number-base icon in the mode label (0 hex, 1 decimal, 2 octal, 3 binary by iCalSort).
void NK2Scical::displayJinziIcon()
{
    switch ( iCalSort ) {
    case 0:
        lblDec->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_hexicon.png", 0, QPixmap::Auto ) );
        iJinziItemNo = 3;
        setDegreePopMenuItemno();
        break;
    case 1:
        lblDec->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_decicon.png", 0, QPixmap::Auto ) );
        iJinziItemNo = 2;
        setDegreePopMenuItemno();
        break;
    case 2:
        lblDec->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_octicon.png", 0, QPixmap::Auto ) );
        iJinziItemNo = 1;
        setDegreePopMenuItemno();
        break;
    case 3:
        lblDec->setPixmap( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_binicon.png", 0, QPixmap::Auto ) );
        iJinziItemNo = 0;
        setDegreePopMenuItemno();
        break;
    default:
        break;
    }
}

// Number-base menu: four modes, the current one checked; the selection sets iJinziItemNo.
void NK2Scical::jinzhiPopupMenu()
{
    QPopupMenu *menu = new QPopupMenu( this, 0 );
    setjinzhiPopMenuItemno();
    menu->insertItem( tr( kMenuBin ), this, "1binaryScical()", 0, 0 );
    menu->insertItem( tr( kMenuOct ), this, "1octavoScical()", 0, 1 );
    menu->insertItem( tr( kMenuDec ), this, "1decimalScical()", 0, 2 );
    menu->insertItem( tr( kMenuHex ), this, "1hexScical()", 0, 3 );
    menu->setCheckable( TRUE );
    menu->setItemChecked( iJinziItemNo, TRUE );
    menu->setActiveItem( iJinziItemNo );
    connect( menu, SIGNAL( activated(int) ), this, SLOT( setMenuJinziItemChecked(int) ) );
    QPoint p( 200, 0 );
#ifdef NOAH_HOST_RESIZE
    p.rx() += width() - 320;            // under its title button, right-aligned
#endif
    menu->popup( mapToGlobal( p ), 0 );
    menu->setFocus();
    menu->exec();
    delete menu;
}

// Angle menu: degree, radian, gradian; the current one checked.
void NK2Scical::anglePopupMenu()
{
    setDegreePopMenuItemno();
    // RE vendor 0x197ec (decoded, libscical fix pass round 2): the angle menu
    // exists only in decimal mode -- iMode (+0x178) is read right after
    // setDegreePopMenuItemno() and a non-zero mode returns before the menu is
    // built (0x19824 lw/0x1982c beqz -> epilogue).  The old code had no guard.
    if ( iMode != 0 )
        return;
    QPopupMenu *menu = new QPopupMenu( this, 0 );
    menu->insertItem( tr( kMenuDeg ), this, "1degreeScical()", 0, 0 );
    menu->insertItem( tr( kMenuRad ), this, "1radianScical()", 0, 1 );
    menu->insertItem( tr( kMenuGrad ), this, "1gradScical()", 0, 2 );
    menu->setCheckable( TRUE );
    menu->setItemChecked( iDegreeItemNo, TRUE );
    menu->setActiveItem( iDegreeItemNo );
    connect( menu, SIGNAL( activated(int) ), this, SLOT( setMenuJiaoDuItemChecked(int) ) );
    QPoint p( 257, 0 );                 // vendor: x 257 (the jinzhi menu: 200)
#ifdef NOAH_HOST_RESIZE
    p.rx() += width() - 320;            // under its title button, right-aligned
#endif
    menu->popup( mapToGlobal( p ), 0 );
    // RE vendor 0x19ae4-0x19afc: popup goes STRAIGHT to exec -- there is no
    // setFocus() (vtable slot 136) in the vendor; the old call was ours (the
    // audit's "one extra virtual call").
    menu->exec();
    delete menu;
}

void NK2Scical::setMenuJinziItemChecked( int item )
{
    iJinziItemNo = item;
}

void NK2Scical::setMenuJiaoDuItemChecked( int item )
{
    iDegreeItemNo = item;
}

// Picture sets of the four modes. The vendor writes every call out: for
// btn[i] (this+0xc8+4*i) 44 setPixmapData, 44 update(), 44 setClkPixmapData,
// each with qpeDir() + a full literal path. Oct's clicked #20 is
// "pic_f_bs.png" in the vendor (kept). Generated from the vendor
// disassembly (2026-12-19).
void NK2Scical::setDecButtonPicDisplay()
{
    btn[0]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ni.png" ) );
    btn[1]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mr.png" ) );
    btn[2]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mc.png" ) );
    btn[3]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_msub.png" ) );
    btn[4]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_madd.png" ) );
    btn[5]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rnd.png" ) );
    btn[6]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_pow10x.png" ) );
    btn[7]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powex.png" ) );
    btn[8]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powxy.png" ) );
    btn[9]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx2.png" ) );
    btn[10]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2nd.png" ) );
    btn[11]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_log.png" ) );
    btn[12]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ln.png" ) );
    btn[13]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx1y.png" ) );
    btn[14]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx12.png" ) );
    btn[15]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ee.png" ) );
    btn[16]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_hyp.png" ) );
    btn[17]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_sin.png" ) );
    btn[18]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_cos.png" ) );
    btn[19]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_tan.png" ) );
    btn[20]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_pi.png" ) );
    btn[21]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_7.png" ) );
    btn[22]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_4.png" ) );
    btn[23]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_1.png" ) );
    btn[24]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_0.png" ) );
    btn[25]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_leftcom.png" ) );
    btn[26]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_8.png" ) );
    btn[27]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_5.png" ) );
    btn[28]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2.png" ) );
    btn[29]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_point.png" ) );
    btn[30]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rightcom.png" ) );
    btn[31]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_9.png" ) );
    btn[32]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_6.png" ) );
    btn[33]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_3.png" ) );
    btn[34]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_minus.png" ) );
    btn[35]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_add.png" ) );
    btn[36]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_sub.png" ) );
    btn[37]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mul.png" ) );
    btn[38]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_div.png" ) );
    btn[39]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_percent.png" ) );
    btn[40]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_del.png" ) );
    btn[41]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ac.png" ) );
    btn[42]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ce.png" ) );
    btn[43]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_equ.png" ) );
    btn[0]->update();
    btn[1]->update();
    btn[2]->update();
    btn[3]->update();
    btn[4]->update();
    btn[5]->update();
    btn[6]->update();
    btn[7]->update();
    btn[8]->update();
    btn[9]->update();
    btn[10]->update();
    btn[11]->update();
    btn[12]->update();
    btn[13]->update();
    btn[14]->update();
    btn[15]->update();
    btn[16]->update();
    btn[17]->update();
    btn[18]->update();
    btn[19]->update();
    btn[20]->update();
    btn[21]->update();
    btn[22]->update();
    btn[23]->update();
    btn[24]->update();
    btn[25]->update();
    btn[26]->update();
    btn[27]->update();
    btn[28]->update();
    btn[29]->update();
    btn[30]->update();
    btn[31]->update();
    btn[32]->update();
    btn[33]->update();
    btn[34]->update();
    btn[35]->update();
    btn[36]->update();
    btn[37]->update();
    btn[38]->update();
    btn[39]->update();
    btn[40]->update();
    btn[41]->update();
    btn[42]->update();
    btn[43]->update();
    btn[0]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_nis.png" ) );
    btn[1]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mrs.png" ) );
    btn[2]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mcs.png" ) );
    btn[3]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_msubs.png" ) );
    btn[4]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_madds.png" ) );
    btn[5]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rnds.png" ) );
    btn[6]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_pow10xs.png" ) );
    btn[7]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powexs.png" ) );
    btn[8]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powxys.png" ) );
    btn[9]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx2s.png" ) );
    btn[10]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2nds.png" ) );
    btn[11]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_logs.png" ) );
    btn[12]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_lns.png" ) );
    btn[13]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx1ys.png" ) );
    btn[14]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx12s.png" ) );
    btn[15]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ees.png" ) );
    btn[16]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_hyps.png" ) );
    btn[17]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_sins.png" ) );
    btn[18]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_coss.png" ) );
    btn[19]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_tans.png" ) );
    btn[20]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_pis.png" ) );
    btn[21]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_7s.png" ) );
    btn[22]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_4s.png" ) );
    btn[23]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_1s.png" ) );
    btn[24]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_0s.png" ) );
    btn[25]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_leftcoms.png" ) );
    btn[26]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_8s.png" ) );
    btn[27]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_5s.png" ) );
    btn[28]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2s.png" ) );
    btn[29]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_points.png" ) );
    btn[30]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rightcoms.png" ) );
    btn[31]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_9s.png" ) );
    btn[32]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_6s.png" ) );
    btn[33]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_3s.png" ) );
    btn[34]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_minuss.png" ) );
    btn[35]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_adds.png" ) );
    btn[36]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_subs.png" ) );
    btn[37]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_muls.png" ) );
    btn[38]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_divs.png" ) );
    btn[39]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_percents.png" ) );
    btn[40]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_dels.png" ) );
    btn[41]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_acs.png" ) );
    btn[42]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ces.png" ) );
    btn[43]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_equs.png" ) );
}

void NK2Scical::setHexButtonPicDisplay()
{
    btn[0]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ni.png" ) );
    btn[1]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mr.png" ) );
    btn[2]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mc.png" ) );
    btn[3]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_msub.png" ) );
    btn[4]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_madd.png" ) );
    btn[5]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rnd.png" ) );
    btn[6]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_pow10x_b.png" ) );
    btn[7]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_powex_b.png" ) );
    btn[8]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powxy.png" ) );
    btn[9]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx2.png" ) );
    btn[10]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2ndb.png" ) );
    btn[11]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_log.png" ) );
    btn[12]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ln.png" ) );
    btn[13]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx1y.png" ) );
    btn[14]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx12.png" ) );
    btn[15]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_e.png" ) );
    btn[16]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_d.png" ) );
    btn[17]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_c.png" ) );
    btn[18]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_b.png" ) );
    btn[19]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_a.png" ) );
    btn[20]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_f.png" ) );
    btn[21]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_7.png" ) );
    btn[22]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_4.png" ) );
    btn[23]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_1.png" ) );
    btn[24]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_0.png" ) );
    btn[25]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_leftcom.png" ) );
    btn[26]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_8.png" ) );
    btn[27]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_5.png" ) );
    btn[28]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2.png" ) );
    btn[29]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_point_b.png" ) );
    btn[30]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rightcom.png" ) );
    btn[31]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_9.png" ) );
    btn[32]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_6.png" ) );
    btn[33]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_3.png" ) );
    btn[34]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_minus.png" ) );
    btn[35]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_add.png" ) );
    btn[36]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_sub.png" ) );
    btn[37]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mul.png" ) );
    btn[38]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_div.png" ) );
    btn[39]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_percent.png" ) );
    btn[40]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_del.png" ) );
    btn[41]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ac.png" ) );
    btn[42]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ce.png" ) );
    btn[43]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_equ.png" ) );
    btn[0]->update();
    btn[1]->update();
    btn[2]->update();
    btn[3]->update();
    btn[4]->update();
    btn[5]->update();
    btn[6]->update();
    btn[7]->update();
    btn[8]->update();
    btn[9]->update();
    btn[10]->update();
    btn[11]->update();
    btn[12]->update();
    btn[13]->update();
    btn[14]->update();
    btn[15]->update();
    btn[16]->update();
    btn[17]->update();
    btn[18]->update();
    btn[19]->update();
    btn[20]->update();
    btn[21]->update();
    btn[22]->update();
    btn[23]->update();
    btn[24]->update();
    btn[25]->update();
    btn[26]->update();
    btn[27]->update();
    btn[28]->update();
    btn[29]->update();
    btn[30]->update();
    btn[31]->update();
    btn[32]->update();
    btn[33]->update();
    btn[34]->update();
    btn[35]->update();
    btn[36]->update();
    btn[37]->update();
    btn[38]->update();
    btn[39]->update();
    btn[40]->update();
    btn[41]->update();
    btn[42]->update();
    btn[43]->update();
    btn[0]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_nis.png" ) );
    btn[1]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mrs.png" ) );
    btn[2]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mcs.png" ) );
    btn[3]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_msubs.png" ) );
    btn[4]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_madds.png" ) );
    btn[5]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rnds.png" ) );
    btn[6]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_pow10x_bs.png" ) );
    btn[7]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_powex_bs.png" ) );
    btn[8]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powxys.png" ) );
    btn[9]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx2s.png" ) );
    btn[10]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2ndbs.png" ) );
    btn[11]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_logs.png" ) );
    btn[12]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_lns.png" ) );
    btn[13]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx1ys.png" ) );
    btn[14]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx12s.png" ) );
    btn[15]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_es.png" ) );
    btn[16]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ds.png" ) );
    btn[17]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_cs.png" ) );
    btn[18]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_bs.png" ) );
    btn[19]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_as.png" ) );
    btn[20]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_fs.png" ) );
    btn[21]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_7s.png" ) );
    btn[22]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_4s.png" ) );
    btn[23]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_1s.png" ) );
    btn[24]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_0s.png" ) );
    btn[25]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_leftcoms.png" ) );
    btn[26]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_8s.png" ) );
    btn[27]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_5s.png" ) );
    btn[28]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2s.png" ) );
    btn[29]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_point_bs.png" ) );
    btn[30]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rightcoms.png" ) );
    btn[31]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_9s.png" ) );
    btn[32]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_6s.png" ) );
    btn[33]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_3s.png" ) );
    btn[34]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_minuss.png" ) );
    btn[35]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_adds.png" ) );
    btn[36]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_subs.png" ) );
    btn[37]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_muls.png" ) );
    btn[38]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_divs.png" ) );
    btn[39]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_percents.png" ) );
    btn[40]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_dels.png" ) );
    btn[41]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_acs.png" ) );
    btn[42]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ces.png" ) );
    btn[43]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_equs.png" ) );
}

void NK2Scical::setOctButtonPicDisplay()
{
    btn[0]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ni.png" ) );
    btn[1]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mr.png" ) );
    btn[2]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mc.png" ) );
    btn[3]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_msub.png" ) );
    btn[4]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_madd.png" ) );
    btn[5]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rnd.png" ) );
    btn[6]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_pow10x_b.png" ) );
    btn[7]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_powex_b.png" ) );
    btn[8]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powxy.png" ) );
    btn[9]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx2.png" ) );
    btn[10]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2ndb.png" ) );
    btn[11]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_log.png" ) );
    btn[12]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ln.png" ) );
    btn[13]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx1y.png" ) );
    btn[14]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx12.png" ) );
    btn[15]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_eeb.png" ) );
    btn[16]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_hypb.png" ) );
    btn[17]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_sinb.png" ) );
    btn[18]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_cosb.png" ) );
    btn[19]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_tanb.png" ) );
    btn[20]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_pib.png" ) );
    btn[21]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_7.png" ) );
    btn[22]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_4.png" ) );
    btn[23]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_1.png" ) );
    btn[24]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_0.png" ) );
    btn[25]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_leftcom.png" ) );
    btn[26]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_8_b.png" ) );
    btn[27]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_5.png" ) );
    btn[28]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2.png" ) );
    btn[29]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_point_b.png" ) );
    btn[30]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rightcom.png" ) );
    btn[31]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_9_b.png" ) );
    btn[32]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_6.png" ) );
    btn[33]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_3.png" ) );
    btn[34]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_minus.png" ) );
    btn[35]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_add.png" ) );
    btn[36]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_sub.png" ) );
    btn[37]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mul.png" ) );
    btn[38]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_div.png" ) );
    btn[39]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_percent.png" ) );
    btn[40]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_del.png" ) );
    btn[41]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ac.png" ) );
    btn[42]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ce.png" ) );
    btn[43]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_equ.png" ) );
    btn[0]->update();
    btn[1]->update();
    btn[2]->update();
    btn[3]->update();
    btn[4]->update();
    btn[5]->update();
    btn[6]->update();
    btn[7]->update();
    btn[8]->update();
    btn[9]->update();
    btn[10]->update();
    btn[11]->update();
    btn[12]->update();
    btn[13]->update();
    btn[14]->update();
    btn[15]->update();
    btn[16]->update();
    btn[17]->update();
    btn[18]->update();
    btn[19]->update();
    btn[20]->update();
    btn[21]->update();
    btn[22]->update();
    btn[23]->update();
    btn[24]->update();
    btn[25]->update();
    btn[26]->update();
    btn[27]->update();
    btn[28]->update();
    btn[29]->update();
    btn[30]->update();
    btn[31]->update();
    btn[32]->update();
    btn[33]->update();
    btn[34]->update();
    btn[35]->update();
    btn[36]->update();
    btn[37]->update();
    btn[38]->update();
    btn[39]->update();
    btn[40]->update();
    btn[41]->update();
    btn[42]->update();
    btn[43]->update();
    btn[0]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_nis.png" ) );
    btn[1]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mrs.png" ) );
    btn[2]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mcs.png" ) );
    btn[3]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_msubs.png" ) );
    btn[4]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_madds.png" ) );
    btn[5]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rnds.png" ) );
    btn[6]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_pow10x_bs.png" ) );
    btn[7]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_powex_bs.png" ) );
    btn[8]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powxys.png" ) );
    btn[9]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx2s.png" ) );
    btn[10]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2ndbs.png" ) );
    btn[11]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_logs.png" ) );
    btn[12]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_lns.png" ) );
    btn[13]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx1ys.png" ) );
    btn[14]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx12s.png" ) );
    btn[15]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_eebs.png" ) );
    btn[16]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_hypbs.png" ) );
    btn[17]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_sinbs.png" ) );
    btn[18]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_cosbs.png" ) );
    btn[19]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_tanbs.png" ) );
    btn[20]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_f_bs.png" ) );
    btn[21]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_7s.png" ) );
    btn[22]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_4s.png" ) );
    btn[23]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_1s.png" ) );
    btn[24]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_0s.png" ) );
    btn[25]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_leftcoms.png" ) );
    btn[26]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_8_bs.png" ) );
    btn[27]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_5s.png" ) );
    btn[28]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2s.png" ) );
    btn[29]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_point_bs.png" ) );
    btn[30]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rightcoms.png" ) );
    btn[31]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_9_bs.png" ) );
    btn[32]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_6s.png" ) );
    btn[33]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_3s.png" ) );
    btn[34]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_minuss.png" ) );
    btn[35]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_adds.png" ) );
    btn[36]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_subs.png" ) );
    btn[37]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_muls.png" ) );
    btn[38]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_divs.png" ) );
    btn[39]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_percents.png" ) );
    btn[40]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_dels.png" ) );
    btn[41]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_acs.png" ) );
    btn[42]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ces.png" ) );
    btn[43]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_equs.png" ) );
}

void NK2Scical::setBinButtonPicDisplay()
{
    btn[0]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ni.png" ) );
    btn[1]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mr.png" ) );
    btn[2]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mc.png" ) );
    btn[3]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_msub.png" ) );
    btn[4]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_madd.png" ) );
    btn[5]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rnd.png" ) );
    btn[6]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_pow10x_b.png" ) );
    btn[7]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_powex_b.png" ) );
    btn[8]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powxy.png" ) );
    btn[9]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx2.png" ) );
    btn[10]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2ndb.png" ) );
    btn[11]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_log.png" ) );
    btn[12]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ln.png" ) );
    btn[13]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx1y.png" ) );
    btn[14]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx12.png" ) );
    btn[15]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_eeb.png" ) );
    btn[16]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_hypb.png" ) );
    btn[17]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_sinb.png" ) );
    btn[18]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_cosb.png" ) );
    btn[19]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_tanb.png" ) );
    btn[20]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_pib.png" ) );
    btn[21]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_7_b.png" ) );
    btn[22]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_4_b.png" ) );
    btn[23]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_1.png" ) );
    btn[24]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_0.png" ) );
    btn[25]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_leftcom.png" ) );
    btn[26]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_8_b.png" ) );
    btn[27]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_5_b.png" ) );
    btn[28]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_2_b.png" ) );
    btn[29]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_point_b.png" ) );
    btn[30]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rightcom.png" ) );
    btn[31]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_9_b.png" ) );
    btn[32]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_6_b.png" ) );
    btn[33]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_3_b.png" ) );
    btn[34]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_minus.png" ) );
    btn[35]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_add.png" ) );
    btn[36]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_sub.png" ) );
    btn[37]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mul.png" ) );
    btn[38]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_div.png" ) );
    btn[39]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_percent.png" ) );
    btn[40]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_del.png" ) );
    btn[41]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ac.png" ) );
    btn[42]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ce.png" ) );
    btn[43]->setPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_equ.png" ) );
    btn[0]->update();
    btn[1]->update();
    btn[2]->update();
    btn[3]->update();
    btn[4]->update();
    btn[5]->update();
    btn[6]->update();
    btn[7]->update();
    btn[8]->update();
    btn[9]->update();
    btn[10]->update();
    btn[11]->update();
    btn[12]->update();
    btn[13]->update();
    btn[14]->update();
    btn[15]->update();
    btn[16]->update();
    btn[17]->update();
    btn[18]->update();
    btn[19]->update();
    btn[20]->update();
    btn[21]->update();
    btn[22]->update();
    btn[23]->update();
    btn[24]->update();
    btn[25]->update();
    btn[26]->update();
    btn[27]->update();
    btn[28]->update();
    btn[29]->update();
    btn[30]->update();
    btn[31]->update();
    btn[32]->update();
    btn[33]->update();
    btn[34]->update();
    btn[35]->update();
    btn[36]->update();
    btn[37]->update();
    btn[38]->update();
    btn[39]->update();
    btn[40]->update();
    btn[41]->update();
    btn[42]->update();
    btn[43]->update();
    btn[0]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_nis.png" ) );
    btn[1]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mrs.png" ) );
    btn[2]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_mcs.png" ) );
    btn[3]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_msubs.png" ) );
    btn[4]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_madds.png" ) );
    btn[5]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rnds.png" ) );
    btn[6]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_pow10x_bs.png" ) );
    btn[7]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_powex_bs.png" ) );
    btn[8]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powxys.png" ) );
    btn[9]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx2s.png" ) );
    btn[10]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_2ndbs.png" ) );
    btn[11]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_logs.png" ) );
    btn[12]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_lns.png" ) );
    btn[13]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx1ys.png" ) );
    btn[14]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_powx12s.png" ) );
    btn[15]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_eebs.png" ) );
    btn[16]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_hypbs.png" ) );
    btn[17]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_sinbs.png" ) );
    btn[18]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_cosbs.png" ) );
    btn[19]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_tanbs.png" ) );
    btn[20]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_pibs.png" ) );
    btn[21]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_7_bs.png" ) );
    btn[22]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_4_bs.png" ) );
    btn[23]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_1s.png" ) );
    btn[24]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_0s.png" ) );
    btn[25]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_leftcoms.png" ) );
    btn[26]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_8_bs.png" ) );
    btn[27]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_5_bs.png" ) );
    btn[28]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_2_bs.png" ) );
    btn[29]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_point_bs.png" ) );
    btn[30]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_rightcoms.png" ) );
    btn[31]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_9_bs.png" ) );
    btn[32]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_6_bs.png" ) );
    btn[33]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_3_bs.png" ) );
    btn[34]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_minuss.png" ) );
    btn[35]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_adds.png" ) );
    btn[36]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_subs.png" ) );
    btn[37]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_muls.png" ) );
    btn[38]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_divs.png" ) );
    btn[39]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_percents.png" ) );
    btn[40]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_dels.png" ) );
    btn[41]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_acs.png" ) );
    btn[42]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_ces.png" ) );
    btn[43]->setClkPixmapData( QPixmap( QPEApplication::qpeDir() + "/pics/np1000/calc/scicalpic/pic_scical_equs.png" ) );
}

#include "nk2scical.moc"
