/*
 * NK2ScicalImpl -- the key logic of the scientific-calculator page (libscical.so).
 *
 * Reconstructed from the vendor disassembly (object size 0x878, base NK2Scical 0x1a0).
 * Layout (vendor offsets):
 *   +0x1a0 .. +0x758  QButtonGroup grp0..grp6 (by value; spacing 0xf4), the key groups
 *   +0x85c            std::list<Operation> opList (sentinel only; the vendor never adds nodes here)
 *   +0x870            int  iKeyCode  (the key code last sent to scical_key_process_program)
 *   +0x874            QMessageBox *pErrBox (the error dialog; the timer posts to it)
 * The key tables (the ids of each group) are the vendor .data values (see nk2scicalimpl.cpp).
 * Signals: scicalInit() (emitted by the ctor, connected to scicalImplInit()).
 * RE: the slot/signal access (public here) is not recovered from the moc table.
 */
#ifndef SCICAL_NK2_SCICAL_IMPL_H
#define SCICAL_NK2_SCICAL_IMPL_H

#include "nk2scical.h"
#include <qbuttongroup.h>
#include <qstring.h>
#include <qevent.h>
#include <qmessagebox.h>
#include <list>

class NK2ScicalImpl : public NK2Scical
{
    Q_OBJECT
public:
    struct Operation {
        int type;
        int value;
    };

    NK2ScicalImpl( QWidget *parent, const char *name, WFlags f, bool hasTaskBar );
    /* No user destructor: the vendor's is compiler-generated (D0/D1 WEAK, no
     * separate D2). The implicit one destroys grp6..grp0, opList and the base, as
     * the vendor's does (audit 2026-12-15). */

    // RE 2026-12-15 (fix pass round 2d): vendor meta-object slot order (0x56a94,
    // 1048 B) -- deal* first, then scical_display_pCalDspBuf/calculator_equ_process_program.
public slots:
    void scicalImplInit();
    void dealDigitBtnGrp( int );
    void dealmemoryBtnGrp( int );
    void dealCommandBtnGrp( int );
    void dealStdBtnGrp( int );
    void dealOneFuncBtnGrp( int );
    void dealTwoFuncBtnGrp( int );
    void dealConvBtnGrp( int );
    void scical_display_pCalDspBuf();
    void calculator_equ_process_program();

signals:
    void scicalInit();

protected:
    void timerEvent( QTimerEvent * );
    void keyPressEvent( QKeyEvent * );

public:
    double execOptCalc();   // vendor: returns 0.0 (in $f0)
    void processACKey();
    void callScical_key_process_program( int );
    void displayErrorMessage();
    void deleteOperation();
    int cntBufpCalDspBufLength( char * );
    bool checkpCalDspBufHasDecimal( char * );
    bool checkpCalDspBufHasLastDigit( char * );

private:
    void display_m_pLineedit();
    void popErrorInformation();

protected:
    // Seven members, not an array: the vendor constructs and destroys each
    // one with a direct call (an array is destroyed in a loop).
    QButtonGroup grp0;          // +0x1a0
    QButtonGroup grp1;          // +0x294
    QButtonGroup grp2;          // +0x388
    QButtonGroup grp3;          // +0x47c
    QButtonGroup grp4;          // +0x570
    QButtonGroup grp5;          // +0x664
    QButtonGroup grp6;          // +0x758
    char pad_84c[0x10];         // +0x84c (no use in the vendor functions)
    std::list<Operation> opList;// +0x85c
    char pad_864[0x0c];         // +0x864
    int iKeyCode;               // +0x870
    QMessageBox *pErrBox;       // +0x874
};

#endif
