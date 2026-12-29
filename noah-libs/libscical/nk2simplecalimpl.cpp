/*
 * NK2SimpleCalImpl -- the calculator logic of the simple-calculator page (libscical.so).
 *
 * Reconstructed from the vendor disassembly (objdump of each function; calls resolved by the
 * GOT, jump tables decoded from the gp-relative tables). Ctor 0x51f20 / 0x52024, dtors
 * 0x51c38.., keyPressEvent 0x55a18, dealStdBtnGrp 0x5516c, dealFuncBtnGrp 0x52ff8, etc.
 * The state machine and the key -> action mapping follow the vendor code; the vendor's
 * debug output (std::cout and printf lines) is kept.
 *
 * RE (approximate, marked where used):
 *  - simplecaDigitDelKeyProcess: the QKeyEvent is built with state 0 (the vendor writes two
 *    modifier bits at +0x14..+0x15, not reproduced); index 12 (Delete) has no ascii entry in
 *    the vendor table (ascii 0 used here); the index is clamped to 12 (the vendor clamps to
 *    13 and reads one entry past its table).
 *  - playResultSound: the character set is "0123456789.-XeE" (vendor); the sound mapping
 *    (-> 23, 18, 27, 28) is taken from the vendor code.
 */
#include "nk2simplecalimpl.h"

#include <qpe/qpeapplication.h>
#include <qpe/noahrootfs.h>
#include <qevent.h>
#include <qfileinfo.h>
#include <qfile.h>
#include <qapplication.h>
#include <qlineedit.h>
#include <qlabel.h>
#include <qpushbutton.h>

#include <stdio.h>
#include <iostream>

// libsciparser (SciCal expression parser; see ../libsciparser/sciparser.h)
#include "../libsciparser/sciparser.h"

// libmadplayer (sound file playback)
extern "C" {
    int InitMp3( void );
    int IsMp3OnIdle( void );
    void StopMp3( void );
    void DestroyMp3( void );   /* audit 2026-12-15 F4: called by ~NK2SimpleCalImpl */
    int PlayMp3File( const char *file, unsigned int offset, unsigned int size, unsigned char key );
}

// Defined in nk2multilineedit.cpp (vendor mouseInputFlag).
extern int mouseInputFlag;
// SciCal global (set by the entry point; defined with the C-level code).
extern QString g_CJGS_Opie_Path;

// Sound file names, index as the vendor table (copied in playSound / playSoundOneByOne).
// Sound file names by key index. The vendor builds this table as a local array in each of
// playSound and playSoundOneByOne (two identical copies in .data).
#define SOUND_FILES { \
    "cal_zero.mp3", "cal_one.mp3", "cal_two.mp3", "cal_three.mp3", "cal_four.mp3", \
    "cal_five.mp3", "cal_six.mp3", "cal_seven.mp3", "cal_eight.mp3", "cal_nine.mp3", \
    "cal_point.mp3", "cal_Mp.mp3", "cal_Mm.mp3", "cal_MC.mp3", "cal_MR.mp3", \
    "cal_delete.mp3", "cal_cleanzero.mp3", "cal_clean.mp3", "cal_add.mp3", "cal_sub.mp3", \
    "cal_mul.mp3", "cal_div.mp3", "cal_equ.mp3", "cal_minus.mp3", "cal_percent.mp3", \
    "cal_sqrt.mp3", "cal_invx.mp3", "cal_x_10_d.mp3", "cal_cifang.mp3" }

// Error messages by -iErrState (GBK text, as the vendor). Index 0 is the normal state. The
// vendor builds the table as a local array in displayErrorMessage.
#define ERROR_MESSAGES { \
    /*  0 */ "\xd5\xfd\xb3\xa3", \
    /*  1 */ "\xba\xaf\xca\xfd\xb9\xa6\xc4\xdc\xce\xb4\xca\xb5\xcf\xd6", \
    /*  2 */ "\xb3\xfd\xca\xfd\xb2\xbb\xc4\xdc\xce\xaa\x30", \
    /*  3 */ "\xbc\xc6\xcb\xe3\xd6\xb5\xb7\xb6\xce\xa7\xd2\xe7\xb3\xf6", \
    /*  4 */ "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xb7\xfb\xba\xc5\xb4\xed\xce\xf3", \
    /*  5 */ "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xb7\xfb\xba\xc5\xb4\xed\xce\xf3", \
    /*  6 */ "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xb7\xfb\xba\xc5\xb4\xed\xce\xf3", \
    /*  7 */ "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xb7\xfb\xba\xc5\xb4\xed\xce\xf3", \
    /*  8 */ "\xca\xe4\xc8\xeb\xb2\xce\xca\xfd\xb4\xed\xce\xf3", \
    /*  9 */ "\xb2\xbb\xc4\xdc\xce\xaa\xb8\xba\xb4\xed\xce\xf3\x28\xbf\xaa\xb7\xbd\x29", \
    /* 10 */ "\xb9\xab\xca\xbd\xd3\xef\xb7\xa8\xb4\xed\xce\xf3", }

// Vendor bounds of getCalcGetLastError: x >= 1e14-0.5 or x <= -(1e14-0.5) is an overflow.
static const double kCalcPos = 99999999999999.5;
static const double kCalcNeg = -99999999999999.5;

NK2SimpleCalImpl::NK2SimpleCalImpl( QWidget *parent, const char *name, WFlags f, bool hasTaskBar )
    : NK2SimpleCal( parent, name, f, hasTaskBar )
{
    // Vendor: the five button groups are constructed by value, then the signal is wired.
    connect( this, SIGNAL( simplecalInit() ), this, SLOT( simplecalImplInit() ) );
    simplecalInit();
}

NK2SimpleCalImpl::~NK2SimpleCalImpl()
{
    /* Audit 2026-12-15 F4: the vendor dtor (0x51d40) calls calcStopMp3() and
     * DestroyMp3() before the member QButtonGroups and the base destructor, so
     * mp3 playback and the decoder are released when the simple page is deleted
     * (deleteAP, ToSimpleCal/ToSciCal). The five ~QButtonGroup calls and the
     * base dtor are implicit (members / base). */
    calcStopMp3();
    DestroyMp3();
}

void NK2SimpleCalImpl::setSoundEnable()
{
}

void NK2SimpleCalImpl::initCalcParam()
{
    iCalState = 2;
    bNeedClear = false;
    dAcc = 0.0;
    dOpd = 0.0;
    iErrState = 0;
    iOperation = 0;
    iDigitFlagState = 0;
    display->setCursorPosition( 0 );
}

void NK2SimpleCalImpl::labelOprDisplay( QString s )
{
    lblMode2->setText( s );
}

void NK2SimpleCalImpl::calcStopMp3()
{
    iMp3Stop = 1;
    if ( !IsMp3OnIdle() )
        StopMp3();
}

// Vendor: the result of CalcGetLastError, or -3 (overflow) when x is outside the range.
int NK2SimpleCalImpl::getCalcGetLastError( double x )
{
    int r = CalcGetLastError();
    if ( x >= kCalcPos || x <= kCalcNeg )
        r = -3;
    return r;
}

// Two-operand form: dAcc op dOpd (the repeated '='); 0 and 23 give dOpd.
double NK2SimpleCalImpl::execCalcTwice( Operation op )
{
    double r = 0.0;
    switch ( op ) {
    case OpInput:
        r = dOpd;
        break;
    case OpPlus:
        r = CalcPlus( dAcc, dOpd );
        iErrState = getCalcGetLastError( r );
        break;
    case OpMinus:
        r = CalcMinus( dAcc, dOpd );
        iErrState = getCalcGetLastError( r );
        break;
    case OpMultiply:
        r = CalcMultiply( dAcc, dOpd );
        iErrState = getCalcGetLastError( r );
        break;
    case OpDivide:
        r = CalcDivide( dAcc, dOpd );
        iErrState = getCalcGetLastError( r );
        break;
    case OpInput23:
        r = dOpd;
        break;
    default:
        break;
    }
    if ( r == 0.0 )     // -0.0 becomes +0.0 (vendor)
        r = 0.0;
    return r;
}

void NK2SimpleCalImpl::processACKeyOperate()
{
    initCalcParam();
    display->setText( QString( "0" ) );
    labelOprDisplay( QString( "" ) );
    dMem = 0.0;
    lblMode1->setText( QString( "" ) );
}

// Speaker-on playback of one sound (the flag +0xc8 is the NK2SimpleCal speaker state).
void NK2SimpleCalImpl::callKuPlayMp3File( QString path )
{
    if ( !IsMp3OnIdle() )
        StopMp3();
    if ( iMp3Ok != 1 )
        return;
    // The size comes from a temporary QFileInfo of QString( path.latin1() ) (a latin1
    // round-trip; the same as path for the ASCII sound paths); PlayMp3File gets path's latin1.
    int size = QFileInfo( QString( path.latin1() ) ).size();
    PlayMp3File( NOAH_PATH_C( path.latin1() ), 0, size, 0 );
    qApp->processEvents();
}

void NK2SimpleCalImpl::playSound( int idx )
{
    QString base = g_CJGS_Opie_Path + "/data/calc/";
    const char *files[29] = SOUND_FILES;
    if ( iSpeakerOn == 1 && idx >= 0 ) {
        QString full = base + QString( files[idx] );
        iMp3Stop = 0;
        callKuPlayMp3File( full );
        for ( ;; ) {
            if ( IsMp3OnIdle() != 0 ) {
                if ( idx != 22 )           // cal_equ: the stop flag is not set after it
                    iMp3Stop = 1;
                break;
            }
            if ( iMp3Stop == 1 ) {
                calcStopMp3();
                break;
            }
        }
    }
}

void NK2SimpleCalImpl::playSoundOneByOne( int idx )
{
    // RE vendor 0x54ad8 (decoded, libscical fix pass round 2): there is NO
    // early iMp3Stop check -- the function starts with the base string
    // construction.  With iMp3Stop == 1 at entry and the speaker gate open,
    // the vendor's do-while still plays once when IsMp3OnIdle() (callKuPlayMp3File
    // + return) and otherwise falls out to calcStopMp3(); the old early
    // return deviated.  (playResultSound -- unlike here -- DOES have the
    // early check, vendor 0x54e50, and gates its calls with it.)
    QString base = g_CJGS_Opie_Path + "/data/calc/";
    const char *files[29] = SOUND_FILES;
    if ( iSpeakerOn == 1 && idx >= 0 ) {
        QString full = base + QString( files[idx] );
        do {
            if ( IsMp3OnIdle() != 0 ) {
                callKuPlayMp3File( full );
                return;
            }
        } while ( iMp3Stop != 1 );
        calcStopMp3();
    }
}

// Speaks the displayed result: each character maps to a sound (digits and '.', '-', 'X', 'e').
// Vendor: the text's latin1 is strcpy'd into a 25-byte stack buffer (no length check; the
// display holds at most ~20 characters) and cut at the QString length.
void NK2SimpleCalImpl::playResultSound()
{
    if ( iMp3Stop == 1 ) {
        calcStopMp3();
        return;
    }
    QString text = display->text();
    int len = text.length();
    char buf[25];
#ifdef __mips__
    strcpy( buf, display->text().latin1() );
    buf[len] = '\0';
#else
    if ( len > 24 )
        len = 24;
    memset( buf, 0, sizeof( buf ) );
    if ( len )
        strncpy( buf, text.latin1(), len );
#endif
    char chars[15] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', '-', 'X', 'e', 'E' };
    int snd;
    int hasE = 0;
    for ( char *p = buf; *p != '\0'; p++ ) {
        for ( int k = 0; k < 15; k++ ) {
            if ( chars[k] == *p ) {
                snd = -1;
                if ( k < 11 )
                    snd = k;
                if ( k == 11 )
                    snd = 23;
                if ( k == 12 )
                    snd = 18;
                if ( k == 13 || k == 14 ) {
                    hasE = 1;
                    snd = 27;
                }
                if ( snd != -1 && iMp3Stop != 1 )
                    playSoundOneByOne( snd );
                break;
            }
        }
    }
    if ( hasE == 1 )
        playSoundOneByOne( 28 );
    do {
        if ( IsMp3OnIdle() != 0 ) {
            iMp3Stop = 1;
            return;
        }
    } while ( iMp3Stop != 1 );
    calcStopMp3();
}

// The display text as a number; an unparsable text gives 0 and sets the error -8 (vendor:
// Qt's toDouble can return a partial value with ok == false; the vendor discards it).
double NK2SimpleCalImpl::simpleCalGetInputValue()
{
    QString s = display->text();
    bool ok = false;
    double v = s.toDouble( &ok );
    if ( !ok ) {
        v = 0.0;
        iErrState = -8;
    }
    return v;
}

double NK2SimpleCalImpl::execCalcEqu( Operation op )
{
    switch ( op ) {
    case OpInput:
        return simpleCalGetInputValue();
    default:
        return 0.0;
    }
}

// One-operand form: dAcc op input (ops 19..22); 0 and 23 give the input; others 0.
double NK2SimpleCalImpl::execCalc( Operation op )
{
    double r = 0.0;
    switch ( op ) {
    case OpInput:
        r = simpleCalGetInputValue();
        break;
    case OpPlus: {
        double in = simpleCalGetInputValue();
        r = CalcPlus( dAcc, in );
        iErrState = getCalcGetLastError( r );
        break;
    }
    case OpMinus: {
        double in = simpleCalGetInputValue();
        r = CalcMinus( dAcc, in );
        iErrState = getCalcGetLastError( r );
        break;
    }
    case OpMultiply: {
        double in = simpleCalGetInputValue();
        r = CalcMultiply( dAcc, in );
        iErrState = getCalcGetLastError( r );
        break;
    }
    case OpDivide: {
        double in = simpleCalGetInputValue();
        r = CalcDivide( dAcc, in );
        iErrState = getCalcGetLastError( r );
        break;
    }
    case OpInput23:
        r = simpleCalGetInputValue();
        break;
    default:
        break;
    }
    if ( r == 0.0 )     // -0.0 becomes +0.0 (vendor)
        r = 0.0;
    return r;
}

void NK2SimpleCalImpl::initializeValue()
{
    dMem = 0.0;
    initCalcParam();
    display->setText( QString( "0" ) );
}

void NK2SimpleCalImpl::displayErrorMessage()
{
    // Vendor: no range check; every error value set in SciCal is -1..-10.
    const char *msg[11] = ERROR_MESSAGES;
    display->setText( tr( msg[-iErrState] ) );
    initCalcParam();
}

// The sign key: negates the display value; the display gets the number with a trailing
// '.' kept when the text ended with '.'. Returns the negated value (vendor).
double NK2SimpleCalImpl::processMinusSubProgram()
{
    QString text = display->text();
    int endsDot = 0;
    if ( text.length() > 1 && text.at( text.length() - 1 ) == '.' )
        endsDot = 1;
    double v = CalcNeg( simpleCalGetInputValue() );
    iErrState = getCalcGetLastError( v );
    text = QString::number( v, 'g', 14 );
    if ( endsDot == 1 )
        text = text + ".";
    display->setText( text );
    return v;
}

// Function keys: 0 sign (+/-), 1 percent, 2 square root, 3 reciprocal (1/x). The results
// of 1..3 become the operand (dOpd) and set the result state 2 (vendor 0x53160: the
// iCalState store is in the delay slot of the bNeedClear test, so it is unconditional).
void NK2SimpleCalImpl::dealFuncBtnGrp( int id )
{
    if ( iErrState < 0 )
        return;

    double r;
    switch ( id ) {
    case 0:
        std::cout << "iCalState = " << iCalState << " mDigitFlagState = " << iDigitFlagState
                  << std::endl;
        if ( iCalState == 1 && iDigitFlagState == 0 ) {
            display->setText( QString::number( 0.0, 'g', 14 ) );
            dOpd = 0.0;
        } else if ( iCalState == 1 && iDigitFlagState == 4 ) {
            processMinusSubProgram();
            iCalState = 0;
            iDigitFlagState = 0;
            iOperation = 0;
            labelOprDisplay( QString( "" ) );
        } else {
            dOpd = processMinusSubProgram();
        }
        break;
    case 1:
        r = CalcDivide( simpleCalGetInputValue(), 100.0 );
        iErrState = getCalcGetLastError( r );
        display->setText( QString::number( r, 'g', 14 ) );
        iCalState = 2;
        if ( bNeedClear ) {
            iOperation = 0;
            bNeedClear = false;
        }
        dOpd = r;
        break;
    case 2:
        r = CalcSqrt( simpleCalGetInputValue() );
        iErrState = getCalcGetLastError( r );
        printf( "----------iErrState=%d---------\n", iErrState );
        display->setText( QString::number( r, 'g', 14 ) );
        iCalState = 2;
        if ( bNeedClear ) {
            iOperation = 0;
            bNeedClear = false;
        }
        dOpd = r;
        break;
    case 3:
        r = CalcDivide( 1.0, simpleCalGetInputValue() );
        iErrState = getCalcGetLastError( r );
        display->setText( QString::number( r, 'g', 14 ) );
        iCalState = 2;
        if ( bNeedClear ) {
            iOperation = 0;
            bNeedClear = false;
        }
        dOpd = r;
        break;
    }

    if ( iErrState < 0 ) {
        printf( "----------iErrState=%d---------\n", iErrState );
        displayErrorMessage();
    }
    playSound( id + 23 );
}

// Digit and '.' key handler for the simple calculator: sends the matching key event to the
// focused QLineEdit. Ids follow the button insertion order in simplecalImplInit (0..9 digits,
// 10 '.', 11 DEL from dealCommandBtnGrp).
// Vendor quirks reproduced: both key tables and the 13 label QStrings are built on the
// stack per call; the id is clamped to 13, one past the tables (every caller passes 0..11);
// the event is heap-allocated and never deleted (sendEvent does not take ownership), so one
// QKeyEvent leaks per keypress.
void NK2SimpleCalImpl::simplecaDigitDelKeyProcess( int param )
{
    int keys[13] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', 0x1003, 0x1007 };
    int ascii[13] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.', 0x1003, 0x1007 };
    QString texts[13] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", ".", "del", "del" };
    QWidget *focus = qApp->focusWidget();
    if ( focus ) {
        if ( !focus->inherits( "QLineEdit" ) || ( focus = qApp->focusWidget() ) == 0 )
            return;
        if ( param > 13 )
            param = 13;
        mouseInputFlag = 1;
        QKeyEvent *ev = new QKeyEvent( QEvent::KeyPress, keys[param], ascii[param], 0,
                                       texts[param], FALSE, 1 );
        qApp->sendEvent( focus, ev );
    }
}

// Clear / delete / DEL keys: id 0 DEL, 1 AC, 2 CE.
void NK2SimpleCalImpl::dealCommandBtnGrp( int id )
{
    calcStopMp3();
    printf( "----NK2ScicalImpl::dealCommandBtnGrp(int =%d )-----\n", id );
    if ( iErrState < 0 )
        return;

    switch ( id ) {
    case 1:
        bNeedClear = false;
        processACKeyOperate();
        break;
    case 2:
        bNeedClear = false;
        iErrState = 0;
        if ( iCalState == 0 ) {
            if ( iOperation == 0 )
                iCalState = 2;
            else
                iCalState = 1;
        } else {
            initCalcParam();
            labelOprDisplay( QString( "" ) );
        }
        display->setText( QString( "0" ) );
        break;
    case 0:
        if ( iCalState == 0 )       // DEL edits the input only while it is being typed
            simplecaDigitDelKeyProcess( 11 );
        break;
    }

    if ( iErrState < 0 )
        displayErrorMessage();
    playSound( id + 15 );
}

// Digit keys 0..9 and '.' (id 0..10).
void NK2SimpleCalImpl::dealDigitBtnGrp( int id )
{
    calcStopMp3();
    bNeedClear = false;
    if ( iCalState == 1 && iDigitFlagState == 4 ) {
        iCalState = 0;
        iDigitFlagState = 0;
        iOperation = 0;
        labelOprDisplay( QString( "" ) );
        // RE vendor 0x53ec0: the reset clears the display to "" (the empty
        // literal @0x5ce24, the same one labelOprDisplay gets), not to "0".
        // The following digit event then inserts into ""; our old "0" was
        // replaced by the digit anyway -- same end state, but keep it exact.
        display->setText( QString( "" ) );
    }
    // RE vendor 0x53ca4..0x53f74: the display text is read into cur before
    // the state test. After an operator (iCalState != 0) the display is
    // normalised to "0" when it holds anything else: operator!=(const char*,
    // QString) on a second text() read, then cur = "0" (operator=(const
    // char*)) and the vtable setText(cur). That makes the first digit after an
    // operator replace the display instead of appending.
    QString cur = display->text();
    if ( iCalState != 0 ) {
        if ( "0" != display->text() ) {
            cur = "0";
            display->setText( cur );
        }
        iCalState = 0;
    }
    simplecaDigitDelKeyProcess( id );
    if ( iErrState < 0 )
        displayErrorMessage();
    iDigitFlagState = 1;
    playSound( id );
}

// Memory keys: 0 M+, 1 M-, 2 MC, 3 MR. With an error only MR works (it still shows the
// memory value); M+/M- do nothing unless iErrState is 0.
void NK2SimpleCalImpl::dealmemoryBtnGrp( int id )
{
    calcStopMp3();
    printf( "----NK2ScicalImpl::dealmemoryBtnGrp(int =%d )-----\n", id );
    if ( iErrState < 0 && id != 3 )
        return;

    switch ( id ) {
    case 0:
        if ( iErrState == 0 ) {
            double in = simpleCalGetInputValue();
            dMem = CalcPlus( dMem, in );
            checkMemoryDisplay();
            iCalState = 2;
        }
        break;
    case 1:
        if ( iErrState == 0 ) {
            double in = simpleCalGetInputValue();
            dMem = CalcMinus( dMem, in );
            checkMemoryDisplay();
            iCalState = 2;
        }
        break;
    case 2:
        dMem = 0.0;
        checkMemoryDisplay();
        iCalState = 2;
        break;
    case 3:
        display->setText( QString::number( dMem, 'g', 14 ) );
        if ( iCalState != 0 )
            iCalState = 0;
        if ( bNeedClear )
            iOperation = 0;
        iDigitFlagState = 1;
        break;
    }

    if ( iErrState < 0 )
        displayErrorMessage();
    playSound( id + 11 );
}

// Memory label: "M" when the memory is not zero.
void NK2SimpleCalImpl::checkMemoryDisplay()
{
    if ( dMem != 0.0 )
        lblMode1->setText( QString( "M" ) );
    else
        lblMode1->setText( QString( "" ) );
}

// Operators and '=': 0 +, 1 -, 2 x, 3 /, 4 =.
void NK2SimpleCalImpl::dealStdBtnGrp( int id )
{
    calcStopMp3();
    bNeedClear = false;
    if ( iErrState < 0 )
        return;

    // Vendor: a jump-table switch with each operator case written out.
    switch ( id ) {
    case 0:
        if ( iCalState == 0 )
            dAcc = execCalc( (Operation)iOperation );
        else if ( iCalState == 1 )
            ;
        else if ( iCalState == 2 )
            dAcc = execCalc( (Operation)iOperation );
        iOperation = 19;
        iCalState = 1;
        display->setText( QString::number( dAcc, 'g', 14 ) );
        iDigitFlagState = 0;
        labelOprDisplay( QString( "+" ) );
        break;
    case 1:
        if ( iCalState == 0 )
            dAcc = execCalc( (Operation)iOperation );
        else if ( iCalState == 1 )
            ;
        else if ( iCalState == 2 )
            dAcc = execCalc( (Operation)iOperation );
        iOperation = 20;
        iCalState = 1;
        display->setText( QString::number( dAcc, 'g', 14 ) );
        iDigitFlagState = 0;
        labelOprDisplay( QString( "-" ) );
        break;
    case 2:
        if ( iCalState == 0 )
            dAcc = execCalc( (Operation)iOperation );
        else if ( iCalState == 1 )
            ;
        else if ( iCalState == 2 )
            dAcc = execCalc( (Operation)iOperation );
        iOperation = 21;
        iCalState = 1;
        display->setText( QString::number( dAcc, 'g', 14 ) );
        iDigitFlagState = 0;
        labelOprDisplay( QString( "x" ) );
        break;
    case 3:
        if ( iCalState == 0 )
            dAcc = execCalc( (Operation)iOperation );
        else if ( iCalState == 1 )
            ;
        else if ( iCalState == 2 )
            dAcc = execCalc( (Operation)iOperation );
        iOperation = 22;
        iCalState = 1;
        display->setText( QString::number( dAcc, 'g', 14 ) );
        iDigitFlagState = 0;
        labelOprDisplay( QString( "/" ) );
        break;
    case 4: {
            // '=': the input becomes dOpd unless state 1 has digits pending (vendor
            // 0x55660); the pending operation is then applied by the state re-read after
            // that call: 0/2 execCalc, 1 execCalcTwice (the repeated '='), others nothing.
            double r;
            if ( !( iCalState == 1 && iDigitFlagState != 0 ) )
                dOpd = simpleCalGetInputValue();
            if ( iCalState == 0 ) {
                r = execCalc( (Operation)iOperation );
                dAcc = r;
                display->setText( QString::number( r, 'g', 14 ) );
            } else if ( iCalState == 1 ) {
                r = execCalcTwice( (Operation)iOperation );
                dAcc = r;
                display->setText( QString::number( r, 'g', 14 ) );
            } else if ( iCalState == 2 ) {
                r = execCalc( (Operation)iOperation );
                dAcc = r;
                display->setText( QString::number( r, 'g', 14 ) );
            }
            bNeedClear = true;
            iCalState = 1;
            iDigitFlagState = 4;
        }
        break;
    }

    if ( iErrState < 0 )
        displayErrorMessage();
    calcStopMp3();
    iMp3Stop = 0;
    playSound( id + 18 );
    if ( id == 4 )
        playResultSound();
    iMp3Stop = 1;
}

// Speaker setting: read from /Settings/calcSpeakerBin.conf (4-byte int).
void NK2SimpleCalImpl::saveCalcSpeakerSet()
{
    if ( !QFile::exists( QString( "/Settings/calcSpeakerBin.conf" ) ) ) {
        FILE *t = fopen( NOAH_PATH_C( "/Settings/calcSpeakerBin.conf" ), "ab" );
#ifndef __mips__
        if ( t )
#endif
        fclose( t );        // vendor: no NULL check (crashes when /Settings cannot be written)
    }
    FILE *fp = fopen( NOAH_PATH_C( "/Settings/calcSpeakerBin.conf" ), "r+b" );
    if ( fp ) {
        fseek( fp, 0, 0 );
        fwrite( &iSpeakerOn, 4, 1, fp );
        fclose( fp );
    }
}

void NK2SimpleCalImpl::loadCalcSpeakerSet()
{
    if ( QFile::exists( QString( "/Settings/calcSpeakerBin.conf" ) ) ) {
        FILE *fp = fopen( NOAH_PATH_C( "/Settings/calcSpeakerBin.conf" ), "rb" );
        if ( fp ) {
            fseek( fp, 0, 0 );
            fread( &iSpeakerOn, 4, 1, fp );
            fclose( fp );
        } else {
            iSpeakerOn = 1;
        }
    } else {
        iSpeakerOn = 1;
        saveCalcSpeakerSet();
    }
}

// The key-release path of the simple calculator: focus the display, clear the pending
// key state and restore the speaker setting.
void NK2SimpleCalImpl::processACKey()
{
    display->setFocus();
    processACKeyOperate();
    loadCalcSpeakerSet();
    mouseInputFlag = 0;
}

void NK2SimpleCalImpl::simplecalImplInit()
{
    initializeValue();

    // Digit keys (ids in insertion order: 0..9, then '.').
    grp1.insert( btn[7] );
    grp1.insert( btn[6] );
    grp1.insert( btn[10] );
    grp1.insert( btn[14] );
    grp1.insert( btn[5] );
    grp1.insert( btn[9] );
    grp1.insert( btn[13] );
    grp1.insert( btn[4] );
    grp1.insert( btn[8] );
    grp1.insert( btn[12] );
    grp1.insert( btn[11] );
    connect( &grp1, SIGNAL( clicked(int) ), this, SLOT( dealDigitBtnGrp(int) ) );

    // Memory keys: M+ M- MC MR.
    grp2.insert( btn[0] );
    grp2.insert( btn[1] );
    grp2.insert( btn[2] );
    grp2.insert( btn[3] );
    connect( &grp2, SIGNAL( clicked(int) ), this, SLOT( dealmemoryBtnGrp(int) ) );

    // DEL AC CE.
    grp3.insert( btn[24] );
    grp3.insert( btn[25] );
    grp3.insert( btn[20] );
    connect( &grp3, SIGNAL( clicked(int) ), this, SLOT( dealCommandBtnGrp(int) ) );

    // + - x / =.
    grp4.insert( btn[16] );
    grp4.insert( btn[17] );
    grp4.insert( btn[18] );
    grp4.insert( btn[19] );
    grp4.insert( btn[26] );
    connect( &grp4, SIGNAL( clicked(int) ), this, SLOT( dealStdBtnGrp(int) ) );

    // +/- % sqrt 1/x.
    grp5.insert( btn[15] );
    grp5.insert( btn[21] );
    grp5.insert( btn[22] );
    grp5.insert( btn[23] );
    connect( &grp5, SIGNAL( clicked(int) ), this, SLOT( dealFuncBtnGrp(int) ) );

    connect( this, SIGNAL( calcSpeakerChange(int) ), this, SLOT( saveCalcSpeakerSet() ) );
    loadCalcSpeakerSet();

    mouseInputFlag = 0;
    iMp3Ok = InitMp3();
}

// Keys: Enter/Return '=', digits and '.', Backspace/Delete DEL (vendor: an if-chain).
void NK2SimpleCalImpl::keyPressEvent( QKeyEvent *e )
{
    calcStopMp3();
    if ( e->key() == 0x1004 || e->key() == 0x1005 )
        dealStdBtnGrp( 4 );
    else if ( e->key() == '0' )
        dealDigitBtnGrp( 0 );
    else if ( e->key() == '1' )
        dealDigitBtnGrp( 1 );
    else if ( e->key() == '2' )
        dealDigitBtnGrp( 2 );
    else if ( e->key() == '3' )
        dealDigitBtnGrp( 3 );
    else if ( e->key() == '4' )
        dealDigitBtnGrp( 4 );
    else if ( e->key() == '5' )
        dealDigitBtnGrp( 5 );
    else if ( e->key() == '6' )
        dealDigitBtnGrp( 6 );
    else if ( e->key() == '7' )
        dealDigitBtnGrp( 7 );
    else if ( e->key() == '8' )
        dealDigitBtnGrp( 8 );
    else if ( e->key() == '9' )
        dealDigitBtnGrp( 9 );
    else if ( e->key() == '.' )
        dealDigitBtnGrp( 10 );
#ifdef NOAH_HOST_PORT
    else if ( e->ascii() == '+' )
        dealStdBtnGrp( 0 );
    else if ( e->ascii() == '-' )
        dealStdBtnGrp( 1 );
    else if ( e->ascii() == '*' )
        dealStdBtnGrp( 2 );
    else if ( e->ascii() == '/' )
        dealStdBtnGrp( 3 );
    else if ( e->ascii() == '=' )
        dealStdBtnGrp( 4 );
#endif
    else if ( e->key() == 0x1003 )
        dealCommandBtnGrp( 0 );
    else if ( e->key() == 0x1007 )
        dealCommandBtnGrp( 0 );
}
