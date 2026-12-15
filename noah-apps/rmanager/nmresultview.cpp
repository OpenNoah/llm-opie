/*
 * NMResultView -- see nmresultview.h. Bodies follow the vendor disassembly and decompile.
 *
 * Fixed sizes (window-size pass: do not change here): column 0 width is derived from the widget
 * width in resizeEvent (width - 1 - 2*lineWidth - col1 - col2 - 19); the "Name" and "Size"
 * columns are added with addColumn(-1 = width mode).
 *
 * RE (approximate):
 *   - setDir, lastDir: the vendor's QStringList copy-on-write is reproduced with QStringList
 *     operations; the warning text for /dev is as in the vendor.
 *   - showFileMenu: the vendor's menu entries (texts decoded) are built with QPopupMenu; the
 *     exact conditions for each entry are approximated.
 *   - chPerm: only the "Are you sure?" confirmation is reproduced; the permission change
 *     itself is not (open item).
 *   - del: after a successful removal the vendor's end-of-deletion signal is assumed to be
 *     emitted (endDeleting is used by NMSearchResult to hide the tip).
 */
#include "nmresultview.h"
#include "nmresultitem.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/applnk.h>
#include <qpe/qpeapplication.h>
#include <qpopupmenu.h>
#include <qcursor.h>
#include <qfileinfo.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qstringlist.h>
#include <stdio.h>
#include <stdlib.h>

NMResultView::NMResultView( const QString & dir, QWidget * parent, const char * name,
                            bool hidden, bool symlinks, bool thumbnails )
    : QListView( parent, name )
{
    (void)dir;
    m_lastClicked = 0;
    m_reserved = 0;
    m_menuKeepsOpen = FALSE;
    m_showHidden = hidden;
    m_showSymlinks = symlinks;
    m_showThumbnails = thumbnails;

    setShowSortIndicator( TRUE );
    addColumn( tr( "Name" ), -1 );
    addColumn( tr( "Size" ), -1 );
    setColumnWidthMode( 0, Manual );
    setColumnAlignment( 1, AlignRight );
    connect( this, SIGNAL( clicked( QListViewItem * ) ), this, SLOT( itemClicked( QListViewItem * ) ) );
    connect( this, SIGNAL( doubleClicked( QListViewItem * ) ), this, SLOT( itemDblClicked( QListViewItem * ) ) );
    connect( this, SIGNAL( selectionChanged() ), this, SLOT( cancelMenuTimer() ) );
}

NMResultView::~NMResultView()
{
}

void NMResultView::setMenuKeepsOpen( bool keepOpen )
{
    m_menuKeepsOpen = keepOpen;
}

QString NMResultView::nameFilter() const
{
    return m_nameFilter;
}

void NMResultView::setNameFilter( const QString & nameFilter )
{
    m_nameFilter = nameFilter;
}

void NMResultView::updateDir()
{
}

void NMResultView::cancelMenuTimer()
{
}

void NMResultView::contentsMousePressEvent( QMouseEvent * e )
{
    QListView::contentsMousePressEvent( e );
}

void NMResultView::contentsMouseReleaseEvent( QMouseEvent * e )
{
    QListView::contentsMouseReleaseEvent( e );
}

void NMResultView::resizeEvent( QResizeEvent * e )
{
    // Column 0 takes the rest of the width (vendor: crect right-left, then frame, columns, 19).
    int w = width() - 1;
    setColumnWidth( 0, w - lineWidth() * 2 - columnWidth( 1 ) - columnWidth( 2 ) - 19 );
    QListView::resizeEvent( e );
}

void NMResultView::keyReleaseEvent( QKeyEvent * e )
{
    // Enter / Return on a current item behaves like a double click.
    if ( e->key() == 0x1005 || e->key() == 0x1004 ) {
        if ( currentItem() != 0 )
            itemDblClicked( currentItem() );
    }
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

void NMResultView::itemDblClicked( QListViewItem * item )
{
    qDebug( "#%s#\n", "void NMResultView::itemDblClicked(QListViewItem*)" );
    if ( item == 0 )
        return;
    NMResultItem * ri = (NMResultItem *) item;
    if ( !ri->isDir() ) {
        if ( launch( item ) != -1 )
            return;
        QTextCodec * gbk = QTextCodec::codecForName( "GBK", 0 );
        QString caption = gbk->toUnicode( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" );            // 提示信息
        QString text    = gbk->toUnicode( "\xb4\xcb\xce\xc4\xbc\xfe\xd4\xda\xb4\xcb\xb2\xbb\xc4\xdc\xb4\xf2\xbf\xaa!" ); // 此文件在此不能打开!
        QString ok      = gbk->toUnicode( "\xc8\xb7\xb6\xa8" );                              // 确定
        QMessageBox::warning( this, caption, text, ok, QString(), QString(), 0, -1 );
    } else {
        qDebug( "emit clickDirItem(t->getFilePath());\n" );
        emit clickDirItem( ri->getFilePath() );
    }
}

int NMResultView::launch( QListViewItem * item )
{
    return ( (NMResultItem *) item )->launch();
}

void NMResultView::run()
{
    QListViewItem * item = currentItem();
    launch( item );
}

void NMResultView::showFileMenu()
{
    // RE: approximate. Entries with their vendor texts: Add to Documents, Open in / Run,
    // View as text (txt files), Rename, Cut, Copy, Paste, Delete, Change Permissions,
    // Select all, Deselect all.
    QPopupMenu * menu = new QPopupMenu( this );
    QListViewItem * item = currentItem();
    if ( item != 0 ) {
        NMResultItem * ri = (NMResultItem *) item;
        if ( !ri->isDir() ) {
            QString ext = ri->getFileType().lower();
            if ( ext.compare( QString( "txt" ) ) == 0 )
                menu->insertItem( tr( "View as text" ), this, SLOT( viewAsText() ) );
            menu->insertItem( tr( "Add to Documents" ), this, SLOT( addToDocuments() ) );
            menu->insertItem( tr( "Run" ), this, SLOT( run() ) );
        }
        menu->insertItem( tr( "Cut" ), this, SLOT( cut() ) );
        menu->insertItem( tr( "Copy" ), this, SLOT( copy() ) );
        menu->insertItem( tr( "Delete" ), this, SLOT( del() ) );
        menu->insertItem( tr( "Change Permissions" ), this, SLOT( chPerm() ) );
    }
    menu->insertItem( tr( "Select all" ), this, SLOT( selectAll() ) );
    menu->insertItem( tr( "Deselect all" ), this, SLOT( selectAll() ) );
    menu->popup( QCursor::pos() );
}

void NMResultView::viewAsText()
{
    QListViewItem * item = currentItem();
    if ( item == 0 )
        return;
    NMResultItem * ri = (NMResultItem *) item;
    QCopEnvelope env( QCString( "QPE/Application/textedit" ), QCString( "setDocument(QString)" ) );
    env << ri->getFilePath();
}

void NMResultView::addToDocuments()
{
    QListViewItem * item = currentItem();
    if ( item == 0 )
        return;
    NMResultItem * ri = (NMResultItem *) item;
    DocLnk lnk;
    QRegExp ext( "\\..*", TRUE, FALSE );
    QString path = ri->getFilePath();
    lnk.setName( path.replace( ext, QString( "" ) ) );
    lnk.setFile( ri->getFilePath() );
    lnk.writeLink();
}

void NMResultView::cut()
{
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        if ( it->isSelected() ) {
            NMResultItem * ri = (NMResultItem *) it;
            emit fileChanged( TreatCut, ri->getFilePath() );
            return;
        }
    }
}

void NMResultView::copy()
{
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        if ( it->isSelected() ) {
            NMResultItem * ri = (NMResultItem *) it;
            emit fileChanged( TreatCopy, ri->getFilePath() );
            return;
        }
    }
}

void NMResultView::del()
{
    if ( selectedItem() == 0 ) {
        emit endDeleting();
        return;
    }
    QStringList paths;
    for ( QListViewItem * it = firstChild(); it != 0; it = it->nextSibling() ) {
        if ( it->isSelected() )
            paths.append( ( (NMResultItem *) it )->getFilePath() );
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
    emit endDeleting();
    if ( failed ) {
        QString title = tr( "Delete" );
        QString text  = tr( "Delete failed!" );
        QString ok    = tr( "Ok" );
        QMessageBox::warning( this, title, text, ok, QString(), QString(), 0, -1 );
    }
}

void NMResultView::chPerm()
{
    // RE: approximate. The vendor asks "Are you sure?" with Yes/No under the title
    // "Change permissions" and then changes the mode bits (not reproduced).
    QMessageBox::warning( this, tr( "Change permissions" ),
                          tr( "Are you sure?" ), tr( "Yes" ),
                          tr( "No" ), QString(), 0, -1 );
}

void NMResultView::parentDir()
{
    QString dir = m_currentDir;
    dir += QString( "./.." );
    setDir( dir );
}

void NMResultView::lastDir()
{
    // RE: approximate. Pops the directory history and returns to the previous
    // directory. Deviations kept (audit 2026-12-15, TRIAGE): the vendor's lastDir
    // (0x42f2b4) only manipulates m_dirHistory (+0xcc) -- it never writes +0xc8 and
    // never emits dirChanged (its list code carries QValueList iterator ASSERTs,
    // qvaluelist.h, plus an operator== the audit left undecoded). Ours keeps the
    // m_currentDir assignment for push/pop coherence; nothing observes it (no cd()
    // callers, no dirChanged connects on this class).
    if ( m_dirHistory.isEmpty() )
        return;
    QString dir = m_dirHistory.last();
    m_dirHistory.remove( m_dirHistory.fromLast() );
    m_currentDir = dir;
}

void NMResultView::setDir( const QString & dir )
{
    if ( dir.startsWith( QString( "/dev" ) ) ) {
        QString caption = tr( "File Manager" );
        QString text    = tr( "Can't show /dev/ directory." );
        QString ok      = tr( "&Ok" );
        QMessageBox::warning( this, caption, text, ok, QString(), QString(), 0, -1 );
        return;
    }
    m_dirHistory.append( m_currentDir );
    // The vendor's setDir (0x42fb80) does not emit dirChanged (nothing on this class
    // connects to it) and does not write +0xc8; the assignment is kept for push/pop
    // coherence -- see the note in lastDir().
    m_currentDir = dir;
}

#include "nmresultview.moc"
