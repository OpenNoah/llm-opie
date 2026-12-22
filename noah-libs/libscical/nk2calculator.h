/*
 * NK2Calculator -- the SciCal main window (libscical.so): the scientific page (NK2ScicalImpl)
 * and the simple page (NK2SimpleCalImpl) as its central widget, and the title-bar buttons.
 *
 * Reconstructed from the vendor binary. An NMQMainWindow subclass with a meta-object.
 * Layout (vendor offsets): +0xcc NK2ScicalImpl* (scientific page, 0x878 bytes),
 * +0xd0 NK2SimpleCalImpl* (simple page, 0x640 bytes), +0xd4 QObject* (owned; the vendor
 * deletes it through its virtual destructor; its type is not identified: RE),
 * +0xd8 bool (true in the scientific mode), +0xd9 bool (set when the scientific page is created).
 * Slots: pressQuitWindow(), deleteAP().
 */
#ifndef SCICAL_NK2_CALCULATOR_H
#define SCICAL_NK2_CALCULATOR_H

#include "nmqmainwindow.h"
#include "nk2scicalimpl.h"
#include "nk2simplecalimpl.h"

class QAccel;

class NK2Calculator : public NMQMainWindow
{
    Q_OBJECT
public:
#ifdef NOAH_HOST_RESIZE
    QSize minimumSizeHint() const;
#endif
    NK2Calculator( QWidget *parent, const char *name, WFlags f, bool hasTaskBar );
    ~NK2Calculator();

    // RE 2026-12-15 (fix pass round 2d): the vendor meta-object (0x55e24, 520 B)
    // declares these four as slots, in this order, all Public -- the two page-switch
    // methods were plain (protected) methods here; the vendor has them as slots.
public slots:
    void NK2CalculatorToSimpleCal();
    void NK2CalculatorToSciCal();
    void pressQuitWindow();
    void deleteAP();

protected:
    void keyPressEvent( QKeyEvent * );
    void paintEvent( QPaintEvent * );
    void closeEvent( QCloseEvent * );

public:
    QImage GetButtonImage( WindowDecorationInterface::Button, int ) const;
    void ButtonClicked( WindowDecorationInterface::Button );
    int GetButtonWidth( WindowDecorationInterface::Button );
    int GetButtonIntervalWidth( WindowDecorationInterface::Button );

protected:
    void hideTaskBarProgram();

private:
    NK2ScicalImpl *pSciPage;        // +0xcc
    NK2SimpleCalImpl *pSimplePage;  // +0xd0
    QAccel *pAccel;                 // +0xd4 (the Escape accelerator)
    bool bSciMode;                  // +0xd8
    bool bSciCreated;               // +0xd9
};

#endif
