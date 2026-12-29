// Helpers of all parts: programs, files, pictures in texts, the widgets of the questions.
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/statfs.h>
#include <sys/wait.h>
#include <unistd.h>
#include <iostream>
#include <qapplication.h>
#include <qdatetime.h>
#include <qdir.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qfontmetrics.h>
#include <qgfx_qws.h>
#include <qimage.h>
#include <qmap.h>
#include <qpainter.h>
#include <qregexp.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qpe/noahfileops.h>       // host builds
#include <qpe/noahpage.h>
#include <qpe/noahrootfs.h>         // NOAH_PATH_C
#include "NSSDriver.h"
#include "NSSPublic.h"
#include "NSSThemeHandle.h"
#include "NSSClozeTest.h"
#include "NSSCorrectionTest.h"
#include "NSSFillTest.h"
#include "NSSImgsDlg.h"
#include "NSSJudgeWidget.h"
#include "NSSLineBase.h"
#include "NSSListeningWidget.h"
#include "NSSMutiSubject.h"
#include "NSSReadingComprehension.h"
#include "NSSSentenceSorting.h"
#include "NSSSingleSubject.h"
#include "NSSSubjectiveTest.h"
#include "NSSWordSorting.h"

#define NSS_TMP_DIR "/tmp/nss"

int NSSPublic::PubIntoType = 0;

// The number of a subject on the pages and the one in the packages.
int NSSPublic::surfaceBookidToLibBookid( int id )
{
    switch ( id ) {
    case 0: return 2;
    case 1: return 3;
    case 2: return 1;
    case 3: return 4;
    case 4: return 5;
    case 5: return 7;
    case 7: return 6;
    case 6: return 9;
    }
    return id;
}

int NSSPublic::LibBookidTosurfaceBookid( int id )
{
    switch ( id ) {
    case 0: return -1;
    case 1: return 2;
    case 2: return 0;
    case 3: return 1;
    case 4: return 3;
    case 5: return 4;
    case 6: return 7;
    case 7: return 5;
    case 8: return 8;
    case 9: return 6;
    }
    return -1;
}

// RE: empty, not called.
void checkDisk()
{
}

int checkDiskSize( const QString &path, int size )
{
    return 1;
}

QPixmap NSSPublic::catchScreen( int x, int y, int w, int h )
{
    QPixmap pm;
#ifdef NOAH_HOST_PORT
    // host: what the window below shows there; the screen is not ours
    if ( QWidget *page = noahPageOf( 0 ) ) {
        const QPoint o = page->mapToGlobal( QPoint( 0, 0 ) );
        pm = QPixmap( w, h );
        pm.fill( Qt::white );
        const QPixmap all = QPixmap::grabWidget( page );
        bitBlt( &pm, o.x() - x, o.y() - y, &all );
        return pm;
    }
#endif
    if ( qt_screen ) {
        QImage img( qt_screen->base(), qt_screen->width(), qt_screen->height(), qt_screen->depth(), 0, 0,
                    QImage::LittleEndian );
        pm.convertFromImage( img.copy( x, y, w, h ), 0 );
    }
    return pm;
}

QSize NSSPublic::getDesktopSize()
{
    if ( !qApp )
        return QSize( 0, 0 );
    QWidget *desktop = QApplication::desktop();
    return QSize( desktop->width(), desktop->height() );
}

NSSExerciseBase *NSSPublic::CreateExerciseByID( int type, QWidget *parent, bool flag )
{
    NSSExerciseBase *widget = 0;
    switch ( type ) {
    case TEST_NONE:
        break;
    case TEST_SINGLE:
        widget = new NSSSingleSubject( parent );
        break;
    case TEST_MULTI:
        widget = new NSSMutiSubject( parent );
        break;
    case TEST_JUDGE:
        widget = new NSSJudgeWidget( parent, flag );
        break;
    case TEST_FILL:
        widget = new NSSFillTest( parent );
        break;
    case TEST_SUBJECTIVE:
        widget = new NSSSubjectiveTest( 0, parent );
        break;
    case TEST_ANSWER:
        widget = new NSSSubjectiveTest( 1, parent );
        break;
    case TEST_CORRECTION:
        widget = new NSSCorrectionTest( parent );
        break;
    case TEST_LINE:
        widget = new NSSLineBase( 0, parent );
        break;
    case TEST_LINE_MULTI:
        widget = new NSSLineBase( 1, parent );
        break;
    case TEST_CLOZE:
        widget = new NSSClozeTest( parent );
        break;
    case TEST_WORDSORTING:
        widget = new NSSWordSorting( parent );
        break;
    case TEST_SENTENCESORTING:
        widget = new NSSSentenceSorting( parent );
        break;
    case TEST_READING:
        widget = new NSSReadingComprehension( parent );
        break;
    case TEST_LISTENING:
        widget = new NSSListeningWidget( parent );
        break;
    }
    return widget;
}

#ifdef NOAH_HOST_ROOTFS
static long s_program = 0;

bool nssStart( const QString &program, const QStringList &args )
{
    QTextCodec *gbk = QTextCodec::codecForName( "GBK" );
    QStringList list;
    for ( QStringList::ConstIterator it = args.begin(); it != args.end(); ++it )
        list.append( gbk->toUnicode( ( *it ).latin1() ) );
    s_program = noahStart( program, list );
    return s_program != 0;
}

bool nssRunning()
{
    if ( s_program && !noahRunning( s_program ) )
        s_program = 0;
    return s_program != 0;
}

void nssKeepBad( const QString &name )
{
    const QString file = QObject::tr( name.latin1() );
    noahRename( file, file + ".bad" );
}
#endif

#ifndef NOAH_HOST_ROOTFS    // host: nssStart()
// RE: not called.
void NSSPublic::execute( const QString &app, const QString &arg, bool wait )
{
    pid_t pid = fork();
    if ( pid == -1 ) {
        NSSLOG( 583, ( "fork error:%s!\n", strerror( errno ) ) )
        return;
    }
    if ( pid == 0 ) {
        QString cmd = "killall  " + app;
        system( cmd.latin1() );
        int ret;
        if ( arg.length() != 0 )
            ret = execlp( app.latin1(), app.latin1(), arg.latin1(), NULL );
        else
            ret = execlp( app.latin1(), app.latin1(), NULL );
        if ( ret == -1 )
            NSSLOG( 596, ( "execl error :%s", strerror( errno ) ) )
        exit( 1 );
    }
    if ( wait )
        ::wait( 0 );
}

// Runs a program with up to five arguments; one that runs already is ended first.
void NSSPublic::execute( const QString &app, bool wait, const char *arg, ... )
{
    pid_t pid = fork();
    if ( pid == -1 ) {
        NSSLOG( 617, ( "fork error:%s!\n", strerror( errno ) ) )
        return;
    }
    if ( pid == 0 ) {
        char *args[6];
        memset( args, 0, sizeof( args ) );
        args[0] = new char[strlen( app.latin1() ) + 1];
        strcpy( args[0], app.latin1() );
        va_list ap;
        va_start( ap, arg );
        for ( int i = 1; arg != 0 && i < 6; i++ ) {
            args[i] = new char[strlen( arg ) + 1];
            strcpy( args[i], arg );
            arg = va_arg( ap, const char * );
        }
        va_end( ap );
        char *const argv[7] = { args[0], args[1], args[2], args[3], args[4], args[5], 0 };
        QString cmd = "killall  " + app;
        system( cmd.latin1() );
        if ( execvp( app.latin1(), argv ) == -1 )
            NSSLOG( 657, ( "execl error :%s", strerror( errno ) ) )
        for ( int i = 0; i < 6; i++ )
            if ( args[i] )
                delete[] args[i];
        exit( 1 );
    }
    if ( wait )
        ::wait( 0 );
}

#endif

// RE: not called.
int getDiskFreeSize( const char *path )
{
    int size = 0;
    QFileInfo info = QFileInfo( QString( path ) );
    QString dir;
    if ( info.isDir() )
        dir = path;
    else if ( info.isFile() ) {
        dir = info.dirPath( true );
        struct stat st;
        if ( stat( NOAH_PATH_C( path ), &st ) == 0 )
            size = st.st_blocks * st.st_blksize - st.st_size;
    } else
        return size;
    struct statfs fs;
    if ( statfs( NOAH_PATH_C( path ), &fs ) == 0 )
        size += fs.f_bfree * fs.f_bsize;
    else {
        NSSLOG( 706, ( strerror( errno ) ) )
        size = 0;
    }
    return size;
}

// The film with this number; the first bytes behind the head of a film are its name.
QString NSSPublic::getAVXfFileNameById( const QString &id )
{
    QTime time;
    time.start();
#ifdef NOAH_HOST_ROOTFS
    const char *dirs[3] = { "/mnt/UsrDisk/视频", "/mnt/UsrDisk/九科同步", "/mnt/mmc" };
    for ( int i = 0; i < 3; i++ ) {
        const QStringList files = noahFind( QObject::tr( dirs[i] ), "*.[aA][vV]?" );
        for ( QStringList::ConstIterator it = files.begin(); it != files.end(); ++it ) {
            QFile file( *it );
            char buf[256] = "";
            if ( !QFileInfo( *it ).isFile() || !file.open( IO_ReadOnly ) || !file.at( 12 ) || file.readBlock( buf, 255 ) <= 0 )
                continue;
            buf[255] = 0;
            if ( id == QString( buf ) )
                return QString( QTextCodec::codecForName( "GBK" )->fromUnicode( *it ) );
        }
    }
    return QString::null;
#else
    QStringList cmds;
    cmds.append( QString( "find %1  -type f  -iname \"*.av?\" " ).arg( QString( "/mnt/UsrDisk/视频" ) ) );
    cmds.append( QString( "find %1  -type f  -iname \"*.av?\" " ).arg( QString( "/mnt/UsrDisk/九科同步" ) ) );
    cmds.append( QString( "find %1  -type f  -iname \"*.av?\" " ).arg( QString( "/mnt/mmc" ) ) );
    QString name = QString::null;
    unsigned int i = 0;
    while ( true ) {
        if ( i >= cmds.count() )
            break;
        QString cmd = cmds[i];
        FILE *fp = popen( cmd.latin1(), "r" );
        if ( fp ) {
            QFile out;
            if ( out.open( IO_ReadOnly, fp ) ) {
                do {
                    char line[1024];
                    memset( line, 0, sizeof( line ) );
                    int len = out.readLine( line, sizeof( line ) - 1 );
                    if ( len > 0 ) {
                        if ( line[len - 1] == '\n' )
                            line[len - 1] = 0;
                        QFile file( QObject::tr( line ) );
                        if ( file.open( IO_ReadOnly ) ) {
                            if ( file.at( 12 ) ) {
                                char buf[256];
                                file.readBlock( buf, 256 );
                                buf[255] = 0;
                                if ( id.compare( QString( buf ) ) == 0 )
                                    name = line;
                            }
                            file.close();
                        } else
                            NSSLOG( 780, ( "open file :%s failed  error:%s", line, strerror( errno ) ) )
                    }
                } while ( !out.atEnd() && name.length() == 0 );
                out.close();
            } else
                NSSLOG( 791, ( "open searchhandle error:%s", strerror( errno ) ) )
            pclose( fp );
        } else
            NSSLOG( 797, ( "popen  error:%s", strerror( errno ) ) )
        if ( name.length() != 0 )
            break;
        i++;
    }
    printf( "--------search time:%dms----------\n", time.elapsed() );
    return name;
#endif
}

// The text, cut and with three points at the end if it is wider than width.
QString NSSPublic::getShortString( const QString &text, int width, QFont font )
{
    QString str = text;
    QFontMetrics fm( font );
    if ( fm.width( str ) > width ) {
        QString part = QObject::tr( "..." );
        for ( unsigned int i = 0; fm.width( part + str[i] ) < width; i++ )
            part += str[i];
        part.remove( 0, 3 );
        if ( part.length() == 0 )
            part = str.left( 1 );
        part += QObject::tr( "..." );
        str = part;
    }
    return str;
}

// The picture beside a package.
QString NSSPublic::getSubjectPixmapFileName( const QString &file )
{
    QString ext[3] = { ".jpg", ".bmp", ".png" };
    QString name;
    for ( int i = file.length(); i >= 0; i-- ) {
        if ( file[i] == '.' ) {
            name = file.left( i );
            for ( int j = 0; j < 3; j++ ) {
                if ( QFile::exists( QObject::tr( ( name + ext[j] ).latin1() ) ) )
                    name = name + ext[j];
                else if ( QFile::exists( QObject::tr( ( name + ext[j].upper() ).latin1() ) ) )
                    name = name + ext[j].upper();
            }
            break;
        }
        if ( file[i] == '/' )
            break;
    }
    return name;
}

// The directory with all above it.
bool CREATEDIR( const QString &dir )
{
#ifdef NOAH_HOST_ROOTFS
    return noahMakeDirs( QObject::tr( dir.latin1() ) ) == 0;
#else
    if ( QFileInfo( QObject::tr( dir.latin1() ) ).exists()
         && ( QFileInfo( QObject::tr( dir.latin1() ) ).isDir() || QFileInfo( QObject::tr( dir.latin1() ) ).isSymLink() ) )
        return true;
    QStringList list = QStringList::split( QString( "/" ), dir );
    QString path = "/";
    for ( unsigned int i = 0; i < list.count(); i++ ) {
        path += list[i];
        QFileInfo info( QObject::tr( path.latin1() ) );
        if ( info.exists() ) {
            if ( info.isFile() ) {
                remove( path.latin1() );
                if ( mkdir( path.latin1(), 0666 ) != 0 ) {
                    NSSLOG( 938, ( "create directory : %s  failed! error:%s!", path.latin1(), strerror( errno ) ) )
                    return false;
                }
            }
        } else {
            if ( mkdir( path.latin1(), 0666 ) != 0 ) {
                NSSLOG( 948, ( "create directory : %s  failed! error:%s!", path.latin1(), strerror( errno ) ) )
                return false;
            }
        }
        path += QString( "/" );
    }
    return true;
#endif
}

// Deletes a file, or a directory with all in it.
void DELETEDIR( QString dir )
{
    QFileInfo info( QObject::tr( dir.latin1() ) );
#ifdef NOAH_HOST_ROOTFS
    if ( !info.exists() )
        return;
    while ( dir.right( 1 ) == "/" )
        dir.truncate( dir.length() - 1 );
    noahRemove( QObject::tr( dir.latin1() ) );
#else
    if ( info.exists() ) {
        if ( info.isDir() ) {
            QDir d( dir );
            QStringList list = d.entryList();
            for ( unsigned int i = 0; i < list.count(); i++ ) {
                if ( QTextCodec::codecForName( "GBK" )->fromUnicode( list[i] ) == "."
                     || QTextCodec::codecForName( "GBK" )->fromUnicode( list[i] ) == ".." )
                    continue;
                if ( dir[dir.length() - 1] != '/' ) {
                    QString path = dir;
                    path += QString( "/" );
                    path += QString( QTextCodec::codecForName( "GBK" )->fromUnicode( list[i] ) );
                    DELETEDIR( path );
                } else {
                    QString path = dir;
                    path += QString( QTextCodec::codecForName( "GBK" )->fromUnicode( list[i] ) );
                    DELETEDIR( path );
                }
            }
            if ( remove( dir.latin1() ) != 0 )
                NSSLOG( 994, ( "delete directory : %s  failed! error:%s!", dir.latin1(), strerror( errno ) ) )
        } else if ( info.isFile() ) {
            if ( remove( dir.latin1() ) != 0 )
                NSSLOG( 1003, ( "delete  : %s  failed! error:%s!", dir.latin1(), strerror( errno ) ) )
        } else
            NSSLOG( 1010, ( "do not know file type  : %s", dir.latin1() ) )
    }
#endif
}

// RE: not called.
void NSSPublic::runApplication( const char *app, int n, const char *arg, ... )
{
    va_list ap;
    va_start( ap, arg );
    QString cmd = app;
    for ( int i = 0; arg != 0 && i < n && i < 4; i++ ) {
        cmd += "######" + QTextCodec::codecForName( "gbk" )->toUnicode( arg );
        arg = va_arg( ap, const char * );
    }
    va_end( ap );
    Global::xxExecute( cmd );
}

// Starts the program of a .desktop file, the arguments behind "######".
void NSSPublic::runDesktop( const char *desktop, int n, const char *arg, ... )
{
    va_list ap;
#ifdef NOAH_HOST_ROOTFS
    // Vendor bug: this firmware's laboratories have other .desktop files, so
    // nothing was started.
    QString program;
    if ( strstr( desktop, "00VLP" ) )
        program = "VLP";
    else if ( strstr( desktop, "01VLC" ) )
        program = "VLC";
    else
        program = AppLnk( QPEApplication::qpeDir() + desktop ).exec();
    QStringList args;
    va_start( ap, arg );
    for ( int i = 0; arg != 0 && i < n && i < 4; i++ ) {
        args.append( arg );
        arg = va_arg( ap, const char * );
    }
    va_end( ap );
    nssStart( program, args );
#else
    AppLnk app( QPEApplication::qpeDir() + desktop );
    if ( app.isValid() ) {
        Global::terminate( &app );
        va_start( ap, arg );
        QString cmd = app.exec();
        for ( int i = 0; arg != 0 && i < n && i < 4; i++ ) {
            cmd += "######" + QTextCodec::codecForName( "gbk" )->toUnicode( arg );
            arg = va_arg( ap, const char * );
        }
        va_end( ap );
        Global::xxExecute( cmd );
    }
#endif
}

#ifdef NOAH_HOST_ROOTFS
bool NSSPublic::program_exists( const QString & )
{
    return nssRunning();
}

bool NSSPublic::program_exists_1( const QString & )
{
    return nssRunning();
}
#else
// Whether the program of a .desktop file runs.
bool NSSPublic::program_exists( const QString &desktop )
{
    AppLnk app( QPEApplication::qpeDir() + desktop );
    bool ret = false;
    if ( app.isValid() ) {
        QString cmd = QString( "ps | grep -c '%1' " ).arg( app.exec() );
        FILE *fp = popen( cmd.latin1(), "r" );
        if ( fp ) {
            char buf[8];
            int len = fread( buf, 1, 7, fp );
            if ( len > 0 ) {
                buf[len] = 0;
                if ( QString( buf ).toInt() > 1 )
                    ret = true;
            }
            pclose( fp );
        }
    }
    return ret;
}

bool NSSPublic::program_exists_1( const QString &name )
{
    QString cmd = QString( "ps | grep -c '%1' " ).arg( name );
    FILE *fp = popen( cmd.latin1(), "r" );
    if ( !fp )
        return false;
    char buf[8];
    int len = fread( buf, 1, 7, fp );
    bool ret = false;
    if ( len > 0 ) {
        buf[len] = 0;
        int count = QString( buf ).toInt();
        if ( count > 1 )
            ret = true;
    }
    pclose( fp );
    return ret;
}
#endif

// The addresses between two 0x11 become pictures.
QString NSSPublic::dealwithImg( NSSDriver *driver, QString text, const QString &dir )
{
    int start = text.find( QChar( 0x11 ) );
    int end = text.find( QChar( 0x11 ), start + 1 );
    QString str;
    int pos = 0;
    while ( start != -1 && end != -1 && start < end ) {
        str += text.mid( pos, start - pos );
        bool ok = false;
        int addr = text.mid( start + 1, end - start - 1 ).toInt( &ok );
        driver->setAddrReadOther( addr, dir );
        QString img = "<img src=\"%1\"/>";
        img = img.arg( QString( driver->m_strOtherFile ) );
        str += img;
        pos = end + 1;
        start = text.find( QChar( 0x11 ), pos );
        end = text.find( QChar( 0x11 ), start + 1 );
    }
    str += text.mid( pos );
    return str;
}

// Raised (type 1) and lowered text as a picture; the pictures made are remembered.
QString NSSPublic::string2img( QString text, QString dir, int type )
{
    CREATEDIR( dir );
    static QMap<QString, QString> supMap;
    static QMap<QString, QString> subMap;
    QString name;
    QMap<QString, QString> *map = type == 0 ? &subMap : &supMap;
    if ( map->contains( text ) && QFile::exists( QObject::tr( ( *map )[text].latin1() ) ) )
        name = ( *map )[text];
    else
        map->remove( text );
    if ( dir[dir.length() - 1] != '/' )
        dir += QString( "/" );
    QString s = text;
    int start = s.find( "<br" );
    int end = s.find( "/>" );
    QString br = "";
    QString str = "";
    while ( start != -1 && end != -1 && start < end ) {
        str += s.mid( 0, start );
        br += QString( "<br/>" );
        s = s.mid( end + 2 );
        start = s.find( "<br" );
        end = s.find( "/>" );
    }
    str += s;
    s = str;
    if ( s.stripWhiteSpace() == QString::null || s.stripWhiteSpace() == "" )
        return QString::null;
    if ( QFile::exists( QObject::tr( name.latin1() ) ) ) {
        QString img( "<img src = \"" );
        img = img + name + "\" />";
        img += br;
        return img;
    }
    name = dir + QString( type == 0 ? "Sub" : "Sup" ) + QString::number( rand() ) + ".png";
    s = QTextCodec::codecForName( "GBK" )->toUnicode( s.latin1() );
    int w = QApplication::fontMetrics().width( s );
    QPixmap pm( w, 24 );
    pm.fill();
    QPainter p( &pm );
    QFont f = p.font();
    f.setPointSize( 12 );
    p.setFont( f );
    if ( !qApp->activeWindow() )
        p.setPen( QColor( 0, 0, 0 ) );
    else
        p.setPen( qApp->activeWindow()->colorGroup().foreground() );
    if ( type == 0 )
        p.drawText( 0, 0, pm.width(), pm.height(), Qt::AlignBottom | Qt::AlignHCenter, s );
    else
        p.drawText( 0, 0, pm.width(), pm.height(), Qt::AlignTop | Qt::AlignHCenter, s );
    QString path;
    if ( name == "" ) {
        while ( true ) {
            path = dir + "file" + QString::number( (uint)( rand() * 1000000000 ) ) + ".png";
            if ( !( QFile::exists( QObject::tr( path.latin1() ) ) && QFileInfo( QObject::tr( path.latin1() ) ).isFile() ) )
                break;
        }
    } else
        path = name;
    pm.save( path, "PNG" );
    map->insert( text, path );
    QString img( "<img src = \"" );
    img = img + path + "\" />";
    img += br;
    return img;
}

// RE: not called.
QString NSSPublic::dealHtmlSubSup( QString text, const QString &dir )
{
    QString str = "";
    QString path = dir;
    if ( path[path.length() - 1] != '/' )
        path += QString( "/" );
    int start = text.find( "<sub>" );
    int end = text.find( "</sub>" );
    QString sub = "";
    while ( start != -1 && end != -1 && start + 5 < end ) {
        str += text.left( start );
        sub = text.mid( start + 5, end - start - 5 );
        str += string2img( sub, QString( NSS_TMP_DIR ) + "/subsup", 0 );
        text = text.mid( end + 6 );
        start = text.find( "<sub>" );
        end = text.find( "</sub>" );
    }
    str += text;
    text = str;
    str = "";
    start = text.find( "<sup>" );
    end = text.find( "</sup>" );
    while ( start != -1 && end != -1 && start + 5 < end ) {
        str += text.left( start );
        str += string2img( text.mid( start + 5, end - start - 5 ), QString( NSS_TMP_DIR ) + "/subsup", 1 );
        text = text.mid( end + 6 );
        start = text.find( "<sup>" );
        end = text.find( "</sup>" );
    }
    str += text;
    str.latin1();
    return str.replace( QRegExp( QChar( '\r' ) ), QString( "<br>" ) );
}

// A name in dir that no file has yet.
QString getTempFileName( const QString &dir )
{
    QString name = "";
    if ( dir[dir.length() - 1] == '/' )
        name = dir + "nssXXXXXX";
    else
        name = dir + "/" + "nssXXXXXX";
#ifdef NOAH_HOST_ROOTFS
    static int number = 0;
    do
        name = name.left( name.length() - 6 ) + QString().sprintf( "%06x", ++number & 0xffffff );
    while ( QFile::exists( QObject::tr( name.latin1() ) ) );
    return name;
#else
    char *buf = new char[strlen( name.latin1() ) + 1];
    strcpy( buf, name.latin1() );
    int fd = mkstemp( buf );
    if ( fd == -1 ) {
        NSSLOG( 1169, ( "create tempfile error:%s", strerror( errno ) ) )
        if ( buf )
            delete[] buf;
        return QString::null;
    }
    unlink( buf );
    close( fd );
    name = buf;
    if ( buf )
        delete[] buf;
    return name;
#endif
}

// Large pictures of a text become small ones that open a window when touched.
QString NSSPublic::setImageContent( QString text, QWidget *parent )
{
    QString str = text;
    QString begin = "<img";
    QString end = "/>";
    QStringList list;
    int from = str.find( begin );
    int to = str.find( end );
    while ( from != -1 && to != -1 ) {
        list.append( str.mid( from + begin.length(), to - from - begin.length() ) );
        str = str.right( str.length() - to - end.length() );
        from = str.find( begin );
        to = str.find( end );
    }
    for ( QStringList::Iterator it = list.begin(); it != list.end(); ++it ) {
        if ( *it == "" )
            break;
        QString file = *it;
        file = file.replace( QRegExp( QString( "src=" ) ), "" );
        file = file.replace( QRegExp( QString( "\"" ) ), "" );
        file = file.stripWhiteSpace();
        QPixmap pm( file );
        if ( pm.width() > 200 ) {
            NSSImgLabel *label = new NSSImgLabel( parent );
            label->setFixedSize( 50, 30 );
            label->setPixmap( pm );
            label->setScaledContents( true );
            label->setLabelName( file );
            QString tag = QString( "<widget address=\"%1\" /><sub>(点击放大)</sub>" ).arg( WIDGETADDRESS( label ) );
            text = text.replace( QRegExp( "<img" + *it + "/>" ), tag );
        }
    }
    return text;
}

// RE: not called.
void NSSPublic::delQuestion( NSSQuestion &question )
{
    if ( !question.data )
        return;
    switch ( question.type ) {
    case TEST_SINGLE:
    case TEST_MULTI:
        delete (STChoose *)question.data;
        break;
    case TEST_JUDGE:
        delete (STJudge *)question.data;
        break;
    case TEST_FILL:
        delete (STFillTest *)question.data;
        break;
    case TEST_SUBJECTIVE:
    case TEST_ANSWER:
        delete (STSubjectiveTest *)question.data;
        break;
    case TEST_CORRECTION:
        delete (STCorrectionTest *)question.data;
        break;
    case TEST_LINE:
    case TEST_LINE_MULTI:
        delete (STLineTest *)question.data;
        break;
    case TEST_CLOZE:
        delete (STClozeTest *)question.data;
        break;
    case TEST_WORDSORTING:
    case TEST_SENTENCESORTING:
        delete (STWordSorting *)question.data;
        break;
    default:
        NSSLOG( 1118, ( "listing question delete error: unknow type!" ) )
        break;
    }
    question.data = 0;
}
