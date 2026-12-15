/*
 * NMInputDialog -- text input dialog of the NoMobile UI (libnm.so.1).
 *
 * Reconstructed from the vendor binary (export list, moc, constructor layout). An NMDialog
 * with a line edit (NMLineEdit) and two soft-key slots (clickSoftLeft, clickSoftRight).
 *
 * RE open item: the vendor's constructor bodies (900 bytes each) and inputDialog's
 * parameter meanings are only partly recovered; the behaviour below follows the exported
 * names and the field accesses, and is approximate in the layout details.
 */
#ifndef NM_INPUT_DIALOG_H
#define NM_INPUT_DIALOG_H

#include "nmdialog.h"
#include <qstring.h>

class NMLineEdit;
class QValidator;

class NMInputDialog : public NMDialog
{
    Q_OBJECT
public:
    NMInputDialog( QWidget *parent, const QString &title, const QString &text,
                   const QString &label );
    ~NMInputDialog();

    static int inputDialog( QWidget *parent, const QString &title, QString &text,
                            const QString &leftText, const QString &rightText, bool modal,
                            int maxLength, QValidator *validator, int mode, int );

    void setEditMode( bool );
    void setEditText( const QString & );
    QString getInputText();
    void setEditValidator( QValidator * );
    void setEditMaxLength( int );

private slots:
    void clickSoftLeft();
    void clickSoftRight();

private:
    NMLineEdit *m_edit;
    QString m_leftText;
    QString m_rightText;
    int m_result;
};

#endif // NM_INPUT_DIALOG_H
