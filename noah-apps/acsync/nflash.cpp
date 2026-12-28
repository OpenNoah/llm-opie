// nflash.cpp: the list of texts
#include <qmap.h>
#include "nflash.h"
#include "crazywidget.h"
#include "listenwidget.h"
#include "dialogwidget.h"
#include "nmwaiter.h"
#include <nmfilebrowser.h>
#include <nmlistbox.h>
#include <qapplication.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qdir.h>
#include <qobjectlist.h>
#ifdef NOAH_HOST_PORT
#include <unistd.h>
#include <qpe/noahfileops.h>
#include <qpe/noahmedialist.h>
#include <qpe/noahpage.h>
#include <qpe/noahrootfs.h>
#include "vntplay.h"
#endif

const char *imageArray[4] = { "clear_a.png", "delete_a.png", "auto_add_a.png", "add_a.png" };
const char *imageArrayDown[4] = { "clear_b.png", "delete_b.png", "auto_add_b.png", "add_b.png" };

int NFlash::iKey = 0;

void NFlash::ButtonClicked( WindowDecorationInterface::Button button )
{
#ifndef __mips__
    if ( button < 4 || button > 7 )
        return;                         // Vendor bug: not checked
#endif
    ( this->*m_button[button - 4] )();
}

void NFlash::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
        close();
    else
        e->ignore();
}

void NFlash::ClearItems()
{
    if ( QMessageBox::information( this, tr( "Delet all item" ), tr( "Delete all item?" ), tr( "OK" ), tr( "Cancel" ) ) )
        return;
    m_list->clear();
    m_files->clear();
    iKey = 0;
}

void NFlash::SetAppType( int language )
{
    m_files->clear();
    m_list->clear();
    m_language = language;
    SearchFile();
}

QImage NFlash::GetButtonImage( WindowDecorationInterface::Button button, int state ) const
{
    return QImage( QString( QPEApplication::qpeDir() += QString( "pics/np1000/Acsync/" ) )
                   + GetButtonImageSrc( button, state ).ascii() );
}

// The first press only selects.
void NFlash::Play( QListBoxItem *item )
{
#ifndef NOAH_HOST_PORT           // sounds are mixed
    system( "killall -9 audio" );
#endif
    if ( m_current != item ) {
        m_current = item;
        return;
    }
    if ( !item ) {
        printf( "file is null\n" );
        return;
    }
    int id = m_list->ID( item );
    QString file = m_files->find( id ).data().latin1();
    const char *name = file.latin1();
    // RE: vendor bug: never closed
#ifdef NOAH_HOST_PORT
    if ( access( NOAH_PATH_C( name ), R_OK ) == 0 ) {
#else
    if ( fopen( name, "rb" ) ) {
#endif
        if ( file.right( 4 ).lower() == ".nwf" ) {
            int kind;
            if ( m_type == SHOW_CRAZY )
                kind = 1;
            else if ( m_type == SHOW_LISTEN )
                kind = 2;
            else
                kind = 0;
#ifdef NOAH_HOST_PORT           // also without the desktop
            noahLaunch( "neplayer", QTextCodec::codecForName( "gbk" )->toUnicode( name ), QString( "0 0 %1" ).arg( kind ) );
            return;
#endif
            AppLnk lnk( QPEApplication::qpeDir() + "apps2/undisplay/" + "neplayer.desktop" );
            if ( lnk.isValid() ) {
                Global::terminate( &lnk );
                QString msg = QString( "%1######%2######%3######%4######%5" ).arg( lnk.exec() )
                              .arg( QTextCodec::codecForName( "gbk" )->toUnicode( name ) ).arg( 0 ).arg( 0 ).arg( kind );
                Global::xxExecute( msg );
            }
            return;
        } else if ( file.right( 4 ).lower() == ".mp3" || file.right( 4 ).lower() == ".vnt" ) {
            if ( m_type == SHOW_CRAZY ) {
                if ( !m_crazy ) {
                    m_crazy = new CrazyWidget;
                    connect( m_crazy, SIGNAL( lostFoucs() ), this, SLOT( destroy() ) );
                    m_crazy->setCurFilePath( file );
#ifdef NOAH_HOST_PORT
                    if ( iCurSelBn != -1 )      // the text could be read
#else
                    if ( m_crazy )
#endif
                        m_crazy->show();
                }
            } else if ( m_type == SHOW_LISTEN ) {
                if ( !m_listen ) {
                    m_listen = new ListenWidget;
                    connect( m_listen, SIGNAL( lostFoucs() ), this, SLOT( destroy() ) );
                    m_listen->setCurFilePath( name );
#ifdef NOAH_HOST_PORT
                    if ( iCurSelBn != -1 )
#else
                    if ( m_listen )
#endif
                        m_listen->show();
                }
            }
        } else if ( file.right( 4 ).lower() == ".nws" ) {
            if ( m_type == SHOW_DIALOG && !m_dialog ) {
                m_dialog = new DialogWidget;
                connect( m_dialog, SIGNAL( lostFoucs() ), this, SLOT( destroy() ) );
                m_dialog->setCurFilePath( name );
#ifdef NOAH_HOST_PORT
                if ( iCurSelBn != -1 )
                    m_dialog->show();
#else
                m_dialog->show();
#endif
            }
        }
    } else
        printf( "file open errror\n" );
}

NFlash::~NFlash()
{
#ifdef NOAH_HOST_PORT           // the list can be closed before the text's window; ends the thread
    if ( m_crazy )
        m_crazy->close();
    if ( m_listen )
        m_listen->close();
    if ( m_dialog )
        m_dialog->close();
    destroy();
#endif
    if ( m_list ) {
        delete m_list;
        m_list = 0;
    }
    if ( m_files ) {
        delete m_files;
        m_files = 0;
    }
    if ( m_waiter ) {
        delete m_waiter;
        m_waiter = 0;
    }
    if ( m_browser ) {
        delete m_browser;
        m_browser = 0;
    }
}

NFlash::NFlash( QWidget *parent, int type, const char *name, WFlags f, bool hasTaskBar )
    : NMQWidget( parent, name, f, hasTaskBar ), m_browser( 0 )
{
    QString captions[] = { QObject::tr( "crazy show" ), QObject::tr( "listen and read" ), QObject::tr( "moreconv" ) };
    setCaption( captions[type] );
    m_type = type;
    Init();
}

void NFlash::Init()
{
    m_files = new QMap<int, QString>;
    m_waiter = new NMWaiter;
    setName( "NFlash" );
    int x = ( QApplication::desktop()->width() - m_waiter->width() ) / 2;
    int y = ( QApplication::desktop()->height() - m_waiter->height() ) / 2;
    m_waiter->move( x, y );
    m_crazy = 0;
    m_listen = 0;
    m_dialog = 0;
    m_list = new NMListBox( this );
    m_list->setHScrollBarMode( QScrollView::Auto );
    m_list->setGeometry( 0, 0, 320, 214 );
    connect( m_list, SIGNAL( releasedKeyDownAtBottomItem(QListBoxItem *) ), this, SLOT( setListBoxTopItem(QListBoxItem *) ) );
    connect( m_list, SIGNAL( releasedKeyUpAtTopItem(QListBoxItem *) ), this, SLOT( setListBoxBottomItem(QListBoxItem *) ) );
    connect( m_list, SIGNAL( pressed(QListBoxItem *) ), this, SLOT( Play(QListBoxItem *) ) );
    connect( m_list, SIGNAL(releasedKeyEnter(QListBoxItem * )), this, SLOT( Play(QListBoxItem *) ) );
    SetCustomButtons( 4 );
    m_button[0] = &NFlash::ClearItems;
    m_button[1] = &NFlash::removeItem;
    m_button[2] = &NFlash::AutoAddFile;
    m_button[3] = &NFlash::openFile;
    if ( m_type != SHOW_DIALOG ) {
        showMaximized();
        SearchFile();
    }
}

void NFlash::SearchFile()
{
    m_files->clear();
    m_list->clear();
    switch ( m_type ) {
    case SHOW_LISTEN:
        SearchingLesson( "/mnt/UsrDisk/学习/听说全能/视听新时空" );
        SearchingLesson( "/mnt/mmc/学习/听说全能/视听新时空" );
        break;
    case SHOW_DIALOG:
        memset( m_path, 0, 256 );
        SetSearchPath( m_path );
        SearchingLesson( m_path );
        memset( m_path, 0, 256 );
        SetSdSearchPath( m_path );
        SearchingLesson( m_path );
        break;
    default:
        SearchingLesson( "/mnt/UsrDisk/学习/听说全能/疯狂脱口秀" );
        SearchingLesson( "/mnt/mmc/学习/听说全能/疯狂脱口秀" );
        break;
    }
    m_list->triggerUpdate( TRUE );
    m_list->sort( TRUE );
    m_list->setSelected( 0, TRUE );
    m_current = m_list->item( m_list->currentItem() );
}

void NFlash::endOpenFile()
{
    if ( m_browser->result() == QDialog::Accepted ) {
        if ( m_browser->isMultiSelection() ) {
            QStringList files;
            QString path;
            NMFileItem *item = (NMFileItem *)m_browser->firstChild();
            for ( ; item; item = (NMFileItem *)item->nextSibling() ) {
                if ( !item->isSelected() )
                    continue;
                path = item->getFilePath();
                if ( QFileInfo( path ).isFile() )
                    files.append( item->getFilePath() );
                else if ( path.right( 3 ) != "/.." )
                    SearchingLesson( path.local8Bit() );
            }
            if ( files.count() ) {
                QString text = QString( "Count:%1\n" ).arg( files.count() );
                QString name;
                QFileInfo info;
                for ( QStringList::Iterator it = files.begin(); it != files.end(); ++it ) {
                    info.setFile( *it );
                    name = info.fileName();
                    name = name.left( name.length() - 4 );
                    if ( name.left( 2 ) == ".." || name.left( 1 ) == "." )
                        continue;
                    iKey++;
                    m_list->insertItem( iKey, name );
                    m_files->insert( iKey, QString( ( *it ).local8Bit() ) );
                }
            }
        } else
            NMFileItem *item = (NMFileItem *)m_browser->selectedItem();
    } else
        printf( "Cancel\n" );
}

void NFlash::openFile()
{
    if ( !m_browser ) {
        m_browser = new NMFileBrowser;
        connect( m_browser, SIGNAL( lostFocus() ), this, SLOT( endOpenFile() ) );
    }
    QString path;
    switch ( m_type ) {
    case SHOW_CRAZY:
        path = QTextCodec::codecForName( "gbk" )->toUnicode( "/mnt/UsrDisk/学习/听说全能/疯狂脱口秀" );
        m_browser->setDir( path );
        m_browser->setNameFilter( "*.mp3;*.vnt;*.nwf" );
        break;
    case SHOW_LISTEN:
        path = QTextCodec::codecForName( "gbk" )->toUnicode( "/mnt/UsrDisk/学习/听说全能/视听新时空" );
        m_browser->setDir( path );
        m_browser->setNameFilter( "*.mp3;*.vnt;*.nwf" );
        break;
    case SHOW_DIALOG:
        memset( m_path, 0, 256 );
        SetSearchPath( m_path );
        path = QTextCodec::codecForName( "gbk" )->toUnicode( m_path );
        m_browser->setDir( path );
        m_browser->setNameFilter( "*.nws" );
        break;
    default:
        path = QTextCodec::codecForName( "gbk" )->toUnicode( "/mnt/UsrDisk/学习/听说全能/疯狂脱口秀" );
        m_browser->setDir( path );
        m_browser->setNameFilter( tr( "*.nwf" ) );
        break;
    }
    m_browser->setMultiSelection( TRUE );
    m_browser->showMaximized();
}

// Only from the list: the file stays, and its path in m_files.
void NFlash::removeItem()
{
    if ( QMessageBox::information( this, tr( "Delet item" ), tr( "Delete this item?" ), tr( "OK" ), tr( "Cancel" ) ) )
        return;
    int current = m_list->currentItem();
    if ( current == -1 ) {
        printf( "no exist current item\n" );
        return;
    }
    int count = m_list->count();
    m_list->removeItem( current );
    if ( current == count - 1 ) {
        m_list->setSelected( 0, TRUE );
        m_list->triggerUpdate( TRUE );
    } else
        m_list->setSelected( current, TRUE );
    m_current = m_list->item( m_list->currentItem() );
}

void NFlash::AutoSearchFile()
{
    m_files->clear();
    m_list->clear();
    if ( m_type == SHOW_DIALOG ) {
        memset( m_path, 0, 256 );
        SetSearchPath( m_path );
        SearchingLesson( m_path );
        memset( m_path, 0, 256 );
        SetSdSearchPath( m_path );
        SearchingLesson( m_path );
    } else {
        SearchingLesson( "/mnt/mmc" );
        SearchingLesson( "/mnt/UsrDisk" );
    }
    m_list->triggerUpdate( TRUE );
    m_list->sort( TRUE );
    m_list->setSelected( 0, TRUE );
    m_waiter->stopWait();
    m_current = m_list->item( m_list->currentItem() );
}

// Adds the texts below path to the list.
void NFlash::SearchingLesson( const char *path )
{
#ifdef NOAH_HOST_PORT
    const QStringList files = noahFindMedia( path, m_type == SHOW_DIALOG ? "nws" : "nwf mp3 vnt" );
    for ( QStringList::ConstIterator it = files.begin(); it != files.end(); ++it ) {
        const QString title = QTextCodec::codecForName( "gbk" )->toUnicode( ( *it ).mid( ( *it ).findRev( "/" ) + 1 ).latin1() );
        iKey++;
        m_list->insertItem( iKey, title.left( title.length() - 4 ) );
        m_files->insert( iKey, *it );
    }
#else
    char cmd[256];
    memset( cmd, 0, 256 );
    char found[] = "/Settings/searchTmpFile";
    switch ( m_type ) {
    case SHOW_CRAZY:
    case SHOW_LISTEN:
        sprintf( cmd, "find %s -name '*.nwf' -type f > %s", path, found );
        break;
    case SHOW_DIALOG:
        sprintf( cmd, "find %s -name '*.nws' -type f > %s", path, found );
        break;
    default:
        sprintf( cmd, "find %s -name '*.nwf' -type f > %s", path, found );
        break;
    }
    system( cmd );
    if ( m_type == SHOW_CRAZY || m_type == SHOW_LISTEN ) {
        sprintf( cmd, "find %s -name '*.mp3' -type f >> %s", path, found );
        system( cmd );
        sprintf( cmd, "find %s -name '*.vnt' -type f >> %s", path, found );
        system( cmd );
    }
    QFile file( found );
    if ( file.open( IO_ReadOnly ) ) {
        QString path;
        QString name;
        QTextCodec *codec = QTextCodec::codecForName( "gbk" );
        char line[256];
        while ( file.readLine( line, 255 ) != -1 ) {
            iKey++;
            path = QString( line ).stripWhiteSpace();
            path.replace( QRegExp( "[\r\n]" ), "" );
            int slash = path.findRev( "/" );
            name = codec->toUnicode( path.right( path.length() - slash - 1 ).latin1() );
            name = name.left( name.length() - 4 );
            m_list->insertItem( iKey, name );
            m_files->insert( iKey, path );
        }
        file.close();
    }
#endif
}

QString NFlash::GetButtonTip( WindowDecorationInterface::Button button )
{
    QString tip( "" );
    switch ( (int)button ) {
    case 4:
        tip = tr( "clear all item" );
        break;
    case 5:
        tip = tr( "delete the select item" );
        break;
    case 6:
        tip = tr( "auto add all Lesson" );
        break;
    case 7:
        tip = tr( "add file" );
        break;
    }
    return tip;
}

QString NFlash::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
{
    QString src;
    src += ( state & 1 ) && ( state & 2 ) ? imageArrayDown[button - 4] : imageArray[button - 4];
    return src;
}

void NFlash::keyReleaseEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Up || e->key() == Key_Down )
        m_current = m_list->item( m_list->currentItem() );
}

void NFlash::AutoAddFile()
{
#ifdef NOAH_HOST_RESIZE         // over the window
    m_waiter->move( noahPopupPos( this, ( 320 - m_waiter->width() ) / 2, ( 240 - m_waiter->height() ) / 2 ) );
#endif
    m_waiter->startWait();
    QTimer::singleShot( 0, this, SLOT( AutoSearchFile() ) );
}

void NFlash::setListBoxBottomItem( QListBoxItem * )
{
    int n = m_list->count();
    if ( n > 1 ) {
        m_list->setSelected( n - 1, TRUE );
        m_list->triggerUpdate( TRUE );
        m_current = m_list->item( m_list->currentItem() );
    }
}

void NFlash::setListBoxTopItem( QListBoxItem * )
{
    m_list->setSelected( 0, TRUE );
    m_list->triggerUpdate( TRUE );
    m_current = m_list->item( m_list->currentItem() );
}

void NFlash::SetSearchPath( char *path )
{
    const char *languages[] = { "英语", "德语", "法语", "日语", "韩语", "西班牙语" };
    strcpy( path, "/mnt/UsrDisk/学习/听说全能/多国会话" );
    strcat( path, "/" );
    strcat( path, languages[m_language] );
}

void NFlash::SetSdSearchPath( char *path )
{
    const char *languages[] = { "英语", "德语", "法语", "日语", "韩语", "西班牙语" };
    strcpy( path, "/mnt/mmc/学习/听说全能/多国会话" );
    strcat( path, "/" );
    strcat( path, languages[m_language] );
}

void NFlash::destroy()
{
    printf( "---------MyFileView::destroy()------------\n" );
    if ( m_crazy ) {
        delete m_crazy;
        m_crazy = 0;
    }
    if ( m_listen ) {
        delete m_listen;
        m_listen = 0;
    }
    if ( m_dialog ) {
        delete m_dialog;
        m_dialog = 0;
    }
}
