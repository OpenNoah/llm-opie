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
#include "nmresultview.h"
#include "gbkstring.h"
#include "nmresultitem.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/applnk.h>
#include <qpe/mimetype.h>
#include <qpe/resource.h>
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

// No out-of-line ~NMResultView: the vendor destructor is implicit (2026-12-18;
// D1/D0 0x442054/0x441cac, next to its moc code, emitted on demand, and no D2).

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

    setColumnWidth( 0, width() - lineWidth() * 2 - columnWidth( 1 ) - columnWidth( 2 ) - 20 );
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

void NMResultView::viewAsText()
{
    // Vendor 0x42f7fc: no null check on currentItem() (vendor quirk, reproduced).
    NMResultItem * ri = (NMResultItem *) currentItem();
    QCopEnvelope env( QCString( "QPE/Application/textedit" ), QCString( "setDocument(QString)" ) );
    env << ri->getFilePath();
}

void NMResultView::addToDocuments()
{
    // vendor (decoded 2026-12-18): no null check on currentItem() (vendor
    // quirk, reproduced); the link name is the item's column-0 text with
    // everything from the first '.' removed -- not the full file path as
    // we had -- and the QRegExp is a temporary of its own statement.
    NMResultItem * item = (NMResultItem *) currentItem();
    DocLnk lnk;
    QString name = item->text( 0 );
    name.replace( QRegExp( "\\..*", TRUE, FALSE ), QString( "" ) );
    lnk.setName( name );
    lnk.setFile( item->getFilePath() );
    lnk.writeLink();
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
        cmd = "/bin/rm -rf \"" + *p + "\"";
        if ( system( cmd.local8Bit().data() ) != 0 ) {
            emit endDeleting();
            QMessageBox::warning( this, tr( "Delete" ), tr( "Delete failed!" ), tr( "Ok" ) );
            break;
        }
        removeItem( selectedItem() );
    }
    emit endDeleting();
}

void NMResultView::chPerm()
{
    // RE vendor 0x431a88 (2026-12-18 recheck): the vendor collects the selected
    // items' paths and asks only when at least one item is selected (list count
    // at 0x431e40). The answer is ignored: no chmod, system or updateDir.
    // `unused` is a never-read vendor local.
    QStringList list;
    QString unused;
    for ( NMResultItem * i = (NMResultItem *) firstChild(); i; i = (NMResultItem *) i->nextSibling() )
        if ( i->isSelected() )
            list.append( i->getFilePath() );
    if ( list.count() == 0 )
        return;
    QMessageBox::warning( this, tr( "Change permissions" ),
                          tr( "Are you sure?" ), tr( "Yes" ),
                          tr( "No" ) );
}

void NMResultView::parentDir()
{
    QString dir = m_currentDir + "./..";   // vendor: inline operator+ (copy, fromLatin1, +=)
    setDir( dir );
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

#include "nmresultview.moc"
