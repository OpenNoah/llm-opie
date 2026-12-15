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

class NK2Calculator : public NMQMainWindow
{
    Q_OBJECT
public:
    NK2Calculator( QWidget *parent, const char *name, WFlags f, bool hasTaskBar );
    ~NK2Calculator();

public slots:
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
    void NK2CalculatorToSciCal();
    void NK2CalculatorToSimpleCal();

private:
    NK2ScicalImpl *pSciPage;        // +0xcc
    NK2SimpleCalImpl *pSimplePage;  // +0xd0
    QObject *pAux;                  // +0xd4 (RE)
    bool bSciMode;                  // +0xd8
    bool bSciCreated;               // +0xd9
};

#endif
