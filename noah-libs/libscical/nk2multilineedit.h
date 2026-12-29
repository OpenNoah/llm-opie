/*
 * nk2multilineedit.h -- the text fields of the calculator: one header with three classes, as the
 * vendor's moc unit shows.
 */
#ifndef SCICAL_NK2_MULTI_LINE_EDIT_H
#define SCICAL_NK2_MULTI_LINE_EDIT_H

#include <qlineedit.h>
#include <qmultilineedit.h>
#include <qstring.h>
#include <qtextview.h>

/*
 * NK2LineEdit -- single-line entry field of the SciCal calculator (libscical.so).
 *
 * Reconstructed from the vendor binary. A QLineEdit subclass with a meta-object and one
 * signal (signalLineEditkeyPressEvent, carrying the key event). The vendor keeps a global
 * flag (mouseInputFlag) that switches the key filter on.
 * RE: keyPressEvent is PARTIAL (see nk2multilineedit.cpp).
 */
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

/*
 * NK2MultiLineEdit -- the multi-line display of the SciCal calculator (libscical.so).
 *
 * Reconstructed from the vendor binary. A QMultiLineEdit subclass with a meta-object: one
 * signal (calculator_equ_process_signal, emitted on Return or Enter) and one private slot
 * (textChangeEvent, connected to the base textChanged signal). It filters keys: digits and
 * the decimal point are checked against the current text, Backspace resets the text to "0"
 * when one character is left, and the other keys are swallowed.
 */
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

/*
 * NMQTextView -- QTextView with the NoMobile meta-object (libscical.so).
 *
 * Reconstructed from the vendor binary. A bare QTextView subclass: no data members and no
 * method overrides beyond the destructor and the meta-object functions.
 */
class NMQTextView : public QTextView
{
    Q_OBJECT
public:
    NMQTextView( QWidget *parent, const char *name );
    ~NMQTextView();
};

#endif
