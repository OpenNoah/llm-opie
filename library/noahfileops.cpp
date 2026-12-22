/* noahfileops.cpp - file operations with libc calls (host-native builds
 * only; see noahfileops.h). */
#ifdef NOAH_HOST_ROOTFS

#ifdef _WIN32
#include "noahposix.h"
#endif
#include "noahfileops.h"
#include "noahrootfs.h"
#include "qpeapplication.h"

#include <qtextcodec.h>
#include <qmessagebox.h>
#include <qfile.h>
#include <qstrlist.h>
#include <qregexp.h>

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <fnmatch.h>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

static QCString join( const QCString &dir, const QCString &name )
{
    QCString p = dir.copy();
    if ( p.isEmpty() || p[(int)p.length() - 1] != '/' )
        p += "/";
    p += name;
    return p;
}

static bool within( const QCString &path, const QCString &dir )
{
    return path == dir ||
           ( path.length() > dir.length() && path[(int)dir.length()] == '/' &&
             qstrncmp( path.data(), dir.data(), dir.length() ) == 0 );
}

/* @device as a host path with its directory resolved, in @host.  The
 * last component is not resolved, and must be a name. */
static int resolve( const QString &device, QCString &host )
{
    char buf[PATH_MAX];
    const char *r = getenv( "NOAH_ROOTFS" );
    if ( !r || !*r || !realpath( r, buf ) || !strcmp( buf, "/" ) )
        return EPERM;
    const QCString root = buf;

    QCString p = QFile::encodeName( device ).copy();
    while ( p.length() > 1 && p[(int)p.length() - 1] == '/' )
        p.truncate( p.length() - 1 );
    const int slash = p.findRev( '/' );
    if ( slash < 0 )
        return EPERM;
    const QCString name = p.mid( slash + 1 );
    if ( name.isEmpty() || name == "." || name == ".." )
        return EPERM;
    if ( !realpath( slash ? p.left( slash ).data() : "/", buf ) )
        return errno;
    const QCString dir = buf;
    if ( !within( dir, root ) ) {
        qWarning( "noahfileops: %s is outside %s", p.data(), root.data() );
        return EPERM;
    }
    host = join( dir, name );
    return 0;
}

static int entries( const QCString &dir, QStrList &names )
{
    DIR *d = opendir( dir );
    if ( !d )
        return errno;
    while ( struct dirent *e = readdir( d ) )
        if ( strcmp( e->d_name, "." ) && strcmp( e->d_name, ".." ) )
            names.append( e->d_name );
    closedir( d );
    return 0;
}

/* Goes on after an error, as rm does; the first one is returned. */
static int removeTree( const QCString &p )
{
    struct stat st;
    if ( lstat( p, &st ) != 0 )
        return errno == ENOENT ? 0 : errno;
    if ( !S_ISDIR( st.st_mode ) )
        return unlink( p ) == 0 ? 0 : errno;
    QStrList names;
    int rc = entries( p, names );
    for ( const char *n = names.first(); n; n = names.next() ) {
        const int e = removeTree( join( p, n ) );
        if ( !rc )
            rc = e;
    }
    if ( rmdir( p ) != 0 && !rc )
        rc = errno;
    return rc;
}

static void copyTimes( const QCString &to, const struct stat &st )
{
    struct timespec t[2];
    t[0] = st.st_atim;
    t[1] = st.st_mtim;
    utimensat( AT_FDCWD, to, t, AT_SYMLINK_NOFOLLOW );
}

/* Written beside the target and renamed over it: a copy that fails (no
 * space) leaves the file that was there. */
static int copyFile( const QCString &from, const QCString &to, const struct stat &st )
{
    const int in = open( from, O_RDONLY | O_NOFOLLOW | O_CLOEXEC );
    if ( in < 0 )
        return errno;
    QCString tmp = join( to.left( to.findRev( '/' ) ), ".noah-copy-XXXXXX" );
    const int out = mkstemp( tmp.data() );
    if ( out < 0 ) {
        const int e = errno;
        close( in );
        return e;
    }
    static char buf[1 << 16];
    int rc = 0;
    while ( !rc ) {
        const ssize_t n = read( in, buf, sizeof( buf ) );
        if ( n < 0 && errno == EINTR )
            continue;
        if ( n < 0 )
            rc = errno;
        if ( n <= 0 )
            break;
        for ( ssize_t done = 0; done < n && !rc; ) {
            const ssize_t w = write( out, buf + done, n - done );
            if ( w >= 0 )
                done += w;
            else if ( errno != EINTR )
                rc = errno;
        }
    }
    if ( fchmod( out, st.st_mode & 07777 ) != 0 && !rc )
        rc = errno;
    if ( close( out ) != 0 && !rc )
        rc = errno;
    close( in );
    if ( !rc ) {
        copyTimes( tmp, st );
        if ( rename( tmp, to ) != 0 )
            rc = errno;
    }
    if ( rc )
        unlink( tmp );
    return rc;
}

/* Goes on after an error, as cp does, but not on a full disk. */
static int copyTree( const QCString &from, const QCString &to )
{
    struct stat st, dst;
    if ( lstat( from, &st ) != 0 )
        return errno;
    const bool there = lstat( to, &dst ) == 0;
    if ( there && st.st_dev == dst.st_dev && st.st_ino == dst.st_ino )
        return EEXIST;

    if ( S_ISDIR( st.st_mode ) ) {
        if ( there && !S_ISDIR( dst.st_mode ) )
            return ENOTDIR;
        QStrList names;
        int rc = entries( from, names );
        if ( rc )
            return rc;
        if ( !there && mkdir( to, 0700 ) != 0 )
            return errno;
        for ( const char *n = names.first(); n && rc != ENOSPC && rc != EDQUOT;
              n = names.next() ) {
            const int e = copyTree( join( from, n ), join( to, n ) );
            if ( !rc || e == ENOSPC || e == EDQUOT )
                rc = e;
        }
        if ( chmod( to, st.st_mode & 07777 ) != 0 && !rc )
            rc = errno;
        copyTimes( to, st );
        return rc;
    }

    if ( there && S_ISDIR( dst.st_mode ) )
        return EISDIR;
    if ( S_ISREG( st.st_mode ) )
        return copyFile( from, to, st );
    if ( S_ISLNK( st.st_mode ) ) {
        char target[PATH_MAX];
        const ssize_t n = readlink( from, target, sizeof( target ) - 1 );
        if ( n < 0 )
            return errno;
        target[n] = 0;
        if ( there && unlink( to ) != 0 )
            return errno;
        return symlink( target, to ) == 0 ? 0 : errno;
    }
    return EINVAL;                      /* device, socket, pipe */
}

/* @to (resolved) is not @from or in it. */
static bool outsideOf( const QCString &from, const QCString &to )
{
    return !within( to, from );
}

int noahRemove( const QString &path )
{
    QCString p;
    const int rc = resolve( path, p );
    return rc ? rc : removeTree( p );
}

int noahRename( const QString &from, const QString &to )
{
    QCString f, t;
    int rc = resolve( from, f );
    if ( !rc )
        rc = resolve( to, t );
    if ( rc )
        return rc;
    return rename( f, t ) == 0 ? 0 : errno;
}

int noahMove( const QString &path, const QString &dir )
{
    QCString f, t;
    int rc = resolve( path, f );
    if ( rc )
        return rc;
    rc = resolve( dir + "/" + QFile::decodeName( f.mid( f.findRev( '/' ) + 1 ) ), t );
    if ( rc )
        return rc;
    if ( !outsideOf( f, t ) )
        return EINVAL;
    if ( rename( f, t ) == 0 )
        return 0;
    if ( errno != EXDEV )
        return errno;
    rc = copyTree( f, t );
    return rc ? rc : removeTree( f );
}

int noahCopy( const QString &path, const QString &target )
{
    QCString f, t;
    int rc = resolve( path, f );
    if ( rc )
        return rc;
    struct stat st;
    QString to = target;
    if ( stat( QFile::encodeName( target ), &st ) == 0 && S_ISDIR( st.st_mode ) )
        to += "/" + QFile::decodeName( f.mid( f.findRev( '/' ) + 1 ) );
    rc = resolve( to, t );
    if ( rc )
        return rc;
    if ( !outsideOf( f, t ) )
        return EINVAL;
    return copyTree( f, t );
}

int noahMakeDir( const QString &path )
{
    QCString p;
    const int rc = resolve( path, p );
    if ( rc )
        return rc;
    return mkdir( p, 0777 ) == 0 ? 0 : errno;
}

static void findIn( const QCString &host, const QString &device,
                    const QCString &pattern, QStringList &found )
{
    QStrList names;
    entries( host, names );
    for ( const char *n = names.first(); n; n = names.next() ) {
        const QCString h = join( host, n );
        QString d = device;
        if ( d.right( 1 ) != "/" )
            d += "/";
        d += QFile::decodeName( n );
        if ( fnmatch( pattern, n, 0 ) == 0 )
            found.append( d );
        struct stat st;
        if ( lstat( h, &st ) == 0 && S_ISDIR( st.st_mode ) )
            findIn( h, d, pattern, found );
    }
}

QStringList noahFind( const QString &dir, const QString &pattern )
{
    QStringList found;
    QCString h;
    if ( resolve( dir, h ) != 0 )
        return found;
    const QCString pat = pattern.utf8();
    struct stat st;
    if ( lstat( h, &st ) != 0 )
        return found;
    if ( fnmatch( pat, h.mid( h.findRev( '/' ) + 1 ), 0 ) == 0 )
        found.append( dir );
    if ( S_ISDIR( st.st_mode ) )
        findIn( h, dir, pat, found );
    return found;
}

#ifndef _WIN32
/* ELF class and machine of @file, as this program's. */
static bool nativeProgram( const QCString &file )
{
    char own[20], its[20];
    const char *names[2] = { "/proc/self/exe", file.data() };
    char *bufs[2] = { own, its };
    for ( int i = 0; i < 2; i++ ) {
        const int fd = open( names[i], O_RDONLY | O_CLOEXEC );
        const bool ok = fd >= 0 && read( fd, bufs[i], 20 ) == 20;
        if ( fd >= 0 )
            close( fd );
        if ( !ok )
            return FALSE;
    }
    return memcmp( own, its, 5 ) == 0 && memcmp( own + 18, its + 18, 2 ) == 0;
}
#endif

QCString noahNativeProgram( const QString &name, const QString &dir )
{
    if ( name.isEmpty() || name.contains( '/' ) )
        return QCString();
    const QCString prog = QFile::encodeName( QPEApplication::qpeDir() + dir + name );
#ifdef _WIN32   /* they are beside this program, not in the root */
    return noah_have_program( name.utf8() ) ? prog : QCString();
#else
    return nativeProgram( prog ) ? prog : QCString();
#endif
}

bool noahLaunch( const QString &exec, const QString &file )
{
    QStringList list = QStringList::split( QRegExp( "  *" ), exec );
    if ( list.isEmpty() )
        return FALSE;
    const QCString prog = noahNativeProgram( list[0] );
    if ( prog.isEmpty() )
        return FALSE;
    list.append( file );

    /* the device's encoding, as its launcher passes them; argv[0] bare */
    QStrList args;
    for ( QStringList::Iterator it = list.begin(); it != list.end(); ++it )
        args.append( (*it).local8Bit() );
    char **argv = new char *[args.count() + 1];
    int n = 0;
    for ( char *a = args.first(); a; a = args.next() )
        argv[n++] = a;
    argv[n] = 0;

#ifdef _WIN32
    const pid_t pid = noah_spawn( prog, argv );
    delete[] argv;
    return pid > 0;
#else
    const pid_t pid = fork();
    if ( pid == 0 ) {
        /* a grandchild: no zombie, and it outlives this program */
        if ( fork() != 0 )
            _exit( 0 );
        setsid();
        for ( int fd = 3; fd < 1024; fd++ )
            close( fd );
        execv( prog, argv );
        _exit( 127 );
    }
    delete[] argv;
    if ( pid < 0 )
        return FALSE;
    while ( waitpid( pid, 0, 0 ) < 0 && errno == EINTR )
        ;
    return TRUE;
#endif
}

void noahNotSupported( QWidget *parent )
{
    static bool shown = FALSE;
    if ( shown )
        return;
    shown = TRUE;
    QTextCodec *gbk = QTextCodec::codecForName( "GBK" );
    if ( !parent )
        parent = qApp->activeWindow() ? qApp->activeWindow() : qApp->mainWidget();
    QMessageBox::warning( parent,
        gbk->toUnicode( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" ),    // 提示信息
        gbk->toUnicode( "\xc4\xbf\xc7\xb0\xd4\xdd\xb2\xbb\xd6\xa7\xb3\xd6\xb4\xcb\xb9\xa6\xc4\xdc\x21" ), // 目前暂不支持此功能!
        gbk->toUnicode( "\xc8\xb7\xb6\xa8" ) );                      // 确定
    shown = FALSE;
}

extern "C" void noahCNotSupported()
{
    noahNotSupported();
}

bool noahCanExecute( const QString &exec )
{
    const QStringList list = QStringList::split( QRegExp( "  *" ), exec );
    if ( !list.isEmpty() && !noahNativeProgram( list[0] ).isEmpty() )
        return TRUE;
    qDebug( "no native build of '%s'", exec.latin1() );
    noahNotSupported();
    return FALSE;
}

#endif
