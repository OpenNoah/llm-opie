/*
 * NMPopupInputDialog -- input popup of the NoMobile UI (libnm.so.1).
 *
 * Rewritten 2026-12-18 from the vendor disassembly; see nmpopupinputdialog.cpp. An
 * NMMessageDialog (no Q_OBJECT: the vendor has no metaobject for it) on the
 * inputdlg_bg.png skin. It holds a caption label (the base class's text label), a line
 * edit and up to two NMPushButtons. sizeof = 196 (the vendor's operator new in the static
 * helpers). The vendor compiled it into nmmessagedialog.cpp (CHECK_PTR file name).
 */
#ifndef NM_POPUP_INPUT_DIALOG_H
#define NM_POPUP_INPUT_DIALOG_H

#include "nmmessagedialog.h"
#include <qstring.h>

class NMLineEdit;
class NMPushButton;
class QValidator;

class NMPopupInputDialog : public NMMessageDialog
{
public:
    // Vendor argument roles: caption is shown above the edit (setSearchDictionaryText);
    // ok and cancel are the button texts (addInputButton / addInputOneButton).
    NMPopupInputDialog( QWidget *parent, const QString &caption, const QString &ok,
                        const QString &cancel );
    ~NMPopupInputDialog();

    void setLineEditValidator( QValidator * );
    void setLineEditMaxLength( int );
    QString getInputText();
    void setSearchDictionaryText( const QString & );
    void setLineEditText( const QString & );
    void setLineEditMode( bool );
    void addInputOneButton( const QString & );
    void addInputButton( const QString &, const QString & );

    // searchDictionary and inputDialog return the entered text (the vendor returns a QString
    // through the hidden result pointer); inputDialog2 returns exec()'s result.
    static QString searchDictionary( QWidget *parent, const QString &caption,
                                     const QString &ok, const QString &text, bool password,
                                     int, int );
    static int inputDialog2( QWidget *parent, const QString &caption, QString &text,
                             const QString &ok, const QString &cancel, bool password,
                             int maxLength, QValidator *, int, int );
    static QString inputDialog( QWidget *parent, const QString &caption, const QString &ok,
                                const QString &cancel, const QString &text, bool password,
                                int, int );

private:
    void adjustForm();              // overrides NMMessageDialog::adjustForm (vtable +416)

    NMLineEdit *m_edit;             // +184 created by setLineEditText
    NMPushButton *m_okButton;       // +188 accept()
    NMPushButton *m_cancelButton;   // +192 reject()
};

#endif // NM_POPUP_INPUT_DIALOG_H
