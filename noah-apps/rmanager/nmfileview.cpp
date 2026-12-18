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

NMFileView::NMFileView( const QString & dir, QWidget * parent, const char * name,
                        bool hidden, bool symlinks, bool thumbnails )
    : QListView( parent, name )
{
    m_fd = 0;
    m_pRename = 0;
    m_pMkdir = 0;
    m_pSearch = 0;
    m_itemToRename = 0;
    m_pLastClicked = 0;
    m_savedSelected = FALSE;
    // Audit 2026-12-15: the vendor's ctor initialises paste mode 0 (ours had 3 --
    // that is the selection STATE, a different field) and state 3, plus the
    // enable bytes: search on, everything else off (vendor 0x41950c..0x419540,
    // 0x419664, 0x419678). The vendor does not initialise +0xf0 (savedSelected);
    // we zero it (never read before rename() writes it).
    m_pasteMode = 0;
    m_selState = 3;
    m_enSearch = 1;
    m_enDelete = 0;
    m_enPaste = 0;
    m_enCut = 0;
    m_enCopy = 0;
    m_enRename = 0;
    m_enNewFolder = 0;
    m_showHidden = hidden;
    m_showSymlinks = symlinks;
    m_showThumbnails = thumbnails;
    m_menuKeepsOpen = FALSE;
    m_NameFilter = "*";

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

void NMFileView::setNameFilter( const QString & nameFilter )
{
    m_NameFilter = nameFilter;
    // Audit 2026-12-15: the vendor calls updateDir() after assigning (0x4193b0).
    updateDir();
}

QString NMFileView::nameFilter() const
{
    return m_NameFilter;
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
    if ( m_showHidden )            // vendor: two setFilter call sites
        d.setFilter( 0x107 );
    else
        d.setFilter( 3 );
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
    const QFileInfoList * list = d.entryInfoList();
    // vendor 0x4170cc: the iterator is built right here, with NO null check
    // on the list (vendor quirk, reproduced; ours tested list != 0).
    QFileInfoListIterator it( *list );

    // RE vendor 0x4170ec: clear() via vtable slot 139, after the listing was
    // taken (order is unobservable — the QFileInfo list is independent).
    clear();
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
        m_enPaste = 0;
        m_enNewFolder = 0;
    } else {
        // RE vendor 0x417118-0x417134: outside /mnt the paste button follows
        // m_pasteMode (normalised to 1 when non-zero — the delay-slot li v0,1
        // at 0x417124/0x417968 proves the store is a literal 1, not the raw
        // mode) and the new-folder button is enabled.
        m_enPaste = ( m_pasteMode != 0 );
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

    // Watch the directory for changes (dnotify, as the vendor does).
    // vendor 0x4174e4 (2026-12-18): m_fd is stored and both fcntl calls are
    // made unconditionally -- a failed open leaves m_fd = -1 (ours only
    // stored a valid fd).
    m_fd = open( path.local8Bit().data(), O_RDONLY );
    fcntl( m_fd, F_SETSIG, SIGRTMIN + 1 );
    fcntl( m_fd, 0x402, 0x1c );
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

void NMFileView::parentDir()
{
    QString dir = m_currentDir;
    dir += QString( "./.." );
    setDir( dir );
}

void NMFileView::lastDir()
{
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

// NMFileView::toRootDir is a pure signal in the vendor (moc emitter at 0x43d780,
// never connected anywhere in the binary -- verified by searching all connect
// strings); the old setDir("/mnt/") body was ours, not the vendor's.

void NMFileView::resizeEvent( QResizeEvent * e )
{
    int w = width() - 1;
    // Audit 2026-12-15: the vendor also subtracts columnWidth(2) (0x40e760),
    // which matters for the 3-column /mnt view.
    setColumnWidth( 0, w - lineWidth() * 2 - columnWidth( 1 ) - columnWidth( 2 ) - 19 );
    QListView::resizeEvent( e );
}

void NMFileView::contentsMousePressEvent( QMouseEvent * e )
{
    QListView::contentsMousePressEvent( e );
}

void NMFileView::contentsMouseReleaseEvent( QMouseEvent * e )
{
    QListView::contentsMouseReleaseEvent( e );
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
        if ( ((NMFileItem *) currentItem())->isDir() )
            setDir( ((NMFileItem *) currentItem())->getFilePath() );
        else if ( currentItem()->isSelected() )
            itemDblClicked( currentItem() );
        else
            currentItem()->setSelected( TRUE );
    }
}

void NMFileView::itemClicked( QListViewItem * item )
{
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
    if ( fi->isDir() ) {
        QString path = fi->getFilePath();
        if ( path.right( 2 ) == ".."
             || path == "/mnt/UsrDisk"
             || path == "/mnt/mmc" ) {
            setDir( path );
            return;
        }
    }
    m_pLastClicked = item;
}

void NMFileView::itemDblClicked( QListViewItem * item )
{
    // Vendor 0x4236b0 -- no qDebug (ours had one).
    if ( item == 0 )
        return;
    NMFileItem * fi = (NMFileItem *) item;
    if ( !fi->isDir() ) {
        if ( fi->launch() != -1 )
            return;
        QString caption = gbkString( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" );            // 提示信息
        QString text    = gbkString( "\xb4\xcb\xce\xc4\xbc\xfe\xd4\xda\xb4\xcb\xb2\xbb\xc4\xdc\xb4\xf2\xbf\xaa!" ); // 此文件在此不能打开!
        QString ok      = gbkString( "\xc8\xb7\xb6\xa8" );                              // 确定
        QMessageBox::warning( this, caption, text, ok, QString(), QString(), 0, -1 );
    } else {
        setDir( fi->getFilePath() );
    }
}

// The vendor's NMFileView has NO showFileMenu/cancelMenuTimer/viewAsText (no
// context menu -- the mouse handlers are 28-byte base forwards); those were ours.

void NMFileView::currentItemChanged()
{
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
        else {
            // The vendor reads item->fileInfo.fileName() (&item+0x24, sret call).
            QString name = ((NMFileItem *) item)->getFileName();
            state = ( name == ".." ) ? 0 : 2;
        }
    }

    if ( state == m_selState ) {
        emit NMSelectionChanged( FALSE );
        return;
    }
    if ( state == 1 ) {
        // Vendor quirk: the "/mnt" state clears the action enable bytes but is
        // NEVER saved to m_selState (the store at 0x40f164 is skipped), so every
        // selectionChanged while at /mnt re-emits TRUE.
        m_enDelete = 0;
        m_enPaste = 0;
        m_enCut = 0;
        m_enCopy = 0;
        m_enRename = 0;
        m_enNewFolder = 0;
        emit NMSelectionChanged( TRUE );
        return;
    }
    m_selState = state;
    if ( state == 0 || state == 3 ) {
        // ".." selected / nothing selected: only new-folder stays enabled.
        m_enNewFolder = 1;
        m_enDelete = 0;
        m_enCut = 0;
        m_enCopy = 0;
        m_enRename = 0;
    } else {
        // state == 2: a real file is selected.
        m_enNewFolder = 1;
        m_enDelete = 1;
        m_enCut = 1;
        m_enCopy = 1;
        m_enRename = 1;
    }
    // m_enPaste (198) is never touched here (cut/copy set it, paste clears it).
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
    QString name = item->text( 0 );
    name.replace( QRegExp( "\\..*", TRUE, FALSE ), QString( "" ) );
    lnk.setName( name );
    lnk.setFile( item->getFilePath() );
    lnk.writeLink();
}

void NMFileView::run()
{
    QListViewItem * item = currentItem();
    if ( item != 0 )
        ( (NMFileItem *) item )->launch();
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
    m_pasteMode = 1;
    if ( firstChild() == 0 )
        return;
    m_flist.clear();
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        if ( it->isSelected() ) {
            m_enPaste = 1;
            m_clipPath = ( (NMFileItem *) it )->getFilePath();
            emit NMSelectionChanged( TRUE );
            return;
        }
    }
}

void NMFileView::copy()
{
    m_pasteMode = 2;
    if ( firstChild() == 0 )
        return;
    m_flist.clear();
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        if ( it->isSelected() ) {
            m_enPaste = 1;
            m_clipPath = ( (NMFileItem *) it )->getFilePath();
            emit NMSelectionChanged( TRUE );
            return;
        }
    }
}

// Vendor paste()'s replace-confirmation, inlined at BOTH call sites by the vendor
// (0x42541c for cut, 0x425824 for copy): caption 提示信息, text 文件已存在,确定替换?,
// buttons 是/否, parent = the view, (null, 0, -1). Returns the clicked button
// (0 = 是, 1 = 否, -1 = escape).
static inline int confirmReplace( QWidget * parent )
{
    QTextCodec * gbk = QTextCodec::codecForName( "GBK", 0 );
    return QMessageBox::warning( parent,
                                 gbk->toUnicode( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" ),                        // 提示信息
                                 gbk->toUnicode( "\xce\xc4\xbc\xfe\xd2\xd1\xb4\xe6\xd4\xda,\xc8\xb7\xb6\xa8\xcc\xe6\xbb\xbb?" ), // 文件已存在,确定替换?
                                 gbk->toUnicode( "\xca\xc7" ),   // 是
                                 gbk->toUnicode( "\xb7\xf1" ),   // 否
                                 QString(), 0, -1 );
}

void NMFileView::paste()
{
    // (2026-12-18) Not converted to gbkString yet: with our branch structure
    // the helper exhausts GCC's inlining budget here and imports an
    // out-of-line QString::~QString. The vendor duplicates the rc check per
    // mode; restructure first.
    // Vendor 0x424184 -- full decode. The clipboard is ONE path (m_clipPath, set by
    // cut/copy); the mode selects mv (1) or cp (2). Every path ends in the same
    // finish block: system("sync"), clip cleared, m_enPaste = 0, mode = 0,
    // updateDir(), endPasting(), NMSelectionChanged(TRUE). Only the "normal" paths
    // then check the rc: 0 silent, 256 → 粘贴失败/磁盘空间不足!/确定, anything else
    // (incl. -1) → tr("Paste file")/tr("Paste failed!")/tr("Ok"). The abort paths
    // (否, and cut-into-same-dir) skip the rc check entirely.
    int rc = 0;
    if ( m_currentDir.startsWith( m_clipPath ) ) {
        // Self-paste (the clip is an ancestor of the current dir): clear the mode
        // so the dispatch falls through to finish, with rc = -1 → "Paste failed!".
        m_pasteMode = 0;
        rc = -1;
    }
    // The vendor calls findRev("/") twice (once for left(), once for mid()), with
    // the case-sensitive default (cs=1, 0x424248); mid() gets the FULL clip length
    // as its count argument.
    QString parent = m_clipPath.left( m_clipPath.findRev( QString( "/" ), -1 ) + 1 );
    QString name = m_clipPath.mid( m_clipPath.findRev( QString( "/" ), -1 ) + 1,
                                   m_clipPath.length() );
    QString origName = name;
    QString dirSlash = m_currentDir + "/";

    bool checkRc = TRUE;
    if ( m_pasteMode == 1 ) {                  // cut
        if ( parent == dirSlash ) {
            // Vendor quirk (0x42537c): the vendor re-checks `name` against a copy
            // of itself (always true) and syncs + finishes WITHOUT the rc check;
            // the false branch (back into the generic cut path) is dead code.
            checkRc = FALSE;
        } else {
            bool go = TRUE;
            if ( QFile::exists( dirSlash + name ) ) {
                go = ( confirmReplace( this ) == 0 );
                if ( go )
                    qApp->processEvents();
            }
            if ( go ) {
                // vendor form: "\" " + "\"" (two literals), const char* first
                QString cmd = "/bin/mv -f \"" + m_clipPath
                              + "\" " + "\"" + m_currentDir + "\"";
                rc = system( cmd.local8Bit().data() );
            } else {
                checkRc = FALSE;               // 否/escape: sync + finish, no rc check
            }
        }
    } else if ( m_pasteMode == 2 ) {           // copy
        if ( parent == dirSlash ) {
            // Same directory: prefix 复件_ until the target name is free.
            QTextCodec * gbk = QTextCodec::codecForName( "GBK", 0 );
            while ( QFile::exists( dirSlash + name ) )
                name = gbk->toUnicode( "\xb8\xb4\xbc\xfe_" ) + name;    // 复件_
        }
        bool go = TRUE;
        if ( QFile::exists( dirSlash + name ) ) {
            go = ( confirmReplace( this ) == 0 );
            if ( go )
                qApp->processEvents();
        }
        if ( go ) {
            QString cmd;
            if ( name == origName )
                // Name unchanged: copy into the directory.
                cmd = "/bin/cp -fpR \"" + m_clipPath
                      + "\" " + "\"" + m_currentDir + "\"";
            else
                // Renamed (复件_ prefix): copy to the explicit target.
                cmd = "/bin/cp -fpR \"" + m_clipPath
                      + "\" " + "\"" + dirSlash + name + "\"";
            rc = system( cmd.local8Bit().data() );
        } else {
            checkRc = FALSE;
        }
    }
    // finish (vendor 0x424408 normal / 0x4253b0 abort)
    system( "sync" );
    m_clipPath = QString::null;
    m_enPaste = 0;
    m_pasteMode = 0;
    updateDir();
    endPasting();
    emit NMSelectionChanged( TRUE );

    if ( !checkRc )
        return;
    if ( rc == 256 ) {
        QTextCodec * gbk = QTextCodec::codecForName( "GBK", 0 );
        QMessageBox::warning( this,
                              gbk->toUnicode( "\xd5\xb3\xcc\xf9\xca\xa7\xb0\xdc" ),             // 粘贴失败
                              gbk->toUnicode( "\xb4\xc5\xc5\xcc\xbf\xd5\xbc\xe4\xb2\xbb\xd7\xe3!" ), // 磁盘空间不足!
                              gbk->toUnicode( "\xc8\xb7\xb6\xa8" ),                             // 确定
                              QString(), QString(), 0, -1 );
    } else if ( rc != 0 ) {
        QMessageBox::warning( this, tr( "Paste file" ), tr( "Paste failed!" ), tr( "Ok" ),
                              QString(), QString(), 0, -1 );
    }
}

void NMFileView::del()
{
    // Vendor 0x413e2c. The selected paths go into a LOCAL list (m_flist is not
    // used); each is removed with /bin/rm -rf "PATH";sync. On the first failure:
    // endDeleting(), the warning, and endDeleting() AGAIN -- the vendor's failure
    // path falls into the same endDeleting() call site (0x414780) as the loop
    // exit, so it is emitted twice. No removeItem(); the refresh happens via the
    // endDeleting() signal.
    QStringList paths;
    QString cmd;                              // vendor: declared up front, assigned below
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        if ( it->isSelected() )
            paths.append( ( (NMFileItem *) it )->getFilePath() );
    }
    if ( paths.isEmpty() ) {                  // includes "no children at all"
        endDeleting();
        return;
    }
    for ( QStringList::Iterator p = paths.begin(); p != paths.end(); ++p ) {
        cmd = "/bin/rm -rf \"" + *p + "\";sync";
        if ( system( cmd.local8Bit().data() ) != 0 ) {
            endDeleting();
            QMessageBox::warning( this, tr( "Delete" ), tr( "Delete failed!" ), tr( "Ok" ) );
            endDeleting();                    // vendor quirk: called twice on failure
            return;
        }
    }
    endDeleting();
}

void NMFileView::rename()
{
    // Vendor 0x412ba0. The selected paths go into a LOCAL list and the dialog only
    // opens when EXACTLY ONE item is selected (count != 1 → silent return, no
    // dialog -- vendor quirk at 0x412fe8). m_flist is not touched. The dialog is
    // cached (m_pRename, parent() = the view's parent) and the lostFocus→
    // endRenaming connect is made once. item->text(0) (virtual slot 8) feeds the
    // dialog's virtual setText (slot 104); the view ends with showMaximized
    // (vtable slot 44, verified against libqte's _ZTV7QWidget).
    QListViewItem * item = currentItem();
    if ( item == 0 )
        return;
    m_itemToRename = (NMFileItem *) item;
    item->pixmap( 0 );                        // vendor discards the result (quirk)
    ensureItemVisible( item );
    horizontalScrollBar()->setValue( 0 );
    m_savedSelected = isSelected( item );
    QStringList list;
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        if ( it->isSelected() )
            list.append( ( (NMFileItem *) it )->getFilePath() );
    }
    if ( list.count() != 1 )
        return;
    if ( m_pRename == 0 ) {
        m_pRename = new NMFileRename( (QWidget *) parent(), 0, FALSE, 0 );
        connect( m_pRename, SIGNAL( lostFocus() ), this, SLOT( endRenaming() ) );
    }
    m_pRename->setText( item->text( 0 ) );
    m_pRename->selectAll();
    m_pRename->showMaximized();
}

void NMFileView::endRenaming()
{
    // Vendor 0x41e218. Cancelled (result != Accepted): restore the selection state
    // saved by rename() (QListView::setSelected(item,bool), vtable slot 149). The
    // vendor does NOT compare the new name with the old one -- rename() is always
    // called; there is NO updateDir() here.
    if ( m_pRename == 0 || m_itemToRename == 0 )
        return;
    if ( m_pRename->result() != QDialog::Accepted ) {
        setSelected( m_itemToRename, m_savedSelected );
        m_itemToRename = 0;
        return;
    }
    if ( !m_itemToRename->rename( m_pRename->text() ) ) {
        QMessageBox::warning( this, tr( "Rename file" ), tr( "Rename failed!" ),
                              tr( "&Ok" ), QString(), QString(), 0, -1 );
    }
    m_itemToRename = 0;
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
    if ( m_pMkdir == 0 )
        return;
    if ( m_pMkdir->result() != QDialog::Accepted )
        return;
    QString path = QString( "%1/%2" ).arg( m_currentDir ).arg( m_pMkdir->text() );
    if ( mkdir( path.local8Bit().data(), 0777 ) != 0 ) {
        QMessageBox::warning( this, m_pMkdir->text(), tr( "Folder creation failed!" ),
                              tr( "Ok" ), QString(), QString(), 0, -1 );
        return;
    }
    system( "/bin/sync" );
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

void NMFileView::entrySearchDir( QString dir )
{
    // Audit 2026-12-15: the vendor calls generateDir(dir) directly (no /dev
    // check, no history append); ours called setDir().
    generateDir( dir );
}

void NMFileView::chPerm()
{
    // RE vendor 0x418a38 (2026-12-18 recheck; the 2026-12-15 audit missed the
    // gate): the vendor collects the selected items' paths and asks only when
    // at least one item is selected (list count at 0x418df0). With nothing
    // selected it returns silently. No chmod/system: on Yes (button 0) it only
    // calls updateDir(). `unused` is a never-read vendor local.
    QStringList list;
    QString unused;
    for ( QListViewItem * i = firstChild(); i; i = i->nextSibling() )
        if ( i->isSelected() )
            list.append( ( (NMFileItem *) i )->getFilePath() );
    if ( list.count() ) {
        if ( QMessageBox::warning( this, tr( "Change permissions" ),
                                   tr( "Are you sure?" ), tr( "Yes" ),
                                   tr( "No" ), QString(), 0, -1 ) == 0 )
            updateDir();
    }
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

void NMFileView::selectAll()
{
    // Audit 2026-12-15: the vendor selects only the non-directories
    // (setSelected(item,TRUE) for !isDir); ours selected all items.
    // The vendor also has two never-used locals (a QStringList and a QString,
    // constructed and destroyed; 2026-12-18 call sweep), as in chPerm.
    QString unused;
    QStringList unusedList;
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        NMFileItem * fi = (NMFileItem *) it;
        if ( fi != 0 && !fi->isDir() )
            setSelected( it, TRUE );   // QListView::setSelected (virtual; vendor vtable+596), not the item's
    }
}

void NMFileView::deselectAll()
{
    QListView::selectAll( FALSE );
}

// Vendor NMFileView::copyFile(const QString &dest, const QString &src) exists (0x40e7d8, 496 B,
// exported) but has NO caller anywhere in the binary -- dead vendor code, so it is documented
// here and not reproduced (corrected 2026-12-18; an earlier note said it was not a vendor
// member). Decode: QFile s(src), d(dest); ok = FALSE; if s.open(IO_ReadOnly|IO_Raw) and
// d.open(IO_WriteOnly|IO_Raw): loop n = s.readBlock(buf, 50000) into a 50000-byte stack
// buffer; n == 50000 -> continue only if d.writeBlock(buf, 50000) == n (else ok = FALSE, stop);
// otherwise write the n > 0 tail (result ignored) and ok = TRUE. Then, whatever happened,
// if stat(src.latin1()) == 0: chmod(dest.latin1(), st_mode). Return ok.

#include "nmfileview.moc"
