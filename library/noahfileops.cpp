/* noahfileops.cpp - file operations with libc calls (host-native builds
 * only; see noahfileops.h). */
#ifdef NOAH_HOST_ROOTFS

#ifdef _WIN32
#include "noahposix.h"
#include <windows.h>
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
    if ( QStringList::split( '/', path ).count() < 2 )
        return EPERM;           /* "/tmp", "/mnt": never all of it */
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

int noahMakeDirs( const QString &path )
{
    const QStringList names = QStringList::split( '/', path );
    if ( path[0] != '/' || names.isEmpty() )
        return EPERM;
    QString p;
    for ( QStringList::ConstIterator it = names.begin(); it != names.end(); ++it ) {
        p += "/" + *it;
        const int rc = noahMakeDir( p );
        if ( rc && rc != EEXIST )
            return rc;
    }
    struct stat st;
    if ( stat( QFile::encodeName( p ), &st ) != 0 )
        return errno;
    return S_ISDIR( st.st_mode ) ? 0 : ENOTDIR;
}

int noahRemoveAll( const QString &prefix )
{
    const int slash = prefix.findRev( '/' );
    const QString dir = prefix.left( slash );
    if ( slash < 1 || prefix[0] != '/' ||
         ( slash == (int)prefix.length() - 1 && QStringList::split( '/', dir ).count() < 2 ) )
        return EPERM;
    const QCString start = prefix.mid( slash + 1 ).utf8();
    QCString p;
    int rc = resolve( dir, p );
    if ( rc )
        return rc;
    struct stat st;
    if ( lstat( p, &st ) != 0 )
        return errno == ENOENT ? 0 : errno;
    if ( !S_ISDIR( st.st_mode ) )
        return ENOTDIR;
    QStrList names;
    rc = entries( p, names );
    for ( const char *n = names.first(); n; n = names.next() ) {
        if ( qstrncmp( n, start.data(), start.length() ) != 0 ||
             ( start.isEmpty() && n[0] == '.' ) )
            continue;
        const int e = removeTree( join( p, n ) );
        if ( !rc )
            rc = e;
    }
    return rc;
}

int noahCopyTimes( const QString &from, const QString &to )
{
    QCString f, t;
    struct stat st;
    int rc = resolve( from, f );
    if ( !rc )
        rc = resolve( to, t );
    if ( rc )
        return rc;
    if ( stat( f, &st ) != 0 )
        return errno;
    copyTimes( t, st );
    return 0;
}

/* --- ISO 9660 images --- */

static uint le32( const uchar *p )
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint)p[3] << 24;
}

struct IsoImage
{
    FILE *f;
    bool joliet;
    int left;               /* entries still allowed: a damaged image may loop */
};

static bool isoRead( const IsoImage &iso, uint sector, void *to, uint size )
{
    return fseek( iso.f, 0, SEEK_END ) == 0 &&
           (Q_UINT64)ftell( iso.f ) >= (Q_UINT64)sector * 2048 + size &&
           fseek( iso.f, (long)sector * 2048, SEEK_SET ) == 0 &&
           fread( to, 1, size, iso.f ) == size;
}

/* As the kernel shows them: no version, no trailing dot; plain ISO names
 * in lower case (ASCII letters).  Null for a name that is not one of a file in @dir. */
static QCString isoName( const IsoImage &iso, const uchar *p, int len )
{
    QString s;
    if ( iso.joliet )
        for ( int i = 0; i + 1 < len; i += 2 )
            s += QChar( (ushort)( p[i] << 8 | p[i + 1] ) );
    else
    {
        /* some packages have GBK names here */
        QTextCodec *gbk = QTextCodec::codecForName( "GBK" );
        s = gbk ? gbk->toUnicode( (const char *)p, len ) : QString::fromLatin1( (const char *)p, len );
        for ( uint i = 0; i < s.length(); i++ )
            if ( s[(int)i] >= 'A' && s[(int)i] <= 'Z' )
                s[(int)i] = s[(int)i].lower();
    }
    const int version = s.findRev( ';' );
    if ( version > 0 )
        s.truncate( version );
    if ( s.length() > 1 && s[(int)s.length() - 1] == '.' )
        s.truncate( s.length() - 1 );
    if ( s.isEmpty() || s == "." || s == ".." )
        return QCString();
    for ( uint i = 0; i < s.length(); i++ )
        if ( s[(int)i].unicode() < 32 || s[(int)i] == '/' || s[(int)i] == '\\' || s[(int)i] == ':' )
            return QCString();
    return QFile::encodeName( s ).copy();
}

static int isoFile( const IsoImage &iso, uint sector, uint size, const QCString &to )
{
    FILE *out = fopen( to, "wb" );
    if ( !out )
        return errno;
    int rc = 0;
    char buf[2048];
    while ( size && !rc ) {
        const uint n = QMIN( size, (uint)sizeof( buf ) );
        if ( !isoRead( iso, sector++, buf, n ) )
            rc = EIO;
        else if ( fwrite( buf, 1, n, out ) != n )
            rc = errno ? errno : EIO;
        size -= n;
    }
    if ( fclose( out ) != 0 && !rc )
        rc = errno;
    return rc;
}

static int isoDir( IsoImage &iso, uint sector, uint size, const QCString &to, int depth )
{
    if ( depth > 16 )
        return ELOOP;
    uchar buf[2048];
    for ( ; size; size -= QMIN( size, 2048u ) ) {
        if ( !isoRead( iso, sector++, buf, sizeof( buf ) ) )
            return EIO;
        /* a record does not cross a sector; a length of 0 ends the sector */
        for ( int at = 0; at + 34 <= 2048 && buf[at]; at += buf[at] ) {
            const uchar *r = buf + at;
            const int len = r[32];
            if ( r[0] < 33 + len || at + r[0] > 2048 )
                return EIO;
            if ( len == 1 && r[33] <= 1 )       /* the directory, its parent */
                continue;
            const QCString name = isoName( iso, r + 33, len );
            if ( name.isEmpty() || --iso.left < 0 )
                return EIO;
            const QCString path = join( to, name );
            int rc;
            if ( r[25] & 2 )
                rc = mkdir( path, 0777 ) != 0 ? errno :
                     isoDir( iso, le32( r + 2 ), le32( r + 10 ), path, depth + 1 );
            else
                rc = isoFile( iso, le32( r + 2 ), le32( r + 10 ), path );
            if ( rc )
                return rc;
        }
    }
    return 0;
}

int noahUnpackIso( const QString &image, const QString &dir )
{
    QCString from, to;
    int rc = resolve( image, from );
    if ( !rc )
        rc = resolve( dir, to );
    if ( rc )
        return rc;
    IsoImage iso;
    iso.f = fopen( from, "rb" );
    if ( !iso.f )
        return errno;
    iso.joliet = FALSE;
    iso.left = 10000;
    uint root = 0, size = 0;
    uchar d[2048];
    for ( uint s = 16; s < 64 && isoRead( iso, s, d, sizeof( d ) ); s++ ) {
        if ( memcmp( d + 1, "CD001", 5 ) || d[0] == 255 )
            break;
        const bool joliet = d[0] == 2 && d[88] == '%' && d[89] == '/' &&
                            ( d[90] == '@' || d[90] == 'C' || d[90] == 'E' );
        if ( ( d[0] == 1 && !size ) || ( joliet && !iso.joliet ) ) {
            root = le32( d + 156 + 2 );
            size = le32( d + 156 + 10 );
            iso.joliet = joliet;
        }
    }
    rc = size ? isoDir( iso, root, size, to, 0 ) : EINVAL;
    fclose( iso.f );
    if ( rc ) {
        qWarning( "noahfileops: %s: %s", from.data(), strerror( rc ) );
        QStrList names;
        entries( to, names );
        for ( const char *n = names.first(); n; n = names.next() )
            removeTree( join( to, n ) );
    }
    return rc;
}

static bool running( long pid )
{
#ifdef _WIN32
    HANDLE h = OpenProcess( SYNCHRONIZE, FALSE, (DWORD)pid );
    if ( !h )
        return GetLastError() == ERROR_ACCESS_DENIED;
    const bool r = WaitForSingleObject( h, 0 ) == WAIT_TIMEOUT;
    CloseHandle( h );
    return r;
#else
    return kill( (pid_t)pid, 0 ) == 0 || errno != ESRCH;
#endif
}

QString noahUnpackBase( const QString &base )
{
    QCString host;
    if ( resolve( base, host ) == 0 ) {
        QStrList names;
        entries( host, names );
        for ( const char *n = names.first(); n; n = names.next() ) {
            char *end;
            const long pid = strtol( n, &end, 10 );
            if ( pid > 0 && *end == '-' && ( pid == (long)getpid() || !running( pid ) ) )
                removeTree( join( host, n ) );
        }
    }
    return base + QString::number( (int)getpid() ) + "-";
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

/* For C sources (noahcfile.h) */
extern "C" void noahCFind( const char *dir, const char *pattern, const char *list )
{
    QTextCodec *gbk = QTextCodec::codecForName( "GBK" );
    QCString path = dir;
    while ( path.length() > 1 && path[(int)path.length() - 1] == '/' )
        path.truncate( path.length() - 1 );
    FILE *f = fopen( NOAH_PATH_C( list ), "wb" );
    if ( !f )
        return;
    const QStringList found = noahFind( gbk->toUnicode( path ), pattern );
    for ( QStringList::ConstIterator it = found.begin(); it != found.end(); ++it )
        fprintf( f, "%s\n", gbk->fromUnicode( *it ).data() );
    fclose( f );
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

long noahStart( const QString &exec, const QStringList &args )
{
    if ( !noahCanExecute( exec ) )
        return 0;
    const QStringList list = QStringList::split( QRegExp( "  *" ), exec ) + args;
    const QCString prog = noahNativeProgram( list[0] );
    QStrList bytes;
    for ( QStringList::ConstIterator it = list.begin(); it != list.end(); ++it )
        bytes.append( (*it).local8Bit() );
    char **argv = new char *[bytes.count() + 1];
    int n = 0;
    for ( char *a = bytes.first(); a; a = bytes.next() )
        argv[n++] = a;
    argv[n] = 0;
#ifdef _WIN32
    const pid_t pid = noah_spawn( prog, argv );
#else
    const pid_t pid = fork();
    if ( pid == 0 ) {
        setsid();
        for ( int fd = 3; fd < 1024; fd++ )
            close( fd );
        execv( prog, argv );
        _exit( 127 );
    }
#endif
    delete[] argv;
    return pid > 0 ? pid : 0;
}

bool noahRunning( long pid )
{
    if ( pid <= 0 )
        return FALSE;
#ifdef _WIN32
    return running( pid );
#else
    return waitpid( (pid_t)pid, 0, WNOHANG ) == 0;      /* a child */
#endif
}

bool noahLaunch( const QString &exec, const QString &file, const QString &after )
{
    QStringList list = QStringList::split( QRegExp( "  *" ), exec );
    if ( list.isEmpty() )
        return FALSE;
    const QCString prog = noahNativeProgram( list[0] );
    if ( prog.isEmpty() )
        return FALSE;
    list.append( file );
    list += QStringList::split( ' ', after );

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

/* Lines of up to 32 columns, a Chinese character has two: a message box
 * does not break plain text, and the screen has 320 pixels. */
static QString lines( const QString &s )
{
    QString out;
    int column = 0;
    for ( int i = 0; i < (int)s.length(); i++ ) {
        const bool wide = s[i].unicode() >= 0x2e80;
        int n = wide ? 2 : 1;           /* a word stays in one piece */
        if ( !wide && ( i == 0 || s[i] == ' ' || s[i - 1] == ' ' || s[i - 1].unicode() >= 0x2e80 ) )
            for ( int k = i + 1; k < (int)s.length() && s[k] != ' ' && s[k].unicode() < 0x2e80; k++ )
                n++;
        const ushort u = s[i].unicode();        /* not these at the start of a line */
        if ( column + n > 32 && u != 0x3002 && u != 0xff0c && u != 0x3001 && u != 0xff1b && u != 0xff09 ) {
            out += '\n';
            column = 0;
        }
        if ( column == 0 && s[i] == ' ' )
            continue;
        out += s[i];
        column += wide ? 2 : 1;
    }
    return out;
}

void noahLeftOut( QWidget *parent, const QString &does, const QString &why )
{
    qDebug( "left out of this port: %s", does.utf8().data() );
    QMessageBox::warning( parent, QString::fromUtf8( "功能已移除" ),
        lines( QString::fromUtf8( "原机作用：" ) + does ) + "\n\n" +
        lines( QString::fromUtf8( "移除原因：" ) + why ),
        QString::fromUtf8( "确定" ) );
}

extern "C" void noahCNotSupported()
{
    noahNotSupported();
}

bool noahCanExecute( const QString &exec )
{
    /* Global::xxExecute's arguments follow, separated by ###### */
    const QStringList list = QStringList::split( QRegExp( "  *" ),
        exec.left( QMIN( (uint)exec.find( "######" ), exec.length() ) ) );
    if ( !list.isEmpty() && !noahNativeProgram( list[0] ).isEmpty() )
        return TRUE;
    qDebug( "no native build of '%s'", exec.latin1() );
    noahNotSupported();
    return FALSE;
}

#endif
