#include <qmap.h>                  // RE: first, for the registers in the constructor
#include <qapplication.h>
#include <qbuttongroup.h>
#include <qdir.h>
#include <qfileinfo.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <stdio.h>
#include <stdlib.h>
#include "madplayer.h"
#include "madplayerinit.h"
#include "nmpushbutton.h"
#include "nmradiobutton.h"
#include "selectmusicdlg.h"

extern "C" int playmp3( const char *name );
#ifdef NOAH_HOST_PORT
#include <qpe/noahrootfs.h>
#define playmp3( name ) playmp3( NOAH_PATH_C( name ) )
#endif

extern QString g_Path;
extern QString PICPATH;
#ifdef NOAH_HOST_PORT           // g_Path may be set later than this
QString g_AlarmDefaultMusic = QString( getenv( "OPIEDIR" ) ) + "/data/alarmmusic/";
#else
QString g_AlarmDefaultMusic = g_Path + "/data/alarmmusic/";
#endif
const char *musicName[MusicCount] = { "音效一", "音效二", "音效三", "音效四", "音效五", "音效六", "音效七", "音效八" };

static inline QString toUnicode( const char *text )
{
    QString s = text;
    s = QTextCodec::codecForName( "GBK" )->toUnicode( text );
    return s;
}
SelectMusicDlg::SelectMusicDlg( QWidget *parent, const char *name, bool modal, WFlags f, bool hasTaskBar )
    : NMQDialog( parent, name, modal, f, hasTaskBar )
{
    setCaption( toUnicode( "内置音效" ) );
    setName( "SMhelp" );
    setWFlags( WStyle_ContextHelp );
    setBackgroundPixmap( QPixmap( g_Path + PICPATH + "selectback.png" ) );
    QFont font;
    m_label = new QLabel( toUnicode( "请选择内置音效" ), this );
    m_label->setBackgroundOrigin( ParentOrigin );
    m_label->setBackgroundPixmap( QPixmap( g_Path + PICPATH + "selectback.png" ) );
    m_label->setGeometry( 28, 14, 200, 15 );
    m_label->setFont( QFont( font.family(), 12 ) );
    m_label->setAlignment( AlignLeft | AlignTop );
    m_group = new QButtonGroup( this );
    m_group->hide();
    m_group->setFrameStyle( 0 );
    m_group->setExclusive( TRUE );
    m_group->setFocusPolicy( NoFocus );
    m_group->setGeometry( 59, 44, 202, 124 );
    structButtonItems();
    for ( int i = 0; i < MusicCount; i++ ) {
        m_buttons[i]->setFont( QFont( font.family(), 12 ) );
        m_buttons[i]->setBackgroundPixmap( *backgroundPixmap() );
        m_buttons[i]->setBackgroundOrigin( ParentOrigin );
        QPalette pal( m_buttons[i]->palette() );
        pal.setColor( QColorGroup::Foreground, black );
        m_buttons[i]->setPalette( pal );
        m_buttons[i]->setFixedWidth( 70 );
        m_group->insert( m_buttons[i], i );
    }
    m_index = 0;
    m_group->setButton( 0 );
    m_ok = new NMPushButton( toUnicode( "确定" ), this, 0, 0 );
    m_ok->setFocusPolicy( NoFocus );
    m_ok->setGeometry( 202, 189, 53, 22 );
    m_ok->setBackgroundOrigin( ParentOrigin );
    m_ok->setBackgroundPixmap( QPixmap( g_Path + PICPATH + "selectback.png" ) );
    m_cancel = new NMPushButton( toUnicode( "取消" ), this, 0, 0 );
    m_cancel->setFocusPolicy( NoFocus );
    m_cancel->setGeometry( 262, 189, 53, 22 );
    m_cancel->setBackgroundOrigin( ParentOrigin );
    m_cancel->setBackgroundPixmap( QPixmap( g_Path + PICPATH + "selectback.png" ) );
    m_grid = new QGridLayout( this, 4, 2, 40, 1 );
    m_grid->addWidget( m_buttons[0], 0, 0 );
    m_grid->addWidget( m_buttons[1], 0, 1 );
    m_grid->addWidget( m_buttons[2], 1, 0 );
    m_grid->addWidget( m_buttons[4], 2, 0 );
    m_grid->addWidget( m_buttons[3], 1, 1 );
    m_grid->addWidget( m_buttons[5], 2, 1 );
    m_grid->addWidget( m_buttons[6], 3, 0 );
    m_grid->addWidget( m_buttons[7], 3, 1 );
#ifdef NOAH_HOST_RESIZE         // placed once; then they follow the picture
    resize( 320, 214 );
    m_grid->activate();
    delete m_grid;
    m_grid = 0;
#endif
    showMaximized();
    connect( m_group, SIGNAL(clicked(int)), this, SLOT(selectChanged(int)) );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(closeMusic()) );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(closeMusic()) );
    connect( m_ok, SIGNAL(clicked()), this, SLOT(accept()) );
    connect( m_cancel, SIGNAL(clicked()), this, SLOT(reject()) );
    m_ready = TRUE;
    if ( !InitMp3() )
        m_ready = FALSE;
    qApp->installEventFilter( this );
}

void SelectMusicDlg::structButtonItems()
{
    int count = 0;
    QDir dir( g_AlarmDefaultMusic );
    if ( dir.exists() ) {
        const QFileInfoList *list = dir.entryInfoList( "*.mp3" );
        QFileInfoListIterator it( *list );
        QFileInfo *fi;
        while ( ( fi = it.current() ) ) {
            m_buttons[count] = new NMRadioButton( toUnicode( musicName[count] ), this, 0 );
            m_buttons[count]->setFocusPolicy( StrongFocus );
            m_paths[count] = fi->filePath();
            // RE: the copy is never freed
            printf( "music path is %s\n", qstrdup( QTextCodec::codecForName( "gb2312" )->fromUnicode( m_paths[count] ) ) );
            if ( count < 7 ) {
                count++;
                ++it;
            } else {
                count++;
                break;
            }
        }
    }
    for ( int i = count; i < MusicCount; i++ ) {
        m_buttons[i] = new NMRadioButton( toUnicode( musicName[i] ), this, 0 );
        m_buttons[i]->hide();
    }
}

QString SelectMusicDlg::getMusicName() const
{
    return toUnicode( musicName[m_index] );
}

SelectMusicDlg::~SelectMusicDlg()
{
    if ( m_grid ) {
        delete m_grid;
        m_grid = 0;
    }
    if ( m_cancel ) {
        delete m_cancel;
        m_cancel = 0;
    }
    if ( m_ok ) {
        delete m_ok;
        m_ok = 0;
    }
    for ( int i = 0; i < MusicCount; i++ ) {
        if ( m_buttons[i] ) {
            delete m_buttons[i];
            m_buttons[i] = 0;
        }
    }
    if ( m_group ) {
        delete m_group;
        m_group = 0;
    }
}

QString SelectMusicDlg::getDefMusicPath()
{
    QDir dir( g_AlarmDefaultMusic );
    QString path = QString::null;
    if ( dir.exists() ) {
        const QFileInfoList *list = dir.entryInfoList( "*.mp3" );
        QFileInfoListIterator it( *list );
        QFileInfo *fi = it.current();
        if ( fi )
            path = fi->filePath();
    }
    return path;
}

int SelectMusicDlg::getMusicNum( const QString &path )
{
    int num = MusicCount;
    QFileInfo info( path );
    if ( info.exists() ) {
        QDir dir( g_AlarmDefaultMusic );
        const QFileInfoList *list = dir.entryInfoList( "*.mp3" );
        QFileInfoListIterator it( *list );
        int i = 0;
        QFileInfo *fi;
        while ( ( fi = it.current() ) ) {
            if ( path == fi->filePath() )
                break;
            ++it;
            i++;
        }
        num = i;
    }
    return num;
}

void SelectMusicDlg::selectChanged( int index )
{
    m_index = index;
    m_path = qstrdup( QTextCodec::codecForName( "gb2312" )->fromUnicode( m_paths[m_index] ) );
    playMusic();
}

bool SelectMusicDlg::eventFilter( QObject *, QEvent *e )
{
    if ( e->type() == QEvent::KeyPress ) {
        int key = ( (QKeyEvent *)e )->key();
        if ( key == Key_Escape ) {
            closeMusic();
            reject();
            return TRUE;
        } else if ( key == Key_Enter ) {
            closeMusic();
            accept();
            return TRUE;
        }
    }
    return FALSE;
}

void SelectMusicDlg::playMusic()
{
    if ( !IsMp3OnIdle() )
        StopMp3();
    if ( m_ready )
        playmp3( m_path );
}

void SelectMusicDlg::closeEvent( QCloseEvent *e )
{
    closeMusic();
    e->accept();
}

void SelectMusicDlg::closeMusic()
{
    StopMp3();
    DestroyMp3();
}

bool SelectMusicDlg::event( QEvent *e )
{
    if ( !e )
        return FALSE;
    if ( e->type() == QEvent::WindowDeactivate && !IsMp3OnIdle() )
        StopMp3();
    return NMQDialog::event( e );
}

QString SelectMusicDlg::getMusicPath() const
{
    return m_paths[m_index];
}

void SelectMusicDlg::setSelect( int index )
{
    if ( index >= 0 && index < MusicCount && m_buttons[index]->isVisible() )
        m_group->setButton( index );
}
