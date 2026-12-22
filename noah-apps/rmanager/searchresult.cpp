/*
 * searchresult.cpp -- NMSearchResult, NMResultView and NMResultItem (rmanager search
 * results window). Declarations stay in nmsearchresult.h, nmresultview.h and
 * nmresultitem.h.
 *
 * One translation unit, as in the vendor build: the three classes' functions interleave
 * in the vendor binary (0x42c9f8 up to NMResultItem::rename at 0x43be90, then the
 * NMResultItem destructors at 0x43c380).
 *
 * Function order: as in filebrowser.cpp, the definition order below was found by a
 * search over real compiles so that GCC 4.1's emitted order matches the vendor's address
 * order (67 of 70 functions in place). It is not the vendor's own source order, which is
 * not recoverable. Do not reorder: register allocation and scheduling tie-breaks of
 * every function in the unit depend on it.
 */

/* ---- from nmsearchresult ---- */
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
#include "nmresultview.h"
#include "nmresultitem.h"
#include "nmsearchresult.h"
#include "gbkstring.h"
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

/* ---- from nmresultview ---- */
/*
 * NMResultView -- see nmresultview.h. Bodies follow the vendor disassembly and decompile.
 *
 * Fixed sizes (window-size pass: do not change here): column 0 width is derived from the widget
 * width in resizeEvent (width - 1 - 2*lineWidth - col1 - col2 - 19); the "Name" and "Size"
 * columns are added with addColumn(-1 = width mode).
 *
 * RE (approximate):
 *   - setDir, lastDir: DECODED (fix pass round 4, vendor 0x42fb80/0x42f2b4) --
 *     setDir appends m_currentDir after the /dev check and returns (no +0xc8
 *     write, no navigation); lastDir value-removes the last history entry
 *     (QValueList<QString>::remove(const T&), the ASSERT "it.node != node" at
 *     qvaluelist.h:226). QStringList IS QValueList<QString> in Qt 2.3.10.
 *   - showFileMenu: DECODED (fix pass round 4, vendor 0x42dfe0): no current
 *     item -> no menu at all; files get Add to Documents + separator +
 *     (Open in <app> [AppLnk icon] | Run [loadPixmap of the item's own text,
 *     if executable]) + unconditional View as text [loadPixmap("txt")] +
 *     separator; both kinds get the common tail Rename/Cut/Copy/Paste/Change
 *     Permissions/Delete/separator/Select all/Deselect all, then popup at
 *     QCursor::pos(). The rename/paste/selectAll/deselectAll slots do not
 *     exist on the class -- their connects fail at run time in the vendor too.
 *   - chPerm: DECODED (fix pass round 4, vendor 0x431a88): the vendor's extra
 *     code is a dead list of the selected items' filePaths -- it is never
 *     read, the warning answer is ignored and there is no permission change
 *     anywhere; the confirmation below is behaviour-identical.
 *   - del: DECODED (fix pass round 6, vendor 0x439130, 3412 B): no-selection ->
 *     endDeleting + return; collect ALL selected paths first (QGArray list, the
 *     sibling walk tests the selected bit); per path system("/bin/rm -rf \"P\"")
 *     -- NO ";sync" here (that is NMFileView::del, a different function); on
 *     success removeItem(selectedItem()) (vtable slot 552) and CONTINUE; on
 *     failure: endDeleting (0x4398c4), warning(tr("Delete"), tr("Delete
 *     failed!"), tr("Ok"), null, null, 0, -1), then endDeleting AGAIN (0x439a44
 *     -- the failure path falls into it); the loop-end check (0x4396bc beq) also
 *     jumps to 0x439a44, so the success path emits endDeleting once.  The old
 *     "assumed emitted on success" note is now verified: it IS.
 */

#include <qpe/qcopenvelope_qws.h>
#include <qpe/mimetype.h>
#include <qpe/resource.h>
#include <qpopupmenu.h>
#include <qcursor.h>
#include <qregexp.h>
#include <qstringlist.h>

/* ---- from nmresultitem ---- */
/*
 * NMResultItem -- one row of the search-result list (NMResultView / NMSearchResult).
 *
 * Same family as NMFileItem: key, getFileType and launch are callee-identical to the
 * NMFileItem versions. The constructor is smaller (name and size columns, no disk-size
 * branches). privateLaunch is NMFileItem::privateLaunch without the _tnm_p branch, with the
 * install-loop banner (puts) and the reboot command "sync;reboot"; it reports through the
 * NMSearchResult owner. RE: see notes/15-rmanager.md.
 */

#include <qtextstream.h>
#include <qdatetime.h>
#include <qstring.h>
#include <qimage.h>
#include <qcstring.h>
#include <qapplication.h>
#include <qfile.h>
#include "noahhost.h"
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_ROOTFS
#include <qpe/noahfileops.h>
#endif
#include <string.h>
#include <math.h>

void NMResultView::updateDir()
{
}

void NMResultView::cancelMenuTimer()
{
}

// No out-of-line ~NMResultView: the vendor destructor is inline (2026-12-18;
// D1/D0 0x442054/0x441cac, next to its moc code, emitted on demand, and no D2).

// Dead vendor code (0x42ca08/0x42ca10/0x42ca18): stores only, never called.
void NMResultView::setShowHidden( bool hidden )
{
    m_showHidden = hidden;
}

void NMResultView::setShowSymlinks( bool symlinks )
{
    m_showSymlinks = symlinks;
}

void NMResultView::setShowThumbnails( bool thumbnails )
{
    m_showThumbnails = thumbnails;
}

void NMResultView::setMenuKeepsOpen( bool keepOpen )
{
    m_menuKeepsOpen = keepOpen;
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

void NMSearchResult::showTip( const QString & tip )
{
    m_pTip->show();
    m_pTip->setText( tip );
}

bool NMResultItem::rename( const QString & name )
{
    // Vendor 0x43be90: the upstream Opie FileItem::rename (filebrowser.cpp:162),
    // not NMFileItem's extended version (no leading-dot test, no replace prompt,
    // no sync; '$' is also forbidden).
    QString oldpath, newpath;

    if ( name.isEmpty() )
        return FALSE;

    if ( name.contains( QRegExp( "[/\\$\"\'\\*\\?]" ) ) )
        return FALSE;

    oldpath = fileInfo.filePath();
    newpath = fileInfo.dirPath() + "/" + name;

#ifdef NOAH_HOST_ROOTFS
    if ( noahRename( oldpath, newpath ) != 0 )
#else
    if ( ::rename( (const char *) oldpath, (const char *) newpath ) != 0 )
#endif
        return FALSE;
    else
        return TRUE;
}

// Dead vendor code: an unexported member at 0x43ad9c, the upstream Opie
// filebrowser FileItem::drawThumbnail (filebrowser.cpp:181). Nothing calls it
// (no GOT entry, call or vtable slot). It is reproduced because it was part of
// the vendor translation unit: its presence changes the call graph, and with
// it the order and code of the other functions (see the comment at the top of filebrowser.cpp). It
// accounts for the vendor imports Config::readNumEntry, DocLnk(QString), QImage,
// smoothScale, QPixmap(int,int,int,Optimization), convertFromImage,
// imageFormat, QPixmap::save, QDateTime::operator==, QFileInfo::dir/exists.
// The vendor runs the commands through local8Bit().
QPixmap NMResultItem::drawThumbnail( const QFileInfo & file )
{
    QString cacheDir = "/tmp/filebrowserThumbnailCache";
    QFileInfo cachedFile( cacheDir + file.filePath() );

    if ( cachedFile.exists() && cachedFile.lastModified() == file.lastModified() ) {
        QPixmap cachedImage( cachedFile.filePath() );
        return cachedImage;
    } else {
        QImage image( file.filePath() );

        // if inside of cache dir, don't render thumbnails! recursive error!
        if ( image.isNull() || file.filePath().contains( QRegExp( "^" + cacheDir ) ) ) {
            DocLnk doc( file.filePath() );
            return doc.pixmap();
        }
        Config cfg( "Filebrowser" );
        cfg.setGroup( "View" );
        int size;
        size = cfg.readNumEntry( "ThumbSize", 72 );
        QPixmap thumb( size, size );

        double scale = (double)image.height() / (double)image.width();
        int newHeight = int( size * scale );
        thumb.convertFromImage( image.smoothScale( size, newHeight ) );

#ifndef NOAH_HOST_ROOTFS                       /* dead code; no commands */
        if ( !cachedFile.dir().exists() ) {
            QString cmd = "/bin/mkdir -p \"" + cachedFile.dirPath() + "\"";
            system( cmd.local8Bit() );
        }

        if ( thumb.save( cachedFile.filePath(), QPixmap::imageFormat( file.filePath() ), 70 ) ) {
            // make thumbnail modify time the same as the image
            QString cmd = "/bin/touch -r \"" + file.filePath() + "\" " +
                "\"" + cachedFile.filePath() + "\"";
            system( cmd.local8Bit() );
        }
#endif

        return thumb;
    }
}

QString NMResultItem::sizeString( unsigned int size )
{
    // Same scaling as NMFileItem::sizeString; the size is taken as a signed int first and
    // negative values are corrected by 2^32 (vendor behaviour).
    double d = (double)(int)size;
    if ( (int)size < 0 )
        d += 4294967296.0;
    /* vendor: a flat "> limit" chain (c.lt.d each, so NaN ends in the B arm);
       each arm returns QString().sprintf(...) + "X" directly (no local, unlike
       NMFileItem::sizeString). Strings in vendor order G, M, K, B. */
    if ( d > 1073741824.0 )                       // > 1 GiB
        return QString().sprintf( "%.1f", d * 9.313225746154785e-10 ) + "G";
    if ( d > 1048576.0 )                          // > 1 MiB
        return QString().sprintf( "%.1f", d * 9.5367431640625e-07 ) + "M";
    if ( d > 1024.0 )
        return QString().sprintf( "%.1f", d * 9.765625e-04 ) + "K";
    return QString::number( d, 'g', 6 ) + "B";
}

void NMResultView::itemClicked( QListViewItem * item )
{
    qDebug( "#%s#\n", "void NMResultView::itemClicked(QListViewItem*)" );
    if ( item == 0 )
        return;
    if ( item == m_lastClicked ) {
        itemDblClicked( item );
        return;
    }
    NMResultItem * ri = (NMResultItem *) item;
    if ( ri->isDir() ) {
        qDebug( "emit clickDirItem(t->getFilePath());\n" );
        emit clickDirItem( ri->getFilePath() );
    } else {
        m_lastClicked = item;
    }
}

void NMResultView::keyReleaseEvent( QKeyEvent * e )
{
    // Enter / Return on a current item behaves like a double click.
    if ( e->key() == 0x1005 || e->key() == 0x1004 ) {
        if ( currentItem() != 0 )
            itemDblClicked( currentItem() );
    }
}

void NMResultView::itemDblClicked( QListViewItem * item )
{
    qDebug( "#%s#\n", "void NMResultView::itemDblClicked(QListViewItem*)" );
    if ( item == 0 )
        return;
    NMResultItem * ri = (NMResultItem *) item;
    if ( ri->isDir() ) {
        qDebug( "emit clickDirItem(t->getFilePath());\n" );
        emit clickDirItem( ri->getFilePath() );
    } else {
        if ( ri->launch() != -1 )
            return;
        QMessageBox::warning( this,
                              gbkString( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" ),   // 提示信息
                              gbkString( "\xb4\xcb\xce\xc4\xbc\xfe\xd4\xda\xb4\xcb\xb2\xbb\xc4\xdc\xb4\xf2\xbf\xaa!" ), // 此文件在此不能打开!
                              gbkString( "\xc8\xb7\xb6\xa8" ) );                     // 确定
    }
}

void NMResultView::run()
{
    // vendor 0x43a6e0: a tail call to NMResultItem::launch() (no NULL check)
    ( (NMResultItem *) currentItem() )->launch();
}

void NMResultView::del()
{
    // vendor 0x439130 (2026-12-18): only selectedItem()'s path is deleted --
    // there is no loop over the children (ours deleted every selected item
    // under multi-selection). cmd is declared up front and assigned. On a
    // failed rm: endDeleting, the warning (default QString::null buttons),
    // then the final endDeleting.
    QStringList paths;
    QString cmd;
    QListViewItem * item = selectedItem();
    if ( item == 0 ) {
        emit endDeleting();
        return;
    }
    paths.append( ( (NMResultItem *) item )->getFilePath() );
    for ( QStringList::Iterator p = paths.begin(); p != paths.end(); ++p ) {
#ifdef NOAH_HOST_ROOTFS
        if ( noahRemove( *p ) != 0 ) {
#else
        cmd = "/bin/rm -rf \"" + *p + "\"";
        if ( system( cmd.local8Bit().data() ) != 0 ) {
#endif
            emit endDeleting();
            QMessageBox::warning( this, tr( "Delete" ), tr( "Delete failed!" ), tr( "Ok" ) );
            break;
        }
        removeItem( selectedItem() );
#ifdef NOAH_HOST_ROOTFS
        noahForgetClick();
#endif
    }
    emit endDeleting();
}

int NMResultItem::launch()
{
    // Application association: $OPIEDIR/apps/resourcemanager.app, group MineType, keyed by
    // the lower-cased extension.
    // vendor 0x422e14 (2026-12-18): Config::File (a2 = 0) -- the path is
    // used literally (ours used Config::User, i.e. ~/Settings/<path>.conf,
    // so the association never loaded). The one-argument readEntryDirect (the
    // const overload, default QString::null); the launch is gated on
    // lnk.isValid() (mLinkFile at +64) -- NOT on the exec string, as ours
    // was (we returned -1 for a non-null empty exec and launched an invalid
    // link).
    QString opieDir( getenv( "OPIEDIR" ) );    // vendor: a named local (freed at the end)
    Config cfg( opieDir + "/apps/resourcemanager.app", Config::File );
    cfg.setGroup( QString( "MineType" ) );

    QString app = cfg.readEntryDirect( getFileType().lower() );

    if ( app.isNull() || app.isEmpty() )
        return privateLaunch();

    AppLnk lnk( QPEApplication::qpeDir() + app );
    if ( lnk.isValid() ) {
#ifdef NOAH_HOST_ROOTFS
        /* no launcher: started from here, if it is a native build */
        Global::terminate( &lnk );
        if ( !noahLaunch( lnk.exec(), fileInfo.filePath() ) )
            noahNotSupported( listView() );
#else
        Global::terminate( &lnk );
        QString cmd = QString( "%1######%2" ).arg( lnk.exec() ).arg( fileInfo.filePath() );
        Global::xxExecute( QTextCodec::codecForName( "gbk" )->toUnicode( cmd.local8Bit().data() ), QString::null );
#endif
        return 0;
    }
    return -1;
}

void NMSearchResult::insertItem( QString & name )
{
    QFileInfo fi( name );
    new NMResultItem( m_pView, fi );
}

NMResultItem::NMResultItem( QListView * parent, const QFileInfo & fi )
    : QListViewItem( parent ), fileInfo( fi )
{
    // Vendor 0x43835c (sizeString(unsigned int) here, unlike NMFileItem).
    setText( 0, fi.fileName() );
    if ( fi.isDir() )
        setText( 1, QString( "<DIR> " ) );
    else
        setText( 1, sizeString( fi.size() ) + " " );

    QString iconName;
    if ( fi.isDir() ) {
        if ( fi.filePath().right( 2 ).compare( QString( ".." ) ) == 0 )
            iconName = "UPDIRECT";
        else
            iconName = "FOLDER";
    } else {
        QString ext = fi.fileName();
        ext.remove( 0, ext.findRev( QChar( '.' ) ) + 1 );
        iconName = ext;
    }

    setPixmap( 0, NMFileTypeIconSet::Instance()->icon( iconName ) );
}

void NMResultView::parentDir()
{
    QString dir = m_currentDir + "./..";   // vendor: inline operator+ (copy, fromLatin1, +=)
    setDir( dir );
}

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

int NMResultItem::privateLaunch()
{
#ifdef NOAH_HOST_ROOTFS
    const QString noahType = getFileType().lower();
    if ( noahType == "_tnm_p" || noahType == "ipk" || noahType == "unipk" ) {
        noahNotSupported( listView() );
        return 0;
    }
    return -1;
#else
    // Package handling for the file types the vendor knows: ipk (ipkg-cl install) and unipk
    // (ipkg-cl remove for each listed package); no _tnm_p arm here.
    // Anything else returns -1.
    // Vendor shape (2026-12-19, from the Ghidra decompile and the
    // disassembly): getFileType().lower() is called again for each test;
    // one script QString is reused by assignment; every GBK string is
    // built at its use (gbkString); QMessageBox::warning uses its default
    // QString::null arguments. pclose(fp) runs even when popen failed
    // (pclose(NULL) at 0x4349a4 / 0x435a18, which crashes in glibc; vendor
    // quirk, reproduced).
    int flag;
    printf( "######%s######\n", "int NMResultItem::privateLaunch()" );
    system( "rm /tmp/ipkg_can_not_uninstall -f" );

    if ( getFileType().lower().compare( QString( "ipk" ) ) == 0 ) {
        // RE: owner window recovered as the list view's parent (see notes).
        NMSearchResult * owner = (NMSearchResult *) listView()->parent();
        owner->showTip( gbkString( "\xb0\xb2\xd7\xb0\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) ); // 安装中...\n请稍候..

        QString pkg = "";
        QString cmd = "mount -o remount rw /\n";
        cmd += QString( "mount -o remount rw /mnt/Data\n" );
        cmd += QString( "mount -o remount rw /mnt/ProgFS\n" );
        system( cmd.local8Bit().data() );

        cmd = QString( "ipkg-cl install %1  -force-overwrite 2>&1\n" ).arg( fileInfo.filePath(), 0 );
        // `line` lives outside the loop (line = buf); line/unused go out of
        // scope after the uninstall-file block (vendor dtor placement).
        flag = -1;
        {
        QString line;
        QString unused;   // dead vendor local (never read or written; ctor/dtor only)
        FILE * fp = popen( cmd.local8Bit().data(), "r" );
        if ( fp != 0 ) {
            char buf[132];
            bool first = TRUE;
            while ( fgets( buf, 0x82, fp ) != 0 ) {
                line = buf;
                line = line.left( line.length() - 1 );
                if ( first ) {
                    // The package name is the second space-separated word of the first line.
                    int i1 = line.find( QChar( ' ' ), 0, TRUE );
                    int i2 = line.find( QChar( ' ' ), i1 + 1, TRUE );
                    pkg = line.mid( i1 + 1, ( i2 - i1 ) - 1 );
                }
                if ( line.contains( "Successfully", TRUE ) != 0 )
                    flag = 0;
                QCopEnvelope env( QCString( "QPE/System" ), QCString( "setScreenSaverInterval(int)" ) );
                env << -1;
                puts( "############installing#####################" );
                qApp->processEvents();
                first = FALSE;
            }
        }
        pclose( fp );

        if ( flag == 0 ) {
            if ( QFile::exists( QString( "/tmp/ipkg_can_not_uninstall" ) ) == 0 ) {
                system( "rm /tmp/ipkg_can_not_uninstall -f" );
                cmd = QString( "mkdir -p %1\n" ).arg( gbkString( "/mnt/UsrDisk/\xb9\xa4\xbe\xdf" ), 0 );  // /mnt/UsrDisk/工具
                cmd += QString( "echo \"%1\" > %2/%3.unipk\n" ).arg( pkg, 0 )
                           .arg( gbkString( "/mnt/UsrDisk/\xb9\xa4\xbe\xdf" ), 0 )
                           .arg( gbkString( "\xd0\xb6\xd4\xd8" ) + pkg, 0 );                   // 卸载
                QString here = fileInfo.filePath();
                here = here.left( here.findRev( QChar( '/' ), -1, TRUE ) );
                cmd += QString( "echo \"%1\" > %2/%3.unipk\n" ).arg( pkg, 0 ).arg( here, 0 )
                           .arg( gbkString( "\xd0\xb6\xd4\xd8" ) + pkg, 0 );
                system( cmd.local8Bit().data() );
            }
        }
        }

        cmd = QString( "sync\n" );
        cmd += QString( "mount -o remount r /mnt/ProgFS\n" );
        cmd += QString( "mount -o remount r /mnt/Data\n" );
        cmd += QString( "mount -o remount r /\n" );
        system( cmd.local8Bit().data() );
        owner->hideTip();

        if ( flag == 0 ) {
            if ( QMessageBox::warning( 0,
                     gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                    // 信息提示
                     gbkString( "\xb0\xb2\xd7\xb0\xb3\xc9\xb9\xa6,\n\xcf\xb5\xcd\xb3\xd0\xe8\xd2\xaa\xd6\xd8\xc6\xf4\xd2\xd4\xca\xb9\xb0\xb2\xd7\xb0\xc9\xfa\xd0\xa7,\n\xca\xc7\xb7\xf1\xcf\xd6\xd4\xda\xd6\xd8\xc6\xf4?\n" ), // 安装成功,\n系统需要重启以使安装生效,\n是否现在重启?\n
                     gbkString( "\xca\xc7" ),                                             // 是
                     gbkString( "\xb7\xf1" ) ) == 0 )                                     // 否
                system( "sync;reboot" );
        } else {
            QMessageBox::warning( listView(),
                gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                    // 信息提示
                gbkString( "\xb0\xb2\xd7\xb0\xca\xa7\xb0\xdc!" ),                   // 安装失败!
                gbkString( "\xc8\xb7\xb6\xa8" ) );                                  // 确定
        }
        return flag;
    }

    if ( getFileType().lower().compare( QString( "unipk" ) ) != 0 )
        return -1;

    // unipk: remove every package listed in the file, one ipkg-cl remove per line.
    flag = -1;
    NMSearchResult * owner = (NMSearchResult *) listView()->parent();
    owner->showTip( gbkString( "\xd0\xb6\xd4\xd8\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) ); // 卸载中...\n请稍候..

    QFile file( fileInfo.filePath() );
    if ( file.open( IO_ReadOnly ) ) {
        {
            QString cmd = "mount -o remount rw /\n";
            cmd += QString( "mount -o remount rw /mnt/Data\n" );
            cmd += QString( "mount -o remount rw /mnt/ProgFS\n" );
            system( cmd.local8Bit().data() );

            QTextStream ts( &file );
            int counter = 1;
            QString line;
            // The exit test is QTextStream::atEnd() (inline: dev ? dev->atEnd()
            // : FALSE, the virtual QIODevice::atEnd). `s` is constructed per
            // line; the remove command reuses the script string.
            while ( !ts.atEnd() ) {
                line = ts.readLine();
                printf( "%3d: %s\n", counter, line.latin1() );

                QString s;
                QString unused;   // dead vendor local (per line, ctor/dtor only)
                cmd = QString( "ipkg-cl remove %1 2>&1\n" ).arg( line, 0 );
                FILE * fp = popen( cmd.local8Bit().data(), "r" );
                if ( fp == 0 ) {
                    flag = -1;
                } else {
                    char buf[132];
                    while ( fgets( buf, 0x82, fp ) != 0 ) {
                        s = buf;
                        s = s.left( s.length() - 1 );
                        if ( s.contains( "Successfully", TRUE ) != 0 )
                            flag = 0;
                        QCopEnvelope env( QCString( "QPE/System" ), QCString( "setScreenSaverInterval(int)" ) );
                        env << -1;
                        qApp->processEvents();
                    }
                }
                pclose( fp );
                if ( flag == 0 ) {
                    cmd = QString( "rm -f %1/%2.unipk\n" )
                              .arg( gbkString( "/mnt/UsrDisk/\xb9\xa4\xbe\xdf" ), 0 )   // /mnt/UsrDisk/工具
                              .arg( gbkString( "\xd0\xb6\xd4\xd8" ) + line, 0 );       // 卸载
                    cmd += QString( "rm -f %1\n" ).arg( fileInfo.filePath(), 0 );
                    system( cmd.local8Bit().data() );
                }
                counter++;
            }

            cmd = QString( "sync\n" );
            cmd += QString( "mount -o remount r /mnt/ProgFS\n" );
            cmd += QString( "mount -o remount r /mnt/Data\n" );
            cmd += QString( "mount -o remount r /\n" );
            system( cmd.local8Bit().data() );
            file.close();
        }
        owner->hideTip();
    } else {
        owner->hideTip();
    }

    if ( flag == 0 ) {
        if ( QMessageBox::warning( 0,
                 gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                    // 信息提示
                 gbkString( "\xd0\xb6\xd4\xd8\xb3\xc9\xb9\xa6,\n\xcf\xb5\xcd\xb3\xd0\xe8\xd2\xaa\xd6\xd8\xc6\xf4\xd2\xd4\xca\xb9\xd0\xb6\xd4\xd8\xc9\xfa\xd0\xa7,\n\xca\xc7\xb7\xf1\xcf\xd6\xd4\xda\xd6\xd8\xc6\xf4?\n" ), // 卸载成功,\n系统需要重启以使卸载生效,\n是否现在重启?\n
                 gbkString( "\xca\xc7" ),
                 gbkString( "\xb7\xf1" ) ) == 0 )
            system( "sync;reboot" );
    } else {
        QMessageBox::warning( listView(),
            gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                            // 信息提示
            gbkString( "\xd0\xb6\xd4\xd8\xca\xa7\xb0\xdc!" ),                           // 卸载失败!
            gbkString( "\xc8\xb7\xb6\xa8" ) );                                          // 确定
    }
    return flag;
#endif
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
#ifndef NOAH_NO_SYNC                           /* host builds: no FS flush */
    system( "sync" );
#endif
}

void NMResultView::chPerm()
{
    // RE: the answer is ignored (no chmod, no refresh). `cmd` is an unused vendor local.
    NMResultItem * i;
    QStringList fl;
    QString cmd;

    if ( ( i = (NMResultItem *) firstChild() ) == 0 )
        return;

    while ( i ) {
        if ( i->isSelected() ) {
            fl += i->getFilePath();
        }
        i = (NMResultItem *) i->nextSibling();
    }
    if ( fl.count() < 1 )
        return;
    QMessageBox::warning( this, tr( "Change permissions" ),
                          tr( "Are you sure?" ), tr( "Yes" ), tr( "No" ) );
}


// No out-of-line ~NMResultItem: the vendor destructor is implicit (2026-12-18;
// D1/D0 0x43c3ec/0x43c380, emitted on demand, and no D2).

QString NMResultItem::key( int column, bool ascending ) const
{
    // vendor 0x430944 (same form as NMFileItem::key): a scratch QString (tmp, the sprintf target) and the two
    // one-character direction prefixes (QChar row 0; cell 0x00 or 0xff).
    // The "special"/".." directory keys group as s1 + ( ... ) -- vendor form.
    QString tmp, s1, s2;
    s1 = QChar( (uchar)( ascending ? 0x00 : 0xff ) );
    s2 = QChar( (uchar)( ascending ? 0xff : 0x00 ) );

    if ( fileInfo.isDir() ) {
        if ( column == 0 ) {
            // ".." (up) and the user disk sort ahead of the other directories.
            if ( fileInfo.filePath().right( 2 ).compare( QString( ".." ) ) == 0
                 || fileInfo.filePath().compare( QString( "/mnt/UsrDisk" ) ) == 0 )
                return s1 + ( s1 + s1 + text( 0 ).lower() );
            else
                return s1 + s1 + s2 + text( 0 ).lower();
        } else if ( column == 1 ) {
            if ( fileInfo.filePath().right( 2 ).compare( QString( ".." ) ) == 0 )
                return s1 + ( s1 + s1 + tmp.sprintf( "%08d", fileInfo.size() ) );
            else
                return s1 + s1 + s2 + tmp.sprintf( "%08d", fileInfo.size() );
        } else {
            return s1 + s2 + text( column ).lower();
        }
    } else {
        if ( column == 1 )
            return s1 + s2 + s2 + tmp.sprintf( "%08d", fileInfo.size() );
        else
            return s1 + s2 + s2 + text( column ).lower();
    }
}

NMResultView::NMResultView( const QString & dir, QWidget * parent, const char * name,
                            bool hidden, bool symlinks, bool thumbnails )
    : QListView( parent, name ),
      // vendor 0x4301d4: the members are set in the initialiser list (their
      // stores are scheduled before m_nameFilter's construction).
      // m_reserved (+0xd8) is never written by the vendor ctor.
      m_lastClicked( 0 ), m_showHidden( hidden ), m_showSymlinks( symlinks ),
      m_showThumbnails( thumbnails ), m_menuKeepsOpen( FALSE )
{
    (void)dir;

    setShowSortIndicator( TRUE );
    addColumn( tr( "Name" ), -1 );
    addColumn( tr( "Size" ), -1 );
    setColumnWidthMode( 0, Manual );
    setColumnAlignment( 1, AlignRight );
    connect( this, SIGNAL( clicked(QListViewItem*) ), this, SLOT( itemClicked(QListViewItem*) ) );
    connect( this, SIGNAL( doubleClicked(QListViewItem*) ), this, SLOT( itemDblClicked(QListViewItem*) ) );
    connect( this, SIGNAL( selectionChanged() ), this, SLOT( cancelMenuTimer() ) );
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

void NMSearchResult::setDir( const QString & dir )
{
    m_pView->setDir( dir );
}

void NMResultView::setDir( const QString & dir )
{
    if ( dir.startsWith( QString( "/dev" ) ) ) {
        QMessageBox::warning( this, tr( "File Manager" ),
                              tr( "Can't show /dev/ directory." ), tr( "&Ok" ) );
        return;
    }
    // RE vendor 0x42fb80 (fully decoded, fix pass round 4): append(m_currentDir)
    // and RETURN.  The vendor never writes +0xc8 (the append value is loaded
    // from 200(s8) at 0x42fe40; no store to it exists in the function, which
    // ends at 0x42fe9c) and never navigates -- m_currentDir is invariant after
    // construction.  The old code wrote m_currentDir = dir; the slots are not
    // connected in either build (unobservable), but the vendor form is kept.
    m_dirHistory.append( m_currentDir );
}

void NMResultView::copy()
{
    // vendor 0x42fa60: same loop shape as cut()
    NMResultItem * it = (NMResultItem *) firstChild();
    if ( !it ) return;
    do {
        if ( it->isSelected() ) {
            emit fileChanged( TreatCopy, it->getFilePath() );
            return;
        }
        it = (NMResultItem *) it->nextSibling();
    } while ( it );
}

void NMResultView::cut()
{
    // vendor 0x42f970: an NMResultItem* iterator, null test then a do/while
    // (the loop shape is what makes the code identical; behaviour: the first
    // selected item is emitted, nothing else).
    NMResultItem * it = (NMResultItem *) firstChild();
    if ( !it ) return;
    do {
        if ( it->isSelected() ) {
            emit fileChanged( TreatCut, it->getFilePath() );
            return;
        }
        it = (NMResultItem *) it->nextSibling();
    } while ( it );
}

void NMResultView::viewAsText()
{
    // Vendor 0x42f7fc: no null check on currentItem() (vendor quirk, reproduced).
    NMResultItem * ri = (NMResultItem *) currentItem();
#ifndef __mips__
    if ( !ri )
        return;
#endif
    QCopEnvelope env( QCString( "QPE/Application/textedit" ), QCString( "setDocument(QString)" ) );
    env << ri->getFilePath();
}

void NMResultView::lastDir()
{
    // RE vendor 0x42f2b4 (fully decoded, fix pass round 4): the removal is the
    // QValueList VALUE overload -- remove( last() ) -- the same shape as
    // NMFileView::lastDir (eq loop + dead ASSERT "it.node != node",
    // qvaluelist.h:226, at 0x42f620/0x42f780) MINUS the generateDir: no
    // navigation, no +0xc8 write, no dirChanged.  The old code popped exactly
    // one node via fromLast() and wrote m_currentDir back; the slots are not
    // connected in either build (unobservable), but the vendor form is kept.
    // The vendor still copies last() into a local that is never used (the
    // generateDir( dir ) argument of the NMFileView version, minus the call).
    if ( m_dirHistory.isEmpty() )
        return;
    QString dir = m_dirHistory.last();
    m_dirHistory.remove( m_dirHistory.last() );
}

void NMResultView::addToDocuments()
{
    // vendor (decoded 2026-12-18): no null check on currentItem() (vendor
    // quirk, reproduced); the link name is the item's column-0 text with
    // everything from the first '.' removed -- not the full file path as
    // we had -- and the QRegExp is a temporary of its own statement.
    NMResultItem * item = (NMResultItem *) currentItem();
    DocLnk lnk;
#ifndef __mips__
    if ( !item )
        return;
#endif
    QString name = item->text( 0 );
    name.replace( QRegExp( "\\..*", TRUE, FALSE ), QString( "" ) );
    lnk.setName( name );
    lnk.setFile( item->getFilePath() );
    lnk.writeLink();
}

void NMResultView::showFileMenu()
{
    // RE vendor 0x42dfe0 (decoded, fix pass round 4): no current item -> NOTHING
    // happens; 0x42e028 jumps straight to the epilogue (the old code built and
    // popped a Select all/Deselect all menu, and the vendor creates the
    // QPopupMenu only after the item check).
    QListViewItem * item = currentItem();
    if ( !item )
        return;
    QPopupMenu * menu = new QPopupMenu( this );
    NMResultItem * ri = (NMResultItem *) item;
    if ( !ri->isDir() ) {
        menu->insertItem( tr( "Add to Documents" ), this, SLOT( addToDocuments() ) );
        menu->insertSeparator();
    }
    // RE 0x42e09c/0x42e0f8: the MimeType and its application() are computed
    // for BOTH paths -- the dir result is dead (0x42e124 discards it);
    // reproduced as found. MimeType has no dtor in the class (qpe/mimetype.h).
    MimeType mt( ri->getFilePath() );
    const AppLnk * app = mt.application();
    if ( !ri->isDir() ) {
        if ( app ) {
            // RE 0x42e168: the label copies AppLnk::mName (+0x4, after the
            // vptr) -- the inlined name() accessor -- then latin1()s the
            // COMBINED string and tr()s THAT runtime string (0x42e1b8/0x42e1d0).
            menu->insertItem( QIconSet( app->pixmap() ),
                              tr( ( "Open in " + app->name() ).latin1() ),
                              this, SLOT( run() ) );
        } else if ( ri->isExecutable() ) {
            // RE 0x42ee2c: the Run icon is loadPixmap of the item's OWN
            // column-0 text -- reproduced as found (usually a null pixmap).
            menu->insertItem( QIconSet( Resource::loadPixmap( ri->text( 0 ) ) ),
                              tr( "Run" ), this, SLOT( run() ) );
        }
        // RE 0x42e2dc: "View as text" is UNCONDITIONAL for files -- the "txt"
        // string at 0x444b10 is the PIXMAP name (loadPixmap), not an extension
        // test; the old code gated the item on the file type.
        menu->insertItem( QIconSet( Resource::loadPixmap( "txt" ) ),
                          tr( "View as text" ), this, SLOT( viewAsText() ) );
        menu->insertSeparator();
    }
    // Common tail (dirs jump here at 0x42e454; files fall through after the
    // separator at 0x42e43c). The rename/paste/selectAll/deselectAll slots do
    // not exist on NMResultView -- their connects fail at run time exactly as
    // in the vendor (SLOT(a) expands to "1a...", qobjectdefs.h:106, matching
    // the vendor's literal "1rename()" strings).
    menu->insertItem( tr( "Rename" ), this, SLOT( rename() ) );
    menu->insertItem( QIconSet( Resource::loadPixmap( "cut" ) ), tr( "Cut" ), this, SLOT( cut() ) );
    menu->insertItem( QIconSet( Resource::loadPixmap( "copy" ) ), tr( "Copy" ), this, SLOT( copy() ) );
    menu->insertItem( QIconSet( Resource::loadPixmap( "paste" ) ), tr( "Paste" ), this, SLOT( paste() ) );
    menu->insertItem( tr( "Change Permissions" ), this, SLOT( chPerm() ) );
    menu->insertItem( QIconSet( Resource::loadPixmap( "close" ) ), tr( "Delete" ), this, SLOT( del() ) );
    menu->insertSeparator();
    menu->insertItem( tr( "Select all" ), this, SLOT( selectAll() ) );
    menu->insertItem( tr( "Deselect all" ), this, SLOT( deselectAll() ) );
    menu->popup( QCursor::pos() );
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

void NMSearchResult::cleanUp()
{
#ifdef NOAH_HOST_ROOTFS
    noahRemove( "/tmp/filebrowserThumbnailCache" );
#else
    QString cmd = QString( "rm -rf /tmp/filebrowserThumbnailCache" );
    system( cmd.local8Bit().data() );
#endif
}

void NMSearchResult::procDirItem( QString dir )
{
    qDebug( "#%s#\n", "void NMSearchResult::procDirItem(QString)" );
    emit clickDirItem( dir );
    close( FALSE );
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

bool NMResultItem::isLib()
{
    // upstream Opie FileItem::isLib form (filebrowser.cpp:143)
    if ( !qstrncmp( "lib", fileInfo.baseName(), 3 ) &&
         ( fileInfo.extension().contains( "so" ) ||
           fileInfo.extension().contains( "a" ) ) )
        return TRUE;
    else
        return FALSE;
}

QString NMResultItem::getFileDate()
{
    QDate d = fileInfo.lastModified().date();
    QString s;
    return s.sprintf( "%4d-%02d-%02d", d.year(), d.month(), d.day() );
}

QString NMResultItem::getFileType()
{
    QString t = fileInfo.fileName();
    t.remove( 0, t.findRev( QChar( '.' ) ) + 1 );
    return t;
}

// Dead vendor code: getFileSize (0x42cee8), getFileDate (0x42d0b8), isLib
// (0x42d228) and rename (0x43be90) exist in the vendor unit (the first two as in
// NMFileItem, the last two in the upstream Opie form), but nothing calls them (unexported, no GOT/call/vtable use).
// Reproduced because they were part of the vendor translation unit (see
// the comment at the top of this file).
unsigned int NMResultItem::getFileSize()
{
    return fileInfo.size();
}

#ifdef NOAH_HOST_RESIZE
/* as NMFileBrowser's */
void NMSearchResult::resizeEvent( QResizeEvent * e )
{
    NMQDialog::resizeEvent( e );
    m_pTitle->setMinimumWidth( 0 );
    m_pTitle->setMaximumWidth( QMAX( width() - 30, 0 ) );
    m_pTip->move( ( width() - m_pTip->width() ) / 2,
                  ( height() - 14 - m_pTip->height() ) / 2 );
}
#endif

void NMResultView::resizeEvent( QResizeEvent * e )
{
    // Column 0 takes the rest of the width (vendor: crect right-left, then frame, columns, 19).

    setColumnWidth( 0, width() - lineWidth() * 2 - columnWidth( 1 ) - columnWidth( 2 ) - 20 );
    QListView::resizeEvent( e );
#ifdef NOAH_HOST_RESIZE
    if ( e->size().width() != e->oldSize().width() )
        triggerUpdate();        /* the contents' width, for the scroll bar */
#endif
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

void NMResultView::contentsMousePressEvent( QMouseEvent * e )
{
    QListView::contentsMousePressEvent( e );
}

void NMResultView::contentsMouseReleaseEvent( QMouseEvent * e )
{
    QListView::contentsMouseReleaseEvent( e );
}

void NMSearchResult::pcmciaMessage( const QCString &, const QByteArray & )
{
}

void NMSearchResult::setNameFilter( const QString & nameFilter )
{
    m_pView->setNameFilter( nameFilter );
}

void NMResultView::setNameFilter( const QString & nameFilter )
{
    m_nameFilter = nameFilter;
}

bool NMSearchResult::isSelected( const QListViewItem * item ) const
{
    return m_pView->isSelected( item );
}

QListViewItem * NMSearchResult::selectedItem() const
{
    return m_pView->selectedItem();
}

bool NMSearchResult::isMultiSelection() const
{
    return m_pView->isMultiSelection();
}

QString NMSearchResult::cd()
{
    return m_pView->cd();
}

QString NMSearchResult::nameFilter() const
{
    return m_pView->nameFilter();
}

QString NMResultView::nameFilter() const
{
    return m_nameFilter;
}

void NMSearchResult::closeEvent( QCloseEvent * e )
{
    reject();       // vendor: virtual call through vtable slot 102 (QDialog::reject)
    emit lostFocus();
    QDialog::closeEvent( e );
}

// Dead vendor code: forwarders to m_pView like NMFileBrowser's (0x42cba8,
// 0x42cc80..0x42cdc0, 0x430064); nothing calls them. They are why the vendor
// exports NMResultView::nameFilter/setNameFilter.
QListViewItem * NMSearchResult::firstChild() const
{
    return m_pView->firstChild();
}

void NMSearchResult::selectedFirstItem()
{
    m_pView->setCurrentItem( m_pView->firstChild() );
    m_pView->setSelected( m_pView->firstChild(), TRUE );
}

void NMSearchResult::hideTip()
{
    m_pTip->hide();
}

#include "nmresultview.moc"
#include "nmsearchresult.moc"
