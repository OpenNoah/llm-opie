/*
 * MyPushButton -- fixed-size push button of the SciCal keypad (libscical.so).
 *
 * Reconstructed from the vendor binary. A plain QPushButton subclass with no data members
 * and no meta-object (no Q_OBJECT). The constructor sets a fixed 30x23 size.
 * RE: the 30x23 size is read from the constructor (setFixedSize(0x1e, 0x17)).
 */
#ifndef SCICAL_MY_PUSH_BUTTON_H
#define SCICAL_MY_PUSH_BUTTON_H

#include <qpushbutton.h>
#include <qstring.h>

class MyPushButton : public QPushButton
{
public:
    MyPushButton( const QString &text, QWidget *parent, const char *name );
};

#endif
