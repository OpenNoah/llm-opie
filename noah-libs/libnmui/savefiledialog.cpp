/*
 * savefiledialog.cpp -- NMSaveFileItem, NMSaveFileView and NMSaveFileDialog of
 * libnmui.so.1 (NP1501): the save-file dialog (used by VLE; libide.so derives from it).
 *
 * The vendor unit is a copy of filebrowser.cpp's classes (the same functions have the
 * same sizes), so this file is filebrowser.cpp with the classes renamed, plus the
 * save-specific parts reconstructed from the vendor disassembly and Ghidra decompile:
 * - init(): one Save button, a "FileName" label and the name line edit in zone C, which
 *   sits ABOVE the list; SetCustomButtons(2); no fixed list height; the view's
 *   selectedFileChanged(QString) fills the line edit (updateFileName).
 * - accept(): name checks, "Can't save here." in /mnt, the replace? prompt (QUrl and
 *   QFileInfo of directory + "/" + name); GetSaveFileName() returns that path.
 * - NMSaveFileView: itemClicked/currentItemChanged emit selectedFileChanged(name) for
 *   files; the constructor also connects selectionChanged() -> currentItemChanged().
 * - NMSaveFileItem::drawThumbnail: upstream Opie dead code (as in rmanager).
 * - ButtonClicked tests bSelAllOn before toggling it; the base dialog has a task bar.
 *
 * Definition order: the reverse of the vendor's address order of this unit (which
 * differs from filebrowser.cpp's), the dnotify handler before init() as there.
 */

#include "nmsavefiledialog.h"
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
#include <qlineedit.h>
#include <qurl.h>
#include <qpixmap.h>
#include <qimage.h>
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

NMSaveFileView * NMSaveFileDialog::fileView = 0;

void NMSaveFileView::contentsMousePressEvent( QMouseEvent * e )
{
	QListView::contentsMousePressEvent( e );
}


void NMSaveFileView::del()
{
	NMSaveFileItem * i;
	QStringList fl;
	QString cmd;
	int err;

	if ( ( i = (NMSaveFileItem *) firstChild() ) == 0 )
		return;

	while ( i ) {
		if ( i->isSelected() ) {
			fl += i->getFilePath();
		}
		i = (NMSaveFileItem *) i->nextSibling();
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


void NMSaveFileView::selectAll()
{
	// Only the non-directories are selected. The vendor has a never-used local
	// QStringList (constructed and destroyed only).
	QStringList unusedList;
	NMSaveFileItem * it = (NMSaveFileItem *) firstChild();
	if ( it == 0 )
		return;
	for ( ; it != 0; it = (NMSaveFileItem *) it->nextSibling() ) {
		if ( !it->isDir() )
			setSelected( it, TRUE );
	}
}


NMSaveFileDialog::NMSaveFileDialog( QWidget * parent, const char * name, bool modal, WFlags f )
	: NMQDialog( parent, name, modal, f, TRUE ),     // hasTaskBar = TRUE (NMFileBrowser: FALSE)
	  bDeleteAbled( TRUE ), bRenameAbled( TRUE ), bSelAllOn( TRUE )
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
	if ( NMSaveFileDialog::fileView )
		NMSaveFileDialog::fileView->updateDir();
}


void NMSaveFileDialog::init( const QString & dir )
{
	setName( "SaveFileDialog" );
	// libqte's np1500 QWidget byte at +0x30 (read by the decoration's Close button).
	qt_vendor_reserved = TRUE;
	SetCustomButtons( 2 );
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

	// Zone C (shown above the list): "FileName", the name line edit and Save.
	zoneC = new QWidget( this, 0, 0 );
	zoneC->setBackgroundColor( bg );
	zoneC->setFixedHeight( 26 );

	fileNameLabel = new QLabel( zoneC, 0, 0 );
	fileNameLabel->setBackgroundColor( bg );
	fileNameLabel->setText( tr( "FileName" ) );

	fileNameEdit = new QLineEdit( zoneC, 0 );
	fileNameEdit->setAlignment( AlignLeft );

	okButton = new QPushButton( zoneC, 0 );
	okButton->setBackgroundColor( bg );
	okButton->setFixedHeight( 26 );
	okButton->setText( tr( "Save" ) );
	connect( okButton, SIGNAL( clicked() ), this, SLOT( accept() ) );
#ifdef NOAH_HOST_PORT
	connect( fileNameEdit, SIGNAL( returnPressed() ), this, SLOT( accept() ) );
#endif

	zoneCLayout = new QGridLayout( zoneC, 1, 3, 0, -1, 0 );
	zoneCLayout->addWidget( fileNameLabel, 0, 0 );
	zoneCLayout->addWidget( fileNameEdit, 0, 1 );
	zoneCLayout->addWidget( okButton, 0, 2 );

	// The view is static: a previous dialog's view is deleted first.
	if ( fileView ) {
		delete fileView;
		fileView = 0;
	}
	fileView = new NMSaveFileView( dir, this, 0, showHidden, showSymlinks, showThumbnails );
	fileView->setAllColumnsShowFocus( TRUE );
	fileView->setMenuKeepsOpen( menuKeepsOpen );

	vLayout = new QVBoxLayout( this, 0, -1, 0 );
	vLayout->addWidget( zoneA );
	vLayout->addWidget( zoneC );
	vLayout->addWidget( fileView );

	connect( fileView, SIGNAL( dirChanged() ), this, SLOT( updateDirMenu() ) );
	connect( fileView, SIGNAL( selectedFileChanged(QString) ), this, SLOT( updateFileName(QString) ) );
	connect( fileView, SIGNAL( dirChanged() ), this, SLOT( updateStateLabel() ) );
	connect( fileView, SIGNAL( selectionChanged() ), this, SLOT( updateStateLabel() ) );

	updateDirMenu();
	fileView->setMultiSelection( FALSE );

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


NMSaveFileView::NMSaveFileView( const QString & dir, QWidget * parent, const char * name,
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
	// Vendor quirk: cancelMenuTimer() is not a slot of the library's NMSaveFileView (the
	// upstream context-menu timer is gone), so this connect fails at run time with
	// "No such slot".
	connect( this, SIGNAL( selectionChanged() ), this, SLOT( cancelMenuTimer() ) );
	connect( this, SIGNAL( selectionChanged() ), this, SLOT( currentItemChanged() ) );
}


void NMSaveFileView::paste()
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


void NMSaveFileView::setNameFilter( const QString & nameFilter )
{
	m_NameFilter = nameFilter;
	updateDir();
}


void NMSaveFileDialog::cardMessage( const QCString & msg, const QByteArray & )
{
	if ( msg == "mtabChanged()" )
		fileView->updateDir();
}


void NMSaveFileView::chPerm()
{
	// The upstream Opie FileView::chPerm without the filePermissions dialog: the
	// selected paths are collected, and the question is asked only when at least one
	// item is selected. No chmod: Yes only refreshes the list. `cmd` is a never-used
	// upstream local; this upstream form (early return, while loop) is the one that
	// compiles to the vendor's code.
	NMSaveFileItem * i;
	QStringList fl;
	QString cmd;

	if ( ( i = (NMSaveFileItem *) firstChild() ) == 0 ) return;

	while ( i ) {
		if ( i->isSelected() ) {
			fl += i->getFilePath();
		}
		i = (NMSaveFileItem *) i->nextSibling();
	}
	if ( fl.count() < 1 ) return;
	if ( QMessageBox::warning( this, tr( "Change permissions" ), tr( "Are you sure?" ),
				tr( "Yes" ), tr( "No" ) ) == 0 ) {
		updateDir();
	}
}


void NMSaveFileView::updateDir()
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


void NMSaveFileDialog::setDir( const QString & dir )
{
	fileView->setDir( dir );
}


void NMSaveFileView::setDir( const QString & dir )
{
	if ( dir.startsWith( "/dev" ) ) {
		QMessageBox::warning( this, tr( "File Manager" ),
			tr( "Can't show /dev/ directory." ), tr( "&Ok" ) );
		return;
	}
	dirHistory += currentDir;
	generateDir( dir );
}


void NMSaveFileView::lastDir()
{
	if ( dirHistory.isEmpty() )
		return;
	QString dir = dirHistory.last();
	// QValueList's VALUE overload: every entry equal to the last one is removed (the
	// history can hold duplicates), with the dead ASSERT of qvaluelist.h.
	dirHistory.remove( dirHistory.last() );
	generateDir( dir );
}


void NMSaveFileView::newFolder()
{
	int t = 1;
	NMSaveFileItem * i;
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

	if ( ( i = (NMSaveFileItem *) firstChild() ) == 0 )
		return;

	while ( i ) {
		if ( i->isDir() && ( i->getFilePath() == nd ) ) {
			setCurrentItem( i );
			rename();
			break;
		}
		i = (NMSaveFileItem *) i->nextSibling();
	}
}


void NMSaveFileView::parentDir()
{
	setDir( currentDir + "./.." );
}


void NMSaveFileView::generateDir( const QString & dir )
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
		(void) new NMSaveFileItem( (QListView *) this, *fi );
		++it;
	}

	emit dirChanged();

	// Watch the directory (dnotify, signal SIGRTMIN+1, see NMSaveFileDialog::init). The
	// descriptor is never closed and is not checked (vendor quirks).
#ifdef NOAH_DIR_WATCH
	fd = NoahDirWatch::openDir( NOAH_PATH_C( path.local8Bit() ) );
#else
	fd = open( NOAH_PATH_C( path.local8Bit() ), O_RDONLY );
#endif
	fcntl( fd, F_SETSIG, SIGRTMIN + 1 );
	fcntl( fd, F_NOTIFY, DN_DELETE | DN_CREATE | DN_RENAME );
}


void NMSaveFileDialog::accept()
{
	// An empty name: warning. A single selected directory is opened in the list. In
	// /mnt (the storage roots) nothing can be saved. A name that is a directory opens it
	// and clears the line edit; an existing file asks "replace?" first. A name that is
	// not a valid URL is silently ignored (vendor).
	// RE: 4 lines of strict diff: the vendor keeps &fileView in a saved register for the
	// setDir call, ours reloads it from the GOT (as NMFileBrowser::accept). emu.py: 40 seeds,
	// 0 mismatching.
	if ( fileNameEdit->text().isNull() || fileNameEdit->text().isEmpty() ) {
		QMessageBox::warning( this, tr( "Warning" ),
			tr( "Please input filename first." ), tr( "&Ok" ) );
		return;
	}
	if ( fileView->isMultiSelection() ) {
		NMSaveFileItem * i = firstChild();
		if ( i ) {
			do {
				if ( i->isSelected() )
					goto selected;
				i = (NMSaveFileItem *) i->nextSibling();
			} while ( i );
		}
	} else if ( selectedItem() ) {
selected:
		if ( !fileView->isMultiSelection() && selectedItem()->isDir() ) {
			fileView->setDir( selectedItem()->getFilePath() );
			return;
		}
	}
	if ( fileView->cd().compare( "/mnt" ) == 0 ) {
		QMessageBox::warning( this, tr( "Warning" ),
			tr( "Can't save here." ), tr( "&Ok" ) );
		return;
	}
	QString name = fileView->cd() + "/" + fileNameEdit->text();
	QUrl url( name );
	if ( url.isValid() ) {
		QFileInfo fi( name );
		if ( fi.isDir() ) {
			fileView->setDir( name );
			fileNameEdit->setText( "" );
		} else {
			if ( fi.exists() ) {
				if ( QMessageBox::warning( this, tr( "warning" ), tr( "replace?" ),
						tr( "Yes" ), tr( "No" ) ) != 0 )
					return;
			}
			QDialog::accept();
			emit lostFocus();
		}
	}
}


NMSaveFileItem::NMSaveFileItem( QListView * parent, const QFileInfo & fi )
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


QString NMSaveFileItem::sizeString( double size )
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


// The upstream Opie FileItem::drawThumbnail (thumbnail cache under
// /tmp/filebrowserThumbnailCache), commands run through local8Bit(). Nothing in the
// library calls it (the NMSaveFileItem constructor does not draw thumbnails); it is kept
// because it was part of the vendor unit (its imports and its effect on the rest of
// the unit's code). Same body as in rmanager (notes 15).
QPixmap NMSaveFileItem::drawThumbnail( const QFileInfo & file )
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

		if ( !cachedFile.dir().exists() ) {
#ifdef NOAH_HOST_ROOTFS
			noahMakeDirs( cachedFile.dirPath() );
#else
			QString cmd = "/bin/mkdir -p \"" + cachedFile.dirPath() + "\"";
			system( NOAH_SHELL_C( cmd.local8Bit() ) );
#endif
		}

		if ( thumb.save( cachedFile.filePath(), QPixmap::imageFormat( file.filePath() ), 70 ) ) {
			// make thumbnail modify time the same as the image
#ifdef NOAH_HOST_ROOTFS
			noahCopyTimes( file.filePath(), cachedFile.filePath() );
#else
			QString cmd = "/bin/touch -r \"" + file.filePath() + "\" " +
				"\"" + cachedFile.filePath() + "\"";
			system( NOAH_SHELL_C( cmd.local8Bit() ) );
#endif
		}

		return thumb;
	}
}


void NMSaveFileView::endRenaming()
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


bool NMSaveFileItem::rename( const QString & name )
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


void NMSaveFileDialog::setNameFilter( const QString & nameFilter )
{
	fileView->setNameFilter( nameFilter );
}


void NMSaveFileDialog::updateDirMenu()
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


void NMSaveFileDialog::updateStateLabel()
{
	// The title-bar button states follow the selection: delete needs a selection
	// outside /mnt, rename exactly one selected item, select-all multi-selection.
	// Then the title-bar strip (24 px above the client area) is repainted through the
	// window-system manager.
	QStringList list;
	NMSaveFileItem * first = 0;     // the first selected item: recorded, never used (vendor)
	NMSaveFileItem * i = (NMSaveFileItem *) fileView->firstChild();
	// Vendor quirk: an empty view returns here, so the button states and the title
	// bar keep the previous directory's values.
	if ( i == 0 )
		return;
	for ( ; i; i = (NMSaveFileItem *) i->nextSibling() ) {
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


void NMSaveFileView::cut()
{
	// RE: not instruction-identical (202 lines of strict diff, same size and the same
	// call multiset). The differences are the spill-slot numbering and which of the
	// QString destructors stay out of line (the call sites of the 10 out-of-line
	// ~QString() calls differ; unit-wide inliner tie-breaks, unchanged by the function
	// order search). emu.py: 40 seeds, 1 mismatching seed, where one side runs the inline ~QString and the other
	// calls the out-of-line one (the emulator stubs calls).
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
	NMSaveFileItem * item;

	if ( ( item = (NMSaveFileItem *) firstChild() ) == 0 )
		return;

	flist.clear();
	while ( item ) {
		if ( item->isSelected() ) {
			flist += item->getFilePath();
		}
		item = (NMSaveFileItem *) item->nextSibling();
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


void NMSaveFileView::rename()
{
	// RE: 30 lines of strict diff (the vendor's copy is 8 bytes longer: an inlined
	// ~QString release block laid out cold); loop, pixmap and tail variants tried without
	// gain. emu.py: 40 seeds, 0 mismatching.
	// The dialog only opens when exactly one item is selected (other counts: silent
	// return). It is cached (rn; parent() = the view's parent) and the lostFocus ->
	// endRenaming connect is made once.
	itemToRename = (NMSaveFileItem *) currentItem();
	if ( itemToRename == 0 )
		return;
	itemToRename->pixmap( 0 );               // vendor discards the result (quirk)
	ensureItemVisible( itemToRename );
	horizontalScrollBar()->setValue( 0 );
	selected = isSelected( itemToRename );
	QStringList list;
	for ( NMSaveFileItem * it = (NMSaveFileItem *) firstChild(); it != 0; it = (NMSaveFileItem *) it->nextSibling() ) {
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


NMSaveFileView::~NMSaveFileView()
{
	// RE: the inlined QValueList/QString member destructors give D0 27 lines of strict
	// diff (s0/s1 and block order; the other copies are identical). emu.py (EMU_PRENAMES=1):
	// 40 seeds, 0 mismatching.
	delete rn;
	rn = 0;
}


void NMSaveFileView::itemClicked( QListViewItem * i )
{
	NMSaveFileItem * t = (NMSaveFileItem *) i;

	if ( t == 0 )
		return;
	if ( t->isDir() )
		setDir( t->getFilePath() );
	else
		emit selectedFileChanged( t->getFileName() );
}


// The chosen file: the list's directory + "/" + the name in the line edit.
QString NMSaveFileDialog::GetSaveFileName()
{
	return fileView->cd() + "/" + fileNameEdit->text();
}


QString NMSaveFileItem::key( int column, bool ascending ) const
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


QString NMSaveFileItem::getFileDate()
{
	QDate d = fileInfo.lastModified().date();
	QString s;
	return s.sprintf( "%4d-%02d-%02d", d.year(), d.month(), d.day() );
}


void NMSaveFileView::itemDblClicked( QListViewItem * i )
{
	NMSaveFileItem * t = (NMSaveFileItem *) i;

	if ( t == 0 )
		return;
	if ( t->launch() == -1 ) {
		QMessageBox::warning( this, tr( "Launch Application" ),
			tr( "Launch failed!" ), tr( "Ok" ) );
	}
}


void NMSaveFileView::run()
{
	// No null check (vendor quirk).
#ifndef __mips__
	if ( !currentItem() )
		return;
#endif
	( (NMSaveFileItem *) currentItem() )->launch();
}


int NMSaveFileItem::launch()
{
	DocLnk doc( fileInfo.filePath(), FALSE );
	doc.execute();
	listView()->clearSelection();
	return 1;
}


void NMSaveFileView::copy()
{
	// Cut files are not kept any longer than necessary.
#ifdef NOAH_HOST_ROOTFS
	noahRemove( "/tmp/qpemoving" );
#else
	system( NOAH_SHELL_C( "rm -rf /tmp/qpemoving" ) );
#endif

	NMSaveFileItem * i;

	if ( ( i = (NMSaveFileItem *) firstChild() ) == 0 )
		return;

	flist.clear();
	while ( i ) {
		if ( i->isSelected() ) {
			flist += i->getFilePath();
		}
		i = (NMSaveFileItem *) i->nextSibling();
	}
}


void NMSaveFileView::addToDocuments()
{
	// No null check on currentItem() (vendor quirk). The link name is the column-0 text
	// with everything from the first '.' removed.
	NMSaveFileItem * item = (NMSaveFileItem *) currentItem();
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


// A file (not a directory) becoming current puts its name into the dialog's line edit.
void NMSaveFileView::currentItemChanged()
{
	NMSaveFileItem * i = (NMSaveFileItem *) currentItem();
	if ( i && !i->isDir() )
		emit selectedFileChanged( i->getFileName() );
}


NMSaveFileDialog::~NMSaveFileDialog()
{
	delete fileNameLabel;
	fileNameLabel = 0;
	delete fileNameEdit;
	fileNameEdit = 0;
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
	delete okButton;
	okButton = 0;
	delete zoneCLayout;
	zoneCLayout = 0;
	delete zoneC;
	zoneC = 0;
	delete cardChannel;
	cardChannel = 0;
}


void NMSaveFileDialog::ButtonClicked( WindowDecorationInterface::Button button )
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
		// Unlike NMFileBrowser, the flag is tested before it is toggled.
		if ( bSelAllOn )
			fileView->selectAll();
		else
			fileView->deselectAll();
		bSelAllOn = !bSelAllOn;
		break;
	default:
		break;
	}
#ifndef NOAH_NO_SYNC	/* host builds: no flush of the device's flash */
	system( "sync;cat /proc/jz/ssfdc" );
#endif
}


void NMSaveFileDialog::cleanUp()
{
#ifdef NOAH_HOST_ROOTFS
	noahRemove( "/tmp/filebrowserThumbnailCache" );
#else
	QString cmd = "rm -rf /tmp/filebrowserThumbnailCache";
	system( NOAH_SHELL_C( cmd.local8Bit() ) );
#endif
}


QString NMSaveFileDialog::GetButtonTip( WindowDecorationInterface::Button button )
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


QString NMSaveFileDialog::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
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


QString NMSaveFileDialog::cd()
{
	return fileView->cd();
}


QString NMSaveFileItem::getFileType()
{
	QString t = fileInfo.fileName();
	t.remove( 0, t.findRev( QChar( '.' ) ) + 1 );
	return t;
}


// Dead code in the vendor library (exported, never called): the upstream Opie
// FileView::copyFile (paste() calls it for plain files).
bool NMSaveFileView::copyFile( const QString & dest, const QString & src )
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


unsigned int NMSaveFileItem::getFileSize()
{
	return fileInfo.size();
}


void NMSaveFileView::resizeEvent( QResizeEvent * e )
{
	setColumnWidth( 0, width() - 2 * lineWidth() - 20 - columnWidth( 1 ) - columnWidth( 2 ) );
	QListView::resizeEvent( e );
}


void NMSaveFileView::contentsMouseReleaseEvent( QMouseEvent * e )
{
	QListView::contentsMouseReleaseEvent( e );
}


bool NMSaveFileDialog::isSelected( const QListViewItem * item ) const
{
	return fileView->isSelected( item );
}


NMSaveFileItem * NMSaveFileDialog::selectedItem() const
{
	return (NMSaveFileItem *) fileView->selectedItem();
}


bool NMSaveFileDialog::isMultiSelection() const
{
	return fileView->isMultiSelection();
}


NMSaveFileItem * NMSaveFileDialog::firstChild() const
{
	return (NMSaveFileItem *) fileView->firstChild();
}


void NMSaveFileDialog::closeEvent( QCloseEvent * e )
{
	reject();
	emit lostFocus();
	QDialog::closeEvent( e );
}


QString NMSaveFileDialog::nameFilter() const
{
	return fileView->nameFilter();
}


QString NMSaveFileView::nameFilter() const
{
	return m_NameFilter;
}


void NMSaveFileDialog::updateFileName( QString name )
{
	fileNameEdit->setText( name );
}


void NMSaveFileDialog::setFileName( QString name )
{
	fileNameEdit->setText( name );
}


int NMSaveFileDialog::GetButtonIntervalWidth( WindowDecorationInterface::Button )
{
	return 2;
}


void NMSaveFileDialog::changeCaption( const QString & caption )
{
	setCaption( caption );
}


void NMSaveFileView::setMenuKeepsOpen( bool keepOpen )
{
	menuKeepsOpen = keepOpen;
}


void NMSaveFileView::setShowThumbnails( bool thumbnails )
{
	showThumbnails = thumbnails;
}


void NMSaveFileView::setShowSymlinks( bool symlinks )
{
	showSymlinks = symlinks;
}


void NMSaveFileView::setShowHidden( bool hidden )
{
	showHidden = hidden;
}
