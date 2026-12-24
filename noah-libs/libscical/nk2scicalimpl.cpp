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
#include <iostream>
#include "nk2scicalimpl.h"

#include <qpe/qpeapplication.h>
#include <qapplication.h>
#include <qmultilineedit.h>
#include <qpushbutton.h>

#include <stdio.h>
#include <string.h>

// libsciparser globals and helpers (../libsciparser/sciparser.h).
#include "../libsciparser/sciparser.h"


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
    grp0.insert( btn[24] );   // +0x128 '0'
    grp0.insert( btn[23] );   // +0x124 '1'
    grp0.insert( btn[28] );   // +0x138 '2'
    grp0.insert( btn[33] );   // +0x14c '3'
    grp0.insert( btn[22] );   // +0x120 '4'
    grp0.insert( btn[27] );   // +0x134 '5'
    grp0.insert( btn[32] );   // +0x148 '6'
    grp0.insert( btn[21] );   // +0x11c '7'
    grp0.insert( btn[26] );   // +0x130 '8'
    grp0.insert( btn[31] );   // +0x144 '9'
    connect( &grp0, SIGNAL( clicked(int) ), this, SLOT( dealDigitBtnGrp(int) ) );

    // Memory keys: MR, MC, M-, M+.
    grp1.insert( btn[1] );    // +0xcc
    grp1.insert( btn[2] );    // +0xd0
    grp1.insert( btn[3] );    // +0xd4
    grp1.insert( btn[4] );    // +0xd8
    connect( &grp1, SIGNAL( clicked(int) ), this, SLOT( dealmemoryBtnGrp(int) ) );

    // Command keys: 2nd, <-, AC, CE, =.
    grp2.insert( btn[10] );   // +0xf0
    grp2.insert( btn[ (0x168 - 0xc8) / 4 ] );                     // +0x168 '<-'
    grp2.insert( btn[ (0x16c - 0xc8) / 4 ] );                     // +0x16c 'AC'
    grp2.insert( btn[ (0x170 - 0xc8) / 4 ] );                     // +0x170 'CE'
    grp2.insert( btn[ (0x174 - 0xc8) / 4 ] );                     // +0x174 '='
    connect( &grp2, SIGNAL( clicked(int) ), this, SLOT( dealCommandBtnGrp(int) ) );

    // Operators and brackets: + - * / ( . ).
    grp3.insert( btn[ (0x154 - 0xc8) / 4 ] );
    grp3.insert( btn[ (0x158 - 0xc8) / 4 ] );
    grp3.insert( btn[ (0x15c - 0xc8) / 4 ] );
    grp3.insert( btn[ (0x160 - 0xc8) / 4 ] );
    grp3.insert( btn[ (0x12c - 0xc8) / 4 ] );
    grp3.insert( btn[ (0x13c - 0xc8) / 4 ] );
    grp3.insert( btn[ (0x140 - 0xc8) / 4 ] );
    connect( &grp3, SIGNAL( clicked(int) ), this, SLOT( dealStdBtnGrp(int) ) );

    // Function keys (one argument): N! rnd 10^x e^x x^2 log ln 2sqrt +/- %.
    grp4.insert( btn[0] );
    grp4.insert( btn[ (0x0dc - 0xc8) / 4 ] );
    grp4.insert( btn[ (0x0e0 - 0xc8) / 4 ] );
    grp4.insert( btn[ (0x0e4 - 0xc8) / 4 ] );
    grp4.insert( btn[ (0x0ec - 0xc8) / 4 ] );
    grp4.insert( btn[ (0x0f4 - 0xc8) / 4 ] );
    grp4.insert( btn[ (0x0f8 - 0xc8) / 4 ] );
    grp4.insert( btn[ (0x100 - 0xc8) / 4 ] );
    grp4.insert( btn[ (0x150 - 0xc8) / 4 ] );
    grp4.insert( btn[ (0x164 - 0xc8) / 4 ] );
    connect( &grp4, SIGNAL( clicked(int) ), this, SLOT( dealOneFuncBtnGrp(int) ) );

    // Two-operand functions: x^y and the root.
    grp5.insert( btn[ (0x0e8 - 0xc8) / 4 ] );
    grp5.insert( btn[ (0x0fc - 0xc8) / 4 ] );
    connect( &grp5, SIGNAL( clicked(int) ), this, SLOT( dealTwoFuncBtnGrp(int) ) );

    // Conversion keys: tan cos sin Hyp EE pi.
    grp6.insert( btn[ (0x114 - 0xc8) / 4 ] );
    grp6.insert( btn[ (0x110 - 0xc8) / 4 ] );
    grp6.insert( btn[ (0x10c - 0xc8) / 4 ] );
    grp6.insert( btn[ (0x108 - 0xc8) / 4 ] );
    grp6.insert( btn[ (0x104 - 0xc8) / 4 ] );
    grp6.insert( btn[ (0x118 - 0xc8) / 4 ] );
    connect( &grp6, SIGNAL( clicked(int) ), this, SLOT( dealConvBtnGrp(int) ) );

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
#ifdef NOAH_HOST_PORT
    else if ( e->key() == Key_Backspace )
        dealCommandBtnGrp( 1 );
    else {
        // the ids of the digit group and of the operator group
        static const char digits[] = "0123456789", ops[] = "+-*/(.)";
        const char c = e->ascii();
        const char *p;
        QButton *b;
        if ( c && ( p = strchr( digits, c ) ) ) {
            if ( ( b = grp0.find( p - digits ) ) && b->isEnabled() )
                dealDigitBtnGrp( p - digits );
        } else if ( c == '-' && iCalType == 1 && ( iCalOpIndex == 0 || iCalOpIndex == 1 ||
                    iCalOpIndex == 4 || iCalOpIndex == 5 ) ) {
            // where a number starts: the sign, the +/- button
            if ( ( b = grp4.find( 8 ) ) && b->isEnabled() )
                dealOneFuncBtnGrp( 8 );
        } else if ( c && ( p = strchr( ops, c ) ) ) {
            if ( ( b = grp3.find( p - ops ) ) && b->isEnabled() )
                dealStdBtnGrp( p - ops );
        }
    }
#endif
}

double NK2ScicalImpl::execOptCalc()
{
    return 0.0;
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

    if ( iCalInv == 1 )
        lbl2nd->show();
    else
        lbl2nd->hide();
    displayJinziIcon();
    if ( iCalHyp == 1 )
        lblHyp->show();
    else
        lblHyp->hide();
    displayDegreeIcon();
}

int NK2ScicalImpl::cntBufpCalDspBufLength( char *s )
{
    int n = 0;
    while ( *s != 0 ) {
        s++;
        n++;
    }
    return n;
}

// True when the buffer has a decimal point among the trailing digits.
bool NK2ScicalImpl::checkpCalDspBufHasDecimal( char *s )
{
    int n = cntBufpCalDspBufLength( s );
    const char *p = s + n - 1;
    do {
        n--;
        char c = *p--;
        if ( c == '.' )
            return TRUE;
        if ( c < '0' || c > '9' )
            return FALSE;
    } while ( n > 0 );
    return FALSE;
}

// True when the last character is a digit or a decimal point.
bool NK2ScicalImpl::checkpCalDspBufHasLastDigit( char *s )
{
    int n = cntBufpCalDspBufLength( s );
    char c = s[n - 1];
    return c == '.' || ( c >= '0' && c <= '9' );
}

void NK2ScicalImpl::display_m_pLineedit()
{
    display->setText( QString::fromLocal8Bit( pCalDspBuf, -1 ) );
}

// The error dialog: the message from the error code (the vendor jump table), a timer that
// posts to the dialog, then the dialog is run and deleted.
void NK2ScicalImpl::popErrorInformation()
{
    QString msg;
    switch ( _CalcErr ) {
    case -2:  msg = tr( kErrDivZero ); break;
    case -3:  msg = tr( kErrOverflow ); break;
    case -10: msg = tr( kErrSyntax ); break;
    case -1:  msg = tr( kErrNotImpl ); break;
    case -4:  msg = tr( kErrSymbol ); break;
    case -5:  msg = tr( kErrSymbol ); break;
    case -6:  msg = tr( kErrExponent ); break;
    case -7:  msg = tr( kErrChar ); break;
    default:  msg = tr( kErrGeneric ); break;
    }

    pErrBox = new QMessageBox( tr( kTitleHint ), tr( kTitleErr ), QMessageBox::Information, 3, 0, 0, 0, 0, TRUE, 0x40 );
    pErrBox->setButtonText( 3, tr( kBtnOk ) );
    pErrBox->setCaption( tr( kTitleHint ) );
    pErrBox->setText( msg );
    startTimer( 3000 );
    pErrBox->exec();
    if ( pErrBox ) {
        delete pErrBox;
        pErrBox = 0;
    }

    if ( _CalcErr == -10 ) {
        _CalcErr = 0;
        return;
    }
    dealCommandBtnGrp( 3 );
}

// Command keys: 0 DEL, 1 ..., 2 CE/..., 3 AC..., 4 '='. The key is taken from the table.
void NK2ScicalImpl::dealCommandBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealCommandBtnGrp(int =%d )-----\n", id );
    int keys[5] = { 90, 174, 76, 83, 74 };
    iKeyCode = keys[id];
    callScical_key_process_program( iKeyCode );
    scical_display_pCalDspBuf();
}

// One-operand function keys (ids 0..9). Like the other key groups, the vendor builds the
// key table on the stack per call and does not range-check id.
void NK2ScicalImpl::dealOneFuncBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealOneFuncBtnGrp(int =%d )-----\n", id );
    int keys[10] = { 108, 89, 84, 98, 105, 107, 106, 103, 71, 85 };
    iKeyCode = keys[id];
    callScical_key_process_program( iKeyCode );
    scical_display_pCalDspBuf();
}

// Two-operand function keys (ids 0..1).
void NK2ScicalImpl::dealTwoFuncBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealTwoFuncBtnGrp(int =%d )-----\n", id );
    int keys[2] = { 104, 102 };
    iKeyCode = keys[id];
    callScical_key_process_program( iKeyCode );
    scical_display_pCalDspBuf();
}

// Operators and brackets (ids 0..6); id 5 on an empty display first sends '0'.
void NK2ScicalImpl::dealStdBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealStdBtnGrp(int =%d )-----\n", id );
    int keys[7] = { 73, 120, 117, 114, 81, 72, 82 };
    if ( id == 5 && strcmp( pCalDspBuf, "" ) == 0 ) {
        iKeyCode = 0x30;
        callScical_key_process_program( 0x30 );
    }
    iKeyCode = keys[id];
    callScical_key_process_program( iKeyCode );
    scical_display_pCalDspBuf();
}

// Digit keys 0..9 (the group has ten buttons).
void NK2ScicalImpl::dealDigitBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealDigitBtnGrp(int =%d )-----\n", id );
    int keys[10] = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57 };
    iKeyCode = keys[id];
    callScical_key_process_program( iKeyCode );
    scical_display_pCalDspBuf();
}

// Memory keys: id 0 MR (recalls the memory value as text), 1 MC, 2 M-, 3 M+.
// Vendor quirks reproduced (0x46670): the key tables are built on the stack per call and id
// has no range check (the group ids are 0..3); MR builds an unused QString of pCalDspBuf, its
// digit loop runs len+1 times and so also sends the NUL's key, -1 (scical_key_process_program
// ignores it outside formula mode); the display is refreshed on every path.
// Not identical: the vendor counts the loop down to an end pointer without the wrap test and
// puts the call for id != 0 last; same calls, same key sequence.
void NK2ScicalImpl::dealmemoryBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealmemoryBtnGrp(int =%d )-----\n", id );
    int keys[4] = { 111, 110, 112, 113 };
    iKeyCode = keys[id];
    if ( id == 0 ) {
        int chars[13] = { 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 72, 71, -1 };
        QString s = QString::number( fCalMNum, 'g', 14 );
        QString buf( pCalDspBuf );
        if ( !checkpCalDspBufHasLastDigit( pCalDspBuf ) ) {
            int len = s.length();
            const char *p = s.latin1();
            for ( const char *q = p; q <= p + len; q++ ) {
                int c = *q;
                int idx;
                if ( c >= '0' && c <= '9' )
                    idx = c - '0';
                else if ( c == '.' )
                    idx = 10;
                else if ( c == '-' )
                    idx = 11;
                else
                    idx = 12;
                iKeyCode = chars[idx];
                callScical_key_process_program( iKeyCode );
            }
        }
    } else {
        callScical_key_process_program( iKeyCode );
    }
    scical_display_pCalDspBuf();
}

// Scientific conversion keys: the key table depends on iCalSort, iCalInv and iCalHyp. The
// vendor builds the five tables on the stack per call, has no range check on id (the group
// ids are 0..5), and after the key resets the 2nd/hyp flags for the first three keys.
void NK2ScicalImpl::dealConvBtnGrp( int id )
{
    printf( "----NK2ScicalImpl::dealConvBtnGrp(int =%d )-----\n", id );
    int invM[6]  = { 'e', 'd', 'c', 'O', 'V', 'a' };        // inv -1, hyp -1
    int invPN[6] = { '\'', '$', '!', 'O', 'V', 'a' };       // inv 1, hyp -1
    int invMP[6] = { '&', '#', ' ', 'O', 'V', 'a' };        // inv -1, hyp 1
    int invPP[6] = { '(', '%', '"', 'O', 'V', 'a' };        // inv 1, hyp 1
    int hex[6]   = { 'A', 'B', 'C', 'D', 'E', 'F' };
    if ( iCalSort == 1 ) {
        if ( iCalInv == -1 && iCalHyp == -1 )
            iKeyCode = invM[id];
        if ( iCalInv == 1 && iCalHyp == -1 )
            iKeyCode = invPN[id];
        if ( iCalInv == -1 && iCalHyp == 1 )
            iKeyCode = invMP[id];
        if ( iCalInv == 1 && iCalHyp == 1 )
            iKeyCode = invPP[id];
    } else {
        iKeyCode = hex[id];
    }
    callScical_key_process_program( iKeyCode );   // an unmatched state keeps the last key
    if ( id < 3 ) {
        iCalInv = -1;
        iCalHyp = -1;
    }
    scical_display_pCalDspBuf();
}
