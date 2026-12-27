/*
 * filebrowser.cpp -- NMFileItem, NMFileView and NMFileBrowser of libnmui.so.1 (NP1501).
 *
 * Reconstructed from the vendor library (disassembly + Ghidra decompile), starting from
 * two sources: rmanager's merged filebrowser.cpp (notes 15; the vendor's rmanager has its
 * own, later copy of these classes -- the functions of the same size are taken from it)
 * and the upstream Opie file browser (noncore/unsupported/filebrowser), whose FileView
 * cut/copy/paste/del/newFolder/chPerm the library still carries, with the shell commands
 * run through local8Bit() and the updateDir() calls after cut/del/newFolder removed (the
 * dnotify signal refreshes the list instead).
 *
 * Definition order: the reverse of the vendor's address order (g++ 4.1 emits a unit's
 * functions roughly in reverse definition order; notes 15, function-order pass).
 */

#include "nmfilebrowser.h"
#include "nmfiletypeiconset.h"
#include "gbkstring.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpe/config.h>
#include <qpe/applnk.h>
#include <qcopchannel_qws.h>
#include <qmessagebox.h>
#include <qdir.h>
#include <qfile.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpixmap.h>
#include <qdatetime.h>
#include <qevent.h>
#include <qscrollbar.h>

#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <sys/stat.h>
#include <qpe/noahrootfs.h>
#include "noahdirwatch.h"
#include <qpe/noahfileops.h>   /* empty on the device */

NMFileView * NMFileBrowser::fileView = 0;

QString NMFileBrowser::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
{
	// X.png / X_clk.png / X_gry.png under pics/np1000/explorer/: disabled -> _gry,
	// pressed (state bits 0 and 1 both set) -> _clk. Other buttons get the bare
	// directory (vendor quirk).
	QString s = QPEApplication::qpeDir();
	s += "pics/np1000/explorer/";
	bool up = !( ( state & 1 ) && ( state & 2 ) );
	switch ( button ) {
	case 4:
		if ( bDeleteAbled )
			s += QString( up ? "delete.png" : "delete_clk.png" );
		else
			s += QString( "delete_gry.png" );
		break;
	case 5:
		if ( bRenameAbled )
			s += QString( up ? "rename.png" : "rename_clk.png" );
		else
			s += QString( "rename_gry.png" );
		break;
	case 6:
		if ( bSelAllOn )
			s += QString( "selall.png" );
		else
			s += QString( "unselall.png" );
		break;
	default:
		break;
	}
	return s;
}


NMFileView::NMFileView( const QString & dir, QWidget * parent, const char * name,
		bool hidden, bool symlinks, bool thumbnails )
	: QListView( parent, name ),
	  fd( 0 ),
	  rn( 0 ), itemToRename( 0 ),
	  showHidden( hidden ), showSymlinks( symlinks ), showThumbnails( thumbnails ),
	  menuKeepsOpen( FALSE ), m_NameFilter( "*" )
{
	setShowSortIndicator( TRUE );
	addColumn( tr( "Name" ) );
	addColumn( tr( "Size" ) );
	setColumnWidthMode( 0, Manual );
	setColumnAlignment( 1, AlignRight );
	generateDir( dir );
	connect( this, SIGNAL( clicked(QListViewItem*) ), this, SLOT( itemClicked(QListViewItem*) ) );
	connect( this, SIGNAL( doubleClicked(QListViewItem*) ), this, SLOT( itemDblClicked(QListViewItem*) ) );
	// Vendor quirk: cancelMenuTimer() is not a slot of the library's NMFileView (the
	// upstream context-menu timer is gone), so this connect fails at run time with
	// "No such slot".
	connect( this, SIGNAL( selectionChanged() ), this, SLOT( cancelMenuTimer() ) );
}


NMFileBrowser::NMFileBrowser( QWidget * parent, const char * name, bool modal, WFlags f )
	: NMQDialog( parent, name, modal, f ),
	  bDeleteAbled( TRUE ), bRenameAbled( TRUE ), bSelAllOn( FALSE ), bNeedConfirm( TRUE )
{
	init( QDir::current().canonicalPath() );
}


// The SIGRTMIN+1 (dnotify) handler init() installs: refresh the list.
#ifdef NOAH_DIR_WATCH
static void dirChanged()
#else
static void dirChangedSignal( int, siginfo_t *, void * )
#endif
{
	if ( NMFileBrowser::fileView )
		NMFileBrowser::fileView->updateDir();
}


void NMFileView::setNameFilter( const QString & nameFilter )
{
	m_NameFilter = nameFilter;
	updateDir();
}


void NMFileBrowser::cardMessage( const QCString & msg, const QByteArray & )
{
	if ( msg == "mtabChanged()" )
		fileView->updateDir();
}


void NMFileView::chPerm()
{
	// The upstream Opie FileView::chPerm without the filePermissions dialog: the
	// selected paths are collected, and the question is asked only when at least one
	// item is selected. No chmod: Yes only refreshes the list. `cmd` is a never-used
	// upstream local; this upstream form (early return, while loop) is the one that
	// compiles to the vendor's code.
	NMFileItem * i;
	QStringList fl;
	QString cmd;

	if ( ( i = (NMFileItem *) firstChild() ) == 0 ) return;

	while ( i ) {
		if ( i->isSelected() ) {
			fl += i->getFilePath();
		}
		i = (NMFileItem *) i->nextSibling();
	}
	if ( fl.count() < 1 ) return;
	if ( QMessageBox::warning( this, tr( "Change permissions" ), tr( "Are you sure?" ),
				tr( "Yes" ), tr( "No" ) ) == 0 ) {
		updateDir();
	}
}


void NMFileView::updateDir()
{
	// Inside the SD card the card size is probed first; when the probe fails the
	// vendor COMPARES currentDir with "/mnt" and discards the result (a typo for '=',
	// so the intended fallback to /mnt never happens). Reproduced literally.
	if ( currentDir.startsWith( "/mnt/mmc" ) ) {
		QString total, avail;
		if ( !Global::Np1000_getSdSize( total, avail ) )
			(void)( currentDir == "/mnt" );
	}
	generateDir( currentDir );
}


void NMFileView::itemClicked( QListViewItem * i )
{
	NMFileItem * t = (NMFileItem *) i;

	if ( t == 0 )
		return;
	if ( t->isDir() )
		setDir( t->getFilePath() );
}


void NMFileBrowser::setDir( const QString & dir )
{
	fileView->setDir( dir );
}


void NMFileView::setDir( const QString & dir )
{
	if ( dir.startsWith( "/dev" ) ) {
		QMessageBox::warning( this, tr( "File Manager" ),
			tr( "Can't show /dev/ directory." ), tr( "&Ok" ) );
		return;
	}
	dirHistory += currentDir;
	generateDir( dir );
}


void NMFileView::lastDir()
{
	if ( dirHistory.isEmpty() )
		return;
	QString dir = dirHistory.last();
	// QValueList's VALUE overload: every entry equal to the last one is removed (the
	// history can hold duplicates), with the dead ASSERT of qvaluelist.h.
	dirHistory.remove( dirHistory.last() );
	generateDir( dir );
}


void NMFileView::generateDir( const QString & dir )
{
	// Only the storage areas are listed; anything else lists /mnt/.
	QString path = "/mnt/";
	if ( dir.startsWith( "/mnt/mmc" ) || dir.startsWith( "/mnt/UsrDisk" ) )
		path = dir;

	QDir d( path );
	if ( !d.exists() || ( d.exists() && !d.isReadable() ) )
		return;

	currentDir = d.canonicalPath();

	if ( !showHidden )
		d.setFilter( QDir::Dirs | QDir::Files );
	else
		d.setFilter( QDir::Dirs | QDir::Files | QDir::Hidden | QDir::All );
	d.setSorting( QDir::Name | QDir::DirsFirst | QDir::IgnoreCase | QDir::Reversed );
	d.setNameFilter( m_NameFilter );
	d.setMatchAllDirs( TRUE );

	// No null check on the list (vendor quirk).
	const QFileInfoList * list = d.entryInfoList();
#ifdef __mips__
	QFileInfoListIterator it( *list );
#else
	QFileInfoList none;
	QFileInfoListIterator it( list ? *list : none );
#endif
	QFileInfo * fi;

	clear();

	// /mnt shows the storage areas with total and usable size columns.
	if ( currentDir == "/mnt" ) {
		if ( columns() == 2 ) {
			removeColumn( 1 );
			addColumn( tr( "TotalSize" ) );
			addColumn( tr( "UsableSize" ) );
			setColumnWidth( 0, 170 );
			setColumnWidth( 1, 60 );
			setColumnWidth( 2, 80 );
			setColumnWidthMode( 0, Manual );
			setColumnAlignment( 1, AlignRight );
			setColumnAlignment( 2, AlignRight );
		}
	} else {
		if ( columns() == 3 ) {
			removeColumn( 1 );
			removeColumn( 1 );
			addColumn( tr( "Size" ) );
			setColumnWidth( 0, 240 );
			setColumnWidth( 1, 60 );
			setColumnWidthMode( 0, Manual );
			setColumnAlignment( 1, AlignRight );
		}
	}

	while ( ( fi = it.current() ) ) {
		// At /mnt only "mmc" (with a card present) and "UsrDisk" are listed.
		if ( currentDir == "/mnt" ) {
			if ( fi->fileName().compare( "mmc" ) == 0 ) {
				QString total, avail;
				if ( !Global::Np1000_getSdSize( total, avail ) ) {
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
		if ( !showSymlinks && fi->isSymLink() ) {
			++it;
			continue;
		}
		(void) new NMFileItem( (QListView *) this, *fi );
		++it;
	}

	emit dirChanged();

	// Watch the directory (dnotify, signal SIGRTMIN+1, see NMFileBrowser::init). The
	// descriptor is never closed and is not checked (vendor quirks).
#ifdef NOAH_DIR_WATCH
	fd = NoahDirWatch::openDir( NOAH_PATH_C( path.local8Bit() ) );
#else
	fd = open( NOAH_PATH_C( path.local8Bit() ), O_RDONLY );
#endif
	fcntl( fd, F_SETSIG, SIGRTMIN + 1 );
	fcntl( fd, F_NOTIFY, DN_DELETE | DN_CREATE | DN_RENAME );
}


void NMFileBrowser::setNameFilter( const QString & nameFilter )
{
	fileView->setNameFilter( nameFilter );
}


void NMFileView::endRenaming()
{
	// Cancelled: restore the selection state rename() saved. Accepted: rename, with a
	// warning on failure. No updateDir() (the dnotify signal refreshes the list).
	if ( rn == 0 || itemToRename == 0 )
		return;
	if ( rn->result() != QDialog::Accepted )
		setSelected( itemToRename, selected );
	else if ( !itemToRename->rename( rn->text() ) )
		QMessageBox::warning( this, tr( "Rename file" ), tr( "Rename failed!" ),
			tr( "&Ok" ) );
	itemToRename = 0;
}


bool NMFileItem::rename( const QString & name )
{
	// FALSE for an empty name, forbidden characters, a leading dot and a failed
	// rename(2); TRUE on success and when the replace prompt is declined (silent no-op).
	QString oldpath, newpath;

	if ( name.isEmpty() )
		return FALSE;

	if ( name.contains( QRegExp( "[/\"'\\*\\?]" ) ) )
		return FALSE;

	if ( name.startsWith( "." ) )
		return FALSE;

	oldpath = fileInfo.filePath();
	newpath = fileInfo.dirPath() + "/" + name;

	if ( QFile::exists( newpath ) ) {
		// 信息提示 / 文件重名,确定替换? / 是 / 否
		if ( QMessageBox::warning( 0, gbkString( "信息提示" ),
					gbkString( "文件重名,确定替换?" ),
					gbkString( "是" ), gbkString( "否" ) ) != 0 )
			return TRUE;
	}

	if ( ::rename( NOAH_PATH_C( oldpath.local8Bit() ), NOAH_PATH_C( newpath.local8Bit() ) ) != 0 )
		return FALSE;
	else
		return TRUE;
}


void NMFileView::parentDir()
{
	setDir( currentDir + "./.." );
}


void NMFileBrowser::ButtonClicked( WindowDecorationInterface::Button button )
{
	// Title-bar buttons: 4 delete, 5 rename, 6 select all / none. Every exit flushes.
	switch ( button ) {
	case 4:
		if ( bDeleteAbled )
			fileView->del();
		break;
	case 5:
		if ( bRenameAbled )
			fileView->rename();
		break;
	case 6:
		bSelAllOn = !bSelAllOn;
		if ( bSelAllOn )
			fileView->selectAll();
		else
			fileView->deselectAll();
		break;
	default:
		break;
	}
#ifndef NOAH_NO_SYNC	/* host builds: no flush of the device's flash */
	system( "sync;cat /proc/jz/ssfdc" );
#endif
}


void NMFileView::del()
{
	NMFileItem * i;
	QStringList fl;
	QString cmd;
	int err;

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

	if ( QMessageBox::warning( this, tr( "Delete" ), tr( "Are you sure?" ),
				tr( "Yes" ), tr( "No" ) ) == 0 ) {
		for ( QStringList::Iterator it = fl.begin(); it != fl.end(); ++it ) {
#ifdef NOAH_HOST_ROOTFS
			err = noahRemove( *it );
#else
			cmd = "/bin/rm -rf \"" + (*it) + "\"";
			err = system( NOAH_SHELL_C( cmd.local8Bit() ) );
#endif
			if ( err != 0 ) {
				QMessageBox::warning( this, tr( "Delete" ), tr( "Delete failed!" ),
					tr( "Ok" ) );
				break;
			}
		}
	}
}


void NMFileView::newFolder()
{
	int t = 1;
	NMFileItem * i;
	QString nd = currentDir + "/NewFolder";

	while ( QFile( nd ).exists() ) {
		nd.sprintf( "%s/NewFolder (%d)", (const char *) currentDir, t++ );
	}

	if ( mkdir( NOAH_PATH_C( (const char *) nd ), 0777 ) != 0 ) {
		QMessageBox::warning( this, tr( "New folder" ),
			tr( "Folder creation failed!" ),
			tr( "Ok" ) );
		return;
	}

	if ( ( i = (NMFileItem *) firstChild() ) == 0 )
		return;

	while ( i ) {
		if ( i->isDir() && ( i->getFilePath() == nd ) ) {
			setCurrentItem( i );
			rename();
			break;
		}
		i = (NMFileItem *) i->nextSibling();
	}
}


NMFileView::~NMFileView()
{
	// RE: the inlined QValueList/QString member destructors give D1 19 lines of strict
	// diff (s0/s1 and block order; the other copies are identical). emu.py (EMU_PRENAMES=1):
	// 40 seeds, 0 mismatching.
	delete rn;
	rn = 0;
}


void NMFileView::paste()
{
	int i, err;
	QString cmd, dest, basename, cd = currentDir;

	if ( cd == "/" )
		cd = "";

	for ( QStringList::Iterator it = flist.begin(); it != flist.end(); ++it ) {
		basename = (*it).mid( (*it).findRev( "/" ) + 1, (*it).length() );

		dest = cd + "/" + basename;
		if ( QFile( dest ).exists() ) {
			i = 1;
			dest = cd + "/Copy of " + basename;
			while ( QFile( dest ).exists() ) {
				dest.sprintf( "%s/Copy (%d) of %s", (const char *) cd, i++,
					(const char *) basename );
			}
		}

		// Directories are copied recursively with cp.
		if ( QFileInfo( (*it) ).isDir() ) {
#ifdef NOAH_HOST_ROOTFS
			err = noahCopy( *it, dest );
#else
			cmd = "/bin/cp -fpR \"" + (*it) + "\" " + "\"" + dest + "\"";
			err = system( NOAH_SHELL_C( cmd.local8Bit() ) );
#endif
		} else if ( !copyFile( dest, (*it) ) ) {
			err = -1;
		} else {
			err = 0;
		}

		if ( err != 0 ) {
			QMessageBox::warning( this, tr( "Paste file" ), tr( "Paste failed!" ),
				tr( "Ok" ) );
			break;
		} else {
			updateDir();
			QListViewItem * i = firstChild();
			basename = dest.mid( dest.findRev( "/" ) + 1, dest.length() );

			while ( i ) {
				if ( i->text( 0 ) == basename ) {
					setCurrentItem( i );
					ensureItemVisible( i );
					break;
				}
				i = i->nextSibling();
			}
		}
	}
}


void NMFileView::selectAll()
{
	// Only the non-directories are selected. The vendor has a never-used local
	// QStringList (constructed and destroyed only).
	QStringList unusedList;
	NMFileItem * it = (NMFileItem *) firstChild();
	if ( it == 0 )
		return;
	for ( ; it != 0; it = (NMFileItem *) it->nextSibling() ) {
		if ( !it->isDir() )
			setSelected( it, TRUE );
	}
}


void NMFileBrowser::updateDirMenu()
{
	// The path label: the view's directory decoded from GBK, with the storage prefixes
	// replaced by their names, and the matching location icon.
	QString iconName;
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
	pathPic->setPixmap( NMFileTypeIconSet::Instance()->icon( iconName ) );
	pathLabel->setText( text );
	updateStateLabel();
}


void NMFileBrowser::updateStateLabel()
{
	// The title-bar button states follow the selection: delete needs a selection
	// outside /mnt, rename exactly one selected item, select-all multi-selection.
	// Then the title-bar strip (24 px above the client area) is repainted through the
	// window-system manager.
	QStringList list;
	NMFileItem * first = 0;     // the first selected item: recorded, never used (vendor)
	NMFileItem * i = (NMFileItem *) fileView->firstChild();
	// Vendor quirk: an empty view returns here, so the button states and the title
	// bar keep the previous directory's values.
	if ( i == 0 )
		return;
	for ( ; i; i = (NMFileItem *) i->nextSibling() ) {
		if ( i->isSelected() ) {
			list.append( i->getFilePath() );
			if ( first == 0 )
				first = i;
		}
	}
	if ( list.count() != 0 && cd().compare( "/mnt/" ) != 0 && cd().compare( "/mnt" ) != 0 ) {
		bDeleteAbled = TRUE;
		if ( list.count() == 1 )
			bRenameAbled = TRUE;
		else
			bRenameAbled = FALSE;
		if ( isMultiSelection() )
			bSelAllOn = TRUE;
		else
			bSelAllOn = FALSE;
	} else {
		bDeleteAbled = FALSE;
		bRenameAbled = FALSE;
		bSelAllOn = FALSE;
	}
	QApplication::postEvent( topData()->qwsManager,
		new QPaintEvent( QRect( 0, -24, width(), 24 ), FALSE ) );
}


void NMFileView::cut()
{
	// RE: not instruction-identical (37 lines of strict diff, same size and the same
	// call multiset). The differences are the spill-slot numbering and which of the
	// QString destructors stay out of line (the call sites of the 10 out-of-line
	// ~QString() calls differ; unit-wide inliner tie-breaks, unchanged by the function
	// order search). emu.py: 40 seeds, 0 mismatching.
	int err;
	QString cmd, dest, basename, cd = "/tmp/qpemoving";
	QStringList newflist;
	newflist.clear();

#ifdef NOAH_HOST_ROOTFS
	noahRemove( cd );
	noahMakeDir( cd );
#else
	cmd = "rm -rf " + cd;
	system( NOAH_SHELL_C( cmd.local8Bit() ) );
	cmd = "mkdir " + cd;
	system( NOAH_SHELL_C( cmd.local8Bit() ) );
#endif

	// The names of the files to cut.
	NMFileItem * item;

	if ( ( item = (NMFileItem *) firstChild() ) == 0 )
		return;

	flist.clear();
	while ( item ) {
		if ( item->isSelected() ) {
			flist += item->getFilePath();
		}
		item = (NMFileItem *) item->nextSibling();
	}

	// Move them into the temporary directory.
	for ( QStringList::Iterator it = flist.begin(); it != flist.end(); ++it ) {
		basename = (*it).mid( (*it).findRev( "/" ) + 1, (*it).length() );

		dest = cd + "/" + basename;

		newflist += dest;

#ifdef NOAH_HOST_ROOTFS
		err = noahMove( *it, cd );
#else
		cmd = "/bin/mv -f \"" + (*it) + "\" " + "\"" + dest + "\"";
		err = system( NOAH_SHELL_C( cmd.local8Bit() ) );
#endif

		if ( err != 0 ) {
			QMessageBox::warning( this, tr( "Cut file" ), tr( "Cut failed!" ),
				tr( "Ok" ) );
			break;
		} else {
			QListViewItem * im = firstChild();
			basename = dest.mid( dest.findRev( "/" ) + 1, dest.length() );

			while ( im ) {
				if ( im->text( 0 ) == basename ) {
					setCurrentItem( im );
					ensureItemVisible( im );
					break;
				}
				im = im->nextSibling();
			}
		}
	}

	// The list now points into the temporary directory, so that paste works.
	flist = newflist;
}


NMFileItem::NMFileItem( QListView * parent, const QFileInfo & fi )
	: QListViewItem( parent ), fileInfo( fi )
{
	// The storage roots get a name, a total and a free size; the user disk shows
	// "1.0G" unless its total is above 1 GiB (vendor quirk: column 1 keeps the fixed
	// text for smaller disks). Ordinary rows read the ARGUMENT fi, not the member copy,
	// and the name is decoded from the file system encoding (GBK).
	QString iconName;
	QString path = fileInfo.filePath();
	double avail, total;

	if ( path.compare( QString( "/mnt/UsrDisk" ) ) == 0 ) {
		iconName = "LOCAL";
		setText( 0, QObject::tr( "local" ) );
		setText( 1, QObject::tr( "1.0G" ) );
		if ( Global::Np1000_getUsrDiskSize( total, avail ) ) {
			// c.le.d in the vendor: a NaN total also replaces "1.0G".
			if ( !( total <= 1073741824.0 ) )
				setText( 1, sizeString( total ) + " " );
			setText( 2, sizeString( avail ) + " " );
		} else {
			setText( 2, QObject::tr( "Unknow" ) );
		}
	} else if ( path.compare( QString( "/mnt/mmc" ) ) == 0 ) {
		iconName = "SD_CARD";
		setText( 0, QObject::tr( "storage" ) );
		if ( Global::Np1000_getSdSize( avail, total ) ) {
			setText( 1, sizeString( avail ) + " " );
			setText( 2, sizeString( total ) + " " );
		} else {
			setText( 1, QObject::tr( "Unknow" ) );
			setText( 2, QObject::tr( "Unknow" ) );
		}
	} else {
		QTextCodec * codec = QTextCodec::codecForName( "gbk", 0 );
		setText( 0, codec->toUnicode( fi.fileName().local8Bit().data() ) );

		if ( fi.isDir() )
			setText( 1, QString( "<DIR> " ) );
		else
			setText( 1, sizeString( fi.size() ) + " " );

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
	}

	setPixmap( 0, NMFileTypeIconSet::Instance()->icon( iconName ) );
}


void NMFileView::copy()
{
	// Cut files are not kept any longer than necessary.
#ifdef NOAH_HOST_ROOTFS
	noahRemove( "/tmp/qpemoving" );
#else
	system( NOAH_SHELL_C( "rm -rf /tmp/qpemoving" ) );
#endif

	NMFileItem * i;

	if ( ( i = (NMFileItem *) firstChild() ) == 0 )
		return;

	flist.clear();
	while ( i ) {
		if ( i->isSelected() ) {
			flist += i->getFilePath();
		}
		i = (NMFileItem *) i->nextSibling();
	}
}


QString NMFileItem::key( int column, bool ascending ) const
{
	// A scratch QString (tmp, the sprintf target) and the two one-character direction
	// prefixes (QChar row 0; cell 0x00 or 0xff). ".." and the user disk sort first.
	QString tmp, s1, s2;
	s1 = QChar( (uchar)( ascending ? 0x00 : 0xff ) );
	s2 = QChar( (uchar)( ascending ? 0xff : 0x00 ) );

	if ( fileInfo.isDir() ) {
		if ( column == 0 ) {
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


QString NMFileItem::getFileDate()
{
	QDate d = fileInfo.lastModified().date();
	QString s;
	return s.sprintf( "%4d-%02d-%02d", d.year(), d.month(), d.day() );
}


QString NMFileItem::sizeString( double size )
{
	QString s;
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


bool NMFileItem::isLib()
{
	QString base = fileInfo.baseName();
	bool r = false;
	if ( qstrncmp( "lib", base.latin1(), 3 ) == 0 ) {
		r = fileInfo.extension( TRUE ).contains( "so", TRUE )
			|| fileInfo.extension( TRUE ).contains( "a", TRUE );
	}
	return r;
}


void NMFileView::itemDblClicked( QListViewItem * i )
{
	NMFileItem * t = (NMFileItem *) i;

	if ( t == 0 )
		return;
	if ( t->launch() == -1 ) {
		QMessageBox::warning( this, tr( "Launch Application" ),
			tr( "Launch failed!" ), tr( "Ok" ) );
	}
}


void NMFileView::run()
{
	// No null check (vendor quirk).
#ifndef __mips__
	if ( !currentItem() )
		return;
#endif
	( (NMFileItem *) currentItem() )->launch();
}


int NMFileItem::launch()
{
	DocLnk doc( fileInfo.filePath(), FALSE );
	doc.execute();
	listView()->clearSelection();
	return 1;
}


void NMFileBrowser::init( const QString & dir )
{
	setName( "FileBrowser" );
	// libqte's np1500 QWidget byte at +0x30 (read by the decoration's Close button).
	qt_vendor_reserved = TRUE;
	setCaption( tr( "File Manager" ) );

	connect( qApp, SIGNAL( aboutToQuit() ), this, SLOT( cleanUp() ) );

	Config cfg( "Filebrowser" );
	cfg.setGroup( "View" );
	bool showHidden = ( cfg.readEntry( "Hidden", "FALSE" ) == "TRUE" );
	bool showSymlinks = ( cfg.readEntry( "Symlinks", "TRUE" ) == "TRUE" );
	bool showThumbnails = ( cfg.readEntry( "Thumbnails", "FALSE" ) == "TRUE" );
	cfg.setGroup( "Menu" );
	bool menuKeepsOpen = ( cfg.readEntry( "KeepOpen", "TRUE" ) == "TRUE" );

	QColor bg( 0xbe, 0xc5, 0xca );

	// Zone A: the location icon and the path.
	zoneA = new QWidget( this, 0, 0 );
	zoneA->setBackgroundColor( bg );
	zoneA->setFixedHeight( 26 );

	pathPic = new QLabel( zoneA, 0, 0 );
	pathPic->setBackgroundColor( bg );
	QString pic = QPEApplication::qpeDir();
	pic += "pics/np1000/explorer/";
	pic += "local.png";
	pathPic->setPixmap( QPixmap( pic ) );

	pathLabel = new QLabel( zoneA, 0, 0 );
	pathLabel->setBackgroundColor( bg );
#ifdef NOAH_HOST_RESIZE
	// Host resize: the label takes the width; the icon keeps what it gets
	// at the vendor width (320 - 290), so the path stays where it was.
	pathPic->setFixedWidth( 30 );
#else
	pathLabel->setFixedWidth( 290 );
#endif
	pathLabel->setAlignment( AlignLeft );

	zoneALayout = new QHBoxLayout( zoneA, 0, -1, 0 );
	zoneALayout->addWidget( pathPic );
	zoneALayout->addWidget( pathLabel );

	// Zone C: the OK and Cancel buttons.
	zoneC = new QWidget( this, 0, 0 );
	zoneC->setFixedHeight( 26 );

	okButton = new QPushButton( zoneC, 0 );
	okButton->setFixedHeight( 26 );
	okButton->setText( tr( "OK" ) );
	connect( okButton, SIGNAL( clicked() ), this, SLOT( accept() ) );

	cancelButton = new QPushButton( zoneC, 0 );
	cancelButton->setFixedHeight( 26 );
	cancelButton->setText( tr( "Cancel" ) );
	connect( cancelButton, SIGNAL( clicked() ), this, SLOT( reject() ) );
	// The signal is connected through SLOT() (code 1): lostFocus is a signal, and Qt
	// accepts a signal as the receiving member.
	connect( cancelButton, SIGNAL( clicked() ), this, SLOT( lostFocus() ) );

	zoneCLayout = new QGridLayout( zoneC, 1, 5, 0, -1, 0 );
	zoneCLayout->addWidget( okButton, 0, 1 );
	zoneCLayout->addWidget( cancelButton, 0, 3 );

	// The view is static: a previous browser's view is deleted first.
	if ( fileView ) {
		delete fileView;
		fileView = 0;
	}
	fileView = new NMFileView( dir, this, 0, showHidden, showSymlinks, showThumbnails );
	fileView->setAllColumnsShowFocus( TRUE );
	fileView->setMenuKeepsOpen( menuKeepsOpen );
#ifdef NOAH_HOST_RESIZE
	// Host resize: the list takes the height (162 at the vendor's 214).
	fileView->setMinimumHeight( 60 );
#else
	fileView->setFixedHeight( 162 );
#endif

	vLayout = new QVBoxLayout( this, 0, -1, 0 );
	vLayout->addWidget( zoneA );
	vLayout->addWidget( fileView );
	vLayout->addWidget( zoneC );

	connect( fileView, SIGNAL( dirChanged() ), this, SLOT( updateDirMenu() ) );
	connect( fileView, SIGNAL( dirChanged() ), this, SLOT( updateStateLabel() ) );
	connect( fileView, SIGNAL( selectionChanged() ), this, SLOT( updateStateLabel() ) );

	updateDirMenu();
	setMultiSelection( FALSE );

	cardChannel = new QCopChannel( "QPE/Card", this, 0 );
	connect( cardChannel, SIGNAL( received(const QCString&,const QByteArray&) ),
		this, SLOT( cardMessage(const QCString&,const QByteArray&) ) );

#ifdef NOAH_DIR_WATCH
	(void) new NoahDirWatch( this, dirChanged );
#else
	struct sigaction sa;
	sa.sa_sigaction = dirChangedSignal;
	sigemptyset( &sa.sa_mask );
	sa.sa_flags = SA_SIGINFO;
	sigaction( SIGRTMIN + 1, &sa, 0 );
#endif
}


void NMFileView::addToDocuments()
{
	// No null check on currentItem() (vendor quirk). The link name is the column-0 text
	// with everything from the first '.' removed.
	NMFileItem * item = (NMFileItem *) currentItem();
#ifndef __mips__
	if ( !item )
		return;
#endif
	DocLnk lnk;
	QString name = item->text( 0 );
	name.replace( QRegExp( "\\..*", TRUE, FALSE ), QString( "" ) );
	lnk.setName( name );
	lnk.setFile( item->getFilePath() );
	lnk.writeLink();
}


NMFileBrowser::~NMFileBrowser()
{
	delete pathPic;
	pathPic = 0;
	delete pathLabel;
	pathLabel = 0;
	delete zoneALayout;
	zoneALayout = 0;
	delete zoneA;
	zoneA = 0;
	delete fileView;
	fileView = 0;
	delete vLayout;
	vLayout = 0;
	delete cancelButton;
	cancelButton = 0;
	delete okButton;
	okButton = 0;
	delete zoneCLayout;
	zoneCLayout = 0;
	delete zoneC;
	zoneC = 0;
	delete cardChannel;
	cardChannel = 0;
}


void NMFileBrowser::cleanUp()
{
#ifdef NOAH_HOST_ROOTFS
	noahRemove( "/tmp/filebrowserThumbnailCache" );
#else
	QString cmd = "rm -rf /tmp/filebrowserThumbnailCache";
	system( NOAH_SHELL_C( cmd.local8Bit() ) );
#endif
}


QString NMFileBrowser::GetButtonTip( WindowDecorationInterface::Button button )
{
	QString tip( "" );
	switch ( button ) {
	case 4:
		tip = tr( "clicked to delete the select item" );
		break;
	case 5:
		tip = tr( "clicked to rename the select file" );
		break;
	default:
		tip = NMTitleButtonsInterface::GetButtonTip( button );
		break;
	}
	return tip;
}


void NMFileBrowser::accept()
{
	// Nothing selected: with bNeedConfirm a warning, and the dialog stays open. A single
	// selected directory is opened in the list instead of closing the dialog.
	// The gotos, the do-while and the two accept()/lostFocus() tails (merged by the
	// compiler) follow the vendor's block layout; RE: the vendor keeps &fileView in a
	// saved register for the setDir call where ours reloads it from the GOT (10 lines of
	// strict diff, register choice only; emu.py: 40 seeds, 0 mismatching).
	if ( fileView->isMultiSelection() ) {
		NMFileItem * i = firstChild();
		if ( i ) {
			do {
				if ( i->isSelected() )
					goto selected;
				i = (NMFileItem *) i->nextSibling();
			} while ( i );
		}
	} else if ( selectedItem() ) {
		goto selected;
	}
	if ( bNeedConfirm ) {
		QMessageBox::warning( this, tr( "Warning" ),
			tr( "Please select item,then click ok." ), tr( "&Ok" ) );
		return;
	}
	QDialog::accept();
	emit lostFocus();
	return;
selected:
	if ( !fileView->isMultiSelection() && selectedItem()->isDir() ) {
		fileView->setDir( selectedItem()->getFilePath() );
		return;
	}
	QDialog::accept();
	emit lostFocus();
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


// Dead code in the vendor library (exported, never called): the upstream Opie
// FileView::copyFile (paste() calls it for plain files).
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
	if ( stat( NOAH_PATH_C( (const char *) src ), &status ) == 0 ) {
		chmod( NOAH_PATH_C( (const char *) dest ), status.st_mode );
	}

	return success;
}


unsigned int NMFileItem::getFileSize()
{
	return fileInfo.size();
}


void NMFileView::resizeEvent( QResizeEvent * e )
{
	setColumnWidth( 0, width() - 2 * lineWidth() - 20 - columnWidth( 1 ) - columnWidth( 2 ) );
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


void NMFileBrowser::setMultiSelection( bool enable )
{
	fileView->setMultiSelection( enable );
	if ( enable )
		SetCustomButtons( 3 );
	else
		SetCustomButtons( 2 );
}


void NMFileView::rename()
{
	// RE: 30 lines of strict diff (the vendor's copy is 8 bytes longer: an inlined
	// ~QString release block laid out cold); loop, pixmap and tail variants tried without
	// gain. emu.py: 40 seeds, 0 mismatching.
	// The dialog only opens when exactly one item is selected (other counts: silent
	// return). It is cached (rn; parent() = the view's parent) and the lostFocus ->
	// endRenaming connect is made once.
	itemToRename = (NMFileItem *) currentItem();
	if ( itemToRename == 0 )
		return;
	itemToRename->pixmap( 0 );               // vendor discards the result (quirk)
	ensureItemVisible( itemToRename );
	horizontalScrollBar()->setValue( 0 );
	selected = isSelected( itemToRename );
	QStringList list;
	for ( NMFileItem * it = (NMFileItem *) firstChild(); it != 0; it = (NMFileItem *) it->nextSibling() ) {
		if ( it->isSelected() )
			list.append( it->getFilePath() );
	}
	if ( list.count() != 1 )
		return;
	if ( rn == 0 ) {
		rn = new NMFileRename( (QWidget *) parent(), 0, TRUE, 0 );
		connect( rn, SIGNAL( lostFocus() ), this, SLOT( endRenaming() ) );
	}
	rn->setText( itemToRename->text( 0 ) );
	rn->selectAll();
	rn->showMaximized();
}


bool NMFileBrowser::isSelected( const QListViewItem * item ) const
{
	return fileView->isSelected( item );
}


NMFileItem * NMFileBrowser::selectedItem() const
{
	return (NMFileItem *) fileView->selectedItem();
}


bool NMFileBrowser::isMultiSelection() const
{
	return fileView->isMultiSelection();
}


NMFileItem * NMFileBrowser::firstChild() const
{
	return (NMFileItem *) fileView->firstChild();
}


QString NMFileBrowser::nameFilter() const
{
	return fileView->nameFilter();
}


QString NMFileView::nameFilter() const
{
	return m_NameFilter;
}


void NMFileBrowser::closeEvent( QCloseEvent * e )
{
	reject();
	emit lostFocus();
	QDialog::closeEvent( e );
}


void NMFileBrowser::setNeedConfirm( bool need )
{
	bNeedConfirm = need;
}


int NMFileBrowser::GetButtonIntervalWidth( WindowDecorationInterface::Button )
{
	return 2;
}


void NMFileBrowser::changeCaption( const QString & caption )
{
	setCaption( caption );
}


void NMFileView::setMenuKeepsOpen( bool keepOpen )
{
	menuKeepsOpen = keepOpen;
}


void NMFileView::setShowThumbnails( bool thumbnails )
{
	showThumbnails = thumbnails;
}


void NMFileView::setShowSymlinks( bool symlinks )
{
	showSymlinks = symlinks;
}


void NMFileView::setShowHidden( bool hidden )
{
	showHidden = hidden;
}
