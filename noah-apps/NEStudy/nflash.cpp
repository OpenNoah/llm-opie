// nflash.cpp: the list of lessons
#include "nflash.h"
#ifndef NOAH_HOST_PORT          // there neplayer plays the lessons, in a window of its own
#include "nflashplay.h"
#endif
#include "nmlistbox.h"
#include "nmwaiter.h"
#include <nmfilebrowser.h>
#include <qapplication.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahmedialist.h>
#include <qpe/noahrootfs.h>
#include <qpe/noahpage.h>
#include <qpe/global.h>
#include <qpe/applnk.h>

static const char *const lessonTypes[] = { "nwe", "nwc nwo", "nwo", "nwx", "nwm" };
#endif

const char *imageArray[4] = { "clear_a.png", "delete_a.png", "auto_add_a.png", "add_a.png" };
const char *imageArrayDown[4] = { "clear_b.png", "delete_b.png", "auto_add_b.png", "add_b.png" };

int NFlash::iKey = 0;

// Reads the lines of the list file from number skip on. Returns the last place.
int NFlash::updateList( int skip )
{
    QFile file( m_config );
    int last = 0;
    if ( file.open( IO_ReadOnly ) ) {
        QString path;
        QString name;
        QTextCodec *codec = QTextCodec::codecForName( "gbk" );
        char line[256];
        // RE: closeEvent() writes the place as a number over the "0000", read here the same way
        file.readLine( line, 255 );
#ifdef NOAH_HOST_PORT           // vendor: as four bytes; row 10 is a line end, and an empty entry followed
        last = atoi( line );
#else
        memcpy( &last, line, 4 );
#endif
        for ( int i = 0; file.readLine( line, 255 ) != -1; i++ ) {
            if ( i < skip )
                continue;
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
    m_list->triggerUpdate( TRUE );
    m_list->sort( TRUE );
#ifdef NOAH_HOST_PORT
    if ( last < 0 || last > (int)m_list->count() - 1 )
#else
    if ( last > m_list->count() - 1 )
#endif
        last = 0;
    return last;
}

NFlash::NFlash( QWidget *parent, int type, int subject, const char *name, WFlags f, bool hasTaskBar )
    : NMQWidget( parent, name, f, hasTaskBar ), m_browser( 0 )
{
    Init();
    m_reserved = 0;
    SetAppType( type, subject );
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

void NFlash::AutoAddFile()
{
    QTimer::singleShot( 0, this, SLOT( AutoSearchFile() ) );
}

QString NFlash::GetButtonImageSrc( WindowDecorationInterface::Button button, int state ) const
{
    QString src;
    src += ( state & 1 ) && ( state & 2 ) ? imageArrayDown[button - 4] : imageArray[button - 4];
    return src;
}

NFlash::~NFlash()
{
    if ( m_list ) {
        delete m_list;
        m_list = 0;
    }
#ifndef NOAH_HOST_PORT
    if ( m_player ) {
        delete m_player;
        m_player = 0;
    }
#endif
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

void NFlash::AutoAddAllLesson()
{
#ifdef NOAH_HOST_PORT
    noahWriteList( m_config, QStringList( "0000" ) );
#else
    char cmd[128] = "";
    sprintf( cmd, "rm -f %s; echo '0000' > %s", m_config, m_config );
    system( cmd );
#endif
    char path[256];
    memset( path, 0, 256 );
    m_files->clear();
    m_list->clear();
    SetSearchPath( path );
    SearchingLesson( path );
    memset( path, 0, 256 );
    SetSdSearchPath( path );
    SearchingLesson( path );
    updateList( 0 );
    m_list->setSelected( 0, TRUE );
    m_waiter->stopWait();
    m_current = m_list->item( m_list->currentItem() );
}

void NFlash::Init()
{
    m_files = new QMap<int, QString>;
    m_waiter = new NMWaiter;
    int x = ( QApplication::desktop()->width() - m_waiter->width() ) / 2;
    int y = ( QApplication::desktop()->height() - m_waiter->height() ) / 2;
    m_waiter->move( x, y );
    m_list = new NMListBox( this );
    m_list->setHScrollBarMode( QScrollView::Auto );
    m_list->setGeometry( 0, 0, 320, 214 );
    connect( m_list, SIGNAL( releasedKeyDownAtBottomItem(QListBoxItem *) ), this, SLOT( setListBoxTopItem(QListBoxItem *) ) );
    connect( m_list, SIGNAL( releasedKeyUpAtTopItem(QListBoxItem *) ), this, SLOT( setListBoxBottomItem(QListBoxItem *) ) );
    connect( m_list, SIGNAL( pressed(QListBoxItem *) ), this, SLOT( Play(QListBoxItem *) ) );
    connect( m_list, SIGNAL(releasedKeyEnter(QListBoxItem * )), this, SLOT( Play(QListBoxItem *) ) );
    SetCustomButtons( 4 );
    showMaximized();
    setName( "NFlash" );
#ifdef NOAH_HOST_PORT
    m_player = 0;
#else
    m_player = new NFlashPlay( this );
#endif
    m_button[0] = &NFlash::ClearItems;
    m_button[1] = &NFlash::removeItem;
    m_button[2] = &NFlash::SearchAllLesson;
    m_button[3] = &NFlash::openFile;
}

void NFlash::AutoSearchFile()
{
    m_files->clear();
    m_list->clear();
    QFile file( m_config );
    if ( file.open( IO_ReadOnly ) ) {
        if ( file.size() < 6 ) {
            SetSearchPath( m_path );
            SearchingLesson( m_path );
            SetSdSearchPath( m_path );
            SearchingLesson( m_path );
        }
        file.close();
    }
    int last = updateList( 0 );
    m_list->setSelected( last, TRUE );
    m_current = m_list->item( m_list->currentItem() );
}

void NFlash::Play( QListBoxItem *item )
{
    if ( m_current != item ) {
        m_current = item;
        return;
    }
    if ( !m_current ) {
        puts( "file is null" );
        return;
    }
    int id = m_list->ID( item );
    QString file = m_files->find( id ).data().latin1();
    const char *name = file.latin1();
#ifdef NOAH_HOST_PORT
    if ( access( NOAH_PATH_C( name ), F_OK ) != 0 ) {
#else
    if ( access( name, F_OK ) != 0 ) {
#endif
        deleteItem();
        return;
    }
#ifdef NOAH_HOST_PORT
    AppLnk player( QPEApplication::qpeDir() + "apps2/undisplay/neplayer.desktop" );
    if ( player.isValid() )
        Global::terminate( &player );   // the lesson before
    if ( !noahLaunch( "neplayer", QString::fromLocal8Bit( name ) ) )
        QMessageBox::information( this, tr( "error" ), tr( "open file error!" ), tr( "ok" ) );
#else
    // RE: vendor bug: never closed
    if ( fopen( name, "rb" ) ) {
        if ( !m_player->playLesson( file ) )
            m_player->showMaximized();
    } else {
        QMessageBox::information( this, tr( "error" ), tr( "open file error!" ), tr( "ok" ) );
        qDebug( "play file error!" );
    }
#endif
}

void NFlash::SetAppType( int type, int subject )
{
    static const char * const names[] = { "studysync", "examaid", "videoteach", "testroom", "neclassical" };
    char cmd[512];
    sprintf( m_config, "/Settings/%s/config.%d", names[type], subject );
#ifdef NOAH_HOST_PORT
    noahMakeDirs( QString( "/Settings/" ) + names[type] );
    if ( !QFile::exists( m_config ) )
        noahWriteList( m_config, QStringList( "0000" ) );
#else
    sprintf( cmd, "if [ ! -d '/Settings/%s' ]; then \n mkdir '/Settings/%s' \nfi \nif [ ! -f '%s' ]; then \n echo '0000' > '%s' \nfi",
             names[type], names[type], m_config, m_config );
    system( cmd );
#endif
    m_files->clear();
    m_list->clear();
    m_type = type;
    m_subject = subject;
    QString captions[] = { tr( "studysync" ), tr( "examaid" ), tr( "videoteach" ), tr( "testroom" ), tr( "classical" ) };
    setCaption( captions[type] );
    AutoAddFile();
}

void NFlash::SetSearchPath( char *path )
{
    const char *dirs[] = { "/mnt/UsrDisk/学习/同步学习", "/mnt/UsrDisk/学习/多科助考", "/mnt/UsrDisk/学习/视频教学",
                           "/mnt/UsrDisk/学习/名校考堂", "/mnt/UsrDisk/数学/图形计算/经典课件" };
    const char *kinds[] = { "词汇", "教辅", "课文", "综合", "其他" };
    const char *subjects[] = { "英语", "语文", "数学", "物理", "化学", "政治", "生物", "历史", "地理", "其他" };
    strcpy( path, dirs[m_type] );
    if ( m_type == STUDY_SYNC ) {
        strcat( path, "/" );
        strcat( path, kinds[m_subject] );
    } else if ( m_type != STUDY_CLASSICAL ) {
        strcat( path, "/" );
        strcat( path, subjects[m_subject] );
    }
}

void NFlash::SearchAllLesson()
{
#ifdef NOAH_HOST_RESIZE         // over the window
    m_waiter->move( noahPopupPos( this, ( 320 - m_waiter->width() ) / 2, ( 240 - m_waiter->height() ) / 2 ) );
#endif
    m_waiter->startWait();
    QTimer::singleShot( 0, this, SLOT( AutoAddAllLesson() ) );
}

void NFlash::endOpenFile()
{
    int select = -1;
    int last;
    if ( m_browser->result() == QDialog::Accepted ) {
        if ( m_browser->isMultiSelection() ) {
            QString path;
            NMFileItem *item = (NMFileItem *)m_browser->firstChild();
            if ( !item )
                return;
            for ( ; item; item = (NMFileItem *)item->nextSibling() ) {
                if ( !item->isSelected() )
                    continue;
                path = item->getFilePath();
                if ( QFileInfo( path ).isFile() ) {
                    QMap<int, QString>::Iterator it;
                    for ( it = m_files->begin(); it != m_files->end(); ++it )
                        if ( !strcmp( path.local8Bit(), it.data().ascii() ) ) {
                            select = m_list->index( m_list->GetItemFromID( it.key() ) );
                            break;
                        }
                    if ( it == m_files->end() ) {
#ifdef NOAH_HOST_PORT
                        noahAppendToList( m_config, QString::fromLatin1( path.local8Bit() ) );
#else
                        char cmd[256];
                        memset( cmd, 0, 256 );
                        sprintf( cmd, "echo \"%s\" >> %s", path.local8Bit().data(), m_config );
                        system( cmd );
#endif
                    }
                } else if ( path.right( 3 ) != "/.." )
                    SearchingLesson( path.local8Bit() );
            }
        } else
            NMFileItem *item = (NMFileItem *)m_browser->selectedItem();
    } else
        printf( "Cancel\n" );
    int n = m_list->count();
    last = updateList( n );
    if ( select != -1 )
        last = select;
    m_list->setSelected( last, TRUE );
    m_current = m_list->item( m_list->currentItem() );
}

// Takes the current lesson out of the list and out of its file.
void NFlash::deleteItem()
{
    int current = m_list->currentItem();
    if ( current == -1 ) {
        puts( "no exist current item" );
        return;
    }
    int id = m_list->ID( m_list->item( current ) );
    QMap<int, QString>::Iterator it = m_files->find( id );
    QString path = it.data().latin1();
#ifdef NOAH_HOST_PORT
    noahRemoveFromList( m_config, path );
#else
    char old[257];
    char line[257];
    sprintf( old, "%s~", m_config );
    rename( m_config, old );
    QFile in( old );
    QFile out( m_config );
    if ( !in.open( IO_ReadOnly ) || !out.open( IO_ReadWrite ) ) {
        in.close();
        return;
    }
    in.readLine( line, 256 );
    out.writeBlock( "0000\n", 5 );
    while ( !in.atEnd() ) {
        int n = in.readLine( line, 256 );
        if ( n == -1 )
            break;
        line[n] = 0;
        QString s( line );
        s.replace( QRegExp( "[\r\n]" ), "" );
        if ( path != s )
            out.writeBlock( line, n );
    }
    in.close();
    out.close();
#endif
    int count = m_list->count();
    m_list->removeItem( current );
    m_files->remove( it );
    if ( current == count - 1 ) {
        m_list->setSelected( 0, TRUE );
        m_list->triggerUpdate( TRUE );
    } else
        m_list->setSelected( current, TRUE );
    m_current = m_list->item( m_list->currentItem() );
}

void NFlash::openFile()
{
    QString path;
    memset( m_path, 0, 256 );
    SetSearchPath( m_path );
    path = QTextCodec::codecForName( "gbk" )->toUnicode( m_path );
    if ( !m_browser ) {
        m_browser = new NMFileBrowser;
        connect( m_browser, SIGNAL( lostFocus() ), this, SLOT( endOpenFile() ) );
    }
    m_browser->setDir( path );
    switch ( m_type ) {
    case STUDY_SYNC:
        m_browser->setNameFilter( tr( "*.nwe" ) );
        break;
    case STUDY_EXAM:
        m_browser->setNameFilter( tr( "*.nwc *.nwo" ) );
        break;
    case STUDY_VIDEO:
        m_browser->setNameFilter( tr( "*.nwo" ) );
        break;
    case STUDY_TEST:
        m_browser->setNameFilter( tr( "*.nwx" ) );
        break;
    case STUDY_CLASSICAL:
        m_browser->setNameFilter( tr( "*.nwm" ) );
        break;
    }
    m_browser->setMultiSelection( TRUE );
    m_browser->showMaximized();
}

void NFlash::ButtonClicked( WindowDecorationInterface::Button button )
{
    ( this->*m_button[button - 4] )();
}

void NFlash::SetSdSearchPath( char *path )
{
    const char *dirs[] = { "/mnt/mmc/学习/同步学习", "/mnt/mmc/学习/多科助考", "/mnt/mmc/学习/视频教学",
                           "/mnt/mmc/学习/名校考堂", "/mnt/mmc/数学/图形计算/经典课件" };
    const char *kinds[] = { "词汇", "教辅", "课文", "综合", "其他" };
    const char *subjects[] = { "英语", "语文", "数学", "物理", "化学", "政治", "生物", "历史", "地理", "其他" };
    strcpy( path, dirs[m_type] );
    if ( m_type == STUDY_SYNC ) {
        strcat( path, "/" );
        strcat( path, kinds[m_subject] );
    } else if ( m_type != STUDY_CLASSICAL ) {
        strcat( path, "/" );
        strcat( path, subjects[m_subject] );
    }
}

void NFlash::closeEvent( QCloseEvent *e )
{
    int current = m_list->currentItem();
    QFile file( m_config );
    if ( file.open( IO_ReadWrite ) ) {
#ifdef NOAH_HOST_PORT
        char row[8];
        sprintf( row, "%04d", current < 0 || current > 9999 ? 0 : current );
        file.writeBlock( row, 4 );
#else
        file.writeBlock( (const char *)&current, 4 );
#endif
        file.close();
    }
    e->accept();
}

QImage NFlash::GetButtonImage( WindowDecorationInterface::Button button, int state ) const
{
    return QImage( QString( QPEApplication::qpeDir() += QString( "pics/np1000/neplayer/" ) )
                   + GetButtonImageSrc( button, state ).ascii() );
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

// Never called.
bool NFlash::isLesson( const char *name, int, int *kind )
{
    char ext[5];
    memset( ext, 0, 5 );
    *kind = -1;
    if ( !name )
        return FALSE;
    int len = strlen( name );
    if ( len < 5 )
        return FALSE;
    memcpy( ext, name + len - 4, 4 );
    for ( int i = 0; i < 4; i++ )
        if ( ext[i] >= 'A' && ext[i] <= 'Z' )
            ext[i] += 'a' - 'A';
    switch ( m_type ) {
    case STUDY_SYNC:
        if ( !memcmp( ext, ".nwe", 4 ) ) {
            *kind = 0;
            return TRUE;
        }
        break;
    case STUDY_EXAM:
        if ( !memcmp( ext, ".nwo", 4 ) || !memcmp( ext, ".nwc", 4 ) ) {
            *kind = 1;
            return TRUE;
        }
        break;
    case STUDY_VIDEO:
        if ( !memcmp( ext, ".nwo", 4 ) ) {
            *kind = 2;
            return TRUE;
        }
        break;
    case STUDY_TEST:
        if ( !memcmp( ext, ".nwx", 4 ) ) {
            *kind = 3;
            return TRUE;
        }
        break;
    case STUDY_CLASSICAL:
        if ( !memcmp( ext, ".nwm", 4 ) ) {
            *kind = 4;
            return TRUE;
        }
        break;
    default:
        *kind = -1;
        return FALSE;
    }
    return *kind != -1;
}

void NFlash::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
        close();
    else
        e->ignore();
}

void NFlash::keyReleaseEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Up || e->key() == Key_Down )
        m_current = m_list->item( m_list->currentItem() );
}

void NFlash::removeItem()
{
    if ( !m_list->count() )
        return;
    if ( QMessageBox::information( this, tr( "Delet item" ), tr( "Delete this item?" ), tr( "ok" ), tr( "cancel" ) ) )
        return;
    deleteItem();
}

void NFlash::setListBoxTopItem( QListBoxItem * )
{
    m_list->setSelected( 0, TRUE );
    m_list->triggerUpdate( TRUE );
    m_current = m_list->item( m_list->currentItem() );
}

void NFlash::ClearItems()
{
    if ( !m_list->count() )
        return;
    if ( QMessageBox::information( this, tr( "Delet all item" ), tr( "Delete all item?" ), tr( "ok" ), tr( "cancel" ) ) )
        return;
#ifdef NOAH_HOST_PORT
    noahWriteList( m_config, QStringList( "0000" ) );
#else
    char cmd[128] = "";
    sprintf( cmd, "rm -f %s; echo '0000' > %s", m_config, m_config );
    system( cmd );
#endif
    m_list->clear();
    m_files->clear();
    iKey = 0;
}

// Adds the files below path to the list that are not in it yet.
void NFlash::SearchingLesson( const char *path )
{
#ifdef NOAH_HOST_PORT
    QStringList known;
    QFile file( m_config );
    if ( file.open( IO_ReadOnly ) ) {
        QByteArray data = file.readAll();
        file.close();
        known = QStringList::split( '\n', QString::fromLatin1( data.data(), data.size() ) );
    }
    QStringList found = noahFindMedia( path, lessonTypes[m_type] );
    found.sort();
    for ( QStringList::Iterator it = found.begin(); it != found.end(); ++it )
        if ( !known.contains( *it ) )
            noahAppendToList( m_config, *it );
#else
    char cmd[512];
    memset( cmd, 0, 512 );
    const char *filters[] = { "*.nwe", "*.nw[co]", "*.nwo", "*.nwx", "*.nwm" };
    sprintf( cmd, "find \"%s\" -name '%s' -type f > %s~", path, filters[m_type], m_config );
    system( cmd );
    sprintf( cmd, "(sort \"%s\" \"%s~\" | uniq -d && cat \"%s~\") | sort | uniq -u >> \"%s\"",
             m_config, m_config, m_config, m_config );
    system( cmd );
#endif
}
