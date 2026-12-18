/*
 * NMPopupInputDialog -- see nmpopupinputdialog.h.
 *
 * Rewritten 2026-12-18 from the vendor disassembly (libnm.so.1.0.0); each function names its
 * vendor address. Checked with a normalised per-function instruction diff against the
 * vendor; see np1501/notes/12-libnm.md for the per-function status.
 */
#include "nmpopupinputdialog.h"
#include "nmmessagedialog_p.h"
#include "nmlineedit.h"
#include "nmpushbutton.h"

#include <qlabel.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qvalidator.h>
#include <qtopia/resource.h>

// Vendor C2 0x1f108. One button when only the OK text is given, two when both are.
NMPopupInputDialog::NMPopupInputDialog( QWidget *parent, const QString &caption,
                                        const QString &ok, const QString &cancel )
    : NMMessageDialog( parent, TRUE, 0, 0 )
{
    m_edit = 0;
    m_okButton = 0;
    m_cancelButton = 0;
    if ( !ok.isNull() && !cancel.isNull() )
        addInputButton( ok, cancel );
    else if ( !ok.isNull() && cancel.isNull() )
        addInputOneButton( ok );
    setLineEditMode( FALSE );
    setSearchDictionaryText( caption );
}

// Vendor D2 0x19344.
NMPopupInputDialog::~NMPopupInputDialog()
{
    delete m_edit;
    delete m_okButton;
    delete m_cancelButton;
}

// Vendor 0x17be8.
void NMPopupInputDialog::setLineEditValidator( QValidator *v )
{
    if ( m_edit )
        m_edit->setValidator( v );
}

// Vendor 0x18074: the length is ignored. The vendor deletes the line edit's current
// validator instead (and does not clear it), reproduced as is.
void NMPopupInputDialog::setLineEditMaxLength( int )
{
    delete m_edit->validator();
}

// Vendor 0x180d4.
QString NMPopupInputDialog::getInputText()
{
    if ( m_edit )
        return m_edit->text();
    return QString::null;
}

// Vendor 0x18a30: the caption goes on the base class's text label (created here on first
// use: left-aligned, auto-mask, white text on black foreground).
void NMPopupInputDialog::setSearchDictionaryText( const QString &text )
{
    if ( !d->text ) {
        d->text = new QLabel( this, 0, 0 );
        d->text->setAutoMask( TRUE );
        d->text->setAlignment( AlignLeft );
        d->text->setGeometry( 6, 6, width() - 12, 20 );
        QPalette pal( d->text->palette() );
        pal.setColor( QColorGroup::Text, QColor( Qt::white ) );
        pal.setColor( QColorGroup::Foreground, QColor( Qt::black ) );
        d->text->setPalette( pal );
    }
    d->text->setText( text );
}

// Vendor 0x1a30c: the line edit is created on first use (44,34 137x26, Dark and Light
// black). A null text is shown as "". The edit is marked edited and focused.
void NMPopupInputDialog::setLineEditText( const QString &text )
{
    if ( !m_edit ) {
        m_edit = new NMLineEdit( this, 0 );
        m_edit->setGeometry( 44, 34, 137, 26 );
        QPalette pal( m_edit->palette() );
        pal.setColor( QColorGroup::Dark, QColor( 0, 0, 0 ) );
        pal.setColor( QColorGroup::Light, QColor( 0, 0, 0 ) );
        m_edit->setPalette( pal );
    }
    if ( !text.isNull() )
        m_edit->setText( text );
    else
        m_edit->setText( "" );
    m_edit->setEdited( TRUE );
    m_edit->setFocus();
}

// Vendor 0x1a580.
void NMPopupInputDialog::setLineEditMode( bool password )
{
    if ( !m_edit )
        setLineEditText( "" );
    if ( password )
        m_edit->setEchoMode( QLineEdit::Password );
    else
        m_edit->setEchoMode( QLineEdit::Normal );
}

// Vendor 0x1a6b8. Centred horizontally on a 240-pixel-wide screen at y = 100.
void NMPopupInputDialog::adjustForm()
{
    QPixmap bg = Resource::loadPixmap( "public/control/inputdlg_bg.png" );
    setBackgroundPixmap( bg );
    setGeometry( ( 240 - bg.width() ) / 2, 100, bg.width(), bg.height() );
    if ( m_cancelButton ) {
        m_okButton->setGeometry( 17, 82, 87, 30 );
        m_cancelButton->setGeometry( 115, 82, 87, 30 );
    } else {
        m_okButton->setGeometry( width() / 2 - 43, height() - 37, 87, 30 );
    }
}

// Vendor 0x1a894: a single OK button on the selector skin. Unlike addInputButton it neither
// deletes an older button nor calls setButton.
void NMPopupInputDialog::addInputOneButton( const QString &text )
{
    m_okButton = new NMPushButton( this, 0, 0 );
    m_okButton->setText( text );
    QPixmap focus = Resource::loadPixmap( "public/control/inputdlg_selector.png" );
    QPixmap normal = Resource::loadPixmap( "public/control/inputdlg_selector.png" );
    m_okButton->setFocusImage( focus, normal );
    m_okButton->setBackgroundPixmap( normal );
    connect( m_okButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
}

// Vendor 0x1b54c. Both buttons use the 87x30 cut of inputdlg_bg.png at (17,82) for both
// states. The base class's setButton is also called, so its NMMsgButtons are created too
// (never laid out: adjustForm is overridden). The cancel button only gets the pixmaps when
// an OK text is given too.
void NMPopupInputDialog::addInputButton( const QString &ok, const QString &cancel )
{
    QPixmap focus;
    QPixmap normal;
    if ( !ok.isNull() ) {
        if ( m_okButton ) {
            delete m_okButton;
            m_okButton = 0;
        }
        m_okButton = new NMPushButton( this, 0, 0 );
        m_okButton->setText( ok );
        normal.resize( 87, 30 );
        QPixmap bg = Resource::loadPixmap( "public/control/inputdlg_bg.png" );
        bitBlt( &normal, 0, 0, &bg, 17, 82, 87, 30, CopyROP, FALSE );
        focus = normal;
        m_okButton->setFocusImage( focus, normal );
        m_okButton->setBackgroundPixmap( normal );
        connect( m_okButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
        setButton( Button0, ok, 0, 0 );
    }
    if ( !cancel.isNull() ) {
        m_cancelButton = new NMPushButton( this, 0, 0 );
        m_cancelButton->setText( cancel );
        m_cancelButton->setFocusImage( focus, normal );
        m_cancelButton->setBackgroundPixmap( normal );
        connect( m_cancelButton, SIGNAL( clicked() ), this, SLOT( reject() ) );
        setButton( Button1, cancel, 0, 0 );
    }
}

// The static helpers heap-allocate the dialog. The vendor's CHECK_PTR file/line (they are
// part of the warning text) are reproduced with #line.

// Vendor 0x1eb68: one OK button; returns the text whatever button closed the dialog.
QString NMPopupInputDialog::searchDictionary( QWidget *parent, const QString &caption,
                                              const QString &ok, const QString &text,
                                              bool password, int, int )
{
    NMPopupInputDialog *dlg = new NMPopupInputDialog( parent, caption, ok, QString::null );
#line 1524 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 186 "nmpopupinputdialog.cpp"
    dlg->setLineEditText( text );
    dlg->setLineEditMode( password );
    dlg->exec();
    QString r = dlg->getInputText();
    delete dlg;
    return r;
}

// Vendor 0x1ecac. The maximum length is raised to the GBK byte length of text (non-Latin-1
// characters count twice) when that is larger; setLineEditMaxLength itself ignores it (see
// above). text receives the edit's content whatever the result.
int NMPopupInputDialog::inputDialog2( QWidget *parent, const QString &caption, QString &text,
                                      const QString &ok, const QString &cancel, bool password,
                                      int maxLength, QValidator *validator, int, int )
{
    NMPopupInputDialog *dlg = new NMPopupInputDialog( parent, caption, ok, cancel );
#line 1482 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 205 "nmpopupinputdialog.cpp"
    dlg->setLineEditText( text );
    dlg->setLineEditMode( password );
    if ( maxLength != -1 ) {
        int len = text.length();
        for ( uint i = 0; i < text.length(); i++ ) {
            if ( text.at( i ).row() != 0 )
                len++;
        }
        dlg->setLineEditMaxLength( maxLength < len ? len : maxLength );
    }
    if ( validator )
        dlg->setLineEditValidator( validator );
    int r = dlg->exec();
    text = dlg->getInputText();
    delete dlg;
    return r;
}

// Vendor 0x1ef28: the text if accepted (result 1), else a null string.
QString NMPopupInputDialog::inputDialog( QWidget *parent, const QString &caption,
                                         const QString &ok, const QString &cancel,
                                         const QString &text, bool password, int, int )
{
    NMPopupInputDialog *dlg = new NMPopupInputDialog( parent, caption, ok, cancel );
#line 1456 "nmmessagedialog.cpp"
    CHECK_PTR( dlg );
#line 232 "nmpopupinputdialog.cpp"
    dlg->setLineEditText( text );
    dlg->setLineEditMode( password );
    int r = dlg->exec();
    QString s;
    if ( r == 1 )
        s = dlg->getInputText();
    delete dlg;
    return s;
}
