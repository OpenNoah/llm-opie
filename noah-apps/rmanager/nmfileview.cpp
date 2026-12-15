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
    m_itemToRename = 0;
    m_pasteMode = 3;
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
    connect( this, SIGNAL( clicked( QListViewItem * ) ), this, SLOT( itemClicked( QListViewItem * ) ) );
    connect( this, SIGNAL( doubleClicked( QListViewItem * ) ), this, SLOT( itemDblClicked( QListViewItem * ) ) );
    connect( this, SIGNAL( selectionChanged() ), this, SLOT( currentItemChanged() ) );
}

NMFileView::~NMFileView()
{
}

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
        QString caption = tr( "File Manager" );
        QString text    = tr( "Can't show /dev/ directory." );
        QString ok      = tr( "&Ok" );
        QMessageBox::warning( this, caption, text, ok, QString(), QString(), 0, -1 );
        return;
    }
    m_dirHistory.append( m_currentDir );
    generateDir( dir );
    setCurrentItem( firstChild() );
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
    if ( !d.exists() || !d.isReadable() )
        return;

    m_currentDir = d.canonicalPath();
    if ( !m_showHidden ) {
        d.setFilter( 3 );
        d.setFilter( 0x107 );
    }
    d.setSorting( 0x1c );
    d.setNameFilter( m_NameFilter );
    d.setMatchAllDirs( TRUE );

    clear();
    bool atMnt = m_currentDir == QString( "/mnt" );
    if ( atMnt ) {
        // RE: the /mnt root shows the storage areas with total/usable size columns.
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
    } else if ( columns() == 3 ) {
        removeColumn( 1 );
        removeColumn( 1 );
        addColumn( tr( "Size" ), -1 );
        setColumnWidth( 0, 240 );
        setColumnWidth( 1, 60 );
        setColumnWidthMode( 0, Manual );
        setColumnAlignment( 1, AlignRight );
    }

    const QFileInfoList * list = d.entryInfoList();
    QListViewItem * first = 0;
    if ( list != 0 ) {
        QFileInfoListIterator it( *list );
        for ( QFileInfo * fi; ( fi = it.current() ) != 0; ++it ) {
            QString name = fi->fileName();
            if ( atMnt && name == QString( "mmc" ) ) {
                // The SD card entry is shown only when a card is present.
                double total = 0, avail = 0;
                if ( Global::Np1000_getSdSize( total, avail ) == 0 )
                    continue;
            }
            if ( name == QString( "." ) )
                continue;
            if ( !m_showSymlinks && fi->isSymLink() )
                continue;
            NMFileItem * item = new NMFileItem( this, *fi );
            if ( first == 0 )
                first = item;
        }
    }
    if ( first != 0 ) {
        setCurrentItem( first );
        setSelected( first, TRUE );
    }
    emit dirChanged();

    // Watch the directory for changes (dnotify, as the vendor does).
    int fd = open( path.local8Bit().data(), O_RDONLY );
    if ( fd >= 0 ) {
        m_fd = fd;
        fcntl( fd, F_SETSIG, SIGRTMIN + 1 );
        fcntl( fd, 0x402, 0x1c );
    }
}

void NMFileView::updateDir()
{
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
    m_dirHistory.remove( m_dirHistory.fromLast() );
    generateDir( dir );
}

void NMFileView::toRootDir()
{
    setDir( QString( "/mnt/" ) );
}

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
        QListViewItem * item = currentItem();
        if ( item == 0 )
            return;
        // Audit 2026-12-15: the vendor opens a directory (setDir), or opens an
        // already-selected file; an UNSELECTED file is only selected
        // (setSelected(TRUE)), not launched. Ours always called itemDblClicked.
        NMFileItem * fi = (NMFileItem *) item;
        if ( fi->isDir() )
            setDir( fi->getFilePath() );
        else if ( item->isSelected() )
            itemDblClicked( item );
        else
            item->setSelected( TRUE );
    }
}

void NMFileView::itemClicked( QListViewItem * item )
{
    qDebug( "#%s#\n", "void NMFileView::itemClicked(QListViewItem*)" );
    if ( item == 0 )
        return;
    NMFileItem * fi = (NMFileItem *) item;
    if ( fi->isDir() ) {
        setDir( fi->getFilePath() );
    }
}

void NMFileView::itemDblClicked( QListViewItem * item )
{
    qDebug( "#%s#\n", "void NMFileView::itemDblClicked(QListViewItem*)" );
    if ( item == 0 )
        return;
    NMFileItem * fi = (NMFileItem *) item;
    if ( !fi->isDir() ) {
        if ( fi->launch() != -1 )
            return;
        QTextCodec * gbk = QTextCodec::codecForName( "GBK", 0 );
        QString caption = gbk->toUnicode( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" );            // 提示信息
        QString text    = gbk->toUnicode( "\xb4\xcb\xce\xc4\xbc\xfe\xd4\xda\xb4\xcb\xb2\xbb\xc4\xdc\xb4\xf2\xbf\xaa!" ); // 此文件在此不能打开!
        QString ok      = gbk->toUnicode( "\xc8\xb7\xb6\xa8" );                              // 确定
        QMessageBox::warning( this, caption, text, ok, QString(), QString(), 0, -1 );
    } else {
        setDir( fi->getFilePath() );
    }
}

void NMFileView::showFileMenu()
{
    // RE: approximate context menu (entries and texts as in the vendor).
    QPopupMenu * menu = new QPopupMenu( this );
    QListViewItem * item = currentItem();
    if ( item != 0 ) {
        NMFileItem * fi = (NMFileItem *) item;
        if ( !fi->isDir() ) {
            if ( fi->getFileType().lower() == QString( "txt" ) )
                menu->insertItem( tr( "View as text" ), this, SLOT( viewAsText() ) );
            menu->insertItem( tr( "Add to Documents" ), this, SLOT( addToDocuments() ) );
            menu->insertItem( tr( "Run" ), this, SLOT( run() ) );
        }
        menu->insertItem( tr( "Cut" ), this, SLOT( cut() ) );
        menu->insertItem( tr( "Copy" ), this, SLOT( copy() ) );
        menu->insertItem( tr( "Paste" ), this, SLOT( paste() ) );
        menu->insertItem( tr( "Delete" ), this, SLOT( del() ) );
        menu->insertItem( tr( "Rename" ), this, SLOT( rename() ) );
        menu->insertItem( tr( "Change Permissions" ), this, SLOT( chPerm() ) );
    }
    menu->insertItem( tr( "Select all" ), this, SLOT( selectAll() ) );
    menu->insertItem( tr( "Deselect all" ), this, SLOT( deselectAll() ) );
    menu->popup( QCursor::pos() );
}

void NMFileView::cancelMenuTimer()
{
}

void NMFileView::currentItemChanged()
{
    emit NMSelectionChanged( selectedItem() != 0 );
}

void NMFileView::addToDocuments()
{
    QListViewItem * item = currentItem();
    if ( item == 0 )
        return;
    NMFileItem * fi = (NMFileItem *) item;
    DocLnk lnk;
    QRegExp ext( "\\..*", TRUE, FALSE );
    QString path = fi->getFilePath();
    lnk.setName( path.replace( ext, QString( "" ) ) );
    lnk.setFile( fi->getFilePath() );
    lnk.writeLink();
}

void NMFileView::run()
{
    QListViewItem * item = currentItem();
    if ( item != 0 )
        ( (NMFileItem *) item )->launch();
}

void NMFileView::viewAsText()
{
    QListViewItem * item = currentItem();
    if ( item == 0 )
        return;
    NMFileItem * fi = (NMFileItem *) item;
    QCopEnvelope env( QCString( "QPE/Application/textedit" ), QCString( "setDocument(QString)" ) );
    env << fi->getFilePath();
}

void NMFileView::cut()
{
    m_flist.clear();
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        if ( it->isSelected() )
            m_flist.append( ( (NMFileItem *) it )->getFilePath() );
    }
    m_pasteMode = 1;
}

void NMFileView::copy()
{
    m_flist.clear();
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        if ( it->isSelected() )
            m_flist.append( ( (NMFileItem *) it )->getFilePath() );
    }
    m_pasteMode = 2;
}

void NMFileView::paste()
{
    // RE: approximate. Cut uses /bin/mv -f, copy uses /bin/cp -fpR; a name collision asks
    // for confirmation (the vendor's message); the view is then refreshed.
    QString dst = m_currentDir;
    dst += QString::fromLatin1( "/", -1 );
    for ( QStringList::Iterator p = m_flist.begin(); p != m_flist.end(); ++p ) {
        QString src = *p;
        QFileInfo fi( src );
        QString target = dst + fi.fileName();
        if ( QFile::exists( target ) ) {
            QTextCodec * gbk = QTextCodec::codecForName( "GBK", 0 );
            QString caption = gbk->toUnicode( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" );        // 提示信息
            QString text    = gbk->toUnicode( "\xce\xc4\xbc\xfe\xd2\xd1\xb4\xe6\xd4\xda,\xc8\xb7\xb6\xa8\xcc\xe6\xbb\xbb?" ); // 文件已存在,确定替换?
            QString yes     = gbk->toUnicode( "\xca\xc7" );
            QString no      = gbk->toUnicode( "\xb7\xf1" );
            if ( QMessageBox::warning( this, caption, text, yes, no, QString(), 0, -1 ) != 0 )
                continue;
        }
        QString cmd = ( m_pasteMode == 1 )
            ? QString( "/bin/mv -f \"" ) + src + QString( "\" \"" ) + target + QString( "\"" )
            : QString( "/bin/cp -fpR \"" ) + src + QString( "\" \"" ) + target + QString( "\"" );
        if ( system( cmd.local8Bit().data() ) != 0 ) {
            QString title = tr( "Paste file" );
            QString text  = tr( "Paste failed!" );
            QString ok    = tr( "Ok" );
            QMessageBox::warning( this, title, text, ok, QString(), QString(), 0, -1 );
            break;
        }
    }
    system( "sync" );
    updateDir();
    endPasting();
    emit NMSelectionChanged( FALSE );
}

void NMFileView::del()
{
    // RE: approximate. Selected items are removed with /bin/rm -rf "<path>" after the
    // "Delete" confirmation; the vendor's per-item message is "Delete failed!".
    if ( selectedItem() == 0 ) {
        endDeleting();
        return;
    }
    QStringList paths;
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        if ( it->isSelected() )
            paths.append( ( (NMFileItem *) it )->getFilePath() );
    }
    bool failed = FALSE;
    for ( QStringList::Iterator p = paths.begin(); p != paths.end(); ++p ) {
        QString cmd = QString( "/bin/rm -rf \"" ) + *p + QString( "\"" );
        if ( system( cmd.local8Bit().data() ) != 0 ) {
            failed = TRUE;
            break;
        }
        removeItem( selectedItem() );
    }
    endDeleting();
    if ( failed ) {
        QString title = tr( "Delete" );
        QString text  = tr( "Delete failed!" );
        QString ok    = tr( "Ok" );
        QMessageBox::warning( this, title, text, ok, QString(), QString(), 0, -1 );
    }
}

void NMFileView::rename()
{
    // RE: approximate. The selected item's name is edited in an NMFileRename dialog; the
    // dialog's lostFocus runs endRenaming.
    QListViewItem * item = currentItem();
    if ( item == 0 )
        return;
    m_itemToRename = (NMFileItem *) item;
    if ( m_pRename == 0 ) {
        m_pRename = new NMFileRename( this, 0, FALSE, 0 );
        connect( m_pRename, SIGNAL( lostFocus() ), this, SLOT( endRenaming() ) );
    }
    m_pRename->setText( m_itemToRename->getFileName() );
    m_pRename->selectAll();
    m_pRename->show();
}

void NMFileView::endRenaming()
{
    if ( m_pRename == 0 || m_itemToRename == 0 )
        return;
    QString name = m_pRename->text();
    if ( name != m_itemToRename->getFileName() ) {
        if ( !m_itemToRename->rename( name ) ) {
            QString ok = tr( "&Ok" );
            QString caption = tr( "Rename" );
            QString text = tr( "Rename failed!" );
            QMessageBox::warning( this, caption, text, ok, QString(), QString(), 0, -1 );
        }
    }
    m_itemToRename = 0;
    updateDir();
}

void NMFileView::newFolder()
{
    NMDirectoryCreate * dlg = new NMDirectoryCreate( this, 0, FALSE, 0 );
    dlg->setCurrentDir( m_currentDir );
    connect( dlg, SIGNAL( lostFocus() ), this, SLOT( endCreating() ) );
    dlg->show();
}

void NMFileView::endCreating()
{
    // RE: the vendor creates the folder named in the dialog; the failure text is not recovered.
    NMDirectoryCreate * dc = (NMDirectoryCreate *) sender();
    if ( dc != 0 ) {
        QDir d( m_currentDir );
        d.mkdir( dc->text() );
    }
    updateDir();
}

void NMFileView::search()
{
    NMFileSearch * dlg = new NMFileSearch( this, 0, FALSE, 0 );
    dlg->setSearchDir( m_currentDir );
    connect( dlg, SIGNAL( entryDir( QString ) ), this, SLOT( entrySearchDir( QString ) ) );
    dlg->show();
}

void NMFileView::entrySearchDir( QString dir )
{
    // Audit 2026-12-15: the vendor calls generateDir(dir) directly (no /dev
    // check, no history append); ours called setDir().
    generateDir( dir );
}

void NMFileView::chPerm()
{
    // Audit 2026-12-15: the vendor does NO chmod/system call here -- it asks
    // "Change permissions / Are you sure?" with Yes/No and, on Yes (button 0),
    // calls updateDir() (0x419270). The earlier "vendor changes the mode bits"
    // note was wrong. (The vendor also collects the selected paths but never
    // uses them; omitted.) QMessageBox::warning returns the clicked button
    // number (0, 1 or 2).
    if ( QMessageBox::warning( this, tr( "Change permissions" ),
                               tr( "Are you sure?" ), tr( "Yes" ),
                               tr( "No" ), QString(), 0, -1 ) == 0 )
        updateDir();
}

void NMFileView::textViewActivated( QWidget * )
{
}

void NMFileView::textViewDeactivated()
{
}

void NMFileView::treatFileChanged( E_TreatType type, QString path )
{
    (void)type;
    (void)path;
    updateDir();
}

void NMFileView::selectAll()
{
    // Audit 2026-12-15: the vendor selects only the non-directories
    // (setSelected(item,TRUE) for !isDir); ours selected all items.
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        NMFileItem * fi = (NMFileItem *) it;
        if ( fi != 0 && !fi->isDir() )
            it->setSelected( TRUE );
    }
}

void NMFileView::deselectAll()
{
    QListView::selectAll( FALSE );
}

void NMFileView::copyFile( const QString & dest, const QString & src )
{
    QFile in( src );
    QFile out( dest );
    if ( !in.open( IO_ReadOnly ) )
        return;
    if ( !out.open( IO_WriteOnly ) )
        return;
    char buf[50000];
    int n;
    while ( ( n = in.readBlock( buf, 50000 ) ) > 0 )
        out.writeBlock( buf, n );
    struct stat st;
    if ( stat( src.local8Bit().data(), &st ) == 0 )
        chmod( dest.local8Bit().data(), st.st_mode );
}

#include "nmfileview.moc"
