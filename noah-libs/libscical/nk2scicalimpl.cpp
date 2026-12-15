/*
 * NK2ScicalImpl -- the key logic of the scientific-calculator page (libscical.so).
 *
 * Reconstructed from the vendor disassembly (ctor 0x55280, scicalImplInit 0x54ce0, the key
 * handlers 0x54600 .. 0x56954, the error dialog 0x455f4). Each key group sends a key code to
 * scical_key_process_program: the code comes from a per-group table (the .data values below),
 * then the display is refreshed. The vendor debug printf lines are kept.
 *
 * RE (approximate, marked where used):
 *  - dealConvBtnGrp: the key tables are chosen by iCalSort / iCalInv / iCalHyp as in the vendor;
 *    the table values are the vendor's six-entry blocks; when none of the combinations applies,
 *    the key is not changed (vendor).
 *  - popErrorInformation: the message texts are the vendor's GBK strings; error codes 1..-9
 *    not listed in the vendor jump table use the generic message.
 *  - timerEvent: the vendor synchronously sends a QCloseEvent to the dialog
 *    (QApplication::sendEvent, audit 2026-12-15 F2); the event is leaked, as the vendor's is.
 */
#include "nk2scicalimpl.h"

#include <qpe/qpeapplication.h>
#include <qapplication.h>
#include <qmultilineedit.h>
#include <qpushbutton.h>

#include <stdio.h>
#include <string.h>

// libsciparser globals and helpers (../libsciparser/sciparser.h).
#include "../libsciparser/sciparser.h"


// Key tables (vendor .data, group id order).
static const int kCmdKeys[5]   = { 90, 174, 76, 83, 74 };                 // dealCommand
static const int kMemKeys[4]   = { 111, 110, 112, 113 };                  // dealmemory (MR, MC, M-, M+)
static const int kDigitKeys[10] = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57 }; // dealDigit
static const int kStdKeys[7]   = { 73, 120, 117, 114, 81, 72, 82 };       // dealStd
static const int kOneKeys[10]  = { 108, 89, 84, 98, 105, 107, 106, 103, 71, 85 }; // dealOneFunc
static const int kTwoKeys[2]   = { 104, 102 };                            // dealTwoFunc
// dealConv: six-entry tables (hex letters, and the inv/hyp combinations).
static const int kConvHex[6]   = { 'A', 'B', 'C', 'D', 'E', 'F' };
static const int kConvInvM[6]  = { 'e', 'd', 'c', 'O', 'V', 'a' };        // inv -1, hyp -1
static const int kConvInvHyp[6]= { '&', '#', ' ', 'O', 'V', 'a' };        // inv -1, hyp 1
static const int kConvInvHypN[6]={ '\'', '$', '!', 'O', 'V', 'a' };       // inv 1, hyp -1
static const int kConvInvHypP[6]={ '(', '%', '"', 'O', 'V', 'a' };        // inv 1, hyp 1
// Character -> dealCommand-like key for the memory recall digits (13 entries: 0..9 . - other).
static const int kMemChar[13]  = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 72, 71, -1 };

// Error texts (GBK, vendor). Index: -iErrCode.
static const char kErrGeneric[] = "\x20\x20\xb4\xed\x20\x20\x20\xce\xf3\x20\xa3\xa1\x20\x20\x20";
static const char kErrNotImpl[] = "\xba\xaf\x20\xca\xfd\x20\xce\xb4\x20\xca\xb5\x20\xcf\xd6";
static const char kErrDivZero[] = "\xb3\xfd\xca\xfd\xb2\xbb\xc4\xdc\xce\xaa\x30";
static const char kErrOverflow[] = "\xbc\xc6\xcb\xe3\xd6\xb5\xb7\xb6\xce\xa7\xd2\xe7\xb3\xf6";
static const char kErrSymbol[] = "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xb7\xfb\xba\xc5\xb4\xed\xce\xf3";
static const char kErrExponent[] = "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xd6\xb8\xca\xfd\xb4\xed\xce\xf3";
static const char kErrChar[] = "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xd7\xd6\xb7\xfb\xb4\xed\xce\xf3";
static const char kErrSyntax[] = "\xd3\xef\x20\xb7\xa8\x20\xb4\xed\x20\xce\xf3\x20\x21";
static const char kTitleHint[] = "\xcc\xe1\xca\xbe";     // 提示
static const char kTitleErr[] = "\xb4\xed\x20\x20\xce\xf3\x20\xa3\xa1";
static const char kBtnOk[] = "\xc8\xb7\xb6\xa8";         // 确定

NK2ScicalImpl::NK2ScicalImpl( QWidget *parent, const char *name, WFlags f, bool hasTaskBar )
    : NK2Scical( parent, name, f, hasTaskBar )
{
    connect( this, SIGNAL( scicalInit() ), this, SLOT( scicalImplInit() ) );
    scicalInit();
    iKeyCode = -1;
    pErrBox = 0;
}

// (No user destructor: the vendor's NK2ScicalImpl dtor is compiler-generated.)

// Wires the key groups to their handlers (vendor order: group, then the connects).
void NK2ScicalImpl::scicalImplInit()
{
    // Digits 0..9 and '.' (ids in insertion order).
    grp[0].insert( btn[24] );   // +0x128 '0'
    grp[0].insert( btn[23] );   // +0x124 '1'
    grp[0].insert( btn[28] );   // +0x138 '2'
    grp[0].insert( btn[33] );   // +0x14c '3'
    grp[0].insert( btn[22] );   // +0x120 '4'
    grp[0].insert( btn[27] );   // +0x134 '5'
    grp[0].insert( btn[32] );   // +0x148 '6'
    grp[0].insert( btn[21] );   // +0x11c '7'
    grp[0].insert( btn[26] );   // +0x130 '8'
    grp[0].insert( btn[31] );   // +0x144 '9'
    connect( &grp[0], SIGNAL( clicked(int) ), this, SLOT( dealDigitBtnGrp(int) ) );

    // Memory keys: MR, MC, M-, M+.
    grp[1].insert( btn[1] );    // +0xcc
    grp[1].insert( btn[2] );    // +0xd0
    grp[1].insert( btn[3] );    // +0xd4
    grp[1].insert( btn[4] );    // +0xd8
    connect( &grp[1], SIGNAL( clicked(int) ), this, SLOT( dealmemoryBtnGrp(int) ) );

    // Command keys: 2nd, <-, AC, CE, =.
    grp[2].insert( btn[10] );   // +0xf0
    grp[2].insert( btn[ (0x168 - 0xc8) / 4 ] );                     // +0x168 '<-'
    grp[2].insert( btn[ (0x16c - 0xc8) / 4 ] );                     // +0x16c 'AC'
    grp[2].insert( btn[ (0x170 - 0xc8) / 4 ] );                     // +0x170 'CE'
    grp[2].insert( btn[ (0x174 - 0xc8) / 4 ] );                     // +0x174 '='
    connect( &grp[2], SIGNAL( clicked(int) ), this, SLOT( dealCommandBtnGrp(int) ) );

    // Operators and brackets: + - * / ( . ).
    grp[3].insert( btn[ (0x154 - 0xc8) / 4 ] );
    grp[3].insert( btn[ (0x158 - 0xc8) / 4 ] );
    grp[3].insert( btn[ (0x15c - 0xc8) / 4 ] );
    grp[3].insert( btn[ (0x160 - 0xc8) / 4 ] );
    grp[3].insert( btn[ (0x12c - 0xc8) / 4 ] );
    grp[3].insert( btn[ (0x13c - 0xc8) / 4 ] );
    grp[3].insert( btn[ (0x140 - 0xc8) / 4 ] );
    connect( &grp[3], SIGNAL( clicked(int) ), this, SLOT( dealStdBtnGrp(int) ) );

    // Function keys (one argument): N! rnd 10^x e^x x^2 log ln 2sqrt +/- %.
    grp[4].insert( btn[0] );
    grp[4].insert( btn[ (0x0dc - 0xc8) / 4 ] );
    grp[4].insert( btn[ (0x0e0 - 0xc8) / 4 ] );
    grp[4].insert( btn[ (0x0e4 - 0xc8) / 4 ] );
    grp[4].insert( btn[ (0x0ec - 0xc8) / 4 ] );
    grp[4].insert( btn[ (0x0f4 - 0xc8) / 4 ] );
    grp[4].insert( btn[ (0x0f8 - 0xc8) / 4 ] );
    grp[4].insert( btn[ (0x100 - 0xc8) / 4 ] );
    grp[4].insert( btn[ (0x150 - 0xc8) / 4 ] );
    grp[4].insert( btn[ (0x164 - 0xc8) / 4 ] );
    connect( &grp[4], SIGNAL( clicked(int) ), this, SLOT( dealOneFuncBtnGrp(int) ) );

    // Two-operand functions: x^y and the root.
    grp[5].insert( btn[ (0x0e8 - 0xc8) / 4 ] );
    grp[5].insert( btn[ (0x0fc - 0xc8) / 4 ] );
    connect( &grp[5], SIGNAL( clicked(int) ), this, SLOT( dealTwoFuncBtnGrp(int) ) );

    // Conversion keys: tan cos sin Hyp EE pi.
    grp[6].insert( btn[ (0x114 - 0xc8) / 4 ] );
    grp[6].insert( btn[ (0x110 - 0xc8) / 4 ] );
    grp[6].insert( btn[ (0x10c - 0xc8) / 4 ] );
    grp[6].insert( btn[ (0x108 - 0xc8) / 4 ] );
    grp[6].insert( btn[ (0x104 - 0xc8) / 4 ] );
    grp[6].insert( btn[ (0x118 - 0xc8) / 4 ] );
    connect( &grp[6], SIGNAL( clicked(int) ), this, SLOT( dealConvBtnGrp(int) ) );

    connect( this, SIGNAL( ScicalImpl_scical_display_pCalDspBuf() ), this, SLOT( scical_display_pCalDspBuf() ) );
    connect( display, SIGNAL( calculator_equ_process_signal() ), this, SLOT( calculator_equ_process_program() ) );
}

// Vendor: the timer (started by the error dialog) synchronously sends a close
// event to the dialog (audit 2026-12-15 F2; was postEvent of a QCustomEvent).
void NK2ScicalImpl::timerEvent( QTimerEvent * )
{
    if ( pErrBox == 0 )
        return;
    killTimers();
    /* Vendor 0x44c5c..0x44cac: ev = new QCloseEvent (type Close=19, posted=0,
     * accepted=0); then a tail call qApp->notify(pErrBox, ev), which is the
     * inline QApplication::sendEvent(pErrBox, ev). Synchronous, and the event
     * is never deleted (the vendor leaks it; sendEvent/notify do not delete).
     * The previous QCustomEvent(19)+postEvent was asynchronous and its
     * isAccepted() read padding (QCustomEvent has no accepted field). */
    QApplication::sendEvent( pErrBox, new QCloseEvent );
}

// Enter/Return runs the '=' command.
void NK2ScicalImpl::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == 0x1005 )
        dealCommandBtnGrp( 4 );
}

int NK2ScicalImpl::execOptCalc()
{
    return 0;
}

void NK2ScicalImpl::processACKey()
{
    display->setFocus();
    dealCommandBtnGrp( 2 );
}

void NK2ScicalImpl::callScical_key_process_program( int key )
{
    scical_key_process_program( key );
}

void NK2ScicalImpl::calculator_equ_process_program()
{
    dealCommandBtnGrp( 4 );
}

void NK2ScicalImpl::displayErrorMessage()
{
    popErrorInformation();
}

void NK2ScicalImpl::deleteOperation()
{
    iKeyCode = 0xae;
    callScical_key_process_program( 0xae );
    scical_display_pCalDspBuf();
}

void NK2ScicalImpl::scical_display_pCalDspBuf()
{
    if ( _CalcErr < 0 ) {
        displayErrorMessage();
        return;
    }
    display_m_pLineedit();
    if ( fCalMNum == 0.0 )
        lblMem->hide();
    else
        lblMem->show();

    if ( iCalInv == 1 ) {
        lbl2nd->show();
        displayJinziIcon();
    } else {
        lbl2nd->hide();
        displayJinziIcon();
    }
    if ( iCalHyp == 1 ) {
        lblHyp->show();
        displayDegreeIcon();
    } else {
        lblHyp->hide();
        displayDegreeIcon();
    }
}

int NK2ScicalImpl::cntBufpCalDspBufLength( char *s )
{
    return (int)strlen( s );
}

// True when the buffer has a decimal point among the trailing digits.
bool NK2ScicalImpl::checkpCalDspBufHasDecimal( char *s )
{
    int n = cntBufpCalDspBufLength( s );
    const char *p = s + n;
    do {
        p--;
        n--;
        if ( *p == '.' )
            return TRUE;
    } while ( ( (unsigned char)*p - 0x30 ) < 10 && n > 0 );
    return FALSE;
}

// True when the last character is a digit or a decimal point.
bool NK2ScicalImpl::checkpCalDspBufHasLastDigit( char *s )
{
    int n = cntBufpCalDspBufLength( s );
    char c = s[n - 1];
    return c == '.' || ( (unsigned char)c - 0x30 ) < 10;
}

void NK2ScicalImpl::display_m_pLineedit()
{
    display->setText( QString::fromLocal8Bit( pCalDspBuf, -1 ) );
}

// The error dialog: the message from the error code (the vendor jump table), a timer that
// posts to the dialog, then the dialog is run and deleted.
void NK2ScicalImpl::popErrorInformation()
{
    QString msg = tr( kErrGeneric );
    switch ( _CalcErr ) {
    case -10: msg = tr( kErrSyntax ); break;
    case -9:
    case -8:  break;                        // generic message (vendor shares the block)
    case -7:  msg = tr( kErrChar ); break;
    case -6:  msg = tr( kErrExponent ); break;
    case -5:
    case -4:  msg = tr( kErrSymbol ); break;
    case -3:  msg = tr( kErrOverflow ); break;
    case -2:  msg = tr( kErrDivZero ); break;
    case -1:  msg = tr( kErrNotImpl ); break;
    default:  break;
    }

    pErrBox = new QMessageBox( tr( kTitleHint ), tr( kTitleErr ), QMessageBox::Information, 3, 0, 0, 0, 0, TRUE, 0x40 );
    pErrBox->setButtonText( 3, tr( kBtnOk ) );
    pErrBox->setCaption( tr( kTitleHint ) );
    pErrBox->setText( msg );
    startTimer( 3000 );
    pErrBox->exec();
    delete pErrBox;
    pErrBox = 0;

    if ( _CalcErr == -10 )
        _CalcErr = 0;
    else
        dealCommandBtnGrp( 3 );
}

// Command keys: 0 DEL, 1 ..., 2 CE/..., 3 AC..., 4 '='. The key is taken from the table.
void NK2ScicalImpl::dealCommandBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealCommandBtnGrp(int =%d )-----\n", id );
    if ( id < 0 || id > 4 )
        return;
    iKeyCode = kCmdKeys[id];
    callScical_key_process_program( iKeyCode );
    scical_display_pCalDspBuf();
}

void NK2ScicalImpl::dealOneFuncBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealOneFuncBtnGrp(int =%d )-----\n", id );
    if ( id < 0 || id > 9 )
        return;
    iKeyCode = kOneKeys[id];
    callScical_key_process_program( iKeyCode );
    scical_display_pCalDspBuf();
}

void NK2ScicalImpl::dealTwoFuncBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealTwoFuncBtnGrp(int =%d )-----\n", id );
    if ( id < 0 || id > 1 )
        return;
    iKeyCode = kTwoKeys[id];
    callScical_key_process_program( iKeyCode );
    scical_display_pCalDspBuf();
}

// Operators and brackets; an '=' or an operator on an empty display first sends '0'.
void NK2ScicalImpl::dealStdBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealStdBtnGrp(int =%d )-----\n", id );
    if ( id < 0 || id > 6 )
        return;
    if ( id == 5 && *pCalDspBuf == '\0' ) {
        iKeyCode = 0x30;
        callScical_key_process_program( 0x30 );
    }
    iKeyCode = kStdKeys[id];
    callScical_key_process_program( iKeyCode );
    scical_display_pCalDspBuf();
}

// Digit keys 0..9 and '.' (id 10 is the decimal point through the digit table: the vendor
// table has the ten digits).
void NK2ScicalImpl::dealDigitBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealDigitBtnGrp(int =%d )-----\n", id );
    if ( id < 0 || id > 9 )
        return;
    iKeyCode = kDigitKeys[id];
    callScical_key_process_program( iKeyCode );
    scical_display_pCalDspBuf();
}

// Memory keys: id 0 MR (recalls the memory value as text), 1 MC, 2 M-, 3 M+.
// Audit 2026-12-15 F5 (deviations kept, low severity): the vendor (0x46670) differs in
// three ways -- (a) it calls scical_display_pCalDspBuf() unconditionally (ours only when
// the buffer has no last digit; the extra call just redraws an unchanged buffer), (b) its
// digit loop runs len+1 times and sends kMemChar[12] == -1 for the NUL (a no-op in normal
// mode; in formula mode it would reach CalKeyTransC(-1)/FormulaButton -- not reproduced
// because it is unverifiable without the device), and (c) it reads kMemKeys[id] with no
// range check (ours guards id 0..3). Kept as the safer, normal-mode-equivalent form.
void NK2ScicalImpl::dealmemoryBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealmemoryBtnGrp(int =%d )-----\n", id );
    if ( id < 0 || id > 3 )
        return;
    iKeyCode = kMemKeys[id];
    if ( id != 0 ) {
        callScical_key_process_program( iKeyCode );
        scical_display_pCalDspBuf();
        return;
    }
    // MR: send the memory value digit by digit (vendor: number(fCalMNum, 'g', 14)).
    QString s = QString::number( fCalMNum, 'g', 14 );
    if ( !checkpCalDspBufHasLastDigit( pCalDspBuf ) ) {
        const char *p = s.latin1();
        int len = s.length();
        for ( int k = 0; k < len && p[k] != '\0'; k++ ) {
            int idx;
            if ( p[k] >= '0' && p[k] <= '9' )
                idx = p[k] - '0';
            else if ( p[k] == '.' )
                idx = 10;
            else if ( p[k] == '-' )
                idx = 11;
            else
                idx = 12;
            iKeyCode = kMemChar[idx];
            callScical_key_process_program( iKeyCode );
        }
        scical_display_pCalDspBuf();
    }
}

// Scientific conversion keys: the key table depends on iCalSort, iCalInv and iCalHyp.
void NK2ScicalImpl::dealConvBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealConvBtnGrp(int =%d )-----\n", id );
    if ( id < 0 || id > 5 )
        return;
    if ( iCalSort != 1 ) {
        iKeyCode = kConvHex[id];
    } else if ( iCalInv == -1 ) {
        if ( iCalHyp == -1 )
            iKeyCode = kConvInvM[id];
        else if ( iCalHyp == 1 )
            iKeyCode = kConvInvHyp[id];
    } else if ( iCalInv == 1 ) {
        if ( iCalHyp == -1 )
            iKeyCode = kConvInvHypN[id];
        else if ( iCalHyp == 1 )
            iKeyCode = kConvInvHypP[id];
    }
    callScical_key_process_program( iKeyCode );   // vendor: common tail (the last key is kept)
    scical_display_pCalDspBuf();
}

#include "nk2scicalimpl.moc"
