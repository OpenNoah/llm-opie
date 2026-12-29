// noah-qws: reading and writing for the host build, and the commands of Noah-IDE. The device's program gives one line
// with "cd", "rm -rf" and the names without quotes to a shell; here the compiler, make and tar are started directly,
// with their arguments one by one, and files are removed by name.
#ifdef NOAH_HOST_PORT
#ifndef _WIN32
#include <errno.h>
#include <fcntl.h>
#include <pty.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#include <utmp.h>
#endif
#include <stdlib.h>
#include <string.h>
#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#include "buildmgr.h"
#include "hostide.h"
#include "ideglobal.h"

static bool readAll( const QString &file, QCString &data )
{
    QFile f( file );
    if ( !f.open( IO_ReadOnly ) )
        return false;
    const uint size = f.size();
    data = QCString( size + 1 );
    const int n = size ? f.readBlock( data.data(), size ) : 0;
    data.data()[n > 0 ? n : 0] = 0;
    return n == (int)size && !( size && memchr( data.data(), 0, size ) );
}

static bool isUtf8( const QCString &data )
{
    return qstrcmp( QString::fromUtf8( data ).utf8(), data ) == 0;
}

bool ideRead( const QString &file, QString &text )
{
    QCString data;
    if ( QFileInfo( file ).isDir() || !readAll( file, data ) )
        return false;
    text = isUtf8( data ) ? QString::fromUtf8( data ) : GBK->toUnicode( data );
    if ( text.isNull() )
        text = "";
    return true;
}

bool ideIsGbk( const QString &file )
{
    QCString data;
    return QFile::exists( file ) && readAll( file, data ) && !isUtf8( data );
}

bool ideWrite( const QString &file, const QString &text )
{
    QCString data;
    if ( ideIsGbk( file ) )
        data = GBK->fromUnicode( text );
    if ( data.isEmpty() || GBK->toUnicode( data ) != text )
        data = text.utf8();
    QFile f( file );
    if ( !f.open( IO_WriteOnly | IO_Truncate ) )
        return false;
    const int size = data.length();
    const bool ok = !size || f.writeBlock( data.data(), size ) == size;
    f.flush();
    const bool flushed = f.status() == IO_Ok;
    f.close();
    return ok && flushed;
}

bool ideReadOnly( const QString &file )
{
    // The examples of the program are unpacked there
    return file.left( 5 ) == "/tmp/" || !QFileInfo( file ).isWritable();
}

void ideWarn( QWidget *parent, const QString &text )
{
    QMessageBox::warning( parent, "Noah-IDE", text, GBK->toUnicode( "确定" ) );       // stays until it is read
}

void ideCannotSave( QWidget *parent, const QString &file )
{
    ideWarn( parent, GBK->toUnicode( "无法保存文件：" ) + "\n" + QFileInfo( file ).fileName() );
}

QString ideQuote( const QString &word )
{
    if ( !word.isEmpty() && word.find( QRegExp( "[^A-Za-z0-9_./+-]" ) ) < 0 )
        return word;
    QString s( "'" );
    for ( uint i = 0; i < word.length(); i++ )
        s += word[(int)i] == '\'' ? QString( "'\\''" ) : QString( word[(int)i] );
    return s + "'";
}

QString ideMakeQuote( const QString &word )
{
    QString s( "" );
    for ( uint i = 0; i < word.length(); i++ ) {
        const QChar c = word[(int)i];
        if ( c == '$' )
            s += '$';
        else if ( c == ' ' || c == '#' || c == '%' )
            s += '\\';
        s += c;
    }
    return s;
}

bool ideTerminal( const QString &dir, const QString &command )
{
#ifdef _WIN32
    noahNotSupported();
    return true;
#else
    // The terminal's shell begins there (MyPty.cpp)
    setenv( "NOAH_START_DIR", NOAH_PATH_C( GBK->fromUnicode( dir ) ), 1 );
    const bool ok = noahLaunch( "embeddedkonsole", command );
    unsetenv( "NOAH_START_DIR" );
    return ok;
#endif
}

BuildMgr::BuildMgr( QMultiLineEdit *output )
{
    m_data = new BuildMgrData( output );
    m_data->m_timer = new QTimer( this );
    connect( m_data->m_timer, SIGNAL( timeout() ), this, SLOT( runTimeout() ) );
}

BuildMgr::~BuildMgr()
{
    stop();
    delete m_data;
}

void BuildMgr::print( const QString &text )
{
    // At the end of the output, which stays in view
    QMultiLineEdit *out = m_data->m_output;
    const int last = out->numLines() - 1;
    out->insertAt( text, last, out->textLine( last ).length() );
    out->setCursorPosition( out->numLines() - 1, 0 );
}

// Ends a command that still runs, with all it has started
void BuildMgr::stop()
{
#ifndef _WIN32
    if ( m_data->m_pid > 0 ) {
        kill( -m_data->m_pid, SIGKILL );
        while ( waitpid( m_data->m_pid, 0, 0 ) < 0 && errno == EINTR )
            ;
    }
    if ( m_data->m_master >= 0 )
        ::close( m_data->m_master );
#endif
    m_data->m_pid = -1;
    m_data->m_master = -1;
    m_data->m_rest = "";
    m_data->m_timer->stop();
}

int BuildMgr::start( const QString &dir, const QStringList &args )
{
#ifdef _WIN32
    noahNotSupported();
    return 1;
#else
    stop();
    const QCString cwd = noahHostPathC( GBK->fromUnicode( dir ) );
    QValueList<QCString> bytes;
    QStringList shown;
    QStringList::ConstIterator it;
    for ( it = args.begin(); it != args.end(); ++it ) {
        // File names in the names of the host
        bytes.append( ( *it ).left( 1 ) == "/" ? QCString( noahHostPathC( GBK->fromUnicode( *it ) ) ) : ( *it ).utf8() );
        shown.append( ideQuote( *it ) );
    }
    char **argv = new char *[bytes.count() + 1];
    uint n;
    for ( n = 0; n < bytes.count(); n++ )
        argv[n] = bytes[n].data();
    argv[n] = 0;

    int slave = -1;
    if ( openpty( &m_data->m_master, &slave, 0, 0, 0 ) < 0 ) {
        delete[] argv;
        m_data->m_master = -1;
        return 0;
    }
    fcntl( m_data->m_master, F_SETFL, fcntl( m_data->m_master, F_GETFL, 0 ) | O_NONBLOCK );
    print( "$ " + shown.join( " " ) + "\n" );
    m_data->m_pid = fork();
    if ( m_data->m_pid == 0 ) {
        login_tty( slave );         // a session of its own, for stop()
        for ( int fd = 3; fd < 1024; fd++ )
            ::close( fd );
        for ( int sig = 1; sig < NSIG; sig++ )
            signal( sig, SIG_DFL );
        unsetenv( "LD_LIBRARY_PATH" );
        unsetenv( "LD_PRELOAD" );
        setenv( "PATH", "/usr/local/bin:/usr/bin:/bin", 1 );
        setenv( "LC_ALL", "C.UTF-8", 1 );
        setenv( "TERM", "dumb", 1 );
        if ( chdir( cwd ) == 0 )
            execvp( argv[0], argv );
        const char *why = strerror( errno );
        if ( write( 2, argv[0], strlen( argv[0] ) ) < 0 || write( 2, ": ", 2 ) < 0 || write( 2, why, strlen( why ) ) < 0 ||
             write( 2, "\n", 1 ) < 0 )
            _exit( 126 );
        _exit( 127 );
    }
    ::close( slave );
    delete[] argv;
    if ( m_data->m_pid < 0 ) {
        stop();
        return 0;
    }
    m_data->m_timer->start( 50 );
    return 1;
#endif
}

void BuildMgr::runTimeout()
{
#ifndef _WIN32
    if ( m_data->m_pid <= 0 )
        return;
    int status = 0;
    const bool ended = waitpid( m_data->m_pid, &status, WNOHANG ) != 0;     // before the last reading
    char text[4096];
    int n;
    int blocks = 0;
    while ( ( ended || blocks++ < 8 ) && ( n = read( m_data->m_master, text, sizeof text - 1 ) ) > 0 ) {
        text[n] = 0;
        m_data->m_rest += text;
    }
    // Whole lines: a character may come in two parts
    const int end = ended ? m_data->m_rest.length() : m_data->m_rest.findRev( '\n' ) + 1;
    if ( end > 0 ) {
        const QCString lines = m_data->m_rest.left( end );
        m_data->m_rest = m_data->m_rest.mid( end );
        QString s = isUtf8( lines ) ? QString::fromUtf8( lines ) : GBK->toUnicode( lines );
        s.replace( QRegExp( "\r" ), "" );
        print( s );
    }
    if ( ended ) {
        m_data->m_pid = -1;
        stop();
        print( GBK->toUnicode( WIFEXITED( status ) && WEXITSTATUS( status ) == 0 ? "完成。\n" : "失败！\n" ) );
    }
#endif
}

// Options as typed, with '..' and ".." around those with blanks
static QStringList splitOptions( const QString &opt )
{
    QStringList list;
    QString word( "" );
    bool in = false;
    QChar quote = 0;
    for ( uint i = 0; i < opt.length(); i++ ) {
        const QChar c = opt[(int)i];
        if ( quote != QChar( 0 ) ) {
            if ( c == quote )
                quote = 0;
            else
                word += c;
        } else if ( c == '"' || c == '\'' ) {
            quote = c;
            in = true;
        } else if ( c.isSpace() ) {
            if ( in )
                list.append( word );
            word = "";
            in = false;
        } else {
            word += c;
            in = true;
        }
    }
    if ( in )
        list.append( word );
    return list;
}

static int compiler( QStringList &args, uint type, const QString &file )
{
    if ( type & IDE_C )
        args << "gcc";
    else if ( type & IDE_CPP )
        args << "g++";
    else
        return 0;
    args << "-fno-diagnostics-show-caret";      // one line for each error: the window is small
    if ( ideIsGbk( file ) )
        args << "-finput-charset=GBK";
    return 1;
}

int BuildMgr::biuld( QString file, QString, QString opt, uint type )
{
    QFileInfo info( file );
    QStringList args;
    if ( !compiler( args, type, file ) )
        return 0;
    // Libraries among the options have to stand behind the source
    args << "-o" << info.baseName() << "./" + info.fileName();
    args += splitOptions( opt );
    args << "-lm";
    return start( info.dirPath( true ), args );
}

int BuildMgr::compile( QString file, QString, QString opt, uint type )
{
    QFileInfo info( file );
    QStringList args;
    if ( !compiler( args, type, file ) )
        return 0;
    args += splitOptions( opt );
    args << "-c" << "-o" << info.baseName() + ".o" << "./" + info.fileName();
    return start( info.dirPath( true ), args );
}

int BuildMgr::make( QString dir, QString opt, uint type )
{
    if ( type & IDE_JAVA )
        return 0;
    QStringList args;
    args << "make";
    if ( !opt.isEmpty() )
        args << opt;
    return start( dir, args );
}

int BuildMgr::run( QString dir, QString prog, QString args, uint )
{
    return ideTerminal( dir, ideQuote( "./" + prog ) + " " + args );
}

// Only for menus the program never shows
int BuildMgr::cmd( QString )
{
    return 0;
}

int BuildMgr::hasMakefile( QString dir )
{
    return QFile::exists( dir + "/makefile" ) || QFile::exists( dir + "/Makefile" ) ||
           QFile::exists( dir + "/GNUmakefile" );
}

void BuildMgr::tar( IdeProj proj )
{
    int up = 0;
    QStringList files;
    for ( uint i = 0; i < proj.m_files.count(); i++ ) {
        const int n = proj.m_files[i].contains( "../" );
        if ( n > up )
            up = n;
        files.append( proj.getAbsPath( proj.m_files[i] ) );
    }
    files.append( proj.getPath() + "/" + proj.getName() + ".bdp" );
    QDir dir( proj.getPath() );
    while ( up-- > 0 )
        dir.cdUp();
    const QString base = dir.absPath() == "/" ? QString( "/" ) : dir.absPath() + "/";
    QStringList args;
    args << "tar" << "-zvcf" << "./" + proj.getName() + ".tar.gz" << "-C" << base;
    for ( QStringList::Iterator it = files.begin(); it != files.end(); ++it )
        args << "./" + ( *it ).mid( base.length() );
    start( proj.getPath(), args );
}

void BuildMgr::ipkg( IdeProj )
{
    noahLeftOut( m_data->m_output->topLevelWidget(), GBK->toUnicode( "把程序打包成学习机的安装包（.ipk）。" ),
                 GBK->toUnicode( "这里编译出的是本机的程序，不能在学习机上运行；它还会清空 /tmp/ipkg。" ) );
}

void BuildMgr::retCompileDone()
{
    emit compileDone();
}

void BuildMgr::retMakeDone()
{
    emit makeDone();
}

void BuildMgr::retCmdDone()
{
    emit cmdDone();
}
#endif
