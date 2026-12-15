/*
 * NK2MultiLineEdit -- the multi-line display of the SciCal calculator (libscical.so).
 *
 * Reconstructed from the vendor binary. A QMultiLineEdit subclass with a meta-object: one
 * signal (calculator_equ_process_signal, emitted on Return or Enter) and one private slot
 * (textChangeEvent, connected to the base textChanged signal). It filters keys: digits and
 * the decimal point are checked against the current text, Backspace resets the text to "0"
 * when one character is left, and the other keys are swallowed.
 */
#ifndef SCICAL_NK2_MULTI_LINE_EDIT_H
#define SCICAL_NK2_MULTI_LINE_EDIT_H

#include <qmultilineedit.h>

class NK2MultiLineEdit : public QMultiLineEdit
{
    Q_OBJECT
public:
    NK2MultiLineEdit( QWidget *parent, const char *name );
    ~NK2MultiLineEdit();

protected:
    void focusInEvent( QFocusEvent * );
    void keyPressEvent( QKeyEvent * );
    void mouseReleaseEvent( QMouseEvent * );

private slots:
    void textChangeEvent();

signals:
    void calculator_equ_process_signal();
};

#endif
