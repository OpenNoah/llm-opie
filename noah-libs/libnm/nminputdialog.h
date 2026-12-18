/*
 * NMInputDialog -- text input dialog of the NoMobile UI (libnm.so.1).
 *
 * Rewritten 2026-12-18 from the vendor disassembly (every function decoded; see
 * nminputdialog.cpp). An NMDialog (320x240) with a header QLabel (+172) and a plain
 * QMultiLineEdit (+176) below it; sizeof = 180 as in the vendor's operator new. The earlier
 * reconstruction used an NMLineEdit and invented QString members; the vendor has neither.
 */
#ifndef NM_INPUT_DIALOG_H
#define NM_INPUT_DIALOG_H

#include "nmdialog.h"
#include <qstring.h>

class QLabel;
class QMultiLineEdit;
class QValidator;

class NMInputDialog : public NMDialog
{
    Q_OBJECT
public:
    NMInputDialog( QWidget *parent, const QString &title, const QString &leftText,
                   const QString &rightText );
    ~NMInputDialog();

    static int inputDialog( QWidget *parent, const QString &title, QString &text,
                            const QString &leftText, const QString &rightText, bool password,
                            int maxLength, QValidator *validator, int, int );

    void setEditMode( bool );
    void setEditText( const QString & );
    QString getInputText();
    void setEditValidator( QValidator * );
    void setEditMaxLength( int );

public slots:   // vendor moc table: both slots public (access 2)
    void clickSoftLeft();
    void clickSoftRight();

private:
    QLabel *m_title;            // +172 (the header bar)
    QMultiLineEdit *m_edit;     // +176
};

#endif // NM_INPUT_DIALOG_H
