#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>
#include <qapplication.h>
#include <qfile.h>
#include <qdir.h>
#include <qtextcodec.h>
#include <qfontmetrics.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtimer.h>
#include "NSSPushButton.h"
#include "NSSSearchFileDialog.h"

#define LISTFILE "/tmp/sslfile.lst"

enum { SEARCH_NONE, SEARCH_RUNNING, SEARCH_END };

static int s_state = SEARCH_NONE;
static int s_width = 291;
static int s_height = 189;

static void setState( int state )
{
    s_state = state;
}

static int getState()
{
    return s_state;
}

void *searchThread( void *arg )
{
    printf( "----------thread start----------\n" );
    setState( SEARCH_RUNNING );
    if ( arg )
        ( (NSSSearchFileDialog *)arg )->run();
    setState( SEARCH_END );
    printf( "----------thread end----------\n" );
    return 0;
}

// vendor: the parent is not used
NSSSearchFileDialog::NSSSearchFileDialog( QWidget *, const char *name )
    : QDialog( 0, name, TRUE, WStyle_Customize )
{
    m_pPattern = 0;
    m_bStop = false;
    m_textTimer = 0;
    m_endTimer = 0;
    setState( SEARCH_NONE );
    m_text = "请稍候,正在检测......";
    strcpy( m_current, m_text.latin1() );
    initUI();
    pthread_mutex_init( &m_mutex, 0 );
}

NSSSearchFileDialog::~NSSSearchFileDialog()
{
    while ( getState() != SEARCH_END ) {
        m_bStop = true;
        usleep( 100 );
    }
    clearNSSStringList( m_dirs );
    clearNSSStringList( m_files );
    if ( m_pLabel ) {
        delete m_pLabel;
        m_pLabel = 0;
    }
    if ( m_pLayout ) {
        delete m_pLayout;
        m_pLayout = 0;
    }
    if ( m_pPattern )
        delete[] m_pPattern;
#ifndef NOAH_HOST_ROOTFS
    remove( LISTFILE );
#endif
    pthread_mutex_destroy( &m_mutex );
}

void NSSSearchFileDialog::initUI()
{
    QPixmap back( QString( getenv( "OPIEDIR" ) ) + "/pics/public/control/msgdlg_bg0.png" );
    int w = qApp ? QApplication::desktop()->width() : 320;
    int h = qApp ? QApplication::desktop()->height() : 240;
    if ( !back.isNull() ) {
        s_width = back.width();
        s_height = back.height();
    }
    setGeometry( ( w - s_width ) / 2, ( h - s_height ) / 2, s_width, s_height );
    setBackgroundPixmap( back );
    m_pLabel = new QLabel( this );
    m_pLabel->setBackgroundOrigin( ParentOrigin );
    m_pLabel->setBackgroundPixmap( back );
    m_pLabel->setText( tr( m_text.latin1() ) );
    m_pLabel->setFixedSize( s_width - 20, 26 );
    QPalette pal( m_pLabel->palette() );
    pal.setColor( QColorGroup::Foreground, white );
    m_pLabel->setPalette( pal );
    NSSPushButton *cancel = new NSSPushButton( QPixmap( QString( getenv( "OPIEDIR" ) ) + "/pics/public/control/msgdlg_bt0.png" ), QPixmap( QString( getenv( "OPIEDIR" ) ) + "/pics/public/control/msgdlg_bt1.png" ), this );
    connect( cancel, SIGNAL( clicked() ), this, SLOT( closeWin() ) );
    cancel->setText( tr( "取消" ) );
    cancel->setTextColor( white );
    m_pLayout = new QVBoxLayout( this, 6 );
    m_pLayout->addSpacing( height() / 4 );
    m_pLayout->addWidget( m_pLabel );
    m_pLayout->addStretch();
    m_pLayout->addWidget( cancel, 0, AlignHCenter );
    m_pLayout->addSpacing( 3 );
}

void NSSSearchFileDialog::closeWin()
{
    m_bStop = true;
}

void NSSSearchFileDialog::customEvent( QCustomEvent * )
{
}

void NSSSearchFileDialog::clearNSSStringList( std::vector<const char *> &list )
{
    for ( std::vector<const char *>::iterator it = list.begin(); it != list.end(); ++it )
        delete[] *it;
    list.clear();
}

void NSSSearchFileDialog::showMessgae()
{
    pthread_t thread = 0;
    pthread_create( &thread, 0, searchThread, this );
    m_textTimer = startTimer( 1000 );
#ifdef NOAH_HOST_PORT
    m_endTimer = startTimer( 100 );     // it is over by then
#else
    m_endTimer = startTimer( 2000 );
#endif
}

int NSSSearchFileDialog::exec()
{
    QTimer::singleShot( 20, this, SLOT( showMessgae() ) );
    return QDialog::exec();
}

void NSSSearchFileDialog::keyPressEvent( QKeyEvent *e )
{
    if ( !e )
        return;
    if ( e->key() == Key_Escape ) {
        m_bStop = true;
        return;
    }
    QDialog::keyPressEvent( e );
}

void NSSSearchFileDialog::closeEvent( QCloseEvent *e )
{
    printf( "-------NSSSearchFileDialog::closeEvent-------111---\n" );
    while ( getState() != SEARCH_END ) {
        struct timeval tv;
        tv.tv_sec = 0;
        tv.tv_usec = 100;
        select( 0, 0, 0, 0, &tv );
    }
    printf( "-------NSSSearchFileDialog::closeEvent-------222---\n" );
    QDialog::closeEvent( e );
}

void NSSSearchFileDialog::stop()
{
    QApplication::postEvent( this, new QCloseEvent );
}

// The path for the label: the disks by name, the start left out when it is too long
QString NSSSearchFileDialog::getShortPathInfo( const QString &path )
{
    QString text( path );
    if ( text.startsWith( "/mnt/UsrDisk" ) )
        text.replace( 0, 12, tr( "本地磁盘:" ) );
    else if ( text.startsWith( "/mnt/mmc" ) )
        text.replace( 0, 8, tr( "存储卡:" ) );
    QFontMetrics fm( fontMetrics() );
    if ( fm.width( text ) > m_pLabel->width() - 6 ) {
        QString part = tr( "..." );
        int i = 0;
        while ( fm.width( part + text[i] ) < m_pLabel->width() - 6 ) {
            part += text[i];
            i++;
        }
        part.remove( 0, 3 );
        if ( part.isEmpty() )
            part = text.left( 1 );
        part += tr( "..." );
        text = part;
    }
    return text;
}

void NSSSearchFileDialog::timerEvent( QTimerEvent *e )
{
    if ( !e )
        return;
    if ( e->timerId() == m_textTimer ) {
        killTimer( m_textTimer );
        m_textTimer = 0;
#ifdef NOAH_HOST_PORT
        if ( pthread_mutex_trylock( &m_mutex ) == 0 ) {
            const QString now = m_current;
            pthread_mutex_unlock( &m_mutex );
            if ( now != m_text ) {
                m_text = now;
                m_pLabel->setText( getShortPathInfo( tr( m_text.latin1() ) ) );
            }
        }
        m_textTimer = startTimer( 50 );
#else
        if ( pthread_mutex_trylock( &m_mutex ) == 0 ) {
            m_textTimer = startTimer( 50 );
        } else {
            // Vendor bug: the text is read and the lock given back when it was NOT got.
            if ( strcmp( m_text.latin1(), m_current ) != 0 ) {
                m_text = m_current;
                m_pLabel->setText( getShortPathInfo( tr( m_text.latin1() ) ) );
            }
            pthread_mutex_unlock( &m_mutex );
            m_textTimer = startTimer( 50 );
        }
#endif
    }
    else if ( e->timerId() == m_endTimer ) {
        killTimer( m_endTimer );
        m_endTimer = 0;
        if ( getState() == SEARCH_END ) {
            killTimer( m_textTimer );
            m_textTimer = 0;
            accept();
        }
        m_endTimer = startTimer( 200 );
    }
}

std::vector<const char *> NSSSearchFileDialog::getlist( const char *file )
{
    QFile f( file );
    QString unused; // vendor
    std::vector<const char *> list;
    if ( f.open( IO_ReadOnly ) ) {
        char line[1024];
        while ( !f.atEnd() ) {
            if ( f.readLine( line, 1024 ) != -1 && line[0] != 0 ) {
                if ( line[strlen( line ) - 1] == '\n' )
                    line[strlen( line ) - 1] = 0;
                if ( line[0] != 0 ) {
                    char *s = new char[strlen( line ) + 1];
                    strcpy( s, line );
                    list.push_back( s );
                }
            }
        }
        f.close();
    }
    return list;
}

void NSSSearchFileDialog::searchDir( const char *dir )
{
#ifdef NOAH_HOST_ROOTFS     // pattern: "*.xxx"
    QTextCodec *gbk = QTextCodec::codecForName( "GBK" );
    QString path = gbk->toUnicode( dir );
    if ( path.right( 1 ) != "/" )
        path += "/";
    const QStringList names = QDir( path ).entryList( QDir::Files | QDir::Hidden );
    for ( QStringList::ConstIterator it = names.begin(); it != names.end(); ++it )
        if ( ( *it ).lower().right( strlen( m_pPattern ) - 1 ) == QString( m_pPattern + 1 ).lower() )
            m_files.push_back( qstrdup( gbk->fromUnicode( path + *it ) ) );
#else
    char cmd[1024];
    if ( dir[strlen( dir ) - 1] == '/' )
        sprintf( cmd, "find %s -maxdepth 1 -iname \"%s\" -type f > %s", dir, m_pPattern, LISTFILE );
    else
        sprintf( cmd, "find %s/ -maxdepth 1 -iname \"%s\" -type f > %s", dir, m_pPattern, LISTFILE );
    system( cmd );
    std::vector<const char *> list = getlist( LISTFILE );
    for ( std::vector<const char *>::iterator it = list.begin(); it != list.end(); ++it )
        m_files.push_back( *it );
#endif
}

#ifdef NOAH_HOST_ROOTFS
// dir and the directories in it, links not followed
static void subDirs( const QString &dir, std::vector<const char *> &list )
{
    list.push_back( qstrdup( QTextCodec::codecForName( "GBK" )->fromUnicode( dir ) ) );
    const QStringList names = QDir( dir ).entryList( QDir::Dirs | QDir::NoSymLinks );
    for ( QStringList::ConstIterator it = names.begin(); it != names.end(); ++it )
        if ( *it != "." && *it != ".." )
            subDirs( dir + ( dir.right( 1 ) == "/" ? "" : "/" ) + *it, list );
}
#endif

void NSSSearchFileDialog::run()
{
    setState( SEARCH_RUNNING );
    if ( !m_bNoSubDirs ) {
        std::vector<const char *> dirs;
        for ( uint i = 0; i < m_dirs.size(); i++ ) {
#ifdef NOAH_HOST_ROOTFS
            subDirs( QTextCodec::codecForName( "GBK" )->toUnicode( m_dirs[i] ), dirs );
#else
            char cmd[1024];
            sprintf( cmd, "find  %s  -type d > %s", m_dirs[i], LISTFILE );
            system( cmd );
            std::vector<const char *> list = getlist( LISTFILE );
            for ( std::vector<const char *>::iterator it = list.begin(); it != list.end(); ++it )
                dirs.push_back( *it );
#endif
        }
        clearNSSStringList( m_dirs );
        m_dirs = dirs;
    }
    if ( !m_bStop )
    for ( std::vector<const char *>::iterator it = m_dirs.begin(); it != m_dirs.end() && !m_bStop; ++it ) {
        if ( ( *it )[0] ) {
            pthread_mutex_lock( &m_mutex );
#ifdef NOAH_HOST_PORT
            strncpy( m_current, *it, 255 );
#else
            strcpy( m_current, *it );
#endif
            m_current[255] = 0;
            pthread_mutex_unlock( &m_mutex );
        }
        searchDir( *it );
    }
    clearNSSStringList( m_dirs );
    setState( SEARCH_END );
}

QStringList NSSSearchFileDialog::NSSStringListToQStribglist( std::vector<const char *> &list )
{
    QStringList result;
    for ( std::vector<const char *>::iterator it = list.begin(); it != list.end(); ++it )
        result.append( *it );
    return result;
}

QStringList NSSSearchFileDialog::getFindedFiles()
{
    return NSSStringListToQStribglist( m_files );
}

std::vector<const char *> NSSSearchFileDialog::QStribglistToNSSStringList( const QStringList &list )
{
    std::vector<const char *> result;
    for ( uint i = 0; i < list.count(); i++ ) {
        QString text = list[i];
        if ( !text.isEmpty() ) {
            char *s = new char[strlen( text.latin1() ) + 1];
            strcpy( s, text.latin1() );
            result.push_back( s );
        }
    }
    return result;
}

void NSSSearchFileDialog::start( const QStringList &dirs, const QString &pattern, bool subDirs )
{
    if ( getState() == SEARCH_RUNNING )
        return;
    m_dirs = QStribglistToNSSStringList( dirs );
    if ( m_pPattern ) {
        delete m_pPattern;
        m_pPattern = 0;
    }
    if ( pattern.latin1()[0] ) {
        m_pPattern = new char[strlen( pattern.latin1() ) + 1];
        strcpy( m_pPattern, pattern.latin1() );
    }
    clearNSSStringList( m_files );
    m_bNoSubDirs = !subDirs;
}
