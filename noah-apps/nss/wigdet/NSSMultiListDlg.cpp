#include <iostream>
#include <stdlib.h>
#include <qfileinfo.h>
#include <qlayout.h>
#include <qregexp.h>
#include <qscrollview.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include "NSSDriver.h"
#include "NSSItemWidget.h"
#include "NSSMultiListDlg.h"
#include "NSSPublic.h"
#include "NSSPushButton.h"
#include "NSSTagsWidget.h"
#include "mycdqlabel.h"

#define NSS_MULT  ( QString( "/tmp/nss" ) + "/mult/" )

NSSMultiListDlg::NSSMultiListDlg( NSSDriver *driver, QString title, QWidget *parent )
    : NSSQDialog( parent, "multilistdlg" )
{
    m_pDriver = driver;
    m_title = title;
    m_pages.setAutoDelete( true );
    m_tags.setAutoDelete( true );
    initUI();
}

NSSMultiListDlg::~NSSMultiListDlg()
{
    if ( !m_pDriver )
        return;
    m_pages.clear();
    for ( int i = 0; i < (int)m_tags.count(); i++ ) {
        for ( int j = 0; j < (int)m_tags.at( i )->projects.count(); j++ ) {
            if ( (int)m_tags.at( i )->projects.at( j )->list.count() > 0 )
                m_tags.at( i )->projects.at( j )->list.clear();
        }
        if ( (int)m_tags.at( i )->projects.count() > 0 )
            m_tags.at( i )->projects.clear();
        if ( (int)m_tags.at( i )->list.count() > 0 )
            m_tags.at( i )->list.clear();
    }
    m_tags.clear();
#ifdef NOAH_HOST_PORT
    NSSLearningWidget::m_runap = false;     // closed while the program it started runs
#endif
    DELETEDIR( NSS_MULT );
    m_pDriver->cdDirAbsPath( m_path );
    releaseKeyboard();
}

void NSSMultiListDlg::back()
{
#ifdef NOAH_HOST_PORT
    reject();
#else
    if ( !NSSLearningWidget::m_runap )
        reject();
#endif
}

bool NSSMultiListDlg::eventFilter( QObject *o, QEvent *e )
{
    if ( o == this ) {
        if ( e->type() == QEvent::WindowDeactivate )
            releaseKeyboard();
        else if ( e->type() == QEvent::WindowActivate )
            grabKeyboard();
    }
    return QObject::eventFilter( o, e );
}

void NSSMultiListDlg::keyPressEvent( QKeyEvent *e )
{
    if ( e->key() == Key_Escape )
        close();
    else if ( e->key() == Key_Up )
        m_pTags->getScrollViewList().at( m_current )->scrollBy( 0, -20 );
    else if ( e->key() == Key_Down )
        m_pTags->getScrollViewList().at( m_current )->scrollBy( 0, 20 );
}

// Cuts the text at a width, a letter takes 12, others 32.
QString NSSMultiListDlg::getChangeTitle( int width, QString text )
{
    QString result( "" );
    QString s = QTextCodec::codecForName( "GBK" )->toUnicode( text.latin1() );
    int w = 0;
    int length = s.length();
    int i = 0;
    while ( i < length ) {
        ushort c = s.at( i ).unicode();
        if ( c >= 0xa1 ) {
            if ( c == 0xa3 ) {
                result += s.mid( i, 1 );
                w += 32;
            }
            else {
                result += s.mid( i, 1 );
                w += 32;
            }
        }
        else {
            result += s.mid( i, 1 );
            w += 12;
        }
        i++;
        if ( w >= width && i < length && i + 1 != length ) {
            result += "...";
            break;
        }
    }
    return result;
}

// Whether a group belongs to the lesson: the digits behind the point in the title
// are what stands before the '-' in the name of the group.
bool NSSMultiListDlg::getIsCompare( QString title, QString name )
{
    QString s = title;
    int pos = s.find( "." );
    QString number( "" );
    if ( pos != -1 ) {
        for ( uint i = pos + 1; i < s.length(); i++ ) {
            if ( s.mid( i, 1 ) >= "0" && s.mid( i, 1 ) <= "9" )
                number += s.mid( i, 1 );
        }
    }
    QString t = name;
    pos = t.find( "-" );
    QString prefix( "" );
    if ( pos != -1 )
        prefix = t.mid( 0, pos );
    if ( prefix == number && number != "" && prefix != "" )
        return true;
    return false;
}

// RE: not called.
QPixmap NSSMultiListDlg::getPixmap( const QString &name )
{
    return QPixmap( NSS_PIC( name + ".png" ) );
}

void NSSMultiListDlg::initData()
{
    if ( !m_pDriver )
        return;
    m_path = m_pDriver->getPwd();
    m_dir = QFileInfo( m_pDriver->getFile() ).dirPath() + "/";
    QString grade = m_pDriver->m_strGrade;
    QString press = m_pDriver->m_strPress;
    QString subject = m_pDriver->getSubjectInfo();
    QString title = grade + "-" + subject + "[" + press + "]" + "-" + m_title;
    m_pTitle->setText( getChangeTitle( 320, title ) );
    NSSDirClass *dir = m_pDriver->m_pDir;
    int count = dir->m_iCount;
    for ( int i = 0; i < count; i++ ) {
        if ( dir->getDirContentSign( i ) == 0x50 ) {
            if ( dir->getDirName( i ).compare( "实践探究" ) != 0 ) {
                MLTagsContent *content = new MLTagsContent;
                content->list.setAutoDelete( true );
                content->projects.setAutoDelete( true );
                content->loaded = 0;
                content->path = m_pDriver->getIndexPwd();
                content->name = dir->getDirName( i );
                m_tags.append( content );
            }
        }
    }
    if ( m_tags.count() ) {
        m_pTags = new NSSTagsWidget( m_pContent );
        connect( m_pTags, SIGNAL( showView(int) ), this, SLOT( loadCurr(int) ) );
        for ( uint i = 0; i < m_tags.count(); i++ ) {
            m_pTags->addScrollViewList( m_tags.at( i )->name );
            QWidget *page = new QWidget( m_pTags->getScrollViewList().at( i )->viewport() );
            page->setBackgroundColor( white );
            page->setFixedWidth( NSSPublic::getDesktopSize().width() - 16 );
            m_pTags->getScrollViewList().at( i )->addChild( page );
            m_pages.append( page );
        }
        QVBoxLayout *layout = new QVBoxLayout( m_pContent );
        layout->addWidget( m_pTags );
    }
}

// Reads the directories of a page. Signs: 0x60 films, 0x61 flash, 0x62 groups,
// 0x70 exercises, 0x40 texts, 0x41 guides, 0x42 word games, 0x43 laboratory, 0x45 sound.
void NSSMultiListDlg::loadData( MLTagsContent *content, int index )
{
    if ( !m_pDriver )
        return;
    if ( m_tags.count() && m_tags.at( index )->loaded == 1 ) {
        m_pages.at( index )->show();
        return;
    }
    content->loaded = 1;
    if ( m_tags.at( index )->path != "" )
        m_pDriver->cdDirIndexAbsPath( m_tags.at( index )->path );
    NSSDirClass *dir = m_pDriver->m_pDir;
    int sign = dir->getDirContentSign( index );
    int mark = dir->getDirMark( index );
    m_pDriver->cdDir( index );
    if ( mark == 1 ) {
        MLProjectContent *project = 0;
        int count = dir->m_iCount;
        for ( int i = 0; i < count; i++ ) {
            dir = m_pDriver->m_pDir;
            sign = dir->getDirContentSign( i );
            mark = dir->getDirMark( i );
            if ( sign >= 0x60 && sign <= 0x62 ) {
                project = new MLProjectContent;
                project->list.setAutoDelete( true );
                project->title = dir->getDirName( i );
                if ( sign == 0x62 )
                    project->description = dir->getBrief( index );
                content->projects.append( project );
            }
            m_pDriver->cdDir( i );
            if ( mark == 1 ) {
                int dirs = dir->m_iCount;
                for ( int j = 0; j < dirs; j++ ) {
                    NSSDirClass *sub = m_pDriver->m_pDir;
                    int subMark = sub->getDirMark( j );
                    QString name = sub->getDirName( j );
                    m_pDriver->cdDir( j );
                    if ( subMark == 1 ) {
                        int added = 0;
                        int subDirs = sub->m_iCount;
                        for ( int k = 0; k < subDirs; k++ ) {
                            NSSDirClass *last = m_pDriver->m_pDir;
                            int lastMark = last->getDirMark( k );
                            m_pDriver->cdDir( k );
                            if ( lastMark != 1 ) {
                                int lastSign = last->getDirContentSign( k );
                                if ( lastSign == 0x40 ) {
                                    MLLearningContent *item = new MLLearningContent;
                                    item->name = last->getDirName( k );
                                    item->type = NSSLearningWidget::TEXTBOOK;
                                    item->path = m_pDriver->getIndexPwd();
                                    item->labFile = content->name;
                                    content->projects.at( i )->list.append( item );
                                }
                                else if ( lastSign == 0x42 ) {
                                    if ( getIsCompare( m_title, name ) ) {
                                        if ( !added ) {
                                            project = new MLProjectContent;
                                            project->list.setAutoDelete( true );
                                            project->title = name;
                                            project->mark = 1;
                                            content->projects.append( project );
                                            added = 1;
                                        }
                                        MLLearningContent *item = new MLLearningContent;
                                        item->type = NSSLearningWidget::SKETCHPAD;
                                        item->name = last->getDirName( k );
                                        item->addr = name;
                                        item->path = m_pDriver->getIndexPwd();
                                        content->projects.at( content->projects.count() - 1 )->list.append( item );
                                    }
                                }
                                else if ( lastSign == 0x41 ) {
                                    if ( getIsCompare( m_title, name ) ) {
                                        if ( !added ) {
                                            project = new MLProjectContent;
                                            project->list.setAutoDelete( true );
                                            project->title = name;
                                            project->mark = 1;
                                            content->projects.append( project );
                                            added = 1;
                                        }
                                        NSSContentDir *dir = m_pDriver->m_pContentDir;
                                        int count = dir->m_iCourseCount;
                                        for ( int n = 0; n < count; n++ ) {
                                            MLLearningContent *item = new MLLearningContent;
                                            item->name = m_pDriver->getName();
                                            item->addr = QString::number( dir->getCourseAddr( n ) );
                                            item->type = NSSLearningWidget::GUIDE;
                                            item->path = m_pDriver->getIndexPwd();
                                            item->title = m_pDriver->getOtherNewFileName( dir->getCourseAddr( n ) );
                                            content->projects.at( content->projects.count() - 1 )->list.append( item );
                                        }
                                    }
                                }
                                else if ( lastSign == 0x43 ) {
                                    QString text = m_pDriver->m_pContentDir->getKnowContent( NSS_MULT, false );
                                    text = tr( text.latin1() );
                                    text.replace( QRegExp( tr( "；" ) ), tr( ";" ) );
                                    QStringList files = QStringList::split( tr( ";" ), text );
                                    for ( int n = 0; n < (int)files.count(); n++ ) {
                                        MLLearningContent *item = new MLLearningContent;
                                        item->name = QFileInfo( QTextCodec::codecForName( "GBK" )->fromUnicode( files[n] ) ).baseName();
                                        if ( m_pDriver->getLabType() == 0 )
                                            item->type = NSSLearningWidget::PHYSICS;
                                        else if ( m_pDriver->getLabType() == 1 )
                                            item->type = NSSLearningWidget::CHEMISTRY;
                                        item->labFile = QTextCodec::codecForName( "GBK" )->fromUnicode( files[n] );
                                        item->path = m_pDriver->getIndexPwd();
                                        content->list.append( item );
                                    }
                                }
                                else if ( lastSign == 0x45 ) {
                                    int count = m_pDriver->m_pContentDir->m_iMp3Count;
                                    for ( int n = 0; n < count; n++ ) {
                                        int addr = m_pDriver->m_pContentDir->getMp3Addr( n );
                                        MLLearningContent *item = new MLLearningContent;
                                        item->title = m_pDriver->getOtherNewFileName( addr );
                                        item->addr = QString::number( n );
                                        item->path = m_pDriver->getIndexPwd();
                                        item->type = NSSLearningWidget::REPEATER;
                                        content->list.append( item );
                                    }
                                }
                            }
                            m_pDriver->backDir();
                        }
                    }
                    else {
                        int subSign = sub->getDirContentSign( j );
                        if ( subSign == 0x40 ) {
                            MLLearningContent *item = new MLLearningContent;
                            item->name = sub->getDirName( j );
                            item->type = NSSLearningWidget::TEXTBOOK;
                            item->path = m_pDriver->getIndexPwd();
                            item->labFile = content->name;
                            content->projects.at( i )->list.append( item );
                        }
                        else if ( subSign == 0x42 ) {
                            MLLearningContent *item = new MLLearningContent;
                            item->type = NSSLearningWidget::SKETCHPAD;
                            item->name = sub->getDirName( j );
                            item->addr = "实践探究";
                            item->path = m_pDriver->getIndexPwd();
                            content->list.append( item );
                        }
                        else if ( subSign == 0x41 ) {
                            NSSContentDir *dir = m_pDriver->m_pContentDir;
                            int count = dir->m_iCourseCount;
                            for ( int n = 0; n < count; n++ ) {
                                MLLearningContent *item = new MLLearningContent;
                                item->name = m_pDriver->getName();
                                item->addr = QString::number( dir->getCourseAddr( n ) );
                                item->type = NSSLearningWidget::GUIDE;
                                item->path = m_pDriver->getIndexPwd();
                                item->title = m_pDriver->getOtherNewFileName( dir->getCourseAddr( n ) );
                                content->list.append( item );
                            }
                        }
                        else if ( subSign == 0x43 ) {
                            QString text = m_pDriver->m_pContentDir->getKnowContent( NSS_MULT, false );
                            text = tr( text.latin1() );
                            text.replace( QRegExp( tr( "；" ) ), tr( ";" ) );
                            QStringList files = QStringList::split( tr( ";" ), text );
                            for ( int n = 0; n < (int)files.count(); n++ ) {
                                MLLearningContent *item = new MLLearningContent;
                                item->name = QFileInfo( QTextCodec::codecForName( "GBK" )->fromUnicode( files[n] ) ).baseName();
                                if ( m_pDriver->getLabType() == 0 )
                                    item->type = NSSLearningWidget::PHYSICS;
                                else if ( m_pDriver->getLabType() == 1 )
                                    item->type = NSSLearningWidget::CHEMISTRY;
                                item->labFile = QTextCodec::codecForName( "GBK" )->fromUnicode( files[n] );
                                item->path = m_pDriver->getIndexPwd();
                                content->list.append( item );
                            }
                        }
                        else if ( subSign == 0x45 ) {
                            int count = m_pDriver->m_pContentDir->m_iMp3Count;
                            for ( int n = 0; n < count; n++ ) {
                                int addr = m_pDriver->m_pContentDir->getMp3Addr( n );
                                MLLearningContent *item = new MLLearningContent;
                                item->title = m_pDriver->getOtherNewFileName( addr );
                                item->addr = QString::number( n );
                                item->path = m_pDriver->getIndexPwd();
                                item->type = NSSLearningWidget::REPEATER;
                                content->list.append( item );
                            }
                        }
                    }
                    m_pDriver->backDir();
                }
            }
            else if ( mark == 2 ) {
                int kind = dir->getDirContentSign( i );
                if ( kind == 0x60 || kind == 0x61 ) {
                    QString info = m_pDriver->m_pDir->getInitName( i );
                    int pos = info.find( '\t' );
                    if ( pos == -1 )
                        break;
                    QString description = info.right( info.length() - pos - 1 );
                    project->description = description;
                    if ( kind == 0x60 ) {
                        QString text = m_pDriver->m_pContentDir->getKnowContent( NSS_MULT, false );
                        text = tr( text.latin1() );
                        text.replace( QRegExp( tr( "；" ) ), tr( ";" ) );
                        QStringList files = QStringList::split( tr( ";" ), text );
                        for ( int n = 0; n < (int)files.count(); n++ ) {
                            MLLearningContent *item = new MLLearningContent;
                            item->name = QTextCodec::codecForName( "GBK" )->fromUnicode( files[n] );
                            item->type = NSSLearningWidget::VIDEO;
                            item->path = m_pDriver->getIndexPwd();
                            item->addr = m_dir;
                            content->projects.at( i )->list.append( item );
                        }
                    }
                    else if ( kind == 0x61 ) {
                        NSSContentDir *dir = m_pDriver->m_pContentDir;
                        int count = dir->m_iCourseCount;
                        for ( int n = 0; n < count; n++ ) {
                            MLLearningContent *item = new MLLearningContent;
                            item->name = m_pDriver->getOtherFile();
                            item->addr = QString::number( dir->getCourseAddr( n ) );
                            item->type = NSSLearningWidget::FLASH;
                            item->path = m_pDriver->getIndexPwd();
                            item->title = m_pDriver->getOtherNewFileName( dir->getCourseAddr( n ) );
                            content->projects.at( i )->list.append( item );
                        }
                    }
                }
                else if ( kind == 0x70 ) {
                    MLLearningContent *item = new MLLearningContent;
                    item->name = dir->getDirName( i );
                    if ( item->name.compare( "更多训练" ) == 0 )
                        item->type = NSSLearningWidget::MOREEXERCISE;
                    else
                        item->type = NSSLearningWidget::EXERCISE;
                    item->path = m_pDriver->getIndexPwd();
                    content->list.append( item );
                }
                else if ( kind == 0x40 ) {
                    MLLearningContent *item = new MLLearningContent;
                    item->name = dir->getDirName( i );
                    item->type = NSSLearningWidget::TEXTBOOK;
                    item->path = m_pDriver->getIndexPwd();
                    item->labFile = content->name;
                    content->list.append( item );
                }
                else if ( kind == 0x43 ) {
                    QString text = m_pDriver->m_pContentDir->getKnowContent( NSS_MULT, false );
                    text = tr( text.latin1() );
                    text.replace( QRegExp( tr( "；" ) ), tr( ";" ) );
                    QStringList files = QStringList::split( tr( ";" ), text );
                    for ( int n = 0; n < (int)files.count(); n++ ) {
                        MLLearningContent *item = new MLLearningContent;
                        item->name = QFileInfo( QTextCodec::codecForName( "GBK" )->fromUnicode( files[n] ) ).baseName();
                        if ( m_pDriver->getLabType() == 0 )
                            item->type = NSSLearningWidget::PHYSICS;
                        else if ( m_pDriver->getLabType() == 1 )
                            item->type = NSSLearningWidget::CHEMISTRY;
                        item->labFile = QTextCodec::codecForName( "GBK" )->fromUnicode( files[n] );
                        item->path = m_pDriver->getIndexPwd();
                        content->list.append( item );
                    }
                }
                else if ( kind == 0x45 ) {
                    int count = m_pDriver->m_pContentDir->m_iMp3Count;
                    for ( int n = 0; n < count; n++ ) {
                        int addr = m_pDriver->m_pContentDir->getMp3Addr( n );
                        MLLearningContent *item = new MLLearningContent;
                        item->title = m_pDriver->getOtherNewFileName( addr );
                        item->addr = QString::number( n );
                        item->path = m_pDriver->getIndexPwd();
                        item->type = NSSLearningWidget::REPEATER;
                        content->list.append( item );
                    }
                }
            }
            m_pDriver->backDir();
        }
    }
    else if ( sign == 0x45 ) {
        int count = m_pDriver->m_pContentDir->m_iMp3Count;
        for ( int n = 0; n < count; n++ ) {
            int addr = m_pDriver->m_pContentDir->getMp3Addr( n );
            MLLearningContent *item = new MLLearningContent;
            item->title = m_pDriver->getOtherNewFileName( addr );
            item->addr = QString::number( n );
            item->path = m_pDriver->getIndexPwd();
            item->type = NSSLearningWidget::REPEATER;
            content->list.append( item );
        }
    }
    m_pDriver->backDir();
    QVBoxLayout *layout = new QVBoxLayout( m_pages.at( index ) );
    if ( content->list.count() ) {
        NSSItemWidget *widget = new NSSItemWidget( m_pDriver, 0, m_pages.at( index ) );
        int big;
        if ( content->list.count() == 1 )
            big = 1;
        else
            big = 2;
        for ( uint i = 0; i < content->list.count(); i++ )
            widget->addLearningList( content->list.at( i ), 0, big );
        widget->show();
        QHBoxLayout *row = new QHBoxLayout();
        row->addStretch();
        row->addWidget( widget );
        row->addSpacing( 25 );
        row->addStretch();
        layout->addLayout( row );
        layout->addSpacing( 10 );
    }
    if ( content->projects.count() ) {
        for ( uint i = 0; i < content->projects.count(); i++ ) {
            NSSItemWidget *widget = new NSSItemWidget( m_pDriver, 1, m_pages.at( index ) );
            widget->setTitleText( content->projects.at( i )->title );
            widget->setDescriptionText( content->projects.at( i )->description );
            int big;
            if ( content->projects.at( i )->list.count() == 1 )
                big = 1;
            else
                big = 2;
            if ( content->projects.at( i )->list.count() ) {
                for ( uint j = 0; j < content->projects.at( i )->list.count(); j++ )
                    widget->addLearningList( content->projects.at( i )->list.at( j ), content->projects.at( i )->mark, big );
            }
            widget->show();
            QHBoxLayout *row = new QHBoxLayout();
            row->addStretch();
            row->addWidget( widget );
            row->addSpacing( 35 );
            row->addStretch();
            layout->addLayout( row );
            layout->addSpacing( 10 );
        }
    }
    m_pages.at( index )->show();
    if ( m_tags.at( index )->path != "" )
        m_pDriver->cdDirIndexAbsPath( m_tags.at( index )->path );
}

void NSSMultiListDlg::loadCurr( int index )
{
    m_current = index;
    loadData( m_tags.at( index ), index );
}

void NSSMultiListDlg::initUI()
{
    QWidget *top = new QWidget( this );
    QPixmap back( NSS_PIC( "list_title_back.png" ) );
    top->setBackgroundPixmap( back );
    top->setFixedSize( back.size() );
    m_pTitle = new MyCDQLabel( top );
    m_pTitle->setFixedWidth( 320 );
    m_pTitle->setBackgroundPixmap( back );
    m_pTitle->setBackgroundOrigin( WindowOrigin );
    m_pTitle->setTextFormat( RichText );
    m_pHelp = new NSSPushButton( top );
    m_pHelp->setNormalPixmap( QPixmap( NSS_PIC( "manage_help.png" ) ) );
    m_pHelp->setHitPixmap( QPixmap( NSS_PIC( "manage_help_hit.png" ) ) );
    m_pHelp->move( NSSPublic::getDesktopSize().width() - 86, 0 );
    m_pBack = new NSSPushButton( top );
    m_pBack->setNormalPixmap( QPixmap( NSS_PIC( "list_back.png" ) ) );
    m_pBack->setHitPixmap( QPixmap( NSS_PIC( "list_back_hit.png" ) ) );
    m_pBack->move( NSSPublic::getDesktopSize().width() - 48, 0 );
    QHBoxLayout *topRow = new QHBoxLayout();
    topRow->addSpacing( 30 );
    topRow->addWidget( m_pTitle );
    topRow->addStretch();
    QVBoxLayout *topLayout = new QVBoxLayout( top );
    topLayout->addSpacing( 4 );
    topLayout->addLayout( topRow );
    QWidget *middle = new QWidget( this );
    middle->setFixedSize( NSSPublic::getDesktopSize().width(), NSSPublic::getDesktopSize().height() - back.height() );
    m_pContent = new QWidget( middle );
    QHBoxLayout *row = new QHBoxLayout();
    row->addStretch();
    row->addWidget( m_pContent );
    row->addStretch();
    QVBoxLayout *middleLayout = new QVBoxLayout( middle );
    middleLayout->addLayout( row );
    QVBoxLayout *layout = new QVBoxLayout( this );
    layout->addWidget( top );
    layout->addWidget( middle );
    connect( m_pHelp, SIGNAL( clicked() ), this, SLOT( help() ) );
    connect( m_pBack, SIGNAL( clicked() ), this, SLOT( back() ) );
    initData();
    m_current = 0;
    loadData( m_tags.at( 0 ), 0 );
}
