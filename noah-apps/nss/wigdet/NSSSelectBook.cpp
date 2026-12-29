#include <iostream>
#include <stdlib.h>
#include <qfile.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpainter.h>
#include <qpe/config.h>
#include <qscrollview.h>
#include <qstringlist.h>
#include "NSSDriver.h"
#include "NSSLabelButton.h"
#include "NSSPublic.h"
#include "NSSSearchFileDialog.h"
#include "NSSSelectBook.h"

NSSSelectBook::NSSSelectBook( int subject, QWidget *parent, const char *, bool modal, uint flags )
    : NSSQDialog( parent, "selectbook", modal, flags ), m_subject( subject )
{
    m_files.setAutoDelete( true );
    m_tags.setAutoDelete( true );
    m_current = -1;
    m_pCue = 0;
    m_empty.load( NSS_PIC( "emptybook.png" ) );
    m_book.load( NSS_PIC( "noahbook.png" ) );
    m_pGrid = 0;
    initUI();
    installEventFilter( this );
    QStringList dirs;
    dirs.append( "/mnt/UsrDisk/" );
    dirs.append( QString( "/mnt/UsrDisk/九科同步" ) + "/" );
    ReAddTags( dirs, false, false );
}

NSSSelectBook::~NSSSelectBook()
{
    m_tags.clear();
}

QString NSSSelectBook::getSelectedBook()
{
    if ( m_current < 0 || (uint)m_current >= m_files.count() )
        return QString::null;
    return m_files.at( m_current )->file;
}

bool NSSSelectBook::eventFilter( QObject *o, QEvent *e )
{
    if ( o == this || o->inherits( "NSSBookTags" ) ) {
        if ( e->type() == QEvent::KeyPress ) {
            QKeyEvent *key = (QKeyEvent *)e;
            if ( key->key() == Key_Right || key->key() == Key_Down ) {
                if ( m_tags.count() ) {
                    if ( m_tags.at() != -1 && m_tags.next() )
                        m_tags.current()->setFocus();
                    else
                        m_tags.first()->setFocus();
                    return true;
                }
            }
            else if ( key->key() == Key_Left || key->key() == Key_Up ) {
                if ( m_tags.count() ) {
                    if ( m_tags.at() != -1 && m_tags.prev() )
                        m_tags.current()->setFocus();
                    else
                        m_tags.last()->setFocus();
                    return true;
                }
            }
            else if ( key->key() == Key_Escape )
                close();
        }
    }
    return QObject::eventFilter( o, e );
}

void NSSSelectBook::currentID( int index )
{
    if ( m_current >= 0 && m_current < (int)m_tags.count() && m_current != index )
        m_tags.at( m_current )->setDown( false );
    m_current = index;
    if ( index >= 0 && index < (int)m_tags.count() ) {
        NSSBookTags *tags = m_tags.at( index );
        if ( tags )
            m_pView->ensureVisible( tags->x(), tags->y() + tags->height() );
    }
}

// The picture of the package in an empty book, or the common book
QPixmap NSSSelectBook::getTagsPixmap( const QString &file )
{
    QString name = NSSPublic::getSubjectPixmapFileName( file );
    if ( QFile::exists( tr( name.latin1() ) ) ) {
        QPixmap picture( name );
        QPixmap book( m_empty );
        bitBlt( &book, 9, 18, &picture, 0, 0, 136, 185 );
        return book;
    }
    return m_book;
}

void NSSSelectBook::selectBookIndex( int index )
{
    m_current = index;
    Config config( "nssconfig" );
    config.setGroup( "SELETEDBOOK" );
    config.writeEntry( QString::number( m_subject ), m_files.at( index )->file );
    accept();
}

void NSSSelectBook::addTags()
{
    m_tags.clear();
    if ( m_pGrid ) {
        delete m_pGrid;
        m_pGrid = 0;
    }
    if ( m_files.count() == 0 ) {
        if ( !m_pCue ) {
            m_pCue = new QLabel( this );
            m_pCue->setBackgroundColor( white );
            m_pCue->setText( tr( "请从www.noahedu.com\n网站下载资源包" ) );
            m_pCue->setAlignment( AlignCenter );
            m_pCue->setFixedSize( m_pCue->sizeHint() );
            m_pCue->move( ( NSSPublic::getDesktopSize().width() - m_pCue->width() ) / 2,
                          ( NSSPublic::getDesktopSize().height() - m_pCue->height() ) / 2 );
        }
        m_pCue->show();
        return;
    }
    if ( m_pCue )
        m_pCue->hide();
    m_pGrid = new QGridLayout( m_pContent, m_files.count() / 3 + ( m_files.count() % 3 ? 1 : 0 ), 3, 5, 5 );
    int i = 0;
    for ( STFileInfo *info = m_files.first(); info; info = m_files.next() ) {
        NSSBookTags *tags = new NSSBookTags( m_pContent );
        tags->setId( i );
        tags->installEventFilter( this );
        tags->setTagsPixmap( getTagsPixmap( info->file ), info->name );
        tags->setBackgroundColor( white );
        connect( tags, SIGNAL( clicked(int) ), this, SLOT( selectBookIndex(int) ) );
        connect( tags, SIGNAL( enter(int) ), this, SLOT( selectBookIndex(int) ) );
        connect( tags, SIGNAL( current(int) ), this, SLOT( currentID(int) ) );
        m_tags.append( tags );
        tags->show();
        m_pGrid->addWidget( tags, i / 3, i % 3, AlignHCenter | AlignTop );
        i++;
    }
}

// The packages found last are kept in the settings, without them or on demand they
// are looked for.
void NSSSelectBook::ReAddTags( const QStringList &dirs, bool subDirs, bool search )
{
    m_files.clear();
    QStringList files;
    Config config( "nssconfig" );
    config.setGroup( "SEARCHFILES" );
    files = config.readListEntry( QString::number( m_subject ), ',' );
    for ( uint i = 0; i < files.count(); i++ ) {
        if ( !QFile::exists( tr( files[i].latin1() ) ) ) {
            files.clear();
            break;
        }
    }
    if ( files.count() == 0 || search ) {
        NSSSearchFileDialog *dlg = new NSSSearchFileDialog();
        if ( dlg ) {
            QString pattern = "*";
            pattern += NSSLIB::SubjectExtension[NSSPublic::surfaceBookidToLibBookid( m_subject )];
            dlg->start( dirs, pattern, subDirs );
            dlg->exec();
            files = dlg->getFindedFiles();
            delete dlg;
            Config save( "nssconfig" );
            save.setGroup( "SEARCHFILES" );
            save.writeEntry( QString::number( m_subject ), files.join( "," ) );
        }
    }
    for ( uint i = 0; i < files.count(); i++ ) {
        STFileInfo *info = new STFileInfo;
        info->file = files[i];
        NSSDriver driver( info->file );
        if ( driver.isOpen() )
            info->name = tr( driver.getBookName().latin1() );
        else
            info->name = tr( "未知名称" );
        m_files.append( info );
    }
    addTags();
}

void NSSSelectBook::RefreshBook()
{
    QStringList dirs;
    dirs.append( "/mnt/UsrDisk/" );
    dirs.append( "/mnt/mmc/" );
    ReAddTags( dirs, true, true );
}

void NSSSelectBook::initUI()
{
    if ( m_subject < 0 || m_subject > 8 )
        m_subject = 0;
    setBackgroundPixmap( QPixmap( NSS_PIC( "selectbook.bmp" ) ) );
    NSSLabelButton *refresh = new NSSLabelButton( QPixmap( NSS_PIC( "refresh.png" ) ), QPixmap( NSS_PIC( "refresh_hit.png" ) ), this );
    refresh->move( 227 - refresh->width(), 0 );
    connect( refresh, SIGNAL( clicked() ), this, SLOT( RefreshBook() ) );
    NSSLabelButton *helpButton = new NSSLabelButton( QPixmap( NSS_PIC( "bluehelp.png" ) ), QPixmap( NSS_PIC( "bluehelp_hit.png" ) ), this );
    helpButton->move( 230, 0 );
    connect( helpButton, SIGNAL( clicked() ), this, SLOT( help() ) );
    NSSLabelButton *closeButton = new NSSLabelButton( QPixmap( NSS_PIC( "blueclose.png" ) ), QPixmap( NSS_PIC( "blueclose_hit.png" ) ),
                                                      this );
    closeButton->move( helpButton->width() + helpButton->x(), 0 );
    connect( closeButton, SIGNAL( clicked() ), this, SLOT( close() ) );
    m_pView = new QScrollView( this );
    m_pView->setFrameShape( QFrame::NoFrame );
    m_pView->viewport()->setBackgroundColor( white );
    m_pView->setHScrollBarMode( QScrollView::AlwaysOff );
    m_pView->setGeometry( 10, 34, 299, 195 );
    m_pContent = new QWidget( m_pView->viewport() );
    m_pView->addChild( m_pContent );
    m_pContent->setBackgroundColor( white );
    m_pContent->setFixedWidth( 279 );
    m_pContent->setMinimumHeight( 195 );
}
