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
    void PlayMp3File( const char *file, int mode, int size, int flags );
}

// Defined in nk2lineedit.cpp (vendor mouseInputFlag).
extern int mouseInputFlag;
// SciCal global (set by the entry point; defined with the C-level code).
extern QString g_CJGS_Opie_Path;

// Sound file names, index as the vendor table (copied in playSound / playSoundOneByOne).
static const char *const kSoundFiles[29] = {
    "cal_zero.mp3", "cal_one.mp3", "cal_two.mp3", "cal_three.mp3", "cal_four.mp3",
    "cal_five.mp3", "cal_six.mp3", "cal_seven.mp3", "cal_eight.mp3", "cal_nine.mp3",
    "cal_point.mp3", "cal_Mp.mp3", "cal_Mm.mp3", "cal_MC.mp3", "cal_MR.mp3",
    "cal_delete.mp3", "cal_cleanzero.mp3", "cal_clean.mp3", "cal_add.mp3", "cal_sub.mp3",
    "cal_mul.mp3", "cal_div.mp3", "cal_equ.mp3", "cal_minus.mp3", "cal_percent.mp3",
    "cal_sqrt.mp3", "cal_invx.mp3", "cal_x_10_d.mp3", "cal_cifang.mp3"
};

// Error messages by -iErrState (GBK text, as the vendor). Index 0 is the normal state.
static const char *const kErrMsg[11] = {
    /*  0 */ "\xd5\xfd\xb3\xa3",
    /*  1 */ "\xba\xaf\xca\xfd\xb9\xa6\xc4\xdc\xce\xb4\xca\xb5\xcf\xd6",
    /*  2 */ "\xb3\xfd\xca\xfd\xb2\xbb\xc4\xdc\xce\xaa\x30",
    /*  3 */ "\xbc\xc6\xcb\xe3\xd6\xb5\xb7\xb6\xce\xa7\xd2\xe7\xb3\xf6",
    /*  4 */ "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xb7\xfb\xba\xc5\xb4\xed\xce\xf3",
    /*  5 */ "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xb7\xfb\xba\xc5\xb4\xed\xce\xf3",
    /*  6 */ "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xb7\xfb\xba\xc5\xb4\xed\xce\xf3",
    /*  7 */ "\xd7\xd6\xb7\xfb\xb1\xed\xb4\xef\xca\xbd\xb7\xfb\xba\xc5\xb4\xed\xce\xf3",
    /*  8 */ "\xca\xe4\xc8\xeb\xb2\xce\xca\xfd\xb4\xed\xce\xf3",
    /*  9 */ "\xb2\xbb\xc4\xdc\xce\xaa\xb8\xba\xb4\xed\xce\xf3\x28\xbf\xaa\xb7\xbd\x29",
    /* 10 */ "\xb9\xab\xca\xbd\xd3\xef\xb7\xa8\xb4\xed\xce\xf3",
};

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

// Two-operand operation: dAcc op dOpd (ops 19..22); 0 and 23 return dOpd; others 0.
double NK2SimpleCalImpl::execCalcTwice( Operation op )
{
    double r = 0.0;
    switch ( op ) {
    case OpInput:
    case OpInput23:
        r = dOpd;
        break;
    case OpPlus:
        r = CalcPlus( dAcc, dOpd );
        break;
    case OpMinus:
        r = CalcMinus( dAcc, dOpd );
        break;
    case OpMultiply:
        r = CalcMultiply( dAcc, dOpd );
        break;
    case OpDivide:
        r = CalcDivide( dAcc, dOpd );
        break;
    default:
        return 0.0;
    }
    if ( op >= OpPlus && op <= OpDivide )
        iErrState = getCalcGetLastError( r );
    /* Audit 2026-12-15 F7: the vendor normalises -0.0 to +0.0 on every return
     * path (0x51b7c..0x51b9c: c.eq.d r,0.0 / bc1f / mov.d r,0.0 -- i.e.
     * if (r == 0.0) r = 0.0;). Without it a "-0" result could display as "-0". */
    if ( r == 0.0 )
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
    // RE vendor 0x52318 (decoded, libscical fix pass round 2): the QFileInfo
    // is built from QString( path.latin1() ) -- a latin1 round-trip of the
    // path (the QString temporary at sp+24, the QFileInfo at sp+28;
    // 0x523b4-0x523e4).  For ASCII paths -- the only realistic ones here,
    // g_CJGS_Opie_Path + "/data/calc/" + cal_*.mp3 -- that is identical to
    // fi(path); reproduced as found.  PlayMp3File then gets the ORIGINAL
    // path's latin1 (a third latin1 call, 0x52460), 0, the size and 0.
    QFileInfo fi( QString( path.latin1() ) );
    int size = fi.size();
    PlayMp3File( path.latin1(), 0, size, 0 );
    qApp->processEvents();
}

void NK2SimpleCalImpl::playSound( int idx )
{
    QString base = g_CJGS_Opie_Path + QString( "/data/calc/" );
    if ( iSpeakerOn == 1 && idx >= 0 ) {
        QString full = base + QString( kSoundFiles[idx] );
        iMp3Stop = 0;
        callKuPlayMp3File( full );
        bool idle = false;
        do {
            if ( IsMp3OnIdle() != 0 ) {
                if ( idx != 22 )           // cal_equ: the stop flag is not set after it
                    iMp3Stop = 1;
                idle = true;
                break;
            }
        } while ( iMp3Stop != 1 );
        if ( !idle )
            calcStopMp3();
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
    QString base = g_CJGS_Opie_Path + QString( "/data/calc/" );
    if ( iSpeakerOn == 1 && idx >= 0 ) {
        QString full = base + QString( kSoundFiles[idx] );
        do {
            if ( IsMp3OnIdle() != 0 ) {
                QString f = full;
                callKuPlayMp3File( f );
                return;
            }
        } while ( iMp3Stop != 1 );
        calcStopMp3();
    }
}

// Speaks the displayed result: each character maps to a sound (digits and '.', '-', 'X', 'e').
void NK2SimpleCalImpl::playResultSound()
{
    if ( iMp3Stop == 1 ) {
        calcStopMp3();
        return;
    }
    static const char chars[] = "0123456789.-XeE";
    QString text = display->text();
    int len = text.length();
    const char *s = text.latin1();
    bool hasE = false;
    for ( int p = 0; p < len && s[p] != '\0'; p++ ) {
        int k = 0;
        for ( ; k < 15; k++ ) {
            if ( chars[k] == s[p] )
                break;
        }
        if ( k == 15 )
            continue;
        int snd;
        if ( k < 11 )
            snd = k;
        else if ( k == 11 )
            snd = 23;
        else if ( k == 12 )
            snd = 18;
        else {
            hasE = true;
            snd = 27;
        }
        if ( iMp3Stop != 1 )
            playSoundOneByOne( snd );
    }
    if ( hasE )
        playSoundOneByOne( 28 );
    do {
        if ( IsMp3OnIdle() != 0 ) {
            iMp3Stop = 1;
            return;
        }
    } while ( iMp3Stop != 1 );
    calcStopMp3();
}

// The display text as a number; an unparsable text sets the error -8.
double NK2SimpleCalImpl::simpleCalGetInputValue()
{
    bool ok = false;
    double v = display->text().toDouble( &ok );
    if ( !ok )
        iErrState = -8;
    return v;
}

double NK2SimpleCalImpl::execCalcEqu( Operation op )
{
    if ( op == OpInput )
        return simpleCalGetInputValue();
    return 0.0;
}

// One-operand form: dAcc op input (ops 19..22); 0 and 23 return the input; others 0.
double NK2SimpleCalImpl::execCalc( Operation op )
{
    double r = 0.0;
    switch ( op ) {
    case OpInput:
    case OpInput23:
        return simpleCalGetInputValue();
    case OpPlus:
    case OpMinus:
    case OpMultiply:
    case OpDivide: {
        double in = simpleCalGetInputValue();
        if ( op == OpPlus )
            r = CalcPlus( dAcc, in );
        else if ( op == OpMinus )
            r = CalcMinus( dAcc, in );
        else if ( op == OpMultiply )
            r = CalcMultiply( dAcc, in );
        else
            r = CalcDivide( dAcc, in );
        iErrState = getCalcGetLastError( r );
        return r;
    }
    default:
        break;
    }
    return 0.0;
}

void NK2SimpleCalImpl::initializeValue()
{
    dMem = 0.0;
    initCalcParam();
    display->setText( QString( "0" ) );
}

void NK2SimpleCalImpl::displayErrorMessage()
{
    int idx = -iErrState;
    if ( idx < 0 || idx > 10 )
        idx = 0;
    display->setText( tr( kErrMsg[idx] ) );
    initCalcParam();
}

// The sign key: negates the display value; the display gets the number with a trailing
// '.' kept when the text ended with '.'. Returns the negated value (vendor).
double NK2SimpleCalImpl::processMinusSubProgram()
{
    QString text = display->text();
    int len = text.length();
    bool endsDot = ( len > 1 && text.at( len - 1 ) == '.' );
    double v = CalcNeg( simpleCalGetInputValue() );
    iErrState = getCalcGetLastError( v );
    QString s = QString::number( v, 'g', 14 );
    if ( endsDot )
        s += QString( "." );
    display->setText( s );
    return v;
}

// Function keys: 0 sign (+/-), 1 percent, 2 square root, 3 reciprocal (1/x).
void NK2SimpleCalImpl::dealFuncBtnGrp( int id )
{
    if ( iErrState < 0 )
        return;

    if ( id == 1 ) {
        double r = CalcDivide( simpleCalGetInputValue(), 100.0 );
        iErrState = getCalcGetLastError( r );
        display->setText( QString::number( r, 'g', 14 ) );
    } else if ( id == 3 ) {
        double r = CalcDivide( 1.0, simpleCalGetInputValue() );
        iErrState = getCalcGetLastError( r );
        display->setText( QString::number( r, 'g', 14 ) );
    } else if ( id == 2 ) {
        double r = CalcSqrt( simpleCalGetInputValue() );
        iErrState = getCalcGetLastError( r );
        printf( "----------iErrState=%d---------\n", iErrState );
        display->setText( QString::number( r, 'g', 14 ) );
    } else if ( id == 0 ) {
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
    }

    if ( id >= 1 && id <= 3 ) {
        if ( bNeedClear ) {
            iCalState = 2;
            iOperation = 0;
            bNeedClear = false;
        }
    }

    if ( iErrState < 0 ) {
        printf( "----------iErrState=%d---------\n", iErrState );
        displayErrorMessage();
    }
    playSound( id + 23 );
}

// Digit and '.' key handler for the simple calculator. Digit ids follow the button insertion
// order in simplecalImplInit (0..9 digits, 10 '.').
void NK2SimpleCalImpl::simplecaDigitDelKeyProcess( int param )
{
    // RE vendor 0x535a0 (decoded, libscical fix pass round 2): the vendor copies
    // its two 12-entry tables onto the stack per call (ascii @rodata 0x5dce8,
    // keys @0x5dcb4 -- the two are IDENTICAL for indices 0..11, they differ
    // only at index 12: 0x1003/0x1007 vs nothing) and builds the 13 label
    // QStrings up front; it also fills the event with k = ascii[param] and
    // a = keys[param] (the tables agree for 0..11, so the swapped sources are
    // unobservable) and clamps with min(param,13) instead of >12->12.  Every
    // reachable caller passes 0..11 (dealDigitBtnGrp ids, dealCommandBtnGrp's
    // 11), so the static tables below produce the same event.
    static const int keys[13] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.',
                                  0x1003, 0x1007 };
    static const int ascii[12] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.',
                                   0x1003 };
    static const char *const texts[12] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
                                           ".", "del" };
    if ( param > 12 )
        param = 12;
    QWidget *focus = qApp->focusWidget();
    if ( focus == 0 || !focus->inherits( "QLineEdit" ) )
        return;
    mouseInputFlag = 1;
    int a = ( param < 12 ) ? ascii[param] : 0;
    const char *t = ( param < 12 ) ? texts[param] : "";
    // RE vendor 0x53880: the event is heap-allocated (new 24) and NEVER
    // deleted -- sendEvent is qApp->notify (qapplication.h:410) and does not
    // take ownership, so the vendor leaks one QKeyEvent per keypress.
    // Reproduced as found (same call as the F2 QCloseEvent fix).  The field
    // stores match the constructor below: type 6 (KeyPress), posted 0, state
    // 0, accpt=1/autor=0 (the |0x100 &~0x200 word op at 0x538e8), count 1.
    QKeyEvent *ev = new QKeyEvent( QEvent::KeyPress, keys[param], a, 0,
                                   QString( t ), FALSE, 1 );
    qApp->sendEvent( focus, ev );
}

// Clear / delete / DEL keys: id 0 DEL, 1 AC, 2 CE.
void NK2SimpleCalImpl::dealCommandBtnGrp( int id )
{
    calcStopMp3();
    printf( "----NK2ScicalImpl::dealCommandBtnGrp(int =%d )-----\n", id );
    if ( iErrState < 0 )
        return;

    if ( id == 1 ) {
        bNeedClear = false;
        processACKeyOperate();
    } else if ( id == 2 ) {
        bNeedClear = false;
        iErrState = 0;
        if ( iCalState == 0 ) {
            iCalState = ( iOperation == 0 ) ? 2 : 1;
        } else {
            initCalcParam();
            labelOprDisplay( QString( "" ) );
        }
        display->setText( QString( "0" ) );
    } else if ( id == 0 ) {
        if ( iCalState == 0 )
            simplecaDigitDelKeyProcess( 11 );
        else {
            // vendor: the DEL key in the other states only plays the sound
            playSound( id + 15 );
            return;
        }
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

// Memory keys: 0 M+, 1 M-, 2 MC, 3 MR.
void NK2SimpleCalImpl::dealmemoryBtnGrp( int id )
{
    calcStopMp3();
    printf( "----NK2ScicalImpl::dealmemoryBtnGrp(int =%d )-----\n", id );
    if ( iErrState < 0 ) {
        if ( id != 3 )
            return;
        // MR still shows the memory value when there is an error.
    } else if ( id == 0 || id == 1 ) {
        if ( iErrState != 0 ) {
            playSound( id + 11 );
            return;
        }
        double in = simpleCalGetInputValue();
        dMem = ( id == 0 ) ? CalcPlus( dMem, in ) : CalcMinus( dMem, in );
        checkMemoryDisplay();
        iCalState = 2;
    } else if ( id == 2 ) {
        dMem = 0.0;
        checkMemoryDisplay();
        iCalState = 2;
    }

    if ( id == 3 ) {
        display->setText( QString::number( dMem, 'g', 14 ) );
        if ( iCalState != 0 )
            iCalState = 0;
        if ( bNeedClear )
            iOperation = 0;
        iDigitFlagState = 1;
    }

    if ( iErrState < 0 )
        displayErrorMessage();
    playSound( id + 11 );
}

// Memory label: "M" when the memory is not zero.
void NK2SimpleCalImpl::checkMemoryDisplay()
{
    if ( dMem == 0.0 )
        lblMode1->setText( QString( "" ) );
    else
        lblMode1->setText( QString( "M" ) );
}

// Operators and '=': 0 +, 1 -, 2 x, 3 /, 4 =.
void NK2SimpleCalImpl::dealStdBtnGrp( int id )
{
    calcStopMp3();
    bNeedClear = false;
    if ( iErrState < 0 )
        return;

    // vendor 0x551bc (2026-12-18): a jump-table switch with each operator
    // case written out (4x execCalc/number/labelOprDisplay in the binary).
    switch ( id ) {
    case 0:
        switch ( iCalState ) {
        case 0: dAcc = execCalc( (Operation)iOperation ); break;
        case 1: break;
        case 2: dAcc = execCalc( (Operation)iOperation ); break;
        }
        iOperation = 19;
        iCalState = 1;
        display->setText( QString::number( dAcc, 'g', 14 ) );
        iDigitFlagState = 0;
        labelOprDisplay( QString( "+" ) );
        break;
    case 1:
        switch ( iCalState ) {
        case 0: dAcc = execCalc( (Operation)iOperation ); break;
        case 1: break;
        case 2: dAcc = execCalc( (Operation)iOperation ); break;
        }
        iOperation = 20;
        iCalState = 1;
        display->setText( QString::number( dAcc, 'g', 14 ) );
        iDigitFlagState = 0;
        labelOprDisplay( QString( "-" ) );
        break;
    case 2:
        switch ( iCalState ) {
        case 0: dAcc = execCalc( (Operation)iOperation ); break;
        case 1: break;
        case 2: dAcc = execCalc( (Operation)iOperation ); break;
        }
        iOperation = 21;
        iCalState = 1;
        display->setText( QString::number( dAcc, 'g', 14 ) );
        iDigitFlagState = 0;
        labelOprDisplay( QString( "x" ) );
        break;
    case 3:
        switch ( iCalState ) {
        case 0: dAcc = execCalc( (Operation)iOperation ); break;
        case 1: break;
        case 2: dAcc = execCalc( (Operation)iOperation ); break;
        }
        iOperation = 22;
        iCalState = 1;
        display->setText( QString::number( dAcc, 'g', 14 ) );
        iDigitFlagState = 0;
        labelOprDisplay( QString( "/" ) );
        break;
    case 4: {
            // '=' — RE vendor 0x55660 (decoded, libscical fix pass round 2): the
            // iCalState==1 test comes FIRST.  State 1 always takes the
            // execCalcTwice path; with iDigitFlagState==0 it routes through the
            // input path first (dOpd = input value: 0x55820 -> 0x55670 ->
            // 0x55830), with iDigitFlagState!=0 it goes directly (no dOpd
            // store).  The other states store dOpd = input and apply the
            // pending operation via execCalc only for states 0/2 (0x558e0 /
            // 0x5598c); every other state just sets the flags.  The old code
            // tested iDigitFlagState first and so took execCalcTwice for
            // states 0/2 with iDigitFlagState!=0 -- a real deviation (e.g.
            // state 2 reached via dealFuncBtnGrp's bNeedClear with digits
            // entered).
            // Source form (2026-12-18): the input is read unless state 1 has
            // digits pending; the pending operation is then applied according
            // to the state re-read after that call (0/2 execCalc, 1
            // execCalcTwice, others nothing).
            double r;
            if ( !( iCalState == 1 && iDigitFlagState != 0 ) )
                dOpd = simpleCalGetInputValue();
            switch ( iCalState ) {
            case 0:
                r = execCalc( (Operation)iOperation );
                dAcc = r;
                display->setText( QString::number( r, 'g', 14 ) );
                break;
            case 1:
                r = execCalcTwice( (Operation)iOperation );
                dAcc = r;
                display->setText( QString::number( r, 'g', 14 ) );
                break;
            case 2:
                r = execCalc( (Operation)iOperation );
                dAcc = r;
                display->setText( QString::number( r, 'g', 14 ) );
                break;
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
    QString file( "/Settings/calcSpeakerBin.conf" );
    if ( !QFile::exists( file ) ) {
        FILE *t = fopen( "/Settings/calcSpeakerBin.conf", "ab" );
        if ( t )
            fclose( t );
    }
    FILE *fp = fopen( "/Settings/calcSpeakerBin.conf", "r+b" );
    if ( fp ) {
        fseek( fp, 0, 0 );
        fwrite( &iSpeakerOn, 4, 1, fp );
        fclose( fp );
    }
}

void NK2SimpleCalImpl::loadCalcSpeakerSet()
{
    QString file( "/Settings/calcSpeakerBin.conf" );
    if ( QFile::exists( file ) ) {
        FILE *fp = fopen( "/Settings/calcSpeakerBin.conf", "rb" );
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

// Digits and operators by key: Return/Enter = equal; digits; Backspace/Delete = DEL.
void NK2SimpleCalImpl::keyPressEvent( QKeyEvent *e )
{
    calcStopMp3();
    switch ( e->key() ) {
    case 0x1004:
    case 0x1005:
        dealStdBtnGrp( 4 );
        break;
    case '0': dealDigitBtnGrp( 0 ); break;
    case '1': dealDigitBtnGrp( 1 ); break;
    case '2': dealDigitBtnGrp( 2 ); break;
    case '3': dealDigitBtnGrp( 3 ); break;
    case '4': dealDigitBtnGrp( 4 ); break;
    case '5': dealDigitBtnGrp( 5 ); break;
    case '6': dealDigitBtnGrp( 6 ); break;
    case '7': dealDigitBtnGrp( 7 ); break;
    case '8': dealDigitBtnGrp( 8 ); break;
    case '9': dealDigitBtnGrp( 9 ); break;
    case '.': dealDigitBtnGrp( 10 ); break;
    case 0x1003:
    case 0x1007:
        dealCommandBtnGrp( 0 );
        break;
    default:
        break;
    }
}

#include "nk2simplecalimpl.moc"
