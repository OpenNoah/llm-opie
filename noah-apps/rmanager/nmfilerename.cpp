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
    : NMQDialog( parent, name, modal, f )
{
    setName( "FileRename" );
    setWFlags( getWFlags() | WStyle_ContextHelp );
    // RE: the vendor also sets a flag byte at +0x30 of the dialog base here (not recovered).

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

    QString bg = QPEApplication::qpeDir();
    bg += QString::fromLatin1( "pics/np1000/systemsettings/rename_bg.png", -1 );
    setBackgroundPixmap( QPixmap( bg, 0, QPixmap::Auto ) );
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
    e->accept();    // RE: the vendor makes a virtual call on the event here (accept assumed)
    emit lostFocus();
    QDialog::closeEvent( e );
}

void NMFileRename::paintEvent( QPaintEvent * e )
{
    QWidget::paintEvent( e );
    QPainter p( this );
    p.drawText( 18, 26, tr( "Input:" ), -1 );
}

#include "nmfilerename.moc"
