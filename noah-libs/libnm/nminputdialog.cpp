/*
 * NMInputDialog -- see nminputdialog.h. Rewritten 2026-12-18 from the vendor disassembly;
 * every function is checked with a normalised per-function instruction diff.
 */
#include "nminputdialog.h"

#include <qtopia/resource.h>
#include <qvalidator.h>
#include <qlabel.h>
#include <qmultilineedit.h>
#include <qpalette.h>
#include <qpixmap.h>

// Vendor C2 0x19f88 (900 B). The dialog is named after the title; leftText and rightText are
// not used by the vendor (inputDialog passes its soft-key texts here, and they are dropped).
NMInputDialog::NMInputDialog( QWidget *parent, const QString &title, const QString &,
                              const QString & )
    : NMDialog( parent, title.latin1(), 0 )
{
    QRect r;
    m_edit = 0;
    setGeometry( 0, 0, 320, 240 );

    m_title = new QLabel( this, 0, 0 );
    m_title->setGeometry( 0, 0, 320, 28 );
    QPixmap bg = Resource::loadPixmap( "public/control/header_bg.png" );
    m_title->setBackgroundPixmap( bg );
    QPalette pal( m_title->palette() );
    pal.setColor( QColorGroup::Foreground, QColor( Qt::white ) );
    m_title->setPalette( pal );
    m_title->setAlignment( AlignCenter );
    m_title->setText( title );

    m_edit = new QMultiLineEdit( this, 0 );
    r = bodyRect();
    m_edit->setGeometry( r.x(), r.y() + 28, r.width(), r.height() - 80 );
    m_edit->setWrapPolicy( QMultiLineEdit::Anywhere );
    m_edit->setWordWrap( QMultiLineEdit::WidgetWidth );
    m_edit->setFocus();
}

// Vendor D2 0x17ec8 (164 B).
NMInputDialog::~NMInputDialog()
{
    delete m_edit;
    delete m_title;
}

// Vendor 0x19d88 (512 B). The 6th argument is the password switch (it goes to
// setEditMode); the last two are unused. The text is copied back whatever exec() returns,
// and exec()'s result is returned. The vendor's CHECK_PTR names nmmessagedialog.cpp:1766
// (the function lived in that file); the #line below reproduces its __FILE__/__LINE__.
int NMInputDialog::inputDialog( QWidget *parent, const QString &title, QString &text,
                                const QString &leftText, const QString &rightText,
                                bool password, int maxLength, QValidator *validator, int, int )
{
    NMInputDialog *dlg = new NMInputDialog( parent, title, leftText, rightText );
#line 1766 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 61 "nminputdialog.cpp"
    dlg->setEditText( text );
    dlg->setEditMode( password );
    if ( maxLength != -1 )
        dlg->setEditMaxLength( maxLength );
    if ( validator )
        dlg->setEditValidator( validator );
    int r = dlg->exec();
    text = dlg->getInputText();
    delete dlg;
    return r;
}

// Vendor 0x198d8 (312 B). The vendor creates nothing when the edit is missing: it calls
// setEditText(""), which itself dereferences the edit. The constructor always creates it,
// so that path is unreachable; it is kept literally.
void NMInputDialog::setEditMode( bool on )
{
    if ( !m_edit )
        setEditText( QString( "" ) );
    if ( on )
        m_edit->setEchoMode( QMultiLineEdit::Password );
    else
        m_edit->setEchoMode( QMultiLineEdit::Normal );
}

// Vendor 0x19420 (320 B): a null text becomes "".
void NMInputDialog::setEditText( const QString &text )
{
    if ( text.isNull() )
        m_edit->setText( QString( "" ) );
    else
        m_edit->setText( text );
    m_edit->setEdited( TRUE );
    m_edit->setFocus();
}

// Vendor 0x17cc0 (128 B).
QString NMInputDialog::getInputText()
{
    if ( m_edit )
        return m_edit->text();
    return QString::null;
}

// Vendor 0x17c48 (48 B).
void NMInputDialog::setEditValidator( QValidator *validator )
{
    if ( m_edit )
        m_edit->setValidator( validator );
}

// Vendor 0x17d40 (44 B).
void NMInputDialog::setEditMaxLength( int length )
{
    if ( m_edit )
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
