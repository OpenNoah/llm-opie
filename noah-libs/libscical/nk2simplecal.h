/*
 * NK2SimpleCal -- the simple-calculator page of SciCal (libscical.so).
 *
 * Reconstructed from the vendor binary. An NMQWidget (QWidget + NMTitleButtonsInterface)
 * subclass with a meta-object. Layout (vendor offsets): +0xc8 int (speaker flag),
 * +0xcc / +0xd0 QLabel* (mode labels), +0xd4 NK2LineEdit* (display), +0xd8..+0x140
 * NMTagButton* btn[27] in the order of the table in nk2simplecal.cpp.
 * Signals: singalCreatePushButton(), calcSpeakerChange(int), CalToScicalSignal(),
 * signalLineEditkeyPressEvent(QKeyEvent*). Slots: createAllPushButton(), speakerBtnProcess().
 * RE: slot access (public here) is not recovered; the vendor moc table gives only names.
 */
#ifndef SCICAL_NK2_SIMPLE_CAL_H
#define SCICAL_NK2_SIMPLE_CAL_H

#include "nmqwidget.h"
#include <qlabel.h>
#include <qkeycode.h>
#include "nk2lineedit.h"
#include "nmtagbutton.h"

class NK2Calculator;

class NK2SimpleCal : public NMQWidget
{
    Q_OBJECT
    friend class NK2Calculator;   // reads the speaker flag (the vendor reads +0xc8 directly)
public:
    NK2SimpleCal( QWidget *parent, const char *name, WFlags f, bool hasTaskBar );
    ~NK2SimpleCal();

public slots:
    void createAllPushButton();
    void speakerBtnProcess();

signals:
    void singalCreatePushButton();
    void calcSpeakerChange( int );
    void CalToScicalSignal();
    void signalLineEditkeyPressEvent( QKeyEvent * );

protected:
    int iSpeakerOn;             // +0xc8
    QLabel *lblMode1;           // +0xcc, text "M"
    QLabel *lblMode2;           // +0xd0, text " "
    NK2LineEdit *display;       // +0xd4
    NMTagButton *btn[27];       // +0xd8 .. +0x140, table order (see nk2simplecal.cpp)
};

#endif
