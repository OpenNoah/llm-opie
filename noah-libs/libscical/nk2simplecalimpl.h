/*
 * NK2SimpleCalImpl -- the calculator logic of the simple-calculator page (libscical.so).
 *
 * Reconstructed from the vendor binary (disassembly of each function; the Ghidra output is
 * only used for names and the GOT callees). Object size 0x640 (base NK2SimpleCal 0x144).
 * Layout (vendor offsets):
 *   +0x144 .. +0x514  QButtonGroup grp1..grp5 (by value; spacing 0xf4)
 *   +0x608  double dMem     (memory register, M+ / M- / MC / MR)
 *   +0x610  double dAcc     (left operand of the pending operation)
 *   +0x618  double dOpd     (second operand; written by the sign key)
 *   +0x620  int    iCalState (0 start, 1 operator pressed, 2 result shown; RE for 3)
 *   +0x624  int    iErrState (error code from CalcGetLastError, or -8 / -3 by the checks)
 *   +0x628  int    iDigitFlagState (1 after a digit, 4 after '=')
 *   +0x62c  int    iMp3Stop  (1 when a stop of the sound is requested)
 *   +0x630  int    iMp3Ok    (return value of InitMp3; 1 enables the sound file playback)
 *   +0x634  int    iOperation (pending operator; Operation value)
 *   +0x638  bool   bNeedClear (set by the last digit/operator; cleared by the next key)
 *
 * The signal simplecalInit() is connected to the slot simplecalImplInit() in the ctor.
 * RE: the sound/keys mapping (button ids = QButtonGroup insertion order) is taken from the
 * vendor insert and connect calls; the enum values other than 0 and 19..22 are not named.
 */
#ifndef SCICAL_NK2_SIMPLE_CAL_IMPL_H
#define SCICAL_NK2_SIMPLE_CAL_IMPL_H

#include "nk2simplecal.h"
#include <qbuttongroup.h>
#include <qstring.h>

class QKeyEvent;

class NK2SimpleCalImpl : public NK2SimpleCal
{
    Q_OBJECT
public:
    enum Operation {
        OpInput = 0,        // plain input value (also 23)
        OpPlus = 19,
        OpMinus = 20,
        OpMultiply = 21,
        OpDivide = 22,
        OpInput23 = 23
    };

    NK2SimpleCalImpl( QWidget *parent, const char *name, WFlags f, bool hasTaskBar );
    ~NK2SimpleCalImpl();

    // RE 2026-12-15 (fix pass round 2d): the vendor's meta-object (staticMetaObject
    // 0x585f4, 1048 B) declares these TEN as slots, in this order, all Public:
    // dealDigitBtnGrp/dealmemoryBtnGrp/dealCommandBtnGrp/dealStdBtnGrp/dealFuncBtnGrp/
    // saveCalcSpeakerSet/setSoundEnable/calcStopMp3/simplecalImplInit/keyPressEvent.
    // The deal*/save slots are the targets of the grp1..grp5 and calcSpeakerChange
    // connects below -- WITHOUT them in the meta-object, QObject::connect's slot
    // lookup (qobject.cpp: rmeta->slot(member,TRUE) -> return FALSE when absent)
    // fails at runtime and the simple-calculator buttons do nothing.  The old header
    // had only simplecalImplInit() here; the rest were plain methods.  keyPressEvent
    // is public in the vendor's meta (access array all 2 = Public).
public slots:
    void dealDigitBtnGrp( int );
    void dealmemoryBtnGrp( int );
    void dealCommandBtnGrp( int );
    void dealStdBtnGrp( int );
    void dealFuncBtnGrp( int );
    void saveCalcSpeakerSet();
    void setSoundEnable();
    void calcStopMp3();
    void simplecalImplInit();
    void keyPressEvent( QKeyEvent * );

signals:
    void simplecalInit();

public:
    void initCalcParam();
    void labelOprDisplay( QString );
    int getCalcGetLastError( double );
    double execCalcTwice( Operation );
    void processACKeyOperate();
    void callKuPlayMp3File( QString );
    void playSound( int );
    void playSoundOneByOne( int );
    void playResultSound();
    double simpleCalGetInputValue();
    double execCalcEqu( Operation );
    double execCalc( Operation );
    void initializeValue();
    void displayErrorMessage();
    double processMinusSubProgram();
    void simplecaDigitDelKeyProcess( int );
    void loadCalcSpeakerSet();
    void processACKey();
    void checkMemoryDisplay();

protected:
    QButtonGroup grp1;      // +0x144 digits 0-9 and '.'
    QButtonGroup grp2;      // +0x238 M+ M- MC MR
    QButtonGroup grp3;      // +0x32c DEL AC CE
    QButtonGroup grp4;      // +0x420 + - x / =
    QButtonGroup grp5;      // +0x514 +/- % sqrt 1/x
    double dMem;            // +0x608
    double dAcc;            // +0x610
    double dOpd;            // +0x618
    int iCalState;          // +0x620
    int iErrState;          // +0x624
    int iDigitFlagState;    // +0x628
    int iMp3Stop;           // +0x62c
    int iMp3Ok;             // +0x630
    int iOperation;         // +0x634
    bool bNeedClear;        // +0x638
};

#endif
