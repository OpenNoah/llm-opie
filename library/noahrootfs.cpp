/* noahrootfs.cpp - the device file system under $NOAH_ROOTFS (host-native
 * builds only; see noahrootfs.h). */
#ifdef NOAH_HOST_ROOTFS

#include "noahrootfs.h"
#include "qpeapplication.h"

#include <qfile.h>
#include <qtextcodec.h>
#include <qregexp.h>

#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

/* $NOAH_ROOTFS without trailing slashes; empty: no translation. */
static QCString rootfs()
{
    static QCString r;
    static bool done = FALSE;

    if ( !done ) {
        const char *e = getenv( "NOAH_ROOTFS" );
        r = e ? e : "";
        while ( r.length() > 1 && r[(int)r.length() - 1] == '/' )
            r.truncate( r.length() - 1 );
        if ( r == "/" )
            r = "";
        done = TRUE;
    }
    return r;
}

static bool startsWithDir( const QString &s, int at, const char *dir )
{
    int n = strlen( dir );
    if ( s.mid( at, n ) != dir )
        return FALSE;
    return (int)s.length() == at + n || s[at + n] == '/';
}

/* Length of the device path at @at in @s that belongs in $NOAH_ROOTFS
 * (up to the end of its first component), or 0. */
static int deviceRootAt( const QString &s, int at )
{
    static const char *const roots[] = {
        "/mnt", "/Settings", "/opt", "/tmp", "/etc", 0
    };
    /* shared with the host QWS server (QVFb screen, socket) */
    static const char *const hostTmp[] = {
        "/tmp/qtembedded-", "/tmp/.qtvfb_", "/tmp/.qt_soundserver-", 0
    };
    QCString r = rootfs();

    if ( r.isEmpty() || s[at] != '/' )
        return 0;
    if ( startsWithDir( s, at, r.data() ) )
        return 0;                       /* already a host path */
    for ( int i = 0; roots[i]; i++ ) {
        if ( !startsWithDir( s, at, roots[i] ) )
            continue;
        if ( i == 3 )
            for ( int j = 0; hostTmp[j]; j++ )
                if ( s.mid( at, strlen( hostTmp[j] ) ) == hostTmp[j] )
                    return 0;
        return strlen( roots[i] );
    }
    return 0;
}

#ifdef _WIN32
/* The device's directory links, which a Windows copy of the root does not
 * have: the place each leads to. */
static QString followLinks( const QString &p )
{
    static const char *const links[][2] = {
        { "/mnt/ProgFS", "/opt" },
        { "/mnt/Settings", "/Settings" },
        { "/opt/QtPalmtop/data", "/mnt/Data" },
        { "/opt/QtPalmtop/Settings", "/Settings" },
        { "/Settings/np1000", "/opt/QtPalmtop/pics/np1000" },
        { "/opt/QtPalmtop/pics/np1000.bak", "/opt/QtPalmtop/pics/np1000" },
    };
    QString s = p;
    int i;
    while ( ( i = s.find( "//" ) ) >= 0 )       /* qpeDir() + "/pics" */
        s.remove( i, 1 );
    for ( i = 0; i < (int)( sizeof( links ) / sizeof( links[0] ) ); i++ )
        if ( startsWithDir( s, 0, links[i][0] ) )
            s = links[i][1] + s.mid( strlen( links[i][0] ) );
    return s;
}
#endif

static QString mapPath( const QString &path )
{
    /* $HOME + "/mnt/...", the device's $HOME being "/" */
    QString p = path;
    if ( p.left( 2 ) == "//" ) {
        int i = 1;
        while ( p[i + 1] == '/' )
            i++;
        if ( deviceRootAt( p, i ) )
            p = p.mid( i );
    }
#ifdef _WIN32
    if ( deviceRootAt( p, 0 ) )
        return QString( rootfs() ) + followLinks( p );
#endif
    if ( deviceRootAt( p, 0 ) )
        return QString( rootfs() ) + p;
    return p;
}

/* Device bytes: the locale's encoding (GBK for zh_CN), as the vendor
 * code produces them (local8Bit, GBK literals and codecs). */
static QString fromDevice( const char *s )
{
    QTextCodec *c = QTextCodec::codecForLocale();
    return c ? c->toUnicode( s ) : QString::fromLatin1( s );
}

static bool validUtf8( const char *s )
{
    const unsigned char *p = (const unsigned char *)s;
    while ( *p ) {
        int n = *p < 0x80 ? 0 : (*p & 0xe0) == 0xc0 ? 1 :
                (*p & 0xf0) == 0xe0 ? 2 : (*p & 0xf8) == 0xf0 ? 3 : -1;
        if ( n < 0 )
            return FALSE;
        p++;
        while ( n-- > 0 ) {
            if ( (*p & 0xc0) != 0x80 )
                return FALSE;
            p++;
        }
    }
    return TRUE;
}

#ifndef _WIN32
/* Some of the firmware's files (the alarm sounds, a few of pe's) keep their
 * GBK names on the disk; decodeName() reads them, so they must be found
 * again.  The UTF-8 name goes first, and is used for what does not exist. */
static QCString findName( const QString &path )
{
    const QCString whole = path.utf8();
    if ( whole.length() == path.length() || ::access( whole, F_OK ) == 0 )
        return whole;
    QTextCodec *c = QTextCodec::codecForLocale();
    if ( !c )
        return whole;
    QCString found;
    int from = 0;
    while ( from < (int)path.length() ) {
        int to = path.find( '/', from + 1 );
        if ( to < 0 )
            to = path.length();
        const QString part = path.mid( from, to - from );
        QCString next = found + part.utf8();
        if ( ::access( next, F_OK ) != 0 ) {
            const QCString device = found + c->fromUnicode( part );
            if ( ::access( device, F_OK ) != 0 )
                return found + path.mid( from ).utf8();
            next = device;
        }
        found = next;
        from = to;
    }
    return found;
}
#endif

static QCString encodeName( const QString &fileName )
{
#ifdef _WIN32
    return mapPath( fileName ).utf8();
#else
    return findName( mapPath( fileName ) );
#endif
}

static QString decodeName( const QCString &local )
{
    /* names the emulated (GBK) apps created stay readable */
    QString s = validUtf8( local.data() ) ? QString::fromUtf8( local.data() )
                                          : fromDevice( local.data() );
    QCString r = rootfs();
    if ( !r.isEmpty() && startsWithDir( s, 0, r.data() ) ) {
        s = s.mid( r.length() );
        if ( s.isEmpty() )
            s = "/";
    }
    return s;
}

QCString noahHostPathC( const char *devicePath )
{
    if ( !devicePath )
        return QCString();
    if ( rootfs().isEmpty() )
        return devicePath;
    return encodeName( fromDevice( devicePath ) );
}

/* --- noahcfile.h --- */

extern "C" const char *noahCPath( const char *path, char *buf, unsigned size )
{
    const QCString p = noahHostPathC( path );
    if ( p.isNull() || p.length() >= size )
        return path;
    strcpy( buf, p.data() );
    return buf;
}

extern "C" int noahCSystem( const char *cmd )
{
    QCString c = QCString( cmd ).stripWhiteSpace();
    if ( c.left( 9 ) != "mkdir -p " )
        return 0;
    c = noahHostPathC( c.mid( 9 ).stripWhiteSpace() );
    const QCString r = rootfs();
    if ( r.isEmpty() || c.left( r.length() + 1 ) != r + "/" )
        return -1;
    for ( int i = r.length() + 1; i <= (int)c.length(); i++ )
        if ( i == (int)c.length() || c[i] == '/' )
            ::mkdir( c.left( i ), 0777 );
    return ::access( c, W_OK );
}

QCString noahHostShellC( const char *cmd )
{
    if ( !cmd )
        return QCString();
    if ( rootfs().isEmpty() )
        return cmd;
    QString s = fromDevice( cmd ), out;
    QString r = QString( rootfs() );
#ifdef _WIN32
    /* whole paths, for followLinks(); spaces in the root's own path */
    char quote = 0;
    for ( int k = 0; k < (int)s.length(); ) {
        if ( s[k] == '/' && deviceRootAt( s, k ) &&
             ( k == 0 || QString( " \t\"'=;:|&<>(" ).contains( s[k - 1] ) ) ) {
            int e = k;
            while ( e < (int)s.length() &&
                    ( quote ? s[e] != quote : !QString( " \t\"';|&<>" ).contains( s[e] ) ) )
                e++;
            QString root = r;
            if ( !quote )
                root.replace( QRegExp( " " ), "\\ " );
            out += root + followLinks( s.mid( k, e - k ) );
            k = e;
            continue;
        }
        if ( s[k] == '"' || s[k] == '\'' ) {
            if ( !quote )
                quote = s[k].latin1();
            else if ( s[k] == quote )
                quote = 0;
        }
        out += s[k++];
    }
    return out.utf8();
#endif
    for ( int i = 0; i < (int)s.length(); i++ ) {
        /* a path starts a word, a quoted string or an assignment */
        if ( s[i] == '/' && deviceRootAt( s, i ) &&
             ( i == 0 || QString( " \t\"'=;:|&<>(" ).contains( s[i - 1] ) ) )
            out += r;
        out += s[i];
    }
    return out.utf8();
}

QString noahPluginPath( const QString &file )
{
    QString dev = file, r = QString( rootfs() );
    if ( !r.isEmpty() && startsWithDir( dev, 0, rootfs().data() ) )
        dev = dev.mid( r.length() );
    QString plugins = QPEApplication::qpeDir() + "plugins/";
    const char *native = getenv( "NOAH_PLUGINS" );

    if ( native && *native && dev.left( plugins.length() ) == plugins ) {
        QString n = QString( native ) + "/" + dev.mid( plugins.length() );
        if ( access( n.local8Bit(), R_OK ) == 0 )
            return n;
    }
    return mapPath( file );
}

/* Before any application static constructor (libqpe initializes first):
 * VLE's read their configuration from /mnt/Settings. */
static struct NoahRootfsInit {
    NoahRootfsInit()
    {
        if ( !rootfs().isEmpty() ) {
            QFile::setEncodingFunction( encodeName );
            QFile::setDecodingFunction( decodeName );
        }
    }
} noahRootfsInit;

#endif
