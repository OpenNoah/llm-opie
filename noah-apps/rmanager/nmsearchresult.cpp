/*
 * NMSearchResult -- see nmsearchresult.h. Bodies follow the vendor disassembly and decompile.
 *
 * Fixed sizes and positions (window-size pass: do not change here):
 *   title label setFixedWidth(290); tip label centred in 320x200 (x=(320-w)/2, y=(200-h)/2),
 *   alignment 0x24; the "Filebrowser" config keys (View/Menu groups) set the view options.
 * RE:
 *   - updateStateLabel posts a paint event to the top-level widget in the vendor (topData
 *     field); reproduced as update().
 *   - the vendor's hide/state handling of the title-bar overlay flag byte at +0x30 is not
 *     recovered.
 */
#include "nmsearchresult.h"
#include "gbkstring.h"
#include "nmresultview.h"
#include "nmresultitem.h"
#include "nmfiletypeiconset.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpe/config.h>
#include <qpe/applnk.h>
#include <qpe/windowdecorationinterface.h>
#include <qpixmap.h>
#include <qdir.h>
#include <qfileinfo.h>
#include <qtextcodec.h>
#include <qmessagebox.h>
#include <qlayout.h>
#include <qtimer.h>
#include <qpainter.h>
#include <qcolor.h>
#include <stdio.h>
#include <stdlib.h>

NMSearchResult::NMSearchResult( QWidget * parent, const char * name, bool modal, WFlags f )
    : NMQDialog( parent, name, modal, f )
{
    m_cut = FALSE;
    m_copy = FALSE;
    m_rename = FALSE;
    m_delete = FALSE;
    // vendor 0x4379b4: m_pView is not cleared here (init() assigns it).
    init( QDir::current().canonicalPath() );
}

NMSearchResult::~NMSearchResult()
{
    // vendor 0x42dc90 (decoded 2026-12-18): delete-and-clear in this order;
    // m_pTip is NOT deleted here (Qt deletes it as a child).
    delete m_pIcon;
    m_pIcon = 0;
    delete m_pTitle;
    m_pTitle = 0;
    delete m_pHLayout;
    m_pHLayout = 0;
    delete m_pZoneC;
    m_pZoneC = 0;
    delete m_pView;
    m_pView = 0;
    delete m_pVLayout;
    m_pVLayout = 0;
}

void NMSearchResult::init( const QString & dir )
{
    setName( "SearchResult" );
    SetCustomButtons( 3 );
    setWFlags( getWFlags() | WStyle_ContextHelp );
    // vendor 0x436800: the +0x30 byte is QWidget::qt_vendor_reserved, set TRUE
    // (as in the rename/new-folder/search dialogs).
    qt_vendor_reserved = TRUE;

    setIcon( AppLnk( QPEApplication::qpeDir() + "apps/5Settings/resourcemanager.desktop" ).pixmap() );

    setCaption( tr( "Search" ) );

    connect( qApp, SIGNAL( aboutToQuit() ), this, SLOT( cleanUp() ) );

    // vendor 0x436a64: li a2,1 -- Config::User (~/Settings/Filebrowser.conf);
    // ours had Config::File, a cwd-relative file (fixed 2026-12-18).
    Config cfg( QString( "Filebrowser" ), Config::User );
    cfg.setGroup( QString( "View" ) );
    bool hidden = cfg.readEntry( QString( "Hidden" ), QString( "FALSE" ) ) == "TRUE";
    bool symlinks = cfg.readEntry( QString( "Symlinks" ), QString( "TRUE" ) ) == "TRUE";
    bool thumbnails = cfg.readEntry( QString( "Thumbnails" ), QString( "FALSE" ) ) == "TRUE";
    cfg.setGroup( QString( "Menu" ) );
    bool keepOpen = cfg.readEntry( QString( "KeepOpen" ), QString( "TRUE" ) ) == "TRUE";

    QColor bg( 0xbe, 0xc5, 0xca );
    // Vendor form: every widget is stored into its member at once and then
    // used through the member (re-read after each call).
    m_pZoneC = new QWidget( this, 0, 0 );
    m_pZoneC->setBackgroundColor( bg );

    m_pIcon = new QLabel( m_pZoneC, 0, 0 );
    m_pIcon->setBackgroundColor( bg );
    QString pic = QPEApplication::qpeDir();
    pic += QString( "pics/np1000/explorer/" );   // vendor: two appends
    pic += QString( "local.png" );
    m_pIcon->setPixmap( QPixmap( pic, 0, QPixmap::Auto ) );
    m_pIcon->hide();

    m_pTitle = new QLabel( m_pZoneC, 0, 0 );
    m_pTitle->setBackgroundColor( bg );
    m_pTitle->setFixedWidth( 290 );
    m_pTitle->setAlignment( 1 );
    m_pTitle->setText( tr( "Search Result" ) );

    m_pHLayout = new QHBoxLayout( m_pZoneC, 0, -1, 0 );
    m_pHLayout->addWidget( m_pIcon, 0, 0 );
    m_pHLayout->addWidget( m_pTitle, 0, 0 );

    m_pView = new NMResultView( dir, this, 0, hidden, symlinks, thumbnails );
    m_pView->setAllColumnsShowFocus( TRUE );
    m_pView->setMenuKeepsOpen( keepOpen );

    m_pVLayout = new QVBoxLayout( this, 0, -1, 0 );
    m_pVLayout->addWidget( m_pZoneC, 0, 0 );
    m_pVLayout->addWidget( m_pView, 0, 0 );

    connect( m_pView, SIGNAL( fileChanged(E_TreatType ,QString ) ),
             this, SIGNAL( fileChanged(E_TreatType ,QString ) ) );
    connect( m_pView, SIGNAL( endDeleting() ), this, SLOT( hideTip() ) );
    connect( m_pView, SIGNAL( selectionChanged() ), this, SLOT( updateStateLabel() ) );
    connect( m_pView, SIGNAL( clickDirItem(QString) ), this, SLOT( procDirItem(QString) ) );

    // vendor 0x437608: an inline AND -- clearWFlags(0x200). Ours called
    // setWFlags(getWFlags() & ~0x200), which in Qt 2 ORs the flags in
    // (qwidget.h:810) and so never cleared the bit (fixed 2026-12-18).
    clearWFlags( 0x200 );

    m_pTip = new QLabel( this, 0, 0x11 );
    QPixmap pix( QPEApplication::qpeDir() + "pics/np1000/systemsettings/tis_1.png", 0, QPixmap::Auto );
    m_pTip->setBackgroundPixmap( pix );      // vendor 0x4377a4: QWidget vtable +84 (entry 92), not QLabel::setPixmap (fixed 2026-12-18)
    m_pTip->setGeometry( ( 320 - pix.width() ) / 2, ( 200 - pix.height() ) / 2,
                      pix.width(), pix.height() );
    m_pTip->setAlignment( 0x24 );
    m_pTip->hide();
}

QListViewItem * NMSearchResult::selectedItem() const
{
    return m_pView->selectedItem();
}

void NMSearchResult::insertItem( QString & name )
{
    QFileInfo fi( name );
    new NMResultItem( m_pView, fi );
}

void NMSearchResult::selectedFirstItem()
{
    m_pView->setCurrentItem( m_pView->firstChild() );
    m_pView->setSelected( m_pView->firstChild(), TRUE );
}

void NMSearchResult::showTip( const QString & tip )
{
    m_pTip->show();
    m_pTip->setText( tip );
}

void NMSearchResult::hideTip()
{
    m_pTip->hide();
}

void NMSearchResult::changeCaption( const QString & caption )
{
    setCaption( caption );
}

void NMSearchResult::dirSelected( int )
{
}

void NMSearchResult::sortName()
{
}

void NMSearchResult::sortSize()
{
}

void NMSearchResult::sortDate()
{
}

void NMSearchResult::sortType()
{
}

void NMSearchResult::updateSorting()
{
}

void NMSearchResult::updateShowHidden()
{
}

void NMSearchResult::updateShowSymlinks()
{
}

void NMSearchResult::updateShowThumbnails()
{
}

void NMSearchResult::pcmciaMessage( const QCString &, const QByteArray & )
{
}

void NMSearchResult::updateStateLabel()
{
    // RE vendor 0x42cf88 (2026-12-18 call sweep; ours called update()): the
    // vendor repaints only the title-bar strip, the same recipe as
    // NMFileBrowser::updateStateLabel: a QPaintEvent(QRect(0,-24,width(),24),
    // FALSE) posted to topData()->qwsManager (no NULL checks). The selection
    // test calls m_pView->selectedItem() directly.
    if ( m_pView->selectedItem() ) {
        m_cut = TRUE;
        m_copy = TRUE;
        m_rename = TRUE;
        m_delete = TRUE;
    } else {
        m_cut = FALSE;
        m_copy = FALSE;
        m_rename = FALSE;
        m_delete = FALSE;
    }
    QApplication::postEvent( topData()->qwsManager,
                             new QPaintEvent( QRect( 0, -24, width(), 24 ), FALSE ) );
}

void NMSearchResult::procDirItem( QString dir )
{
    qDebug( "#%s#\n", "void NMSearchResult::procDirItem(QString)" );
    emit clickDirItem( dir );
    close( FALSE );
}

void NMSearchResult::cleanUp()
{
    QString cmd = QString( "rm -rf /tmp/filebrowserThumbnailCache" );
    system( cmd.local8Bit().data() );
}

void NMSearchResult::accept()
{
    // A single selected directory is opened in the list instead of closing the window.
    // vendor form: selectedItem() is called again at each use (2026-12-18).
    if ( m_pView->isMultiSelection() == 0 && selectedItem() != 0
         && ((NMResultItem *) selectedItem())->isDir() ) {
        m_pView->setDir( ((NMResultItem *) selectedItem())->getFilePath() );
    } else {
        QDialog::accept();
        emit lostFocus();
    }
}

void NMSearchResult::closeEvent( QCloseEvent * e )
{
    reject();       // vendor: virtual call through vtable slot 102 (QDialog::reject)
    emit lostFocus();
    QDialog::closeEvent( e );
}

QString NMSearchResult::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
{
    // state bit 0: pressed; bit 1 (inverted) selects the "clicked" variant.

    QString s = QPEApplication::qpeDir();
    s += QString( "pics/np1000/explorer/" );
    // vendor: the clicked state is computed after the directory prefix
    bool up = !( ( state & 1 ) && ( state & 2 ) );   // not clicked
    switch ( button ) {
    case 4:     // delete
        if ( m_delete )
            s += QString( up ? "delete.png" : "delete_clk.png" );
        else
            s += QString( "delete_gry.png" );
        break;
    case 5:     // cut
        if ( m_cut )
            s += QString( up ? "cut.png" : "cut_clk.png" );
        else
            s += QString( "cut_gry.png" );
        break;
    case 6:     // copy
        if ( m_copy )
            s += QString( up ? "copy.png" : "copy_clk.png" );
        else
            s += QString( "copy_gry.png" );
        break;
    case 7:     // rename
        if ( m_rename )
            s += QString( up ? "rename.png" : "rename_clk.png" );
        else
            s += QString( "rename_gry.png" );
        break;
    default:
        break;
    }
    return s;
}

void NMSearchResult::ButtonClicked( WindowDecorationInterface::Button button )
{
    switch ( button ) {
    case 5:
        if ( m_cut )
            m_pView->cut();
        break;
    case 6:
        if ( m_copy )
            m_pView->copy();
        break;
    case 4:
        if ( !m_delete )
            break;
        if ( QMessageBox::warning( this,
                                   gbkString( "\xc9\xbe\xb3\xfd" ),                   // 删除
                                   gbkString( "\xc8\xb7\xb6\xa8\xc9\xbe\xb3\xfd?" ),   // 确定删除?
                                   gbkString( "\xca\xc7" ),                           // 是
                                   gbkString( "\xb7\xf1" ),                           // 否
                                   QString::null, 0, -1 ) == 0 ) {
            m_pTip->show();
            m_pTip->setText( gbkString( "\xc9\xbe\xb3\xfd\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) ); // 删除中...\n请稍候..
            QTimer::singleShot( 0, m_pView, SLOT( del() ) );
        }
        break;
    default:
        break;
    }
    system( "sync" );
}

#include "nmsearchresult.moc"
