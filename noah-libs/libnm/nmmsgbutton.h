/*
 * NMMsgButton -- push button used by the NoMobile message dialog (libnm.so.1).
 *
 * Reconstructed from the vendor binary. No state of its own: the text (QButton::btext),
 * the down bit (QButton bits) and the rect (QWidget::crect) are all inherited. The class
 * is not a QObject in the vendor build (no moc exports).
 */
#ifndef NM_MSG_BUTTON_H
#define NM_MSG_BUTTON_H

#include <qpushbutton.h>

class NMMsgButton : public QPushButton
{
public:
    NMMsgButton( QWidget *parent, const char *name );
    ~NMMsgButton() {}   // RE: inline in the vendor (weak D0/D1 symbols, no out-of-line D2)

    void init();

protected:
    void drawButton( QPainter *p );
};

#endif // NM_MSG_BUTTON_H
