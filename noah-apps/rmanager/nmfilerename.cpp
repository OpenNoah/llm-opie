/*
 * NMFileRename -- see nmfilerename.h. Bodies follow the vendor disassembly; the callee
 * sequence was checked with cmp-callseq.py. Fixed geometry (not to be changed by the
 * window-size pass): line edit setGeometry(18,32,218,24), OK button setGeometry(240,30,60,28),
 * paint text at (18,26). The vendor background is pics/np1000/systemsettings/rename_bg.png.
 */
#include "nmfilerename.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpixmap.h>

NMFileRename::NMFileRename( QWidget * parent, const char * name, bool modal, WFlags f )
    : NMQDialog( parent, name, modal, f, TRUE )     // vendor: hasTaskBar = TRUE
{
    setName( "FileRename" );
    setWFlags( getWFlags() | WStyle_ContextHelp );
    // vendor: the byte at +0x30 is libqte's np1500 QWidget::qt_vendor_reserved
    // (the title-bar Close acts as "back to the previous window").
    qt_vendor_reserved = TRUE;

    setCaption( tr( "Rename" ) );

    m_pLineEdit = new QLineEdit( this, 0 );
    m_pLineEdit->setMaxLength( 30 );
    m_pLineEdit->setFrame( FALSE );
    m_pLineEdit->setGeometry( 18, 32, 218, 24 );
    connect( m_pLineEdit, SIGNAL( returnPressed() ), this, SLOT( accept() ) );
    connect( m_pLineEdit, SIGNAL( returnPressed() ), this, SIGNAL( lostFocus() ) );

    m_pOkButton = new QPushButton( this, 0 );
    m_pOkButton->setText( tr( "OK" ) );
    m_pOkButton->setGeometry( 240, 30, 60, 28 );
    connect( m_pOkButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
    connect( m_pOkButton, SIGNAL( clicked() ), this, SIGNAL( lostFocus() ) );

    setBackgroundPixmap( QPixmap( QPEApplication::qpeDir()
                                  + "pics/np1000/systemsettings/rename_bg.png" ) );
}

NMFileRename::~NMFileRename()
{
}

void NMFileRename::setText( const QString & text )
{
    m_pLineEdit->setText( text );
}

void NMFileRename::selectAll()
{
    m_pLineEdit->selectAll();
}

QString NMFileRename::text() const
{
    return m_pLineEdit->text();
}

void NMFileRename::closeEvent( QCloseEvent * e )
{
    Global::hideInputMethod();
    reject();       // vendor: virtual call through vtable slot 102 (QDialog::reject)
    emit lostFocus();
    QDialog::closeEvent( e );
}

void NMFileRename::paintEvent( QPaintEvent * e )
{
    QWidget::paintEvent( e );
    QPainter p( this );
#ifdef NOAH_HOST_RESIZE
    p.drawText( m_pLineEdit->x(), m_pLineEdit->y() - 6, tr( "Input:" ), -1 );   // above the field
#else
    p.drawText( 18, 26, tr( "Input:" ), -1 );
#endif
}

#include "nmfilerename.moc"
