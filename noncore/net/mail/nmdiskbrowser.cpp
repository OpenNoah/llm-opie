/* NMDiskItem, NMDiskView, NMDiskBrowser -- see nmdiskbrowser.h. */

#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include "nmdiskbrowser.h"
#include "nmfiletypeiconset.h"
#include "nmshiftlabel.h"
#include "vicon2button.h"

#include <qpe/qpeapplication.h>
#include <qpe/global.h>
#include <qpe/config.h>
#include <qpe/applnk.h>
#include <qmessagebox.h>
#include <qdir.h>
#include <qfile.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qdict.h>
#include <qevent.h>
#include <qdatetime.h>

#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <qpe/noahfileops.h>   /* empty on the device */

NMDiskView *NMDiskBrowser::fileView = 0;

static void dirChangedSignal( int, siginfo_t *, void * );

/*
 * Pictures compiled into the program. The vendor's only one is "searching.BMP" (150x60, 24 bits);
 * nothing in the program asks for it (GetButtonImage() gets "search.png" or "search_clk.png"),
 * so the picture itself is left out here.
 */
static const unsigned char searching_data[ 27174 ] = { 0 };

static const struct EmbedImage {
    int size;
    const unsigned char *data;
    const char *name;
} embed_vec[] = {
    { 27174, searching_data, "searching.BMP" },
    { 0, 0, 0 }
};

static inline const QByteArray &qembed_findData( const char *name )
{
    static QDict<QByteArray> dict;
    QByteArray *ba = dict.find( name );
    if ( !ba ) {
        for ( int i = 0; embed_vec[ i ].data; i++ ) {
            if ( strcmp( embed_vec[ i ].name, name ) == 0 ) {
                ba = new QByteArray;
                ba->setRawData( (char *) embed_vec[ i ].data, embed_vec[ i ].size );
                dict.insert( name, ba );
                break;
            }
        }
        if ( !ba ) {
            static QByteArray dummy;
            return dummy;
        }
    }
    return *ba;
}

NMDiskBrowser::NMDiskBrowser( QWidget *parent, const char *name, bool modal, WFlags f, bool save )
    : NMQDialog( parent, name, modal, f, FALSE )
{
    m_save = save;
    if ( m_save )
        setCaption( tr( "save attechment" ) );
    else
        setCaption( tr( "add attechment" ) );
    setFixedSize( 320, 214 );
    init( QString( "/mnt/" ) );
}

void NMDiskBrowser::init( const QString &dir )
{
    SetCustomButtons( 1 );
    setWFlags( getWFlags() | WStyle_ContextHelp );

    connect( qApp, SIGNAL( aboutToQuit() ), this, SLOT( cleanUp() ) );

    Config cfg( "Filebrowser" );
    cfg.setGroup( "View" );
    bool hidden = ( cfg.readEntry( "Hidden", "FALSE" ) == "TRUE" );
    bool symlinks = ( cfg.readEntry( "Symlinks", "TRUE" ) == "TRUE" );
    bool thumbnails = ( cfg.readEntry( "Thumbnails", "FALSE" ) == "TRUE" );
    cfg.setGroup( "Menu" );
    bool keepOpen = ( cfg.readEntry( "KeepOpen", "TRUE" ) == "TRUE" );

    m_timer = new QTimer( this );
    connect( m_timer, SIGNAL( timeout() ), this, SLOT( movingPath() ) );

    pathZone = new QWidget( this );
    pathPic = new QLabel( pathZone );
    QString pic = QPEApplication::qpeDir();
    pic += "pics/np1000/explorer/";
    pic += "local.png";
    pathPic->setPixmap( QPixmap( pic ) );

    pathLabel = new NMShiftLabel( pathZone );
    pathLabel->setFixedWidth( 290 );
    pathLabel->setFixedHeight( 20 );
    pathLayout = new QHBoxLayout( pathZone );
    pathLayout->addWidget( pathPic );
    pathLayout->addWidget( pathLabel );

    if ( fileView ) {
        delete fileView;
        fileView = 0;
    }
    fileView = new NMDiskView( dir, this, 0, hidden, symlinks, thumbnails );
    fileView->setAllColumnsShowFocus( TRUE );
    fileView->setMenuKeepsOpen( keepOpen );

    buttonZone = new QWidget( this );
    buttonLayout = new QHBoxLayout( buttonZone );
    saveButton = new VIcon2Button( "/opt/QtPalmtop/pics/np1000/email/pl_button_save.png",
                                   "/opt/QtPalmtop/pics/np1000/email/pl_button_save_on.png", buttonZone );
    addButton = new VIcon2Button( "/opt/QtPalmtop/pics/np1000/email/pl_button_add.png",
                                  "/opt/QtPalmtop/pics/np1000/email/pl_button_add_on.png", buttonZone );
    if ( m_save ) {
        addButton->hide();
        saveButton->show();
    } else {
        addButton->show();
        saveButton->hide();
    }
    cancelButton = new VIcon2Button( "/opt/QtPalmtop/pics/np1000/email/pl_button_cancel.png",
                                     "/opt/QtPalmtop/pics/np1000/email/pl_button_cancel_on.png", buttonZone );
    buttonLayout->addWidget( saveButton );
    buttonLayout->addWidget( addButton );
    buttonLayout->addWidget( cancelButton );

    vLayout = new QVBoxLayout( this );
    vLayout->addWidget( pathZone );
    vLayout->addWidget( fileView );
    vLayout->addWidget( buttonZone );

    connect( saveButton, SIGNAL( clicked() ), this, SLOT( saveAttachment() ) );
    connect( addButton, SIGNAL( clicked() ), this, SLOT( addAttachment() ) );
    connect( cancelButton, SIGNAL( clicked() ), this, SLOT( closeWindow() ) );
    connect( fileView, SIGNAL( dirChanged() ), this, SLOT( updateDirMenu() ) );

    updateDirMenu();
    setMultiSelection( FALSE );

    struct sigaction sa;
    sa.sa_sigaction = dirChangedSignal;
    sigemptyset( &sa.sa_mask );
    sa.sa_flags = SA_SIGINFO;
    sigaction( SIGRTMIN + 1, &sa, 0 );
}

NMDiskView::NMDiskView( const QString &dir, QWidget *parent, const char *name,
                        bool hidden, bool symlinks, bool thumbnails )
    : QListView( parent, name ),
      fd( 0 ),
      showHidden( hidden ), showSymlinks( symlinks ), showThumbnails( thumbnails ),
      menuKeepsOpen( FALSE ), m_nameFilter( "*" ), m_attachmentPath( "" )
{
    setShowSortIndicator( TRUE );
    addColumn( tr( "Name" ) );
    addColumn( tr( "Size" ) );
    setColumnWidthMode( 0, Manual );
    setColumnAlignment( 1, AlignRight );
    setColumnWidthMode( 0, Manual );
    setColumnAlignment( 1, AlignRight );
    generateDir( dir );
    connect( this, SIGNAL( clicked(QListViewItem*) ), this, SLOT( itemClicked(QListViewItem*) ) );
    connect( this, SIGNAL( doubleClicked(QListViewItem*) ), this, SLOT( itemDblClicked(QListViewItem*) ) );
}

static void dirChangedSignal( int, siginfo_t *, void * )
{
    if ( NMDiskBrowser::fileView )
        NMDiskBrowser::fileView->updateDir();
}

void NMDiskBrowser::setNameFilter( const QString &nameFilter )
{
    fileView->setNameFilter( nameFilter );
}

void NMDiskView::setNameFilter( const QString &nameFilter )
{
    m_nameFilter = nameFilter;
    updateDir();
}

void NMDiskBrowser::pcmciaMessage( const QCString &msg, const QByteArray & )
{
    if ( msg == "mtabChanged()" )
        fileView->updateDir();
}

void NMDiskView::updateDir()
{
    generateDir( currentDir );
}

void NMDiskView::itemClicked( QListViewItem *i )
{
    if ( !i )
        return;
    if ( ( (NMDiskItem *) i )->isFile() ) {
        m_attachmentPath = ( (NMDiskItem *) i )->getFilePath();
    } else {
        m_attachmentPath = "";
        setDir( ( (NMDiskItem *) i )->getFilePath() );
        setMultiSelection( FALSE );
        showMaximized();
    }
}

void NMDiskView::itemDblClicked( QListViewItem *i )
{
    if ( !i )
        return;
    if ( ( (NMDiskItem *) i )->isDir() ) {
        m_attachmentPath = "";
        setDir( ( (NMDiskItem *) i )->getFilePath() );
    } else if ( ( (NMDiskItem *) i )->isFile() ) {
        m_attachmentPath = ( (NMDiskItem *) i )->getFilePath();
    } else if ( ( (NMDiskItem *) i )->launch() == -1 ) {
        QMessageBox::warning( this, tr( "Launch Application" ), tr( "Launch failed!" ), tr( "Ok" ) );
    }
}

void NMDiskView::parentDir()
{
    setDir( currentDir + "./.." );
}

void NMDiskBrowser::accept()
{
    if ( !fileView->isMultiSelection() && selectedItem() && selectedItem()->isDir() )
        fileView->setDir( selectedItem()->getFilePath() );
    else {
        QDialog::accept();
        emit lostFocus();
    }
}

void NMDiskBrowser::setDir( const QString &dir )
{
    fileView->setDir( dir );
}

void NMDiskView::setDir( const QString &dir )
{
    if ( dir.startsWith( "/dev" ) ) {
        QMessageBox::warning( this, tr( "File Manager" ), tr( "Can't show /dev/ directory." ), tr( "&Ok" ) );
        return;
    }
    dirHistory += currentDir;
    generateDir( dir );
}

void NMDiskView::lastDir()
{
    if ( dirHistory.isEmpty() )
        return;
    QString newDir = dirHistory.last();
    dirHistory.remove( dirHistory.last() );
    generateDir( newDir );
}

void NMDiskView::generateDir( const QString &dir )
{
    // only the storage areas are listed, for anything else /mnt/
    QString path = "/mnt/";
    if ( dir.startsWith( "/mnt/mmc" ) || dir.startsWith( "/mnt/UsrDisk" ) )
        path = dir;

    QDir d( path );
    if ( !d.exists() )
        d = QDir( "/mnt/" );
    if ( d.exists() && !d.isReadable() )
        return;

    currentDir = d.canonicalPath();
    if ( !showHidden )
        d.setFilter( QDir::Dirs | QDir::Files );
    else
        d.setFilter( QDir::Dirs | QDir::Files | QDir::Hidden | QDir::All );
    d.setSorting( QDir::Name | QDir::DirsFirst | QDir::IgnoreCase | QDir::Reversed );
    d.setNameFilter( m_nameFilter );
    d.setMatchAllDirs( TRUE );

    const QFileInfoList *list = d.entryInfoList();
    QFileInfoListIterator it( *list );
    QFileInfo *fi;

    clear();
    while ( ( fi = it.current() ) ) {
        // in /mnt only the user disk and an SD card that is there
        if ( currentDir == "/mnt" ) {
            if ( fi->fileName().compare( "mmc" ) == 0 ) {
                QString totalSize, availSize;
                if ( Global::Np1000_getSdSize( totalSize, availSize ) ) {
                    printf( "#####true##Global::Np1000_getSdSize(totalSize,availSize)#####\n" );
                } else {
                    printf( "#####false##Global::Np1000_getSdSize(totalSize,availSize)#####\n" );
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
        (void) new NMDiskItem( (QListView *) this, *fi );
        ++it;
    }
    emit dirChanged();

    // the directory is watched: signal SIGRTMIN+1, see NMDiskBrowser::init()
#ifdef NOAH_HOST_PORT
    if ( fd > 0 )
        ::close( fd );
#endif
    fd = open( NOAH_PATH_C( path.local8Bit() ), O_RDONLY );
    fcntl( fd, F_SETSIG, SIGRTMIN + 1 );
    fcntl( fd, F_NOTIFY, DN_DELETE | DN_CREATE | DN_RENAME );
}

NMDiskItem::NMDiskItem( QListView *parent, const QFileInfo &fi )
    : QListViewItem( parent ), fileInfo( fi )
{
    qDebug( "#filepath#%s#\n", fileInfo.filePath().ascii() );

    QString iconName;
    QString path = fileInfo.filePath();
    double avail, total;

    if ( path.compare( QString( "/mnt/UsrDisk" ) ) == 0 ) {
        // "1.0G" is replaced only when the disk is bigger than 1 GiB
        iconName = "LOCAL";
        setText( 0, QObject::tr( "local" ) );
        setText( 1, QObject::tr( "1.0G" ) );
        if ( Global::Np1000_getUsrDiskSize( total, avail ) ) {
            if ( !( total <= 1073741824.0 ) )
                setText( 1, sizeString( (unsigned int) total ) + " " );
            setText( 2, sizeString( (unsigned int) avail ) + " " );
        } else {
            setText( 2, QObject::tr( "Unknow" ) );
        }
    } else if ( path.compare( QString( "/mnt/mmc" ) ) == 0 ) {
        iconName = "SD_CARD";
        setText( 0, QObject::tr( "storage" ) );
        Global::Np1000_getSdSize( avail, total );
        Global::Np1000_getSdSize( avail, total );
        if ( Global::Np1000_getSdSize( avail, total ) ) {
            setText( 1, sizeString( (unsigned int) avail ) + " " );
            setText( 2, sizeString( (unsigned int) total ) + " " );
        } else {
            setText( 1, QObject::tr( "Unknow" ) );
            setText( 2, QObject::tr( "Unknow" ) );
        }
    } else {
        QTextCodec *codec = QTextCodec::codecForName( "gbk", 0 );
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

QString NMDiskItem::sizeString( unsigned int size )
{
    double d = size;
    if ( d > 1073741824.0 )
        return QString().sprintf( "%.1f", d / 1073741824.0 ) + "G";
    else if ( d > 1048576.0 )
        return QString().sprintf( "%.1f", d / 1048576.0 ) + "M";
    else if ( d > 1024.0 )
        return QString().sprintf( "%.1f", d / 1024.0 ) + "K";
    else
        return QString::number( d ) + "B";
}

QImage NMDiskBrowser::GetButtonImage( WindowDecorationInterface::Button button, int state ) const
{
    return QImage( qembed_findData( GetButtonImageSrc( button, state ).latin1() ) );
}

QString NMDiskItem::key( int column, bool ascending ) const
{
    // directories first: one-character prefix 0 or 255, ".." before the others
    QString tmp;
    QString s1;
    s1 = QChar( (uchar)( ascending ? 0 : 255 ) );

    if ( fileInfo.isDir() ) {
        if ( column == 0 ) {
            if ( fileInfo.filePath().right( 2 ).compare( QString( ".." ) ) == 0 )
                return s1 + ( s1 + text( 0 ).lower() );
            return s1 + text( 0 ).lower();
        }
        if ( column == 1 ) {
            if ( fileInfo.filePath().right( 2 ).compare( QString( ".." ) ) == 0 )
                return s1 + ( s1 + tmp.sprintf( "%08d", fileInfo.size() ) );
            return s1 + tmp.sprintf( "%08d", fileInfo.size() );
        }
    } else {
        if ( column == 1 )
            return tmp.sprintf( "%08d", fileInfo.size() );
    }
    return text( column ).lower();
}

void NMDiskView::run()
{
    ( (NMDiskItem *) currentItem() )->launch();
}

int NMDiskItem::launch()
{
    DocLnk doc( fileInfo.filePath(), FALSE );
    doc.execute();
    listView()->clearSelection();
    return 1;
}

QString NMDiskItem::getFileDate()
{
    QDate d = fileInfo.lastModified().date();
    return QString().sprintf( "%4d-%02d-%02d", d.year(), d.month(), d.day() );
}

void NMDiskView::addToDocuments()
{
    NMDiskItem *i = (NMDiskItem *) currentItem();
    DocLnk f;
    QString n = i->text( 0 );
    n.replace( QRegExp( "\\..*" ), "" );
    f.setName( n );
    f.setFile( i->getFilePath() );
    f.writeLink();
}

NMDiskBrowser::~NMDiskBrowser()
{
    if ( pathPic )
        delete pathPic;
    pathPic = 0;
    if ( pathLabel )
        delete pathLabel;
    pathLabel = 0;
    if ( pathLayout )
        delete pathLayout;
    pathLayout = 0;
    if ( pathZone )
        delete pathZone;
    pathZone = 0;
    if ( fileView )
        delete fileView;
    fileView = 0;
    if ( vLayout )
        delete vLayout;
    vLayout = 0;
}

void NMDiskBrowser::updateDirMenu()
{
    QString iconName;       // set, but the icon is not shown
    QString text = QTextCodec::codecForName( "gbk" )->toUnicode( fileView->cd().local8Bit().data() );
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
    if ( text.contains( '/' ) > 0 )
        iconName = "FOLDER";
    pathLabel->setText( text );
    QFontMetrics fm( pathLabel->font() );
    if ( fm.width( text ) < 291 ) {
        if ( m_timer->isActive() )
            m_timer->stop();
    } else {
        m_timer->start( 3000 );
    }
}

void NMDiskBrowser::cleanUp()
{
#ifdef NOAH_HOST_ROOTFS
    noahRemove( "/tmp/filebrowserThumbnailCache" );
#else
    QString cmd = "rm -rf /tmp/filebrowserThumbnailCache";
    system( NOAH_SHELL_C( cmd.local8Bit() ) );
#endif
}

QString NMDiskBrowser::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
{
    QString s;
    bool up = !( ( state & 1 ) && ( state & 2 ) );
    switch ( button ) {
    case 4:
        s += QString( up ? "search.png" : "search_clk.png" );
        break;
    default:
        break;
    }
    return s;
}

QString NMDiskBrowser::GetButtonTip( WindowDecorationInterface::Button button )
{
    QString tip( "" );
    switch ( button ) {
    case 4:
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip( button );
        break;
    }
    return tip;
}

QString NMDiskBrowser::cd()
{
    return QTextCodec::codecForName( "gbk" )->toUnicode( fileView->cd().local8Bit().data() );
}

QString NMDiskBrowser::getAddAttachmentPath()
{
    return QTextCodec::codecForName( "gbk" )->toUnicode( fileView->getAddAttachmentPath().local8Bit().data() );
}

QString NMDiskItem::getFileType()
{
    QString ext = fileInfo.fileName();
    ext.remove( 0, ext.findRev( QChar( '.' ) ) + 1 );
    return ext;
}

unsigned int NMDiskBrowser::getFileSize()
{
    NMDiskItem *i = (NMDiskItem *) fileView->currentItem();
    if ( !i->isSelected() )
        return 0;
    return i->getFileSize();
}

unsigned int NMDiskItem::getFileSize()
{
    return fileInfo.size();
}

void NMDiskView::resizeEvent( QResizeEvent *e )
{
    setColumnWidth( 0, width() - 2 * lineWidth() - columnWidth( 1 ) - columnWidth( 2 ) - 20 );
    QListView::resizeEvent( e );
}

void NMDiskView::contentsMousePressEvent( QMouseEvent *e )
{
    QListView::contentsMousePressEvent( e );
}

void NMDiskView::contentsMouseReleaseEvent( QMouseEvent *e )
{
    QListView::contentsMouseReleaseEvent( e );
}

void NMDiskBrowser::saveAttachment()
{
    emit sigSaveAttachment();
}

void NMDiskBrowser::addAttachment()
{
    if ( fileView->currentItem()->isSelected() )
        emit sigAddAttachment();
}

bool NMDiskBrowser::isSelected( const NMDiskItem *item ) const
{
    return fileView->isSelected( item );
}

NMDiskItem *NMDiskBrowser::selectedItem() const
{
    return (NMDiskItem *) fileView->selectedItem();
}

bool NMDiskBrowser::isMultiSelection() const
{
    return fileView->isMultiSelection();
}

NMDiskItem *NMDiskBrowser::firstChild() const
{
    return (NMDiskItem *) fileView->firstChild();
}

QString NMDiskBrowser::nameFilter() const
{
    return fileView->nameFilter();
}

QString NMDiskView::nameFilter() const
{
    return m_nameFilter;
}

QString NMDiskView::getAddAttachmentPath()
{
#ifdef NOAH_HOST_PORT       // was the file clicked last, whichever is selected
    NMDiskItem *i = (NMDiskItem *)currentItem();
    return i && i->isSelected() && i->isFile() ? i->getFilePath() : QString( "" );
#else
    return m_attachmentPath;
#endif
}

void NMDiskBrowser::movingPath()
{
    pathLabel->moveText( -2 );
    m_timer->changeInterval( 200 );
}

void NMDiskBrowser::setMultiSelection( bool enable )
{
    fileView->setMultiSelection( enable );
}

void NMDiskBrowser::closeWindow()
{
    close();
}

int NMDiskBrowser::GetButtonIntervalWidth( WindowDecorationInterface::Button )
{
    return 2;
}

void NMDiskBrowser::ButtonClicked( WindowDecorationInterface::Button )
{
}

void NMDiskBrowser::changeCaption( const QString &caption )
{
    setCaption( caption );
}

void NMDiskView::setMenuKeepsOpen( bool keepOpen )
{
    menuKeepsOpen = keepOpen;
}

void NMDiskView::setShowThumbnails( bool thumbnails )
{
    showThumbnails = thumbnails;
}

void NMDiskView::setShowSymlinks( bool symlinks )
{
    showSymlinks = symlinks;
}

void NMDiskView::setShowHidden( bool hidden )
{
    showHidden = hidden;
}
