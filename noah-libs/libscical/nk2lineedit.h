/*
 * NK2LineEdit -- single-line entry field of the SciCal calculator (libscical.so).
 *
 * Reconstructed from the vendor binary. A QLineEdit subclass with a meta-object and one
 * signal (signalLineEditkeyPressEvent, carrying the key event). The vendor keeps a global
 * flag (mouseInputFlag) that switches the key filter on.
 * RE: keyPressEvent is PARTIAL (see nk2lineedit.cpp).
 */
#ifndef SCICAL_NK2_LINE_EDIT_H
#define SCICAL_NK2_LINE_EDIT_H

#include <qlineedit.h>
#include <qstring.h>

class NK2LineEdit : public QLineEdit
{
    Q_OBJECT
public:
    NK2LineEdit( QWidget *parent, const char *name );
    NK2LineEdit( const QString &text, QWidget *parent, const char *name );
    ~NK2LineEdit();

protected:
    void keyPressEvent( QKeyEvent * );

signals:
    void signalLineEditkeyPressEvent( QKeyEvent * );
};

#endif
