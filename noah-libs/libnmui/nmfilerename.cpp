/*
 * nmfilerename.cpp -- NMFileRename of libnmui.so.1 (NP1501): the rename dialog that
 * NMFileView::rename() opens (a line edit and an OK button over a background image).
 *
 * Reconstructed from the vendor library (disassembly + Ghidra decompile); text(),
 * selectAll() and paintEvent() are the bodies of rmanager's own copy of this dialog
 * (notes 15), which compile to the same code. Unlike rmanager's copy, the library's
 * dialog checks the extension in clickedOk() before accepting.
 *
 * Fixed geometry: line edit (18,32,218,24), OK button (240,30,60,28), the "Input:" text
 * at (18,26); background pics/np1000/systemsettings/rename_bg.png.
 */

#include "nmfilerename.h"
#include "gbkstring.h"

#include <qpe/qpeapplication.h>
#include <qmessagebox.h>
#include <qpixmap.h>

NMFileRename::NMFileRename( QWidget * parent, const char * name, bool modal, WFlags f )
	: NMQDialog( parent, name, modal, f, TRUE ),
	  m_pLineEdit( 0 ), okButton( 0 )
{
	setName( "FileRename" );
	// libqte's np1500 QWidget byte at +0x30 (the title-bar Close acts as "back to the
	// previous window").
	qt_vendor_reserved = TRUE;
	setCaption( tr( "Rename" ) );

	m_pLineEdit = new QLineEdit( this, 0 );
	m_pLineEdit->setMaxLength( 30 );
	m_pLineEdit->setFrame( FALSE );
	m_pLineEdit->setGeometry( 18, 32, 218, 24 );
	connect( m_pLineEdit, SIGNAL( returnPressed() ), this, SLOT( clickedOk() ) );

	okButton = new QPushButton( this, 0 );
	okButton->setText( tr( "OK" ) );
	okButton->setGeometry( 240, 30, 60, 28 );
	connect( okButton, SIGNAL( clicked() ), this, SLOT( clickedOk() ) );

	setBackgroundPixmap( QPixmap( QPEApplication::qpeDir()
		+ "pics/np1000/systemsettings/rename_bg.png" ) );
}

void NMFileRename::paintEvent( QPaintEvent * e )
{
	QWidget::paintEvent( e );
	QPainter p( this );
	p.drawText( 18, 26, tr( "Input:" ), -1 );
}

NMFileRename::~NMFileRename()
{
	delete m_pLineEdit;
	m_pLineEdit = 0;
	delete okButton;
	okButton = 0;
}

void NMFileRename::clickedOk()
{
	// Changing an existing extension asks first (提示信息 / 如果改变文件扩展名,\n可能导致
	// 文件不可用,\n确实要更改吗? / 是 / 否); 否 keeps the dialog open. The extension is
	// everything from the last '.' (a name without '.' gives the empty string), and only
	// an old name that has one is checked.
	QString s = m_oldText;
	QString oldExt = s.remove( 0, s.findRev( '.' ) );
	s = m_pLineEdit->text();
	QString newExt = s.remove( 0, s.findRev( '.' ) );
	if ( oldExt.startsWith( "." ) && oldExt != newExt ) {
		if ( QMessageBox::warning( this, gbkString( "提示信息" ),
					gbkString( "如果改变文件扩展名,\n可能导致文件不可用,\n确实要更改吗?" ),
					gbkString( "是" ), gbkString( "否" ) ) != 0 )
			return;
	}
	accept();
	emit lostFocus();
}

void NMFileRename::closeEvent( QCloseEvent * e )
{
	reject();
	emit lostFocus();
	QDialog::closeEvent( e );
}

void NMFileRename::selectAll()
{
	m_pLineEdit->selectAll();
}

void NMFileRename::setText( const QString & text )
{
	m_oldText = text;
	m_pLineEdit->setText( text );
}

QString NMFileRename::text() const
{
	return m_pLineEdit->text();
}
