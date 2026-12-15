/*
 * NMPopupInputDialog -- input popup of the NoMobile UI (libnm.so.1).
 *
 * Reconstructed from the export list; derives from NMMessageDialog (its constructor calls
 * the NMMessageDialog constructor with modal = TRUE). It holds a line edit, a search
 * dictionary text, and the input buttons added with addInputButton.
 *
 * RE open items: the bodies are approximate (the vendor's button layout and the dictionary
 * search are not reconstructed); the static helpers keep the vendor's signatures.
 */
#ifndef NM_POPUP_INPUT_DIALOG_H
#define NM_POPUP_INPUT_DIALOG_H

#include "nmmessagedialog.h"
#include <qstring.h>

class NMLineEdit;
class QValidator;

class NMPopupInputDialog : public NMMessageDialog
{
public:
    NMPopupInputDialog( QWidget *parent, const QString &title, const QString &text,
                        const QString &label );
    ~NMPopupInputDialog();

    void setLineEditValidator( QValidator * );
    void setLineEditMaxLength( int );
    QString getInputText();
    void setSearchDictionaryText( const QString & );
    void setLineEditText( const QString & );
    void setLineEditMode( bool );
    void addInputOneButton( const QString & );
    void addInputButton( const QString &, const QString & );

    static int searchDictionary( QWidget *parent, const QString &title, const QString &text,
                                 const QString &label, bool, int, int );
    static int inputDialog2( QWidget *parent, const QString &title, QString &text,
                             const QString &label, const QString &button, bool, int,
                             QValidator *, int, int );
    static int inputDialog( QWidget *parent, const QString &title, const QString &text,
                            const QString &label, const QString &button, bool, int, int );

private:
    void adjustForm();

    NMLineEdit *m_edit;
    QString m_dictionaryText;
};

#endif // NM_POPUP_INPUT_DIALOG_H
