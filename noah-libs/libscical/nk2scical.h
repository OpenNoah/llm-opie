/*
 * NK2Scical -- the scientific-calculator page of SciCal (libscical.so).
 *
 * Reconstructed from the vendor binary (the disassembly and the GOT callee names; the
 * button table and the picture tables are the vendor values, see nk2scical.cpp).
 * An NMQWidget subclass with a meta-object. Layout (vendor offsets):
 *   +0xc8 .. +0x174  NMTagButton* btn[44] (scientific keys, table order)
 *   +0x178 int  iMode           (0 decimal, 1 hex, 2 binary, 3 octal)
 *   +0x180 NK2MultiLineEdit* display
 *   +0x184 QLabel* lblDec ("dec" icon), +0x188 lblDeg (angle icon), +0x18c lbl2nd,
 *   +0x190 lblHyp (hidden at start), +0x194 lblMem (hidden at start)
 *   +0x198 int  iJinziItemNo    (checked item of the number-base menu)
 *   +0x19c int  iDegreeItemNo   (checked item of the angle menu)
 * Signals: singalCreatePushButton(), CalToSimpleCalSignal(), ScicalImpl_scical_display_pCalDspBuf().
 * Slots: createAllPushButton(), the mode slots (decimalScical ... gradScical), and the two
 * menu slots (setMenuJinziItemChecked, setMenuJiaoDuItemChecked).
 * RE: the slot/signal access (public here) is not recovered from the moc table.
 */
#ifndef SCICAL_NK2_SCICAL_H
#define SCICAL_NK2_SCICAL_H

#include "nmqwidget.h"
#include <qlabel.h>
#include <qstring.h>
#include "nk2simplecal.h"
#include "nk2multilineedit.h"

// C-level helpers of libscical (declared with C linkage in the vendor).
void scical_key_process_program( int );   /* C++ linkage in the vendor (_Z26...) */

extern "C" {
    void scical_WM_NOTIFY_PARM_ID_MENU_NUM( int );
    void scical_wm_create_init( void );
    void scical_set_TrigMode( void );
    void wm_delete_process( void );   /* audit 2026-12-15 F3: called by ~NK2Scical */
}

class NK2Scical : public NMQWidget
{
    Q_OBJECT
public:
    NK2Scical( QWidget *parent, const char *name, WFlags f, bool hasTaskBar );
    ~NK2Scical();

    // RE 2026-12-15 (fix pass round 2d): vendor meta-object (0x56314, 1320 B) declares
    // the twelve slots in THIS order (all Public) and the three signals as
    // CalToSimpleCalSignal / ScicalImpl_scical_display_pCalDspBuf / singalCreatePushButton.
    // jinzhiPopupMenu/anglePopupMenu were plain methods here; the vendor has them as
    // slots (they are the menu-popup entry points).
public slots:
    void createAllPushButton();
    void jinzhiPopupMenu();
    void anglePopupMenu();
    void binaryScical();
    void octavoScical();
    void decimalScical();
    void hexScical();
    void degreeScical();
    void radianScical();
    void gradScical();
    void setMenuJinziItemChecked( int );
    void setMenuJiaoDuItemChecked( int );

signals:
    void CalToSimpleCalSignal();
    void ScicalImpl_scical_display_pCalDspBuf();
    void singalCreatePushButton();

public:
    void hexOctEnableBtn();
    void octBinEnableBtn();
    void hexOctDisableBtn();
    void octBinDisableBtn();
    void decHexEnableBtn();
    void decHexDisableBtn();
    void displayJinziIcon();
    void displayDegreeIcon();
    void setjinzhiPopMenuItemno();
    void setDegreePopMenuItemno();
    void setDecButtonPicDisplay();
    void setHexButtonPicDisplay();
    void setOctButtonPicDisplay();
    void setBinButtonPicDisplay();

protected:
    NMTagButton *btn[44];           // +0xc8
    int iMode;                      // +0x178
    int pad_17c;                    // +0x17c (not used by the vendor functions)
    NK2MultiLineEdit *display;      // +0x180
    QLabel *lblDec;                 // +0x184
    QLabel *lblDeg;                 // +0x188
    QLabel *lbl2nd;                 // +0x18c
    QLabel *lblHyp;                 // +0x190
    QLabel *lblMem;                 // +0x194
    int iJinziItemNo;               // +0x198
    int iDegreeItemNo;              // +0x19c
#ifdef NOAH_HOST_RESIZE
    void resizeEvent( QResizeEvent * );
    class NoahStretch *noahStretch;     // host builds: noahresize.h
#endif
};

#endif
