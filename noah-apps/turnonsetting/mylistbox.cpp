#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qdir.h>
#include <qfileinfo.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/config.h>
#include <qpe/qpeapplication.h>
#include "mylistbox.h"

MyListBox::~MyListBox()
{
}

void MyListBox::reloadList()
{
    clear();
    m_paths.clear();
    Config cfg( "TurnonSetting" );
    cfg.setGroup( "Setting" );
    if ( m_type == SettingPicture ) {
        m_current = cfg.readEntryDirect( "PICTURE", QString::null );
        m_dir = QTextCodec::codecForName( "gbk" )->toUnicode( "/mnt/UsrDisk/娱乐/我的相册/" );
        m_filter = "*.png *.jpg *.gif";
    } else {
        m_current = cfg.readEntryDirect( "MUSIC", QString::null );
        m_dir = QTextCodec::codecForName( "gbk" )->toUnicode( "/mnt/UsrDisk/娱乐/诺亚音乐/" );
        m_filter = "*.mp3";
    }
    loadList( m_dir, m_filter );
}

void MyListBox::loadList( QString dir, QString filter )
{
    QDir d( dir );
    if ( !d.exists() )
        return;
    if ( d.exists() && !d.isReadable() )
        return;
    d.setFilter( QDir::Dirs | QDir::Files | QDir::Drives | QDir::Hidden );
    d.setNameFilter( filter );
    d.setMatchAllDirs( TRUE );
    const QFileInfoList *list = d.entryInfoList();
    QFileInfoListIterator it( *list );
    QFileInfo *fi;
    while ( ( fi = it.current() ) ) {
        if ( fi->isDir() ) {
            if ( fi->fileName() == "." || fi->fileName() == ".." ) {
                ++it;
                continue;
            }
            loadList( fi->filePath(), filter );
        } else {
            QString path = fi->filePath();
            m_paths.append( new QString( path ) );
            if ( m_current != QString::null
                 && m_current.compare( QTextCodec::codecForName( "gbk" )->toUnicode( path.local8Bit().data() ) ) == 0 ) {
                insertItem( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/checkbox_sel.png" ),
                            QTextCodec::codecForName( "gbk" )->toUnicode( path.mid( path.findRev( '/' ) + 1 ).local8Bit().data() ) );
                m_checked = item( count() - 1 );
            } else {
                insertItem( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/checkbox_unsel.png" ),
                            QTextCodec::codecForName( "gbk" )->toUnicode( path.mid( path.findRev( '/' ) + 1 ).local8Bit().data() ) );
            }
        }
        ++it;
    }
}

void MyListBox::setCheckItem( QListBoxItem *i )
{
    if ( !i || i == m_checked )
        return;
    if ( m_checked )
        setUnCheckItem( m_checked );
    QString text = i->text();
    int n = index( i );
    takeItem( i );              // RE: never deleted
    insertItem( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/checkbox_sel.png" ), text, n );
    setCurrentItem( n );
    m_checked = item( n );
}

void MyListBox::selectNone()
{
    setUnCheckItem( m_checked );
    m_checked = 0;
    update();
}

MyListBox::MyListBox( SettingType type, QWidget *parent, const char *name, WFlags f )
    : QListBox( parent, name, f | WRepaintNoErase ), m_type( type ), m_checked( 0 )
{
    setSelectionMode( NoSelection );
    reloadList();
    connect( this, SIGNAL(clicked ( QListBoxItem * )), this, SLOT(setCheckItem(QListBoxItem *)) );
}

void MyListBox::setUnCheckItem( QListBoxItem *i )
{
    if ( !i )
        return;
    QString text = i->text();
    int n = index( i );
    takeItem( i );              // RE: never deleted
    insertItem( QPixmap( QPEApplication::qpeDir() + "pics/np1000/systemsettings/checkbox_unsel.png" ), text, n );
}

QString MyListBox::currentPath()
{
    if ( !m_checked )
        return QString::null;
    return *m_paths.at( index( m_checked ) );
}
