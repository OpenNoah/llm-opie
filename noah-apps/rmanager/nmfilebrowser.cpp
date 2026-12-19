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
 *   - the SIGRTMIN+1 handler installed in init: DECODED (fix pass round 6) --
 *     a real handler { if (fileView) fileView->updateDir(); } at vendor
 *     0x419468, installed with SA_SIGINFO and an empty mask; the old
 *     "sa_handler not set / SIG_IGN" note missed the delay-slot store.
 *   - updateStateLabel, the event filter and updateDirMenu: DECODED (fix pass
 *     round 6 -- see the per-function comments).
 */
#include "nmfilebrowser.h"
#include "gbkstring.h"
#include "nmfileview.h"
#include "nmfileitem.h"
#include "nmfiletypeiconset.h"
#include "nmshiftlabel.h"
#include "nmtitlebuttonsinterface.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpe/config.h>
#include <qpe/applnk.h>
#include <qpe/qpeapplication.h>
#include <qpe/qcopenvelope_qws.h>
#include <qapplication.h>
#include <qevent.h>
#include <qfontmetrics.h>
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
    // Vendor C1 0x41b3dc (936 B, decoded 2026-12-18; audit 2026-12-15 open item): when the
    // program runs as "RM_html" (argv[0]) the browser makes sure the web-page folder exists
    // and starts there (path bytes are GBK, as in the vendor .rodata:
    // /mnt/UsrDisk/<entertainment>/<web browsing>/); otherwise it starts in the current directory. The vendor does not
    // pre-zero the widget pointers (init() assigns them all).
    if ( QString( "RM_html" ).compare( qApp->argv()[0] ) == 0 ) {
        QDir().mkdir( QString::fromLocal8Bit( "/mnt/UsrDisk/\xd3\xe9\xc0\xd6/"
                                              "\xcd\xf8\xd2\xb3\xd4\xc4\xc0\xc0/" ),
                      TRUE );
        init( QString::fromLocal8Bit( "/mnt/UsrDisk/\xd3\xe9\xc0\xd6/"
                                      "\xcd\xf8\xd2\xb3\xd4\xc4\xc0\xc0/" ) );
    } else {
        init( QDir::current().canonicalPath() );
    }
}

// Vendor D1 0x410a54 (468 B, decoded 2026-12-18; audit 2026-12-15 open item): flushes the
// file system, then deletes the owned widgets/layouts and the static file view in this
// order, nulling each pointer.
NMFileBrowser::~NMFileBrowser()
{
    system( "sync" );
    delete m_pIcon;
    m_pIcon = 0;
    delete m_pPathShift;
    m_pPathShift = 0;
    delete m_pHLayout;
    m_pHLayout = 0;
    delete m_pZone;
    m_pZone = 0;
    delete fileView;
    fileView = 0;
    delete m_pVLayout;
    m_pVLayout = 0;
}

// RE vendor 0x419468 (decoded, fix pass round 6): the SIGRTMIN+1 handler init
// installs is a REAL function, not SIG_IGN -- the old note missed the delay-slot
// store in init (the handler address 0x419468 is loaded at 0x41b230 and stored
// to sa_handler via the sigemptyset-call delay slot at 0x41b238; sa_flags =
// SA_SIGINFO (8) goes in via the __libc_current_sigrtmin-call delay slot at
// 0x41b250).  The handler (0x419468, 0x34 B) loads the static fileView and,
// when non-null, tail-calls NMFileView::updateDir() -- a directory-change
// notification refreshes the file list.  Its SA_SIGINFO arguments are ignored,
// like the vendor's.
static void dirChangedSignal( int, siginfo_t *, void * )
{
    if ( NMFileBrowser::fileView != 0 )
        NMFileBrowser::fileView->updateDir();
}

void NMFileBrowser::init( const QString & dir )
{
    setName( "rmanager" );
    m_timer = new QTimer( this, 0 );
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( movingPath() ) );

    setWFlags( getWFlags() | WStyle_ContextHelp );
    SetCustomButtons( 7 );
    setCaption( tr( "Resource Manager" ) );

    setIcon( AppLnk( QPEApplication::qpeDir() + "apps/5Settings/resourcemanager.desktop" ).pixmap() );

    connect( qApp, SIGNAL( aboutToQuit() ), this, SLOT( cleanUp() ) );

    // vendor 0x41a39c: li a2,1 -- Config::User (~/Settings/Filebrowser.conf);
    // ours had Config::File, a cwd-relative file (fixed 2026-12-18).
    Config cfg( QString( "Filebrowser" ), Config::User );
    cfg.setGroup( QString( "View" ) );
    // Audit 2026-12-15 lead, now verified in the vendor init (0x41a044): the
    // defaults are Hidden="FALSE" (0x41a498), Symlinks="TRUE" (0x41a5e0),
    // Thumbnails="FALSE" (0x41a71c) -- ours had Symlinks="FALSE".
    bool hidden = cfg.readEntry( QString( "Hidden" ), QString( "FALSE" ) ) == "TRUE";
    bool symlinks = cfg.readEntry( QString( "Symlinks" ), QString( "TRUE" ) ) == "TRUE";
    bool thumbnails = cfg.readEntry( QString( "Thumbnails" ), QString( "FALSE" ) ) == "TRUE";
    cfg.setGroup( QString( "Menu" ) );
    // KeepOpen defaults to "TRUE" in the vendor (0x41a8e4); ours had "FALSE".
    bool keepOpen = cfg.readEntry( QString( "KeepOpen" ), QString( "TRUE" ) ) == "TRUE";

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

    // vendor 0x41ad60 (2026-12-18): a previous static fileView is deleted
    // (virtual deleting dtor) and cleared before the new one is created.
    if ( fileView ) {
        delete fileView;
        fileView = 0;
    }
    fileView = new NMFileView( dir, this, 0, hidden, symlinks, thumbnails );
    fileView->setAllColumnsShowFocus( TRUE );
    fileView->setMenuKeepsOpen( keepOpen );

    m_pVLayout = new QVBoxLayout( this, 0, -1, 0 );
    m_pVLayout->addWidget( m_pZone, 0, 0 );
    m_pVLayout->addWidget( fileView, 0, 0 );

    connect( fileView, SIGNAL( endDeleting() ), this, SLOT( hideTip() ) );
    connect( fileView, SIGNAL( endPasting() ), this, SLOT( hideTip() ) );
    connect( fileView, SIGNAL( dirChanged() ), this, SLOT( updateDirMenu() ) );
    connect( fileView, SIGNAL( NMSelectionChanged(bool) ), this, SLOT( updateStateLabel(bool) ) );

    updateDirMenu();

    QCopChannel * card = new QCopChannel( QCString( "QPE/Card" ), this, 0 );
    connect( card, SIGNAL( received(const QCString&,const QByteArray&) ),
             this, SLOT( cardMessage(const QCString&,const QByteArray&) ) );

    installEventFilter( this );
    fileView->installEventFilter( this );

    m_pTip = new QLabel( this, 0, 0x11 );
    QPixmap pix( QPEApplication::qpeDir() + "pics/np1000/systemsettings/tis_1.png", 0, QPixmap::Auto );
    m_pTip->setBackgroundPixmap( pix );   // vendor: QWidget vtable +84 (entry 92), not QLabel::setPixmap -- the tip text is drawn over the image (fixed 2026-12-18)
    m_pTip->setGeometry( ( 320 - pix.width() ) / 2, ( 200 - pix.height() ) / 2,
                         pix.width(), pix.height() );
    m_pTip->setAlignment( 0x24 );
    m_pTip->hide();

    // RE vendor 0x41b224..0x41b268 (decoded, fix pass round 6): sa_flags =
    // SA_SIGINFO, sa_sigaction = dirChangedSignal (a REAL handler -- see above;
    // the vendor's sa_handler field IS set, via the sigemptyset-call delay
    // slot), empty mask; sigaction(SIGRTMIN+1, &sa, 0).  The glibc struct is
    // sa_flags@0, handler@4, mask@8 -- the vendor's stores match (sp+304/308/312).
    struct sigaction sa;
    sa.sa_sigaction = dirChangedSignal;
    sigemptyset( &sa.sa_mask );
    sa.sa_flags = SA_SIGINFO;
    sigaction( SIGRTMIN + 1, &sa, 0 );
}

QString NMFileBrowser::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
{
    // Vendor 0x410dfc. The names are the vendor's (X.png / X_clk.png / X_gry.png under
    // pics/np1000/explorer/). State decode: disabled (the NMFileView enable byte is 0)
    // -> X_gry.png; clicked -> X_clk.png; else X.png. The vendor's "clicked" test is
    // (state & 1) && ((state >> 1) & 1) (0x410eb4..0x410fc4, delay-slot dance).
    // Out-of-range buttons return the bare directory (no file name) -- vendor quirk.
    QString s = QPEApplication::qpeDir();
    s += QString( "pics/np1000/explorer/" );
    // vendor: the clicked state is computed after the directory prefix
    bool up = !( ( state & 1 ) && ( state & 2 ) );   // not clicked
    switch ( button ) {
    case 4:
        if ( fileView->enSearch() )
            s += QString( up ? "search.png" : "search_clk.png" );
        else
            s += QString( "search_gry.png" );
        break;
    case 5:
        if ( fileView->enDelete() )
            s += QString( up ? "delete.png" : "delete_clk.png" );
        else
            s += QString( "delete_gry.png" );
        break;
    case 6:
        if ( fileView->enPaste() )
            s += QString( up ? "paste.png" : "paste_clk.png" );
        else
            s += QString( "paste_gry.png" );
        break;
    case 7:
        if ( fileView->enCut() )
            s += QString( up ? "cut.png" : "cut_clk.png" );
        else
            s += QString( "cut_gry.png" );
        break;
    case 8:
        if ( fileView->enCopy() )
            s += QString( up ? "copy.png" : "copy_clk.png" );
        else
            s += QString( "copy_gry.png" );
        break;
    case 9:
        if ( fileView->enRename() )
            s += QString( up ? "rename.png" : "rename_clk.png" );
        else
            s += QString( "rename_gry.png" );
        break;
    case 10:
        if ( fileView->enNewFolder() )
            s += QString( up ? "new.png" : "new_clk.png" );
        else
            s += QString( "new_gry.png" );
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
            if ( QMessageBox::warning( this,
                                       gbkString( "\xc9\xbe\xb3\xfd" ),                 // 删除
                                       gbkString( "\xc8\xb7\xb6\xa8\xc9\xbe\xb3\xfd?" ), // 确定删除?
                                       gbkString( "\xca\xc7" ),                         // 是
                                       gbkString( "\xb7\xf1" ) ) == 0 ) {               // 否
                m_pTip->show();
                m_pTip->setText( gbkString( "\xc9\xbe\xb3\xfd\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) ); // 删除中...\n请稍候..
                QTimer::singleShot( 0, fileView, SLOT( del() ) );
            }
        }
        break;
    case 6:
        if ( fileView->enPaste() ) {
            m_pTip->show();
            m_pTip->setText( gbkString( "\xd5\xb3\xcc\xf9\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) ); // 粘贴中...\n请稍候..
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
    // Vendor 0x40fa4c: jump table over button-4. The typos "paster" and "creat"
    // are the vendor's. Out-of-range buttons get the base class tip (2026-12-18
    // call sweep; it returns QString(""), empty but not null -- ours returned
    // a null QString()).
    QString tip( "" );
    switch ( button ) {
    case 4:  tip = tr( "clicked to search" ); break;
    case 5:  tip = tr( "clicked to delete the select item" ); break;
    case 6:  tip = tr( "clicked to paster the file" ); break;
    case 7:  tip = tr( "clicked to cut the select file" ); break;
    case 8:  tip = tr( "clicked to copy the select file" ); break;
    case 9:  tip = tr( "clicked to rename the select file" ); break;
    case 10: tip = tr( "clicked to creat new folder" ); break;
    default: tip = NMTitleButtonsInterface::GetButtonTip( button ); break;
    }
    return tip;
}

void NMFileBrowser::setMultiSelection( bool )
{
    // vendor 0x40e328 is an empty body (`jr ra`): the flag is NOT forwarded
    // to the view (2026-12-18; ours called fileView->setMultiSelection).
    // isMultiSelection() does read the view.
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

void NMFileBrowser::updateStateLabel( bool selected )
{
    // RE vendor 0x40e5c8 (decoded, fix pass round 6): the vendor does NOT
    // update() here.  false -> do nothing (0x40e5f0 beqz -> epilogue); true ->
    // post the title-bar-strip QPaintEvent to the window-system manager -- the
    // same recipe as libscical's F1 fix: rec = QRect(0,-24,width(),24), whose
    // stored corners are x1=0, y1=-24, x2=width()-1 = crect.p2.x-crect.p1.x
    // (the vendor computes that difference directly: lw this+0x4c/this+0x54,
    // subu -- crect sits at +0x4c after fpos +0x44), y2=-1; reg =
    // QRegion(rec,Rectangle); erase=FALSE (sb zero,32); posted=0 (sb zero,8);
    // then QApplication::postEvent(topData()->qwsManager, ev) -- QTLWExtra+40
    // is qwsManager (QRegion is 4 B, QWS-manager block enabled).  The vendor
    // has no NULL check on topData()/qwsManager; both are non-null for this
    // realized top-level window.
    if ( !selected )
        return;
    QApplication::postEvent( topData()->qwsManager,
                             new QPaintEvent( QRect( 0, -24, width(), 24 ), FALSE ) );
}

void NMFileBrowser::cardMessage( const QCString & msg, const QByteArray & )
{
    // Vendor 0x41933c: the MESSAGE name is tested (a1 = msg; inline qstrcmp via
    // QCString::operator==), not the data argument as ours used to.
    if ( msg == "mtabChanged()" )
        fileView->updateDir();
}

void NMFileBrowser::movingPath()
{
    // RE vendor 0x40e3b8 (decoded, fix pass round 6): m_pPathShift->moveText(-2)
    // (the step is -2, not -1) and then m_timer->changeInterval(200) -- the
    // vendor resets the timer interval to 200 ms on every tick.
    m_pPathShift->moveText( -2 );
    m_timer->changeInterval( 200 );
}

void NMFileBrowser::cleanUp()
{
    QString cmd = QString( "rm -rf /tmp/filebrowserThumbnailCache" );
    system( cmd.local8Bit().data() );
}

void NMFileBrowser::updateDirMenu()
{
    // RE vendor 0x40fe94 (decoded, fix pass round 6; was an approximation that
    // only did setText(cd())).  The vendor:
    //  1. round-trips the view's current directory through the GBK codec:
    //     s0 = QString(fileView->m_currentDir) (direct member copy at +0xd0),
    //     codecForName("gbk", 0), s0.local8Bit(), codec->toUnicode(data) -> s4;
    //  2. s4 == "/mnt" (compare) -> s4 = tr("My Disks"), icon name "LOCAL";
    //     else s4.startsWith("/mnt/mmc") -> s4 = tr("storage:") + s4.mid(8),
    //     icon name "SD_CARD"; else startsWith("/mnt/UsrDisk") ->
    //     s4 = tr("local:") + s4.mid(12), icon name "LOCAL"; else s4 stays
    //     (icon name = a global initial value the vendor carries through a
    //     zero GOT slot, retained at entry and released at exit --
    //     UNOBSERVABLE: every absolute cd contains '/', so step 3 overwrites
    //     the name with "FOLDER" before it is ever used);
    //  3. if s4.contains('/', TRUE) -- QString::contains COUNTS occurrences
    //     (qstring.cpp:13062) and the vendor skips the overwrite on count <= 0
    //     (blez, 0x4100cc) -- icon name = "FOLDER";
    //  4. pix = NMFileTypeIconSet::Instance()->icon(name) (icon() takes QString
    //     by value; the vendor copies the name first), m_pIcon->setPixmap(pix)
    //     -- VIRTUAL (QLabel::setPixmap, qlabel.h:101; vtable slot 456;
    //     m_pIcon at this+0xfc);
    //  5. m_pPathShift->setText(s4);
    //  6. fm = QFontMetrics(m_pPathShift->font()) -- the inline QWidget fnt
    //     member at +0x68; w = fm.width(s4, -1) (the -1 is the default);
    //     w < 291: if m_timer->isActive() (the inline id >= 0 -- the vendor
    //     reads QTimer::id at +36 and bgez) -> m_timer->stop();
    //     w >= 291: m_timer->start(3000, FALSE) -- the 3000 arrives via the
    //     beqz DELAY SLOT (0x410228 li a1,3000) so BOTH paths get it;
    //     FALSE = sshot (a REPEATING 3 s timer -- the scroll driver);
    //  7. updateStateLabel(TRUE) -- the title-bar repaint for the new state.
    // Vendor form (2026-12-18): codec first, a temporary cd()/local8Bit, a
    // compare() for "/mnt", and the prefix lengths taken from QString
    // temporaries.
    QString iconName;      // vendor: constructed first (sp+88)
    QString text = QTextCodec::codecForName( "gbk", 0 )->toUnicode( fileView->cd().local8Bit().data() );
    if ( text.compare( "/mnt" ) == 0 ) {
        text = tr( "My Disks" );
        iconName = "LOCAL";
    } else if ( text.startsWith( QString( "/mnt/mmc" ) ) ) {
        text = tr( "storage:" ) + text.mid( QString( "/mnt/mmc" ).length() );
        iconName = "SD_CARD";
    } else if ( text.startsWith( QString( "/mnt/UsrDisk" ) ) ) {
        text = tr( "local:" ) + text.mid( QString( "/mnt/UsrDisk" ).length() );
        iconName = "LOCAL";
    }
    if ( text.contains( '/', TRUE ) > 0 )
        iconName = "FOLDER";
    m_pIcon->setPixmap( NMFileTypeIconSet::Instance()->icon( iconName ) );
    m_pPathShift->setText( text );
    QFontMetrics fm( m_pPathShift->font() );
    if ( fm.width( text ) < 291 ) {
        if ( m_timer->isActive() )
            m_timer->stop();
    } else {
        m_timer->start( 3000, FALSE );
    }
    updateStateLabel( TRUE );
}

void NMFileBrowser::accept()
{
    // A single selected directory is opened in the list instead of closing the window.
    // vendor form: selectedItem() is called again at each use (2026-12-18).
    if ( fileView->isMultiSelection() == 0 && selectedItem() != 0
         && ((NMFileItem *) selectedItem())->isDir() ) {
        fileView->setDir( ((NMFileItem *) selectedItem())->getFilePath() );
    } else {
        QDialog::accept();
        emit lostFocus();
    }
}

void NMFileBrowser::closeEvent( QCloseEvent * e )
{
    reject();       // vendor: virtual call through vtable slot 102 (QDialog::reject)
    emit lostFocus();
    QDialog::closeEvent( e );
}

bool NMFileBrowser::eventFilter( QObject * o, QEvent * e )
{
    // RE vendor 0x419d04 (decoded, fix pass round 6): KeyPress (type 6) only.
    // Escape (0x1000): cd().compare("/mnt") == 0 -> close() -- the inline
    // QWidget::close() -> the VIRTUAL QWidget::close(bool) with FALSE (vtable
    // slot 204, a1=0); else fileView->generateDir( cd() + "/.." ) -- the vendor
    // copies cd(), builds QString::fromLatin1("/..") and operator+'s them, then
    // calls NMFileView::generateDir on the static fileView (0x419f50).
    // Backspace (0x1003): ButtonClicked(5) -- the DELETE button, a virtual call
    // through vtable slot 424 (0x419da0).  Every path falls into the default:
    // QObject::eventFilter(o, e) (0x419d48; it returns FALSE -- qobject.cpp:741
    // -- so the event is NOT consumed; neither NMQDialog nor QWidget overrides
    // eventFilter in this tree).  The key is read as ushort @16 (lhu), like the
    // vendor.  CORRECTED 2026-12-19: the up-navigation path returns TRUE
    // without calling QObject::eventFilter (0x419ff0).
    if ( e->type() == QEvent::KeyPress ) {
        QKeyEvent * ke = (QKeyEvent *) e;
        if ( ke->key() == Qt::Key_Escape ) {
            if ( cd().compare( QString( "/mnt" ) ) == 0 )   // vendor form (compare, not ==)
                close();
            else {
                fileView->generateDir( cd() + "/.." );
                return TRUE;    // vendor 0x419ff0: consumed (li v0,1), no base call
            }
        } else if ( ke->key() == Qt::Key_Backspace ) {
            ButtonClicked( (WindowDecorationInterface::Button) 5 );
        }
    }
    return QObject::eventFilter( o, e );
}

#include "nmfilebrowser.moc"
