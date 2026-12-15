/*
 * NMDirectoryCreate -- see nmdirectorycreate.h. Bodies follow the vendor disassembly.
 * Fixed geometry (for the window-size pass): line edit setGeometry(18,32,218,24),
 * OK button setGeometry(240,30,60,28), prompt "Input:" painted at (18,26).
 * RE: the vendor's closeEvent makes a virtual call on the event (accept assumed); the
 * procOK "not existing" branch calls a virtual at vtable slot 101 (accept assumed).
 */
#include "nmdirectorycreate.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpixmap.h>
#include <qfile.h>
#include <qtextcodec.h>
#include <qmessagebox.h>

NMDirectoryCreate::NMDirectoryCreate( QWidget * parent, const char * name, bool modal, WFlags f )
    : NMQDialog( parent, name, modal, f )
{
    setName( "DirectoryCreate" );
    setWFlags( getWFlags() | WStyle_ContextHelp );
    // RE: the vendor also sets a flag byte at +0x30 of the dialog base here (not recovered).

    setCaption( tr( "NewFolder" ) );

    m_pLineEdit = new QLineEdit( this, 0 );
    m_pLineEdit->setMaxLength( 30 );
    m_pLineEdit->setFrame( FALSE );
    m_pLineEdit->setGeometry( 18, 32, 218, 24 );
    connect( m_pLineEdit, SIGNAL( returnPressed() ), this, SLOT( procOK() ) );

    m_pOkButton = new QPushButton( this, 0 );
    m_pOkButton->setText( tr( "OK" ) );
    m_pOkButton->setGeometry( 240, 30, 60, 28 );
    connect( m_pOkButton, SIGNAL( clicked() ), this, SLOT( procOK() ) );

    QString bg = QPEApplication::qpeDir();
    bg += QString::fromLatin1( "pics/np1000/systemsettings/create_bg.png", -1 );
    setBackgroundPixmap( QPixmap( bg, 0, QPixmap::Auto ) );
}

NMDirectoryCreate::~NMDirectoryCreate()
{
}

void NMDirectoryCreate::setText( const QString & text )
{
    m_pLineEdit->setText( text );
}

void NMDirectoryCreate::setCurrentDir( QString dir )
{
    m_currentDir = dir;
}

QString NMDirectoryCreate::text() const
{
    return m_pLineEdit->text();
}

void NMDirectoryCreate::closeEvent( QCloseEvent * e )
{
    Global::hideInputMethod();
    reject();       // vendor: virtual call through vtable slot 102 (QDialog::reject)
    emit lostFocus();
    QDialog::closeEvent( e );
}

void NMDirectoryCreate::paintEvent( QPaintEvent * e )
{
    QWidget::paintEvent( e );
    QPainter p( this );
    p.drawText( 18, 26, tr( "Input:" ), -1 );
}

void NMDirectoryCreate::procOK()
{
    QTextCodec * gbk = QTextCodec::codecForName( "GBK", 0 );

    // Vendor 0x4299d0: the empty test is text().isNull() || text().isEmpty() --
    // the unicode pointer is checked first (0x429a28), then the length from a
    // second text() call (0x429a54).
    if ( text().isNull() || text().isEmpty() ) {
        QString caption = gbk->toUnicode( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" );      // 信息提示
        QString msg = gbk->toUnicode( "\xc7\xeb\xca\xe4\xc8\xeb\xce\xc4\xbc\xfe\xbc\xd0\xc3\xfb\xb3\xc6!" ); // 请输入文件夹名称!
        QString ok = gbk->toUnicode( "\xc8\xb7\xb6\xa8" );                           // 确定
        QMessageBox::warning( this, caption, msg, ok, QString(), QString(), 0, -1 );
        return;
    }

    QString path = m_currentDir;
    path += QString::fromLatin1( "/", -1 );
    path += text();
    if ( QFile::exists( path ) == 0 ) {
        accept();       // vendor: virtual vtable slot 101 = QDialog::accept (0x429fcc)
        emit lostFocus();
        return;
    }

    QString caption = gbk->toUnicode( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" );      // 信息提示
    QString msg = gbk->toUnicode( "\xce\xc4\xbc\xfe(\xbc\xd0)\xc3\xfb\xd2\xd1\xb4\xe6\xd4\xda\xa3\xac\xc7\xeb\xd6\xd8\xd0\xc2\xca\xe4\xc8\xeb!" ); // 文件(夹)名已存在，请重新输入! (vendor 0x44493c -- no 称; the old comment said 名称)
    QString ok = gbk->toUnicode( "\xc8\xb7\xb6\xa8" );                               // 确定
    QMessageBox::warning( this, caption, msg, ok, QString(), QString(), 0, -1 );
}

#include "nmdirectorycreate.moc"
