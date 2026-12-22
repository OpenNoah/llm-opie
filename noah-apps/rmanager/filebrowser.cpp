/*
 * filebrowser.cpp -- NMFileView, NMFileBrowser and NMFileItem (rmanager, NP1501 file
 * manager). Declarations stay in nmfileview.h, nmfilebrowser.h and nmfileitem.h.
 *
 * One translation unit, as in the vendor build (and as in Opie's filebrowser.cpp, which
 * this code derives from): the three classes' functions interleave in the vendor binary
 * (0x40e2e0 up to NMFileView::paste at 0x424184).
 *
 * Function order: GCC 4.1 at -O2 emits a unit's functions in reverse postorder of the
 * call graph, walked from the newest node, and the register-allocation and scheduling
 * tie-breaks of every function depend on what was compiled before it. The definition
 * order below was found by a search over real compiles so that the emitted order matches
 * the vendor's address order as closely as possible (69 of 75 functions in place; the rest
 * are positioned by the inliner's clone order, which the definition order cannot move).
 * It is not the vendor's own source order, which is not recoverable. Do not reorder.
 */

/* ---- from nmfileview ---- */
/*
 * NMFileView -- see nmfileview.h.
 *
 * Reconstructed from the vendor disassembly and decompile. Literal strings and command
 * templates are the vendor's (GBK-decoded at use). Approximate parts are marked RE: the
 * paste/delete/chPerm/search/new-folder dialog wiring and the context menu.
 *
 * Fixed sizes (window-size pass: do not change here): columns Name (width mode manual),
 * Size (alignment right); for the /mnt root the vendor uses fixed column widths 240/60 and
 * 170/60/80 (approximate).
 */
#include "nmfileview.h"
#include "gbkstring.h"
#include "nmfileitem.h"
#include "nmfilerename.h"
#include "nmdirectorycreate.h"
#include "nmfilesearch.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpopupmenu.h>
#include <qcursor.h>
#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <qpe/applnk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <sys/stat.h>
#include "noahhost.h"
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_ROOTFS
#include <qpe/noahfileops.h>
#endif
#ifdef NOAH_HOST_ROOTFS
#include <errno.h>
#include <qsocketnotifier.h>
#endif

/* ---- from nmfilebrowser ---- */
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
#include "nmfiletypeiconset.h"
#include "nmshiftlabel.h"
#include "nmtitlebuttonsinterface.h"

#include <qpe/config.h>
#include <qapplication.h>
#include <qevent.h>
#include <qfontmetrics.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qcolor.h>
#include <qlayout.h>

/* ---- from nmfileitem ---- */
/*
 * NMFileItem -- see nmfileitem.h.
 *
 * Constructor, getFileSize, getFileType, isLib, getFileDate and sizeString follow the vendor
 * code (disassembly checked: callee sequence and constants). Remaining methods are marked
 * with RE: where they are approximate.
 */

#include <qdatetime.h>
#include <qstring.h>
#include <qimage.h>
#include <qcstring.h>
#include <qtextstream.h>
#include <qstack.h>

// No out-of-line ~NMFileItem: the vendor destructor is implicit (2026-12-18;
// D1/D0 0x42666c/0x426600, emitted on demand, and no D2).

NMFileView * NMFileBrowser::fileView = 0;

// RE vendor 0x419468 (decoded, fix pass round 6): the SIGRTMIN+1 handler init
// installs is a REAL function, not SIG_IGN -- the old note missed the delay-slot
// store in init (the handler address 0x419468 is loaded at 0x41b230 and stored
// to sa_handler via the sigemptyset-call delay slot at 0x41b238; sa_flags =
// SA_SIGINFO (8) goes in via the __libc_current_sigrtmin-call delay slot at
// 0x41b250).  The handler (0x419468, 0x34 B) loads the static fileView and,
// when non-null, tail-calls NMFileView::updateDir() -- a directory-change
// notification refreshes the file list.  Its SA_SIGINFO arguments are ignored,
// like the vendor's.
#ifdef NOAH_HOST_ROOTFS
/* Host builds: the handler only writes to a pipe, and the event loop
 * refreshes the list (the vendor's rebuilds it inside the signal handler,
 * wherever the program was).  Not while a dialog, or the progress tip of
 * a delete or paste to come, relies on the selection. */
static int noahDirPipe[2] = { -1, -1 };

static void dirChangedSignal( int, siginfo_t *, void * )
{
    const int e = errno;
    write( noahDirPipe[1], "", 1 );
    errno = e;
}

class NoahDirNotifier : public QSocketNotifier
{
public:
    NoahDirNotifier( int fd, QObject * parent )
        : QSocketNotifier( fd, QSocketNotifier::Read, parent ) {}
protected:
    bool event( QEvent * e )
    {
        if ( e->type() != QEvent::SockAct && e->type() != QEvent::Timer )
            return QSocketNotifier::event( e );
        killTimers();
        char buf[64];
        while ( read( noahDirPipe[0], buf, sizeof( buf ) ) > 0 )
            ;
        NMFileBrowser * w = (NMFileBrowser *) parent();
        if ( w->noahBusy() )
            startTimer( 300 );
        else if ( NMFileBrowser::fileView != 0 )
            NMFileBrowser::fileView->updateDir();
        return TRUE;
    }
};
#else
static void dirChangedSignal( int, siginfo_t *, void * )
{
    if ( NMFileBrowser::fileView != 0 )
        NMFileBrowser::fileView->updateDir();
}
#endif

// Dead vendor code: an unexported member at 0x414b4c, the upstream Opie
// filebrowser FileItem::drawThumbnail (filebrowser.cpp:181). Nothing calls it
// (no GOT entry, call or vtable slot). It is reproduced because it was part of
// the vendor translation unit: its presence changes the call graph, and with
// it the order and code of the other functions (see the comment at the top of this file). It
// accounts for the vendor imports Config::readNumEntry, DocLnk(QString), QImage,
// smoothScale, QPixmap(int,int,int,Optimization), convertFromImage,
// imageFormat, QPixmap::save, QDateTime::operator==, QFileInfo::dir/exists.
// The vendor runs the commands through local8Bit().
QPixmap NMFileItem::drawThumbnail( const QFileInfo & file )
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

// Dead vendor code: NMFileView::copyFile (0x40e7d8, exported, never called),
// the upstream Opie FileView::copyFile (filebrowser.cpp:487). Reproduced for
// the same reason as NMFileItem::drawThumbnail.
bool NMFileView::copyFile( const QString & dest, const QString & src )
{
    char bf[ 50000 ];
    int  bytesRead;
    bool success = TRUE;
    struct stat status;

    QFile s( src );
    QFile d( dest );

    if ( s.open( IO_ReadOnly | IO_Raw ) &&
         d.open( IO_WriteOnly | IO_Raw ) ) {
        while ( ( bytesRead = s.readBlock( bf, sizeof( bf ) ) ) == sizeof( bf ) ) {
            if ( d.writeBlock( bf, sizeof( bf ) ) != sizeof( bf ) ) {
                success = FALSE;
                break;
            }
        }
        if ( success && ( bytesRead > 0 ) ) {
            d.writeBlock( bf, bytesRead );
        }
    } else {
        success = FALSE;
    }

    // Set file permissions
    if ( stat( (const char *) src, &status ) == 0 ) {
        chmod( (const char *) dest, status.st_mode );
    }

    return success;
}

// No out-of-line ~NMFileView: the vendor destructor is implicit (2026-12-18).
// Its D1/D0 are emitted on demand next to the moc code (0x43eb64/0x43ef40)
// and it has no D2; an out-of-line empty body would add a D2 that, like the
// libnmui copy, gets exported.

void NMFileView::setShowHidden( bool hidden )
{
    // Audit 2026-12-15: the vendor stores only (8 bytes; no updateDir -- the
    // refresh happens elsewhere). Ours used to tail-call updateDir().
    m_showHidden = hidden;
}

void NMFileView::setShowSymlinks( bool symlinks )
{
    // Audit 2026-12-15: the vendor stores only (no updateDir).
    m_showSymlinks = symlinks;
}

void NMFileView::setShowThumbnails( bool thumbnails )
{
    m_showThumbnails = thumbnails;
}

void NMFileView::setMenuKeepsOpen( bool keepOpen )
{
    m_menuKeepsOpen = keepOpen;
}

void NMFileBrowser::changeCaption( const QString & caption )
{
    setCaption( caption );
}

void NMFileBrowser::dirSelected( int )
{
}

int NMFileBrowser::GetButtonIntervalWidth( WindowDecorationInterface::Button )
{
    return 2;   // vendor 0x40e320: li v0,2 (ours returned 0)
}

void NMFileBrowser::setMultiSelection( bool )
{
    // vendor 0x40e328 is an empty body (`jr ra`): the flag is NOT forwarded
    // to the view (2026-12-18; ours called fileView->setMultiSelection).
    // isMultiSelection() does read the view.
}

// NMFileBrowser::toRootDir is a pure signal in the vendor (emitter 0x43d6c0);
// the old "fileView->toRootDir()" forward was ours (and impossible: Qt2 signals
// are protected).

void NMFileBrowser::showTip( const QString & tip )
{
    m_pTip->show();
    m_pTip->setText( tip );
}

void NMFileView::itemClicked( QListViewItem * item )
{
    // RE: not instruction-identical (same behaviour): block order and registers
    // of the QString temporaries.
    // Vendor 0x423ca4 -- no qDebug (ours had one). First tap on an item only
    // RECORDS it (m_pLastClicked); the second tap on the same item launches via
    // itemDblClicked. Directory entries for "..", /mnt/UsrDisk and /mnt/mmc
    // navigate immediately (setDir) WITHOUT being recorded as last-clicked.
    if ( item == 0 )
        return;
    if ( item == m_pLastClicked ) {
        itemDblClicked( item );
        return;
    }
    NMFileItem * fi = (NMFileItem *) item;
    // vendor: getFilePath() again for each test, compare(QString(...)) == 0
    if ( fi->isDir()
         && ( fi->getFilePath().right( 2 ).compare( QString( ".." ) ) == 0
              || fi->getFilePath().compare( QString( "/mnt/UsrDisk" ) ) == 0
              || fi->getFilePath().compare( QString( "/mnt/mmc" ) ) == 0 ) ) {
        setDir( fi->getFilePath() );
        return;
    }
    m_pLastClicked = item;
}

void NMFileView::keyReleaseEvent( QKeyEvent * e )
{
    if ( e->key() == 0x1005 || e->key() == 0x1004 ) {
        // Audit 2026-12-15: the vendor opens a directory (setDir), or opens an
        // already-selected file; an UNSELECTED file is only selected
        // (setSelected(TRUE)), not launched. Ours always called itemDblClicked.
        // Vendor form (2026-12-18): currentItem() is called again at each use.
        if ( currentItem() == 0 )
            return;
        NMFileItem * ci = (NMFileItem *) currentItem();   // one call for isDir and the path
        if ( ci == 0 )      // vendor 0x423b70: the second call is null-checked too
            return;
        if ( ci->isDir() )
            setDir( ci->getFilePath() );
        else if ( currentItem()->isSelected() )
            itemDblClicked( currentItem() );
        else
            currentItem()->setSelected( TRUE );
    }
}

void NMFileView::itemDblClicked( QListViewItem * item )
{
    // Vendor 0x4236b0 -- no qDebug (ours had one).
    if ( item == 0 )
        return;
    NMFileItem * fi = (NMFileItem *) item;
    if ( fi->isDir() ) {
        setDir( fi->getFilePath() );
    } else {
        if ( fi->launch() != -1 )
            return;
        QMessageBox::warning( this,
                              gbkString( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" ),   // 提示信息
                              gbkString( "\xb4\xcb\xce\xc4\xbc\xfe\xd4\xda\xb4\xcb\xb2\xbb\xc4\xdc\xb4\xf2\xbf\xaa!" ), // 此文件在此不能打开!
                              gbkString( "\xc8\xb7\xb6\xa8" ) );                     // 确定
    }
}

void NMFileView::run()
{
    // Vendor 0x423670: no null check -- launch() on a null item if nothing is
    // current (vendor quirk, reproduced).
#ifndef __mips__
    if ( !currentItem() )
        return;
#endif
    ( (NMFileItem *) currentItem() )->launch();
}

int NMFileItem::launch()
{
    // RE: not instruction-identical (same behaviour): the place of the `return -1` block.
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

bool NMFileItem::rename( const QString & name )
{
    // Vendor 0x41d7b4. Return values, verified in the disassembly (CORRECTED
    // 2026-12-19 -- the older notes claimed non-zero "scratch register" returns,
    // but each of these paths loads 0 in a branch delay slot):
    //   empty name, forbidden characters, leading dot, rename(2) failure -> FALSE
    //   (so endRenaming() shows "Rename failed!"); 否/escape at the replace
    //   prompt -> TRUE (silent no-op); success -> /bin/sync, TRUE.
    QString oldPath;
    QString newPath;
    if ( name.isEmpty() )            // vendor reads name.d->len == 0 (0x41d830)
        return FALSE;

    // Characters that are not allowed in a file name: / " ' * ?
    if ( name.contains( QRegExp( "[/\"'\\*\\?]", TRUE, FALSE ) ) )
        return FALSE;

    if ( name.startsWith( QString( "." ) ) )
        return FALSE;

    oldPath = fileInfo.filePath();
    newPath = fileInfo.dirPath( FALSE ) + "/" + name;

    if ( QFile::exists( newPath ) ) {
        // "File name in use, replace?" -- parent = 0 (NMFileItem is not a QWidget).
        if ( QMessageBox::warning( 0,
                                   gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),   // 信息提示
                                   gbkString( "\xce\xc4\xbc\xfe\xd6\xd8\xc3\xfb,\xc8\xb7\xb6\xa8\xcc\xe6\xbb\xbb?" ), // 文件重名,确定替换?
                                   gbkString( "\xca\xc7" ),     // 是
                                   gbkString( "\xb7\xf1" ) )    // 否
             != 0 )
            return TRUE;
    }

#ifdef NOAH_HOST_ROOTFS
    if ( noahRename( oldPath, newPath ) != 0 ) {
#else
    if ( ::rename( oldPath.local8Bit().data(), newPath.local8Bit().data() ) != 0 ) {
#endif
        perror( "rename\n" );
        return FALSE;
    }
#ifndef NOAH_NO_SYNC                           /* host builds: no FS flush */
    system( "/bin/sync" );
#endif
    return TRUE;
}

int NMFileItem::privateLaunch()
{
#ifdef NOAH_HOST_ROOTFS
    const QString noahType = getFileType().lower();
    if ( noahType == "_tnm_p" || noahType == "ipk" || noahType == "unipk" ) {
        noahNotSupported( listView() );
        return 0;
    }
    return -1;
#else
    // Package handling for the file types the vendor knows: _tnm_p (unpack and run
    // install.sh), ipk (ipkg-cl install), unipk (ipkg-cl remove for each listed package).
    // Anything else returns -1.
    // Vendor shape (2026-12-19, from the Ghidra decompile and the
    // disassembly): getFileType().lower() is called again for each test;
    // one script QString is reused by assignment; every GBK string is
    // built at its use (gbkString); QMessageBox::warning uses its default
    // QString::null arguments. pclose(fp) runs even when popen failed
    // (pclose(NULL) at 0x420f9c / 0x4220c8, which crashes in glibc; vendor
    // quirk, reproduced).
    int flag;
    printf( "######%s######\n", "int NMFileItem::privateLaunch()" );
    system( "rm /tmp/ipkg_can_not_uninstall -f" );

    if ( getFileType().lower().compare( QString( "_tnm_p" ) ) == 0 ) {
        // the directory literal is re-constructed at each use
        QString cmd = QString( "rm -rf %1 \n" ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 );
        cmd += QString( "mkdir -p %1 \n" ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 );
        cmd += QString( "tar -zxvf %1 -C %2 \n" ).arg( fileInfo.filePath(), 0 ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 );
        cmd += QString( "chmod 777 %1%2 \n" ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 ).arg( QString( "install.sh" ), 0 );
        cmd += QString( "%1%2 \n" ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 ).arg( QString( "install.sh" ), 0 );
        cmd += QString( "rm -rf %1 \n" ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 );
        system( cmd.local8Bit().data() );
        return 0;
    }

    if ( getFileType().lower().compare( QString( "ipk" ) ) == 0 ) {
        // RE: owner window recovered as the list view's parent (see notes).
        NMFileBrowser * owner = (NMFileBrowser *) listView()->parent();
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
                system( "sync;sleep 2;reboot" );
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
    NMFileBrowser * owner = (NMFileBrowser *) listView()->parent();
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
            system( "sync;sleep 2;reboot" );
    } else {
        QMessageBox::warning( listView(),
            gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                            // 信息提示
            gbkString( "\xd0\xb6\xd4\xd8\xca\xa7\xb0\xdc!" ),                           // 卸载失败!
            gbkString( "\xc8\xb7\xb6\xa8" ) );                                          // 确定
    }
    return flag;
#endif
}

void NMFileView::endRenaming()
{
    // Vendor 0x41e218. Cancelled (result != Accepted): restore the selection state
    // saved by rename() (QListView::setSelected(item,bool), vtable slot 149). The
    // vendor does NOT compare the new name with the old one -- rename() is always
    // called; there is NO updateDir() here.
    if ( m_pRename == 0 || m_itemToRename == 0 )
        return;
    if ( m_pRename->result() != QDialog::Accepted )
        setSelected( m_itemToRename, m_savedSelected );
    else if ( !m_itemToRename->rename( m_pRename->text() ) )
        QMessageBox::warning( this, tr( "Rename file" ), tr( "Rename failed!" ),
                              tr( "&Ok" ) );
    m_itemToRename = 0;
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
#ifndef NOAH_NO_SYNC                           /* host builds: no FS flush */
    system( "sync;cat /proc/jz/ssfdc" );
#endif
}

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
#ifdef NOAH_HOST_ROOTFS
    if ( noahDirPipe[0] < 0 && pipe2( noahDirPipe, O_NONBLOCK | O_CLOEXEC ) == 0 )
        (void) new NoahDirNotifier( noahDirPipe[0], this );
#endif
    struct sigaction sa;
    sa.sa_sigaction = dirChangedSignal;
    sigemptyset( &sa.sa_mask );
    sa.sa_flags = SA_SIGINFO;
    sigaction( SIGRTMIN + 1, &sa, 0 );
}

void NMFileView::parentDir()
{
    QString dir = m_currentDir + "./..";   // vendor: inline operator+ (copy, fromLatin1, +=)
    setDir( dir );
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

NMFileView::NMFileView( const QString & dir, QWidget * parent, const char * name,
                        bool hidden, bool symlinks, bool thumbnails )
    : QListView( parent, name ),
      // Vendor 0x41949c: every member is set in the initialiser list
      // (declaration order). Search on, the other enable bytes off, paste mode
      // 0, selection state 3. +0xf0 (m_savedSelected) is NOT initialised (it is
      // never read before rename() writes it).
      m_enSearch( 1 ), m_enDelete( 0 ), m_enPaste( 0 ), m_enCut( 0 ), m_enCopy( 0 ),
      m_enRename( 0 ), m_enNewFolder( 0 ), m_fd( 0 ),
      m_pRename( 0 ), m_pMkdir( 0 ), m_pSearch( 0 ), m_itemToRename( 0 ),
      m_pLastClicked( 0 ),
      m_showHidden( hidden ), m_showSymlinks( symlinks ), m_showThumbnails( thumbnails ),
      m_menuKeepsOpen( FALSE ), m_NameFilter( "*" ), m_pasteMode( 0 ), m_selState( 3 )
{
    setShowSortIndicator( TRUE );
    addColumn( tr( "Name" ), -1 );
    addColumn( tr( "Size" ), -1 );
    setColumnWidthMode( 0, Manual );
    setColumnAlignment( 1, AlignRight );
    generateDir( dir );
    // Connect strings with the vendor's exact spelling (its rodata holds
    // "clicked(QListViewItem*)" etc.).
    connect( this, SIGNAL( clicked(QListViewItem*) ), this, SLOT( itemClicked(QListViewItem*) ) );
    connect( this, SIGNAL( doubleClicked(QListViewItem*) ), this, SLOT( itemDblClicked(QListViewItem*) ) );
    connect( this, SIGNAL( selectionChanged() ), this, SLOT( currentItemChanged() ) );
}

// NMFileView::textViewActivated/textViewDeactivated are pure signals in the vendor
// (moc emitters at 0x43e734/0x43d700, never connected); the old empty bodies were
// ours.

void NMFileView::treatFileChanged( E_TreatType type, QString path )
{
    // Vendor 0x419418: stores the mode + the clipboard path (fed from
    // NMFileSearch/NMResultView's fileChanged signal), then refreshes.
    m_pasteMode = type;
    m_clipPath = path;
    updateDir();
}

void NMFileBrowser::setNameFilter( const QString & nameFilter )
{
    fileView->setNameFilter( nameFilter );
}

void NMFileView::setNameFilter( const QString & nameFilter )
{
    m_NameFilter = nameFilter;
    // Audit 2026-12-15: the vendor calls updateDir() after assigning (0x4193b0).
    updateDir();
}

void NMFileBrowser::cardMessage( const QCString & msg, const QByteArray & )
{
    // Vendor 0x41933c: the MESSAGE name is tested (a1 = msg; inline qstrcmp via
    // QCString::operator==), not the data argument as ours used to.
    if ( msg == "mtabChanged()" )
        fileView->updateDir();
}

void NMFileView::chPerm()
{
    // The upstream Opie form without its permissions dialog: Yes only refreshes the list.
    // `cmd` is an unused upstream local.
    NMFileItem * i;
    QStringList fl;
    QString cmd;

    if ( ( i = (NMFileItem *) firstChild() ) == 0 )
        return;

    while ( i ) {
        if ( i->isSelected() ) {
            fl += i->getFilePath();
        }
        i = (NMFileItem *) i->nextSibling();
    }
    if ( fl.count() < 1 )
        return;
    if ( QMessageBox::warning( this, tr( "Change permissions" ),
                               tr( "Are you sure?" ), tr( "Yes" ), tr( "No" ) ) == 0 ) {
        updateDir();
    }
}


// RE vendor 0x41891c (2026-12-18 call sweep; ours was a bare generateDir):
// inside the SD card the vendor probes the card size first, and when the
// probe fails it COMPARES m_currentDir with "/mnt" and discards the result
// (almost certainly a typo for '=': the intended fallback to /mnt never
// happens). Reproduced literally, so the observable difference is the extra
// Np1000_getSdSize call.
void NMFileView::updateDir()
{
    if ( m_currentDir.startsWith( "/mnt/mmc" ) ) {
        double total, freeSize;
        if ( !Global::Np1000_getSdSize( total, freeSize ) )
            (void)( m_currentDir == "/mnt" );
    }
    generateDir( m_currentDir );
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

void NMFileBrowser::setDir( const QString & dir )
{
    fileView->setDir( dir );
}

void NMFileView::setDir( const QString & dir )
{
    if ( dir.startsWith( QString( "/dev" ) ) ) {
        QMessageBox::warning( this, tr( "File Manager" ), tr( "Can't show /dev/ directory." ),
                              tr( "&Ok" ), QString::null, QString::null, 0, -1 );
        return;
    }
    m_dirHistory.append( m_currentDir );
    // RE vendor 0x418290: append(m_currentDir) -- the value is loaded from
    // 208(s7) at 0x418550 -- then generateDir(dir), which ends with the
    // unconditional firstChild() selection; the vendor's setDir imports no
    // firstChild/setCurrentItem, so the old redundant setCurrentItem call
    // here was ours (it became a duplicate once generateDir selected
    // firstChild() itself, fix pass round 3).
    generateDir( dir );
    // vendor 0x41859c (2026-12-18): then setSorting(0, TRUE) through the
    // vtable (+620 = QListView::setSorting(int,bool)); ours omitted it.
    setSorting( 0, TRUE );
}

void NMFileView::entrySearchDir( QString dir )
{
    // Audit 2026-12-15: the vendor calls generateDir(dir) directly (no /dev
    // check, no history append); ours called setDir().
    generateDir( dir );
}

#ifdef NOAH_HOST_ROOTFS
/* paste()'s rc for an errno value: 256 is its "disk full" box, which the
 * vendor shows for every failed command. */
static int noahPasteResult( int e )
{
    return e == 0 ? 0 : e == ENOSPC || e == EDQUOT ? 256 : -1;
}
#endif

void NMFileView::paste()
{
    // Vendor 0x424184 -- full decode, vendor shape (2026-12-19, from the
    // Ghidra decompile and the disassembly). The clipboard is ONE path
    // (m_clipPath, set by cut/copy); the mode selects mv (1) or cp (2).
    // Self-paste (the clip is an ancestor of the current dir) clears the mode
    // and leaves rc = -1. Every path syncs and clears the clipboard; the
    // abort paths (same-dir cut, and 否/escape at the replace prompt) return
    // without the rc check. rc: 0 silent; -1 and anything but 256 ->
    // tr("Paste file")/tr("Paste failed!")/tr("Ok") (two separate calls in
    // the vendor); 256 -> 粘贴失败/磁盘空间不足!/确定.
    // RE: not instruction-identical: the order of the message box blocks at the end and
    // the stack slots of their temporaries.
    // findRev is called twice (left() and mid()), case-sensitive; mid() gets
    // the FULL clip length as its count.
    QString cmd;
    int rc = -1;
    if ( m_currentDir.startsWith( m_clipPath ) )
        m_pasteMode = 0;
    else
        rc = 0;
    QString parent = m_clipPath.left( m_clipPath.findRev( "/" ) + 1 );
    QString name = m_clipPath.mid( m_clipPath.findRev( "/" ) + 1, m_clipPath.length() );
    QString dirSlash = m_currentDir + "/";
    QString newName = name;

    switch ( m_pasteMode ) {
    case 1:                                    // cut
        // Vendor quirk (0x42537c): newName is still a copy of name, so the
        // second test is always true: a same-directory cut just aborts.
        // The abort paths sync/clear and return without the rc check
        // (the copies are merged into one block at 0x425398).
        if ( parent == dirSlash && name == newName ) {
#ifndef NOAH_NO_SYNC                           /* host builds: no FS flush */
            system( "sync" );
#endif
            m_enPaste = 0;
            m_pasteMode = 0;
            m_clipPath = QString::null;
            updateDir();
            endPasting();
            emit NMSelectionChanged( TRUE );
            return;
        }
        if ( QFile::exists( dirSlash + newName ) ) {
            if ( QMessageBox::warning( this,
                     gbkString( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" ),                        // 提示信息
                     gbkString( "\xce\xc4\xbc\xfe\xd2\xd1\xb4\xe6\xd4\xda,\xc8\xb7\xb6\xa8\xcc\xe6\xbb\xbb?" ), // 文件已存在,确定替换?
                     gbkString( "\xca\xc7" ),   // 是
                     gbkString( "\xb7\xf1" ) )  // 否
                 != 0 ) {
#ifndef NOAH_NO_SYNC                           /* host builds: no FS flush */
                system( "sync" );
#endif
                m_enPaste = 0;
                m_pasteMode = 0;
                m_clipPath = QString::null;
                updateDir();
                endPasting();
                emit NMSelectionChanged( TRUE );
                return;
            }
            qApp->processEvents();
        }
        // vendor form: "\" " + "\"" (two literals), const char* first
#ifdef NOAH_HOST_ROOTFS
        rc = noahPasteResult( noahMove( m_clipPath, m_currentDir ) );
#else
        cmd = "/bin/mv -f \"" + m_clipPath + "\" " + "\"" + m_currentDir + "\"";
        rc = system( cmd.local8Bit().data() );
#endif
        break;
    case 2:                                    // copy
        if ( parent == dirSlash ) {
            // Same directory: prefix 复件_ until the target name is free.
            while ( QFile::exists( dirSlash + newName ) )
                newName = gbkString( "\xb8\xb4\xbc\xfe_" ) + newName;    // 复件_
        }
        if ( QFile::exists( dirSlash + newName ) ) {
            if ( QMessageBox::warning( this,
                     gbkString( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" ),                        // 提示信息
                     gbkString( "\xce\xc4\xbc\xfe\xd2\xd1\xb4\xe6\xd4\xda,\xc8\xb7\xb6\xa8\xcc\xe6\xbb\xbb?" ), // 文件已存在,确定替换?
                     gbkString( "\xca\xc7" ),   // 是
                     gbkString( "\xb7\xf1" ) )  // 否
                 != 0 ) {
#ifndef NOAH_NO_SYNC                           /* host builds: no FS flush */
                system( "sync" );
#endif
                m_enPaste = 0;
                m_pasteMode = 0;
                m_clipPath = QString::null;
                updateDir();
                endPasting();
                emit NMSelectionChanged( TRUE );
                return;
            }
            qApp->processEvents();
        }
#ifdef NOAH_HOST_ROOTFS
        rc = noahPasteResult( noahCopy( m_clipPath,
                 newName == name ? m_currentDir : dirSlash + newName ) );
#else
        if ( newName == name )
            // Name unchanged: copy into the directory.
            cmd = "/bin/cp -fpR \"" + m_clipPath + "\" " + "\"" + m_currentDir + "\"";
        else
            // Renamed (复件_ prefix): copy to the explicit target.
            cmd = "/bin/cp -fpR \"" + m_clipPath + "\" " + "\"" + dirSlash + newName + "\"";
        rc = system( cmd.local8Bit().data() );
#endif
        break;
    }
    // finish (vendor 0x424408)
#ifndef NOAH_NO_SYNC                           /* host builds: no FS flush */
    system( "sync" );
#endif
    m_enPaste = 0;
    m_pasteMode = 0;
    m_clipPath = QString::null;
    updateDir();
    endPasting();
    emit NMSelectionChanged( TRUE );

    // rc check: 256 -> GBK "disk full" box; -1 and any other non-zero rc ->
    // the tr() box (two separate copies of that call in the vendor).
    if ( rc != 0 ) {
        if ( rc != -1 ) {
            if ( rc == 256 )
                QMessageBox::warning( this,
                    gbkString( "\xd5\xb3\xcc\xf9\xca\xa7\xb0\xdc" ),             // 粘贴失败
                    gbkString( "\xb4\xc5\xc5\xcc\xbf\xd5\xbc\xe4\xb2\xbb\xd7\xe3!" ), // 磁盘空间不足!
                    gbkString( "\xc8\xb7\xb6\xa8" ) );                             // 确定
            else
                QMessageBox::warning( this, tr( "Paste file" ), tr( "Paste failed!" ), tr( "Ok" ) );
        } else
            QMessageBox::warning( this, tr( "Paste file" ), tr( "Paste failed!" ), tr( "Ok" ) );
    }
}

NMFileItem::NMFileItem( QListView * parent, const QFileInfo & fi )
    : QListViewItem( parent ), fileInfo( fi )
{
    // Vendor 0x415c40. The storage rows share two uninitialised doubles; the SD
    // query passes them in the opposite order (and is made three times, the
    // first two results unused -- vendor quirk). Ordinary rows read the
    // ARGUMENT fi, not the member copy.
    qDebug( "#filepath#%s#\n", fileInfo.filePath().ascii() );

    QString iconName;
    QString path = fileInfo.filePath();
    double b, a;

    if ( path.compare( QString( "/mnt/UsrDisk" ) ) == 0 ) {
        // Internal user disk.
        iconName = "LOCAL";
        setText( 0, QObject::tr( "local" ) );
        if ( Global::Np1000_getUsrDiskSize( a, b ) != 0 ) {
            setText( 1, sizeString( a ) + " " );
            setText( 2, sizeString( b ) + " " );
        } else {
            setText( 1, QObject::tr( "Unknow" ) );
            setText( 2, QObject::tr( "Unknow" ) );
        }
    } else if ( path.compare( QString( "/mnt/mmc" ) ) == 0 ) {
        iconName = "SD_CARD";
        setText( 0, QObject::tr( "storage" ) );
        Global::Np1000_getSdSize( b, a );
        Global::Np1000_getSdSize( b, a );
        if ( Global::Np1000_getSdSize( b, a ) != 0 ) {
            setText( 1, sizeString( b ) + " " );
            setText( 2, sizeString( a ) + " " );
        } else {
            setText( 1, QObject::tr( "Unknow" ) );
            setText( 2, QObject::tr( "Unknow" ) );
        }
    } else {
        // Ordinary entry: name decoded from the file system encoding (GBK).
        QTextCodec * codec = QTextCodec::codecForName( "gbk", 0 );
        setText( 0, codec->toUnicode( fi.fileName().local8Bit().data() ) );

        if ( fi.isDir() ) {
            setText( 1, QString( "<DIR> " ) );
        } else {
            // uint -> double (the compiler's cvt.d.w + 2^32 fix-up)
            setText( 1, sizeString( fi.size() ) + " " );
        }

        if ( fi.isDir() != 0 ) {
            if ( fi.filePath().right( 2 ).compare( QString( ".." ) ) == 0 )
                iconName = "UPDIRECT";
            else
                iconName = "FOLDER";
        } else {
            QString ext = fi.fileName();
            ext.remove( 0, ext.findRev( QChar( '.' ) ) + 1 );
            iconName = ext;
        }
    }

    setPixmap( 0, NMFileTypeIconSet::Instance()->icon( iconName ) );
}

void NMFileView::del()
{
    // Vendor quirk: after a failure endDeleting() is emitted twice (in the loop and at the
    // end). `int err` and the early return are the upstream Opie form.
    NMFileItem * i;
    QStringList fl;
    QString cmd;
    int err;

    if ( ( i = (NMFileItem *) firstChild() ) == 0 ) {
        endDeleting();
        return;
    }
    while ( i ) {
        if ( i->isSelected() ) {
            fl += i->getFilePath();
        }
        i = (NMFileItem *) i->nextSibling();
    }
    if ( fl.count() < 1 ) {
        endDeleting();
        return;
    }
    for ( QStringList::Iterator it = fl.begin(); it != fl.end(); ++it ) {
#ifdef NOAH_HOST_ROOTFS
        err = noahRemove( *it );
#else
        cmd = "/bin/rm -rf \"" + (*it) + "\";sync";
        err = system( cmd.local8Bit() );
#endif
        if ( err != 0 ) {
            endDeleting();
            QMessageBox::warning( this, tr( "Delete" ), tr( "Delete failed!" ), tr( "Ok" ) );
            break;
        }
    }
    endDeleting();
}


void NMFileView::lastDir()
{
    // RE: not instruction-identical (same behaviour): the order of a few instructions, and
    // the path of qvaluelist.h in the ASSERT text.
    if ( m_dirHistory.isEmpty() )
        return;
    QString dir = m_dirHistory.last();
    // RE vendor 0x417cfc: the removal is QValueList's VALUE overload --
    // remove( last() ) -- which deletes EVERY node equal to the last entry
    // (the eq loop plus the dead ASSERT "it.node != node", qvaluelist.h:226,
    // reached at 0x418088/0x4181f4), not just the last node.  The history
    // can contain duplicates (A->B->A->B), so this is observable; the old
    // remove(fromLast()) popped exactly one entry.  (QStringList IS
    // QValueList<QString> in Qt 2.3.10 -- qstringlist.h:45 -- so the member
    // type and layout already match the vendor's +0xd4.)
    m_dirHistory.remove( m_dirHistory.last() );
    generateDir( dir );
}

QString NMFileItem::sizeString( double size )
{
    QString s;
    /* vendor: a flat "> limit" chain (c.lt.d each, so NaN ends in the B arm)
       and each arm assigns QString().sprintf(...) + "X" (a temporary;
       inline operator+: a copy, fromLatin1, +=, then operator=). Strings in vendor order G, M, K, B. */
    if ( size > 1073741824.0 )                       // > 1 GiB
        s = QString().sprintf( "%.1f", size * 9.313225746154785e-10 ) + "G";
    else if ( size > 1048576.0 )                     // > 1 MiB
        s = QString().sprintf( "%.1f", size * 9.5367431640625e-07 ) + "M";
    else if ( size > 1024.0 )
        s = QString().sprintf( "%.1f", size * 9.765625e-04 ) + "K";
    else
        s = QString::number( size ) + "B";
    return s;
}

void NMFileView::deselectAll()
{
    QListView::selectAll( FALSE );
}

void NMFileView::selectAll()
{
    // RE: not instruction-identical (same behaviour): the inlined destructor of the list.
    // Audit 2026-12-15: the vendor selects only the non-directories
    // (setSelected(item,TRUE) for !isDir); ours selected all items.
    // The vendor also has one never-used local QStringList (constructed and
    // destroyed only; 0x4133a8). The empty-list early return has its own
    // copy of the list destructor in the vendor.
    QStringList unusedList;
    NMFileItem * it = (NMFileItem *) firstChild();
    if ( it == 0 )
        return;
    for ( ; it != 0; it = (NMFileItem *) it->nextSibling() ) {
        if ( !it->isDir() )
            setSelected( it, TRUE );   // QListView::setSelected (virtual; vendor vtable+596), not the item's
    }
}

void NMFileView::rename()
{
    // The dialog opens only when exactly one item is selected. It is made once and
    // cached; its lostFocus() ends the renaming. pixmap()'s result is discarded (vendor).
    m_itemToRename = (NMFileItem *) currentItem();
    if ( m_itemToRename == 0 )
        return;
    m_itemToRename->pixmap( 0 );
    ensureItemVisible( m_itemToRename );
    horizontalScrollBar()->setValue( 0 );
    m_savedSelected = isSelected( m_itemToRename );
    NMFileItem * i;
    QStringList fl;

    if ( ( i = (NMFileItem *) firstChild() ) == 0 )
        return;

    while ( i ) {
        if ( i->isSelected() ) {
            fl += i->getFilePath();
        }
        i = (NMFileItem *) i->nextSibling();
    }
    if ( fl.count() != 1 )
        return;
    if ( m_pRename == 0 ) {
        m_pRename = new NMFileRename( (QWidget *) parent(), 0, FALSE, 0 );
        connect( m_pRename, SIGNAL( lostFocus() ), this, SLOT( endRenaming() ) );
    }
    m_pRename->setText( m_itemToRename->text( 0 ) );
    m_pRename->selectAll();
    m_pRename->showMaximized();
}

QString NMFileItem::key( int column, bool ascending ) const
{
    // vendor 0x4117dc: a scratch QString (tmp, the sprintf target) and the two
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

void NMFileView::copy()
{
    // RE: not instruction-identical (same behaviour): register choice in the inlined list clear.
    m_pasteMode = 2;
    NMFileItem * i;

    if ( ( i = (NMFileItem *) firstChild() ) == 0 )
        return;

    m_flist.clear();
    while ( i ) {
        if ( i->isSelected() ) {
            m_enPaste = 1;
            m_clipPath = i->getFilePath();
            emit NMSelectionChanged( TRUE );
            return;
        }
        i = (NMFileItem *) i->nextSibling();
    }
}


// The vendor's NMFileView has no viewAsText (it was ours; see the note above).

// cut/copy share one structure (vendor cut 0x412920, copy 0x41155c): the mode is
// stored FIRST, then the view's children are checked, then m_flist is cleared (the
// vendor's COW-clear of the +0xd8 list -- nothing ever fills or reads it), then the
// FIRST selected item is taken into the single-path clipboard (m_clipPath) with
// m_enPaste = 1 and NMSelectionChanged(TRUE) emitted immediately. No selection:
// silent return (the mode stays set).

void NMFileView::cut()
{
    // RE: not instruction-identical (same behaviour): register choice in the inlined list clear.
    m_pasteMode = 1;
    NMFileItem * it = (NMFileItem *) firstChild();   // vendor: one firstChild() call
    if ( it == 0 )
        return;
    m_flist.clear();
    for ( ; it != 0; it = (NMFileItem *) it->nextSibling() ) {
        if ( it->isSelected() ) {
            m_enPaste = 1;
            m_clipPath = it->getFilePath();
            emit NMSelectionChanged( TRUE );
            return;
        }
    }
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

// Vendor D1 0x410a54 (468 B, decoded 2026-12-18; audit 2026-12-15 open item): flushes the
// file system, then deletes the owned widgets/layouts and the static file view in this
// order, nulling each pointer.
NMFileBrowser::~NMFileBrowser()
{
#ifndef NOAH_NO_SYNC                           /* host builds: no FS flush */
    system( "sync" );
#endif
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
#ifdef NOAH_HOST_RESIZE
    if ( fm.width( text ) <= m_pPathShift->width() ) {
#else
    if ( fm.width( text ) < 291 ) {
#endif
        if ( m_timer->isActive() )
            m_timer->stop();
    } else {
        m_timer->start( 3000, FALSE );
    }
    updateStateLabel( TRUE );
}

void NMFileBrowser::cleanUp()
{
#ifdef NOAH_HOST_ROOTFS
    noahRemove( "/tmp/filebrowserThumbnailCache" );
#else
    QString cmd = QString( "rm -rf /tmp/filebrowserThumbnailCache" );
    system( cmd.local8Bit().data() );
#endif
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

void NMFileView::search()
{
    // Vendor 0x40f8d4. No qDebug. The dialog is cached (m_pSearch, parent()); both
    // connects are made once. setSearchDir runs on EVERY call. The fileChanged
    // connect strings carry the vendor's exact (odd) spacing -- Qt2's connect
    // strips whitespace when the exact match fails (qt_rmWS, qobject.cpp:1531).
    if ( m_pSearch == 0 ) {
        m_pSearch = new NMFileSearch( (QWidget *) parent(), 0, FALSE, 0 );
        connect( m_pSearch, SIGNAL( entryDir(QString) ),
                 this, SLOT( entrySearchDir(QString) ) );
        connect( m_pSearch, SIGNAL( fileChanged(E_TreatType ,QString ) ),
                 this, SLOT( treatFileChanged(E_TreatType ,QString ) ) );
    }
    m_pSearch->setSearchDir( m_currentDir );
    m_pSearch->showMaximized();
}

void NMFileView::newFolder()
{
    // Vendor 0x40f764. The dialog is cached (m_pMkdir, parent()) with the
    // lostFocus→endCreating connect made once; setCurrentDir runs on EVERY call.
    qDebug( "####%s####\n", "void NMFileView::newFolder()" );
    if ( m_pMkdir == 0 ) {
        m_pMkdir = new NMDirectoryCreate( (QWidget *) parent(), 0, FALSE, 0 );
        connect( m_pMkdir, SIGNAL( lostFocus() ), this, SLOT( endCreating() ) );
    }
    m_pMkdir->setCurrentDir( m_currentDir );
    m_pMkdir->showMaximized();
}

void NMFileView::endCreating()
{
    // Vendor 0x40f340. POSIX mkdir(path, 0777) of "%1/%2".arg(currentDir).arg(text);
    // success → system("/bin/sync"); failure → warning with the FOLDER NAME as the
    // caption (vendor quirk). No updateDir().
    qDebug( "####%s####\n", "void NMFileView::endCreating()" );
    if ( m_pMkdir != 0 && m_pMkdir->result() == QDialog::Accepted ) {
        QString path = QString( "%1/%2" ).arg( m_currentDir ).arg( m_pMkdir->text() );
#ifdef NOAH_HOST_ROOTFS
        if ( noahMakeDir( path ) != 0 )
#else
        if ( mkdir( path.local8Bit().data(), 0777 ) != 0 )
#endif
            QMessageBox::warning( this, m_pMkdir->text(), tr( "Folder creation failed!" ),
                                  tr( "Ok" ) );
#ifndef NOAH_NO_SYNC                           /* host builds: no FS flush */
        else
            system( "/bin/sync" );
#endif
    }
}

// The vendor's NMFileView has NO showFileMenu/cancelMenuTimer/viewAsText (no
// context menu -- the mouse handlers are 28-byte base forwards); those were ours.

void NMFileView::currentItemChanged()
{
    // RE: not instruction-identical (same behaviour): the vendor keeps two
    // separate copies of the blocks of case 0 and case 3.
    // Vendor 0x40f0ec. Note: the qDebug prints the function's OWN SIGNATURE
    // string (rodata 0x444784), not the directory -- verified in the disassembly.
    qDebug( "#%s#\n", "void NMFileView::currentItemChanged()" );

    int state;
    if ( m_currentDir == "/mnt" )
        state = 1;                     // at the storage root
    else {
        QListViewItem * item = selectedItem();
        if ( item == 0 )
            state = 3;                 // nothing selected
        // The vendor reads item->fileInfo.fileName() (&item+0x24, sret call).
        else if ( ((NMFileItem *) item)->getFileName() == ".." )
            state = 0;
        else
            state = 2;
    }

    if ( state == m_selState ) {
        emit NMSelectionChanged( FALSE );
        return;
    }
    // Corrected 2026-12-19: the store to m_selState (0x40f164) sits in the
    // delay slot of the "state == 1" branch, so it runs on every path,
    // including /mnt. A second selectionChanged at /mnt therefore emits
    // FALSE (the old reading, "never saved", re-emitted TRUE each time).
    m_selState = state;
    switch ( state ) {
    case 0:
        // ".." selected: only new-folder stays enabled.
        m_enNewFolder = 1;
        m_enDelete = 0;
        m_enCut = 0;
        m_enCopy = 0;
        m_enRename = 0;
        break;
    case 1:
        // at the storage root: clear every action enable byte
        m_enDelete = 0;
        m_enPaste = 0;
        m_enCut = 0;
        m_enCopy = 0;
        m_enRename = 0;
        m_enNewFolder = 0;
        emit NMSelectionChanged( TRUE );
        return;
    case 2:
        // a real file is selected.
        m_enNewFolder = 1;
        m_enDelete = 1;
        m_enCut = 1;
        m_enCopy = 1;
        m_enRename = 1;
        emit NMSelectionChanged( TRUE );
        return;
    case 3:
        // nothing selected: same as "..".
        m_enNewFolder = 1;
        m_enDelete = 0;
        m_enCut = 0;
        m_enCopy = 0;
        m_enRename = 0;
        break;
    }
    // m_enPaste (198) is only cleared at /mnt (cut/copy set it, paste clears it).
    emit NMSelectionChanged( TRUE );
}

void NMFileView::addToDocuments()
{
    // vendor (decoded 2026-12-18): no null check on currentItem() (vendor
    // quirk, reproduced); the link name is the item's column-0 text with
    // everything from the first '.' removed -- not the full file path as
    // we had -- and the QRegExp is a temporary of its own statement.
    NMFileItem * item = (NMFileItem *) currentItem();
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

QString NMFileItem::getFileDate()
{
    QDate d = fileInfo.lastModified().date();
    QString s;
    return s.sprintf( "%4d-%02d-%02d", d.year(), d.month(), d.day() );
}

bool NMFileItem::isLib()
{
    QString base = fileInfo.baseName();
    bool r = false;
    // vendor: inline qstrncmp( "lib", latin1, 3 ) (NULL -> 0 - literal)
    if ( qstrncmp( "lib", base.latin1(), 3 ) == 0 ) {
        r = fileInfo.extension( TRUE ).contains( "so", TRUE )
            || fileInfo.extension( TRUE ).contains( "a", TRUE );
    }
    return r;
}

void NMFileView::generateDir( const QString & dir )
{
    // Only the storage roots are accepted; anything else lists /mnt/.
    QString path = QString( "/mnt/" );
    if ( dir.startsWith( QString( "/mnt/mmc" ) ) || dir.startsWith( QString( "/mnt/UsrDisk" ) ) )
        path = dir;

    QDir d( path, QString::null, 0x10, 7 );
    if ( !d.exists() )
        d = QDir( QString( "/mnt/" ), QString::null, 0x10, 7 );
    // vendor 0x416f98 (2026-12-18): three exists() calls, literally.
    if ( !d.exists() )
        return;
    if ( d.exists() && !d.isReadable() )
        return;

    m_currentDir = d.canonicalPath();
    // RE vendor 0x417044: m_showHidden (!= 0) selects the hidden-inclusive
    // filter 0x107 (Dirs|Files|Hidden), otherwise 3 (Dirs|Files).
    if ( !m_showHidden )           // vendor: two setFilter call sites
        d.setFilter( 3 );
    else
        d.setFilter( 0x107 );
    d.setSorting( 0x1c );
    d.setNameFilter( m_NameFilter );
    d.setMatchAllDirs( TRUE );

    // RE vendor 0x4170bc: entryInfoList(-1, -1) -- the `li a1,-1` at 0x4170c0
    // is the CALL's DELAY SLOT (it executes before the callee body), so the
    // `li a1,1` at 0x4170a8 belonged to setMatchAllDirs(TRUE), not to this
    // call.  Default filter+sort -- our no-argument call has the same
    // semantics and honours the setFilter()/setSorting() above.  (The round-3
    // "entryInfoList(1,-1) / vendor libqte differs" open question was a
    // delay-slot misread.)
#ifdef NOAH_HOST_ROOTFS
    /* The watch at the end of this function, set before the listing: a
     * change while listing then refreshes again (the watch tells one). */
    if ( m_fd > 0 )
        ::close( m_fd );
    m_fd = open( QFile::encodeName( m_currentDir ), O_RDONLY | O_CLOEXEC );
    fcntl( m_fd, F_SETSIG, SIGRTMIN + 1 );
    fcntl( m_fd, F_NOTIFY, DN_CREATE | DN_DELETE | DN_RENAME );
#endif
    const QFileInfoList * list = d.entryInfoList();
    // vendor 0x4170cc: the iterator is built right here, with NO null check
    // on the list (vendor quirk, reproduced; ours tested list != 0).
#ifndef __mips__
    if ( !list ) {
        clear();
        return;
    }
#endif
    QFileInfoListIterator it( *list );

    // RE vendor 0x4170ec: clear() via vtable slot 139, after the listing was
    // taken (order is unobservable — the QFileInfo list is independent).
    clear();
#ifdef NOAH_HOST_ROOTFS
    /* The vendor keeps the freed item's address; a new item there takes
     * its first tap for the second, and opens. */
    m_pLastClicked = 0;
#endif
    // vendor: m_currentDir == "/mnt" (const char* overload) is re-tested here
    // and on every loop iteration -- no cached flag.
    if ( m_currentDir == "/mnt" ) {
        // RE: the /mnt root shows the storage areas with total/usable size
        // columns (vendor 0x417a04 block).
        if ( columns() == 2 ) {
            removeColumn( 1 );
            addColumn( tr( "TotalSize" ), -1 );
            addColumn( tr( "UsableSize" ), -1 );
            setColumnWidth( 0, 170 );
            setColumnWidth( 1, 60 );
            setColumnWidth( 2, 80 );
            setColumnWidthMode( 0, Manual );
            setColumnAlignment( 1, AlignRight );
            setColumnAlignment( 2, AlignRight );
        }
        // RE vendor 0x417994/0x417ba0 (+ delay slots): at /mnt the paste and
        // new-folder toolbar buttons are disabled.
        m_enNewFolder = 0;
        m_enPaste = 0;
    } else {
        // RE vendor 0x417118-0x417134: outside /mnt the paste button follows
        // m_pasteMode (normalised to 1 when non-zero — the delay-slot li v0,1
        // at 0x417124/0x417968 proves the store is a literal 1, not the raw
        // mode) and the new-folder button is enabled.
        if ( m_pasteMode == 0 )
            m_enPaste = 0;
        else
            m_enPaste = 1;
        m_enNewFolder = 1;
        if ( columns() == 3 ) {
            // RE vendor 0x417bbc block: collapse back to the single Size
            // column; the enable bytes above are left untouched on this path.
            removeColumn( 1 );
            removeColumn( 1 );
            addColumn( tr( "Size" ), -1 );
            setColumnWidth( 0, 240 );
            setColumnWidth( 1, 60 );
            setColumnWidthMode( 0, Manual );
            setColumnAlignment( 1, AlignRight );
        }
    }

    QFileInfo * fi;
    while ( ( fi = it.current() ) != 0 ) {   // vendor: explicit ++it at each skip
        // RE vendor 0x417150-0x417894 (decoded, fix pass round 5): at /mnt
        // ONLY the two storage entries are listed -- "mmc" (with the SD-card
        // check below) and "UsrDisk" (string @0x443e9c); every other entry,
        // INCLUDING "." and "..", is skipped. The matches then fall through
        // the generic checks. fileName() is called again at each test
        // (vendor form, 2026-12-18).
        if ( m_currentDir == "/mnt" ) {
            if ( fi->fileName().compare( "mmc" ) == 0 ) {
                // RE vendor 0x4172a0: the QString& overload of
                // Np1000_getSdSize. On failure a marker is printed and the
                // entry skipped (0x417898 + iterator++); on success one is
                // printed too (0x4172c8). The SD card entry is only shown
                // with a card present.
                QString total, avail;
                if ( Global::Np1000_getSdSize( total, avail ) ) {
                    puts( "#####true##Global::Np1000_getSdSize(totalSize,availSize)#####" );
                } else {
                    puts( "#####false##Global::Np1000_getSdSize(totalSize,availSize)#####" );
                    ++it;
                    continue;
                }
            } else if ( fi->fileName().compare( "UsrDisk" ) != 0 ) {
                ++it;
                continue;
            }
        }
        if ( fi->fileName() == "." ) {
            ++it;
            continue;
        }
        if ( !m_showSymlinks && fi->isSymLink() ) {
            ++it;
            continue;
        }
        new NMFileItem( this, *fi );
        ++it;
    }
    // RE vendor 0x417460/0x417488: the first child is selected
    // unconditionally — there is no "an item was created" guard in the vendor.
    setCurrentItem( firstChild() );
    setSelected( firstChild(), TRUE );
    emit dirChanged();

#ifdef NOAH_HOST_RESIZE
    /* the widths above are for the device's window */
    if ( isVisible() && width() != 320 )
        setColumnWidth( 0, width() - lineWidth() * 2 - columnWidth( 1 ) - columnWidth( 2 ) - 20 );
#endif

    // Watch the directory for changes (dnotify, as the vendor does).
    // vendor 0x4174e4 (2026-12-18): m_fd is stored and both fcntl calls are
    // made unconditionally -- a failed open leaves m_fd = -1 (ours only
    // stored a valid fd).
#ifndef NOAH_HOST_ROOTFS                       /* host builds: before listing it */
    m_fd = open( path.local8Bit().data(), O_RDONLY );
    fcntl( m_fd, F_SETSIG, SIGRTMIN + 1 );
    fcntl( m_fd, 0x402, 0x1c );
#endif
}

QString NMFileItem::getFileType()
{
    QString t = fileInfo.fileName();
    t.remove( 0, t.findRev( QChar( '.' ) ) + 1 );
    return t;
}

QString NMFileBrowser::cd()
{
    return fileView->cd();
}

unsigned int NMFileItem::getFileSize()
{
    return fileInfo.size();
}

// NMFileView::toRootDir is a pure signal in the vendor (moc emitter at 0x43d780,
// never connected anywhere in the binary -- verified by searching all connect
// strings); the old setDir("/mnt/") body was ours, not the vendor's.

void NMFileView::resizeEvent( QResizeEvent * e )
{

    // Audit 2026-12-15: the vendor also subtracts columnWidth(2) (0x40e760),
    // which matters for the 3-column /mnt view.
    setColumnWidth( 0, width() - lineWidth() * 2 - columnWidth( 1 ) - columnWidth( 2 ) - 20 );
    QListView::resizeEvent( e );
#ifdef NOAH_HOST_RESIZE
    if ( e->size().width() != e->oldSize().width() )
        triggerUpdate();        /* the contents' width, for the scroll bar */
#endif
}

void NMFileView::contentsMousePressEvent( QMouseEvent * e )
{
    QListView::contentsMousePressEvent( e );
}

void NMFileView::contentsMouseReleaseEvent( QMouseEvent * e )
{
    QListView::contentsMouseReleaseEvent( e );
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

bool NMFileBrowser::isSelected( const QListViewItem * item ) const
{
    return fileView->isSelected( item );
}

QListViewItem * NMFileBrowser::selectedItem() const
{
    return fileView->selectedItem();
}

bool NMFileBrowser::isMultiSelection() const
{
    return fileView->isMultiSelection();
}

QListViewItem * NMFileBrowser::firstChild() const
{
    return fileView->firstChild();
}

void NMFileBrowser::closeEvent( QCloseEvent * e )
{
    reject();       // vendor: virtual call through vtable slot 102 (QDialog::reject)
    emit lostFocus();
    QDialog::closeEvent( e );
}

QString NMFileBrowser::nameFilter() const
{
    return fileView->nameFilter();
}

QString NMFileView::nameFilter() const
{
    return m_NameFilter;
}

void NMFileBrowser::movingPath()
{
    // RE vendor 0x40e3b8 (decoded, fix pass round 6): m_pPathShift->moveText(-2)
    // (the step is -2, not -1) and then m_timer->changeInterval(200) -- the
    // vendor resets the timer interval to 200 ms on every tick.
    m_pPathShift->moveText( -2 );
    m_timer->changeInterval( 200 );
}

#ifdef NOAH_HOST_ROOTFS
/* A list refresh now would change the selection under a dialog or a
 * delete or paste about to run. */
bool NMFileBrowser::noahBusy() const
{
    return qApp->activeModalWidget() != 0 || qApp->activePopupWidget() != 0
        || m_pTip->isVisible() || ( fileView != 0 && fileView->noahDialogOpen() );
}

bool NMFileView::noahDialogOpen() const
{
    return ( m_pRename != 0 && m_pRename->isVisible() )
        || ( m_pMkdir != 0 && m_pMkdir->isVisible() )
        || ( m_pSearch != 0 && m_pSearch->isVisible() );
}
#endif

#ifdef NOAH_HOST_RESIZE
/* The path takes the window's width; the tip stays centred (the vendor
 * centres it in 320x200 of the 320x214 window). */
void NMFileBrowser::resizeEvent( QResizeEvent * e )
{
    NMQDialog::resizeEvent( e );
    /* not setFixedSize: libqte limits minimum sizes to the screen's 320 */
    const int w = QMAX( width() - 30, 0 );
    m_pIcon->setFixedWidth( 30 );
    m_pPathLabel->setMinimumSize( 0, 20 );
    m_pPathLabel->setMaximumSize( w, 20 );
    m_pPathShift->setMinimumWidth( 0 );
    m_pPathShift->setMaximumWidth( w );
    m_pPathShift->resize( w, m_pPathShift->height() );
    m_pTip->move( ( width() - m_pTip->width() ) / 2,
                  ( height() - 14 - m_pTip->height() ) / 2 );
    if ( e->size() != e->oldSize() )
        updateDirMenu();
}
#endif

void NMFileBrowser::hideTip()
{
    m_pTip->hide();
}

#include "nmfileview.moc"
#include "nmfilebrowser.moc"
