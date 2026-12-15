/*
 * NMFileBrowser -- see nmfilebrowser.h. init() follows the vendor decompile (strings, geometry,
 * connections and the order of the settings reads). The title-bar button mapping is the one
 * the vendor jump table gives: 4 search, 5 delete, 6 paste, 7 cut, 8 copy, 9 rename, 10 new folder.
 *
 * Fixed sizes (window-size pass: do not change here): path label setFixedSize(290,20); path
 * shift label setFixedWidth(290); tip label centred in 320x200 (x=(320-w)/2, y=(200-h)/2),
 * alignment 0x24.
 *
 * RE (approximate, see notes):
 *   [2026-12-15 fix pass: GetButtonImageSrc, GetButtonIntervalWidth, GetButtonTip and
 *    ButtonClicked are now decoded from the vendor disassembly (0x410dfc/0x40e320/
 *    0x40fa4c/0x41ce80) -- the enable-byte gating, the _clk/_gry image states, the
 *    delete/paste progress tips and the per-button system("sync;cat /proc/jz/ssfdc")
 *    are all reproduced.]
 *   - the SIGRTMIN+1 handler installed in init: the vendor's sa_handler field is not set in
 *     the recovered code; SIG_IGN is used here.
 *   - updateDirMenu and updateStateLabel and the event filter: approximate.
 */
#include "nmfilebrowser.h"
#include "nmfileview.h"
#include "nmfileitem.h"
#include "nmshiftlabel.h"
#include "nmtitlebuttonsinterface.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpe/config.h>
#include <qpe/applnk.h>
#include <qpe/qpeapplication.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpixmap.h>
#include <qdir.h>
#include <qtextcodec.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qcolor.h>
#include <qlayout.h>
#include <qpopupmenu.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

NMFileView * NMFileBrowser::fileView = 0;

NMFileBrowser::NMFileBrowser( QWidget * parent, const char * name, bool modal, WFlags f )
    : NMQDialog( parent, name, modal, f )
{
    m_pTip = 0;
    m_pPathShift = 0;
    m_pPathLabel = 0;
    m_pIcon = 0;
    m_pZone = 0;
    m_pHLayout = 0;
    m_pVLayout = 0;
    m_timer = 0;
    init( QDir::current().canonicalPath() );
}

NMFileBrowser::~NMFileBrowser()
{
}

void NMFileBrowser::init( const QString & dir )
{
    setName( "rmanager" );
    m_timer = new QTimer( this, 0 );
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( movingPath() ) );

    setWFlags( getWFlags() | WStyle_ContextHelp );
    SetCustomButtons( 7 );
    setCaption( tr( "Resource Manager" ) );

    QString lnk = QPEApplication::qpeDir();
    lnk += QString::fromLatin1( "apps/5Settings/resourcemanager.desktop", -1 );
    AppLnk app( lnk );
    setIcon( app.pixmap() );

    connect( qApp, SIGNAL( aboutToQuit() ), this, SLOT( cleanUp() ) );

    Config cfg( QString( "Filebrowser" ), Config::File );
    cfg.setGroup( QString( "View" ) );
    // Audit 2026-12-15 lead, now verified in the vendor init (0x41a044): the
    // defaults are Hidden="FALSE" (0x41a498), Symlinks="TRUE" (0x41a5e0),
    // Thumbnails="FALSE" (0x41a71c) -- ours had Symlinks="FALSE".
    bool hidden = cfg.readEntry( QString( "Hidden" ), QString( "FALSE" ) ) == QString( "TRUE" );
    bool symlinks = cfg.readEntry( QString( "Symlinks" ), QString( "TRUE" ) ) == QString( "TRUE" );
    bool thumbnails = cfg.readEntry( QString( "Thumbnails" ), QString( "FALSE" ) ) == QString( "TRUE" );
    cfg.setGroup( QString( "Menu" ) );
    // KeepOpen defaults to "TRUE" in the vendor (0x41a8e4); ours had "FALSE".
    bool keepOpen = cfg.readEntry( QString( "KeepOpen" ), QString( "TRUE" ) ) == QString( "TRUE" );

    QColor bg( 0xbe, 0xc5, 0xca );
    m_pZone = new QWidget( this, 0 );
    m_pZone->setBackgroundColor( bg );

    m_pIcon = new QLabel( m_pZone, 0 );
    m_pIcon->setBackgroundColor( bg );
    QString pic = QPEApplication::qpeDir();
    pic += QString( "pics/np1000/explorer/" );
    pic += QString( "local.png" );
    m_pIcon->setPixmap( QPixmap( pic, 0, QPixmap::Auto ) );

    m_pPathLabel = new QLabel( m_pZone, 0 );
    m_pPathLabel->setBackgroundColor( bg );
    m_pPathLabel->setFixedSize( 290, 20 );

    m_pPathShift = new NMShiftLabel( m_pPathLabel, 0, 0 );
    m_pPathShift->setBackgroundColor( bg );
    m_pPathShift->setFixedWidth( 290 );

    m_pHLayout = new QHBoxLayout( m_pZone, 0, -1, 0 );
    m_pHLayout->addWidget( m_pIcon, 0, 0 );
    m_pHLayout->addWidget( m_pPathLabel, 0, 0 );

    fileView = new NMFileView( dir, this, 0, hidden, symlinks, thumbnails );
    fileView->setAllColumnsShowFocus( TRUE );
    fileView->setMenuKeepsOpen( keepOpen );

    m_pVLayout = new QVBoxLayout( this, 0, -1, 0 );
    m_pVLayout->addWidget( m_pZone, 0, 0 );
    m_pVLayout->addWidget( fileView, 0, 0 );

    connect( fileView, SIGNAL( endDeleting() ), this, SLOT( hideTip() ) );
    connect( fileView, SIGNAL( endPasting() ), this, SLOT( hideTip() ) );
    connect( fileView, SIGNAL( dirChanged() ), this, SLOT( updateDirMenu() ) );
    connect( fileView, SIGNAL( NMSelectionChanged( bool ) ), this, SLOT( updateStateLabel( bool ) ) );

    updateDirMenu();

    QCopChannel * card = new QCopChannel( QCString( "QPE/Card" ), this, 0 );
    connect( card, SIGNAL( received( const QCString &, const QByteArray & ) ),
             this, SLOT( cardMessage( const QCString &, const QByteArray & ) ) );

    installEventFilter( this );
    fileView->installEventFilter( this );

    m_pTip = new QLabel( this, 0, 0x11 );
    QString tp = QPEApplication::qpeDir();
    tp += QString::fromLatin1( "pics/np1000/systemsettings/tis_1.png", -1 );
    QPixmap pix( tp, 0, QPixmap::Auto );
    m_pTip->setPixmap( pix );
    m_pTip->setGeometry( ( 320 - pix.width() ) / 2, ( 200 - pix.height() ) / 2,
                         pix.width(), pix.height() );
    m_pTip->setAlignment( 0x24 );
    m_pTip->hide();

    // RE: the vendor installs a real-time signal action for the directory-change notification.
    struct sigaction sa;
    sigemptyset( &sa.sa_mask );
    sa.sa_flags = SA_SIGINFO;
    sa.sa_handler = SIG_IGN;
    sigaction( SIGRTMIN + 1, &sa, 0 );
}

QString NMFileBrowser::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
{
    // Vendor 0x410dfc. The names are the vendor's (X.png / X_clk.png / X_gry.png under
    // pics/np1000/explorer/). State decode: disabled (the NMFileView enable byte is 0)
    // -> X_gry.png; clicked -> X_clk.png; else X.png. The vendor's "clicked" test is
    // (state & 1) && ((state >> 1) & 1) (0x410eb4..0x410fc4, delay-slot dance).
    // Out-of-range buttons return the bare directory (no file name) -- vendor quirk.
    bool clk = FALSE;
    if ( state & 1 )
        clk = ( ( ( state >> 1 ) ^ 1 ) & 1 ) == 0;
    QString s = QPEApplication::qpeDir();
    s += QString( "pics/np1000/explorer/" );
    switch ( button ) {
    case 4:
        s += !fileView->enSearch()    ? QString( "search_gry.png" )
           : clk                      ? QString( "search_clk.png" )
                                      : QString( "search.png" );
        break;
    case 5:
        s += !fileView->enDelete()    ? QString( "delete_gry.png" )
           : clk                      ? QString( "delete_clk.png" )
                                      : QString( "delete.png" );
        break;
    case 6:
        s += !fileView->enPaste()     ? QString( "paste_gry.png" )
           : clk                      ? QString( "paste_clk.png" )
                                      : QString( "paste.png" );
        break;
    case 7:
        s += !fileView->enCut()       ? QString( "cut_gry.png" )
           : clk                      ? QString( "cut_clk.png" )
                                      : QString( "cut.png" );
        break;
    case 8:
        s += !fileView->enCopy()      ? QString( "copy_gry.png" )
           : clk                      ? QString( "copy_clk.png" )
                                      : QString( "copy.png" );
        break;
    case 9:
        s += !fileView->enRename()    ? QString( "rename_gry.png" )
           : clk                      ? QString( "rename_clk.png" )
                                      : QString( "rename.png" );
        break;
    case 10:
        s += !fileView->enNewFolder() ? QString( "new_gry.png" )
           : clk                      ? QString( "new_clk.png" )
                                      : QString( "new.png" );
        break;
    default:
        break;                    // vendor: the directory alone
    }
    return s;
}

void NMFileBrowser::ButtonClicked( WindowDecorationInterface::Button button )
{
    // Vendor 0x41ce80: a jump table over button-4 (valid range [4..10]); EVERY exit --
    // including out-of-range buttons and disabled buttons -- ends with
    // system("sync;cat /proc/jz/ssfdc") (0x44429c). The delete button confirms with
    // the GBK dialog 删除/确定删除?/是/否 and, on 是, shows the progress tip
    // 删除中...\n请稍候.. before the deferred del(); paste shows 粘贴中...\n请稍候..
    // (the vendor inlines m_pTip->show() + m_pTip->setText(tip) -- showTip() is the
    // same two calls). The tips use singleShot(0, fileView, SLOT(...)) so the view
    // runs the operation after this handler returns. The vendor calls codecForName
    // per message inside each case; one call per case here is behaviour-identical.)
    switch ( button ) {
    case 4:
        if ( fileView->enSearch() )
            fileView->search();
        break;
    case 5:
        if ( fileView->enDelete() ) {
            QTextCodec * gbk = QTextCodec::codecForName( "GBK", 0 );
            QString caption = gbk->toUnicode( "\xc9\xbe\xb3\xfd" );                                   // 删除
            QString text    = gbk->toUnicode( "\xc8\xb7\xb6\xa8\xc9\xbe\xb3\xfd?" );                 // 确定删除?
            QString yes     = gbk->toUnicode( "\xca\xc7" );                                           // 是
            QString no      = gbk->toUnicode( "\xb7\xf1" );                                           // 否
            if ( QMessageBox::warning( this, caption, text, yes, no, QString(), 0, -1 ) == 0 ) {
                showTip( gbk->toUnicode( "\xc9\xbe\xb3\xfd\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) ); // 删除中...\n请稍候..
                QTimer::singleShot( 0, fileView, SLOT( del() ) );
            }
        }
        break;
    case 6:
        if ( fileView->enPaste() ) {
            QTextCodec * gbk = QTextCodec::codecForName( "GBK", 0 );
            showTip( gbk->toUnicode( "\xd5\xb3\xcc\xf9\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) );    // 粘贴中...\n请稍候..
            QTimer::singleShot( 0, fileView, SLOT( paste() ) );
        }
        break;
    case 7:
        if ( fileView->enCut() )
            fileView->cut();
        break;
    case 8:
        if ( fileView->enCopy() )
            fileView->copy();
        break;
    case 9:
        if ( fileView->enRename() )
            fileView->rename();
        break;
    case 10:
        if ( fileView->enNewFolder() )
            fileView->newFolder();
        break;
    default:
        break;
    }
    system( "sync;cat /proc/jz/ssfdc" );
}

int NMFileBrowser::GetButtonIntervalWidth( WindowDecorationInterface::Button )
{
    return 2;   // vendor 0x40e320: li v0,2 (ours returned 0)
}

QString NMFileBrowser::GetButtonTip( WindowDecorationInterface::Button button )
{
    // Vendor 0x40fa4c: jump table over button-4; out of range -> empty. The typos
    // "paster" and "creat" are the vendor's.
    switch ( button ) {
    case 4:  return tr( "clicked to search" );
    case 5:  return tr( "clicked to delete the select item" );
    case 6:  return tr( "clicked to paster the file" );
    case 7:  return tr( "clicked to cut the select file" );
    case 8:  return tr( "clicked to copy the select file" );
    case 9:  return tr( "clicked to rename the select file" );
    case 10: return tr( "clicked to creat new folder" );
    default: return QString();
    }
}

void NMFileBrowser::setMultiSelection( bool enable )
{
    fileView->setMultiSelection( enable );
}

bool NMFileBrowser::isMultiSelection() const
{
    return fileView->isMultiSelection();
}

void NMFileBrowser::setNameFilter( const QString & nameFilter )
{
    fileView->setNameFilter( nameFilter );
}

QString NMFileBrowser::nameFilter() const
{
    return fileView->nameFilter();
}

bool NMFileBrowser::isSelected( const QListViewItem * item ) const
{
    return fileView->isSelected( item );
}

QListViewItem * NMFileBrowser::selectedItem() const
{
    return fileView->selectedItem();
}

QListViewItem * NMFileBrowser::firstChild() const
{
    return fileView->firstChild();
}

void NMFileBrowser::setDir( const QString & dir )
{
    fileView->setDir( dir );
}

QString NMFileBrowser::cd()
{
    return fileView->cd();
}

// NMFileBrowser::toRootDir is a pure signal in the vendor (emitter 0x43d6c0);
// the old "fileView->toRootDir()" forward was ours (and impossible: Qt2 signals
// are protected).

void NMFileBrowser::showTip( const QString & tip )
{
    m_pTip->show();
    m_pTip->setText( tip );
}

void NMFileBrowser::hideTip()
{
    m_pTip->hide();
}

void NMFileBrowser::changeCaption( const QString & caption )
{
    setCaption( caption );
}

void NMFileBrowser::dirSelected( int )
{
}

void NMFileBrowser::updateStateLabel( bool )
{
    // RE: approximate. The button enable state follows the selection.
    update();
}

void NMFileBrowser::cardMessage( const QCString &, const QByteArray & data )
{
    if ( data.data() != 0 && strcmp( data.data(), "mtabChanged()" ) == 0 )
        fileView->updateDir();
}

void NMFileBrowser::movingPath()
{
    m_pPathShift->moveText( -1 );     // RE: scroll step not recovered
}

void NMFileBrowser::cleanUp()
{
    QString cmd = QString( "rm -rf /tmp/filebrowserThumbnailCache" );
    system( cmd.local8Bit().data() );
}

void NMFileBrowser::updateDirMenu()
{
    // RE: approximate. The path label shows the current directory of the file view.
    m_pPathShift->setText( fileView->cd() );
}

void NMFileBrowser::accept()
{
    // A single selected directory is opened in the list instead of closing the window.
    if ( fileView->isMultiSelection() == 0 && selectedItem() != 0 ) {
        NMFileItem * item = (NMFileItem *) selectedItem();
        if ( item->isDir() ) {
            fileView->setDir( item->getFilePath() );
            return;
        }
    }
    QDialog::accept();
    emit lostFocus();
}

void NMFileBrowser::closeEvent( QCloseEvent * e )
{
    reject();       // vendor: virtual call through vtable slot 102 (QDialog::reject)
    emit lostFocus();
    QDialog::closeEvent( e );
}

bool NMFileBrowser::eventFilter( QObject * o, QEvent * e )
{
    // RE: approximate. The vendor filters the dialog and the file view; not recovered.
    return QObject::eventFilter( o, e );
}

#include "nmfilebrowser.moc"
