/*
 * RCBButton -- push button of the ring confirm box (RingConfirmBox, libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QPushButton with a cut-corner mask (setGeometry)
 * and a bevelled drawButton. Not a QObject in the vendor build (no moc exports).
 */
#ifndef NM_RCB_BUTTON_H
#define NM_RCB_BUTTON_H

#include <qpushbutton.h>

class RCBButton : public QPushButton
{
public:
    RCBButton( QWidget *parent, const char *name );
    ~RCBButton() {}   // RE: inline in the vendor (weak D0/D1 symbols, no out-of-line D2)

    void setGeometry( int x, int y, int w, int h );

protected:
    void drawButton( QPainter *p );
};

#endif // NM_RCB_BUTTON_H
