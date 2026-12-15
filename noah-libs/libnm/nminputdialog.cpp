/*
 * NMInputDialog -- see nminputdialog.h. Approximate in the layout (RE open items).
 */
#include "nminputdialog.h"
#include "nmlineedit.h"

#include <qvalidator.h>
#include <qlabel.h>

NMInputDialog::NMInputDialog( QWidget *parent, const QString &title, const QString &text,
                              const QString &label )
    : NMDialog( parent, "input", 0 )
{
    m_result = 0;   // RE: the vendor passes modal = TRUE through NMDialog.
    m_edit = new NMLineEdit( this, 0 );
    m_edit->setText( text );
    m_edit->setComment( label );
    setTitle( title );
}

NMInputDialog::~NMInputDialog()
{
}

int NMInputDialog::inputDialog( QWidget *parent, const QString &title, QString &text,
                                const QString &leftText, const QString &rightText, bool modal,
                                int maxLength, QValidator *validator, int mode, int )
{
    NMInputDialog dlg( parent, title, text, QString::null );
    dlg.m_leftText = leftText;
    dlg.m_rightText = rightText;
    dlg.setEditMode( mode != 0 );
    dlg.setEditMaxLength( maxLength );
    dlg.setEditValidator( validator );
    if ( dlg.exec() == QDialog::Accepted ) {
        text = dlg.getInputText();
        return 1;
    }
    return 0;
}

void NMInputDialog::setEditMode( bool on )
{
    m_edit->setEchoMode( on ? QLineEdit::Password : QLineEdit::Normal );
}

void NMInputDialog::setEditText( const QString &text )
{
    m_edit->setText( text );
}

QString NMInputDialog::getInputText()
{
    return m_edit->text();
}

void NMInputDialog::setEditValidator( QValidator *validator )
{
    m_edit->setValidator( validator );
}

void NMInputDialog::setEditMaxLength( int length )
{
    m_edit->setMaxLength( length );
}

void NMInputDialog::clickSoftLeft()
{
    accept();
}

void NMInputDialog::clickSoftRight()
{
    reject();
}

#include "nminputdialog.moc"
