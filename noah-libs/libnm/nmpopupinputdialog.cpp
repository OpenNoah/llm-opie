/*
 * NMPopupInputDialog -- see nmpopupinputdialog.h. Approximate bodies (RE open items).
 */
#include "nmpopupinputdialog.h"
#include "nmlineedit.h"

#include <qvalidator.h>

NMPopupInputDialog::NMPopupInputDialog( QWidget *parent, const QString &title,
                                        const QString &text, const QString &label )
    : NMMessageDialog( parent, TRUE, 0, 0 )
{
    m_edit = new NMLineEdit( this, 0 );
    m_edit->setText( text );
    m_edit->setComment( label );
    setText( title );
    adjustForm();
}

NMPopupInputDialog::~NMPopupInputDialog()
{
}

void NMPopupInputDialog::setLineEditValidator( QValidator *validator )
{
    m_edit->setValidator( validator );
}

void NMPopupInputDialog::setLineEditMaxLength( int length )
{
    m_edit->setMaxLength( length );
}

QString NMPopupInputDialog::getInputText()
{
    return m_edit->text();
}

void NMPopupInputDialog::setSearchDictionaryText( const QString &text )
{
    m_dictionaryText = text;
}

void NMPopupInputDialog::setLineEditText( const QString &text )
{
    m_edit->setText( text );
}

void NMPopupInputDialog::setLineEditMode( bool on )
{
    m_edit->setEchoMode( on ? QLineEdit::Password : QLineEdit::Normal );
}

void NMPopupInputDialog::addInputOneButton( const QString &text )
{
    addButtons( text, QString::null );
}

void NMPopupInputDialog::addInputButton( const QString &b0, const QString &b1 )
{
    addButtons( b0, b1 );
}

void NMPopupInputDialog::adjustForm()
{
    // RE open item: the vendor lays out the line edit and the buttons (476 bytes).
    m_edit->setGeometry( 0, 0, width(), 0x20 );
}

int NMPopupInputDialog::searchDictionary( QWidget *parent, const QString &title,
                                          const QString &text, const QString &label,
                                          bool, int, int )
{
    NMPopupInputDialog dlg( parent, title, text, label );
    dlg.exec();
    return dlg.getInputText().length() != 0 ? 1 : 0;
}

int NMPopupInputDialog::inputDialog2( QWidget *parent, const QString &title, QString &text,
                                      const QString &label, const QString &button, bool,
                                      int, QValidator *validator, int maxLength, int )
{
    NMPopupInputDialog dlg( parent, title, text, label );
    dlg.setLineEditValidator( validator );
    dlg.setLineEditMaxLength( maxLength );
    dlg.addInputOneButton( button );
    if ( dlg.exec() == QDialog::Accepted ) {
        text = dlg.getInputText();
        return 1;
    }
    return 0;
}

int NMPopupInputDialog::inputDialog( QWidget *parent, const QString &title,
                                     const QString &text, const QString &label,
                                     const QString &button, bool, int, int )
{
    NMPopupInputDialog dlg( parent, title, text, label );
    dlg.addInputOneButton( button );
    return dlg.exec() == QDialog::Accepted ? 1 : 0;
}

