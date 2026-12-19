/*
 * NMFileItem -- see nmfileitem.h.
 *
 * Constructor, getFileSize, getFileType, isLib, getFileDate and sizeString follow the vendor
 * code (disassembly checked: callee sequence and constants). Remaining methods are marked
 * with RE: where they are approximate.
 */
#include "nmfileitem.h"
#include "gbkstring.h"
#include "nmfiletypeiconset.h"

#include <qpe/global.h>
#include <qtextcodec.h>
#include <qdatetime.h>
#include <qdir.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qfileinfo.h>
#include <qcstring.h>
#include <qapplication.h>
#include <qregexp.h>
#include <qmessagebox.h>
#include <qfile.h>
#include <qtextstream.h>
#include <qdatetime.h>
#include <qpe/config.h>
#include <qpe/applnk.h>
#include <qpe/qpeapplication.h>
#include <qpe/qcopenvelope_qws.h>
#include "nmfilebrowser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// No out-of-line ~NMFileItem: the vendor destructor is implicit (2026-12-18;
// D1/D0 0x42666c/0x426600, emitted on demand, and no D2).

NMFileItem::NMFileItem( QListView * parent, const QFileInfo & fi )
    : QListViewItem( parent ), fileInfo( fi )
{
    // Vendor 0x415c40. The storage rows share two uninitialised doubles; the SD
    // query passes them in the opposite order (and is made three times, the
    // first two results unused -- vendor quirk). Ordinary rows read the
    // ARGUMENT fi, not the member copy.
    qDebug( "#filepath#%s#\n", fileInfo.filePath().ascii() );

    QString iconName;
    QString path = fileInfo.filePath();
    double b, a;

    if ( path.compare( QString( "/mnt/UsrDisk" ) ) == 0 ) {
        // Internal user disk.
        iconName = "LOCAL";
        setText( 0, QObject::tr( "local" ) );
        if ( Global::Np1000_getUsrDiskSize( a, b ) != 0 ) {
            setText( 1, sizeString( a ) + " " );
            setText( 2, sizeString( b ) + " " );
        } else {
            setText( 1, QObject::tr( "Unknow" ) );
            setText( 2, QObject::tr( "Unknow" ) );
        }
    } else if ( path.compare( QString( "/mnt/mmc" ) ) == 0 ) {
        iconName = "SD_CARD";
        setText( 0, QObject::tr( "storage" ) );
        Global::Np1000_getSdSize( b, a );
        Global::Np1000_getSdSize( b, a );
        if ( Global::Np1000_getSdSize( b, a ) != 0 ) {
            setText( 1, sizeString( b ) + " " );
            setText( 2, sizeString( a ) + " " );
        } else {
            setText( 1, QObject::tr( "Unknow" ) );
            setText( 2, QObject::tr( "Unknow" ) );
        }
    } else {
        // Ordinary entry: name decoded from the file system encoding (GBK).
        QTextCodec * codec = QTextCodec::codecForName( "gbk", 0 );
        setText( 0, codec->toUnicode( fi.fileName().local8Bit().data() ) );

        if ( fi.isDir() ) {
            setText( 1, QString( "<DIR> " ) );
        } else {
            // uint -> double (the compiler's cvt.d.w + 2^32 fix-up)
            setText( 1, sizeString( fi.size() ) + " " );
        }

        if ( fi.isDir() != 0 ) {
            if ( fi.filePath().right( 2 ).compare( QString( ".." ) ) == 0 )
                iconName = "UPDIRECT";
            else
                iconName = "FOLDER";
        } else {
            QString ext = fi.fileName();
            ext.remove( 0, ext.findRev( QChar( '.' ) ) + 1 );
            iconName = ext;
        }
    }

    setPixmap( 0, NMFileTypeIconSet::Instance()->icon( iconName ) );
}

QString NMFileItem::key( int column, bool ascending ) const
{
    // vendor 0x4117dc: a scratch QString (tmp, the sprintf target) and the two
    // one-character direction prefixes (QChar row 0; cell 0x00 or 0xff).
    // The "special"/".." directory keys group as s1 + ( ... ) -- vendor form.
    QString tmp, s1, s2;
    s1 = QChar( (uchar)( ascending ? 0x00 : 0xff ) );
    s2 = QChar( (uchar)( ascending ? 0xff : 0x00 ) );

    if ( fileInfo.isDir() ) {
        if ( column == 0 ) {
            // ".." (up) and the user disk sort ahead of the other directories.
            if ( fileInfo.filePath().right( 2 ).compare( QString( ".." ) ) == 0
                 || fileInfo.filePath().compare( QString( "/mnt/UsrDisk" ) ) == 0 )
                return s1 + ( s1 + s1 + text( 0 ).lower() );
            else
                return s1 + s1 + s2 + text( 0 ).lower();
        } else if ( column == 1 ) {
            if ( fileInfo.filePath().right( 2 ).compare( QString( ".." ) ) == 0 )
                return s1 + ( s1 + s1 + tmp.sprintf( "%08d", fileInfo.size() ) );
            else
                return s1 + s1 + s2 + tmp.sprintf( "%08d", fileInfo.size() );
        } else {
            return s1 + s2 + text( column ).lower();
        }
    } else {
        if ( column == 1 )
            return s1 + s2 + s2 + tmp.sprintf( "%08d", fileInfo.size() );
        else
            return s1 + s2 + s2 + text( column ).lower();
    }
}

QString NMFileItem::getFileType()
{
    QString t = fileInfo.fileName();
    t.remove( 0, t.findRev( QChar( '.' ) ) + 1 );
    return t;
}

unsigned int NMFileItem::getFileSize()
{
    return fileInfo.size();
}

QString NMFileItem::getFileDate()
{
    QDate d = fileInfo.lastModified().date();
    QString s;
    return s.sprintf( "%4d-%02d-%02d", d.year(), d.month(), d.day() );
}

bool NMFileItem::isLib()
{
    QString base = fileInfo.baseName();
    bool r = false;
    // vendor: inline qstrncmp( "lib", latin1, 3 ) (NULL -> 0 - literal)
    if ( qstrncmp( "lib", base.latin1(), 3 ) == 0 ) {
        r = fileInfo.extension( TRUE ).contains( "so", TRUE )
            || fileInfo.extension( TRUE ).contains( "a", TRUE );
    }
    return r;
}

QString NMFileItem::sizeString( double size )
{
    QString s;
    /* vendor: a flat "> limit" chain (c.lt.d each, so NaN ends in the B arm)
       and each arm assigns QString().sprintf(...) + "X" (a temporary;
       inline operator+: a copy, fromLatin1, +=, then operator=). Strings in vendor order G, M, K, B. */
    if ( size > 1073741824.0 )                       // > 1 GiB
        s = QString().sprintf( "%.1f", size * 9.313225746154785e-10 ) + "G";
    else if ( size > 1048576.0 )                     // > 1 MiB
        s = QString().sprintf( "%.1f", size * 9.5367431640625e-07 ) + "M";
    else if ( size > 1024.0 )
        s = QString().sprintf( "%.1f", size * 9.765625e-04 ) + "K";
    else
        s = QString::number( size ) + "B";
    return s;
}

int NMFileItem::privateLaunch()
{
    // Package handling for the file types the vendor knows: _tnm_p (unpack and run
    // install.sh), ipk (ipkg-cl install), unipk (ipkg-cl remove for each listed package).
    // Anything else returns -1.
    // Vendor shape (2026-12-19, from the Ghidra decompile and the
    // disassembly): getFileType().lower() is called again for each test;
    // one script QString is reused by assignment; every GBK string is
    // built at its use (gbkString); QMessageBox::warning uses its default
    // QString::null arguments. pclose(fp) runs even when popen failed
    // (pclose(NULL) at 0x420f9c / 0x4220c8, which crashes in glibc; vendor
    // quirk, reproduced).
    int flag;
    printf( "######%s######\n", "int NMFileItem::privateLaunch()" );
    system( "rm /tmp/ipkg_can_not_uninstall -f" );

    if ( getFileType().lower().compare( QString( "_tnm_p" ) ) == 0 ) {
        // the directory literal is re-constructed at each use
        QString cmd = QString( "rm -rf %1 \n" ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 );
        cmd += QString( "mkdir -p %1 \n" ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 );
        cmd += QString( "tar -zxvf %1 -C %2 \n" ).arg( fileInfo.filePath(), 0 ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 );
        cmd += QString( "chmod 777 %1%2 \n" ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 ).arg( QString( "install.sh" ), 0 );
        cmd += QString( "%1%2 \n" ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 ).arg( QString( "install.sh" ), 0 );
        cmd += QString( "rm -rf %1 \n" ).arg( QString( "/mnt/UsrDisk/_tnm_p_tmp./" ), 0 );
        system( cmd.local8Bit().data() );
        return 0;
    }

    if ( getFileType().lower().compare( QString( "ipk" ) ) == 0 ) {
        // RE: owner window recovered as the list view's parent (see notes).
        NMFileBrowser * owner = (NMFileBrowser *) listView()->parent();
        owner->showTip( gbkString( "\xb0\xb2\xd7\xb0\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) ); // 安装中...\n请稍候..

        QString pkg = "";
        QString cmd = "mount -o remount rw /\n";
        cmd += QString( "mount -o remount rw /mnt/Data\n" );
        cmd += QString( "mount -o remount rw /mnt/ProgFS\n" );
        system( cmd.local8Bit().data() );

        cmd = QString( "ipkg-cl install %1  -force-overwrite 2>&1\n" ).arg( fileInfo.filePath(), 0 );
        // `line` lives outside the loop (line = buf); line/unused go out of
        // scope after the uninstall-file block (vendor dtor placement).
        flag = -1;
        {
        QString line;
        QString unused;   // dead vendor local (never read or written; ctor/dtor only)
        FILE * fp = popen( cmd.local8Bit().data(), "r" );
        if ( fp != 0 ) {
            char buf[132];
            bool first = TRUE;
            while ( fgets( buf, 0x82, fp ) != 0 ) {
                line = buf;
                line = line.left( line.length() - 1 );
                if ( first ) {
                    // The package name is the second space-separated word of the first line.
                    int i1 = line.find( QChar( ' ' ), 0, TRUE );
                    int i2 = line.find( QChar( ' ' ), i1 + 1, TRUE );
                    pkg = line.mid( i1 + 1, ( i2 - i1 ) - 1 );
                }
                if ( line.contains( "Successfully", TRUE ) != 0 )
                    flag = 0;
                QCopEnvelope env( QCString( "QPE/System" ), QCString( "setScreenSaverInterval(int)" ) );
                env << -1;
                qApp->processEvents();
                first = FALSE;
            }
        }
        pclose( fp );

        if ( flag == 0 ) {
            if ( QFile::exists( QString( "/tmp/ipkg_can_not_uninstall" ) ) == 0 ) {
                system( "rm /tmp/ipkg_can_not_uninstall -f" );
                cmd = QString( "mkdir -p %1\n" ).arg( gbkString( "/mnt/UsrDisk/\xb9\xa4\xbe\xdf" ), 0 );  // /mnt/UsrDisk/工具
                cmd += QString( "echo \"%1\" > %2/%3.unipk\n" ).arg( pkg, 0 )
                           .arg( gbkString( "/mnt/UsrDisk/\xb9\xa4\xbe\xdf" ), 0 )
                           .arg( gbkString( "\xd0\xb6\xd4\xd8" ) + pkg, 0 );                   // 卸载
                QString here = fileInfo.filePath();
                here = here.left( here.findRev( QChar( '/' ), -1, TRUE ) );
                cmd += QString( "echo \"%1\" > %2/%3.unipk\n" ).arg( pkg, 0 ).arg( here, 0 )
                           .arg( gbkString( "\xd0\xb6\xd4\xd8" ) + pkg, 0 );
                system( cmd.local8Bit().data() );
            }
        }
        }

        cmd = QString( "sync\n" );
        cmd += QString( "mount -o remount r /mnt/ProgFS\n" );
        cmd += QString( "mount -o remount r /mnt/Data\n" );
        cmd += QString( "mount -o remount r /\n" );
        system( cmd.local8Bit().data() );
        owner->hideTip();

        if ( flag == 0 ) {
            if ( QMessageBox::warning( 0,
                     gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                    // 信息提示
                     gbkString( "\xb0\xb2\xd7\xb0\xb3\xc9\xb9\xa6,\n\xcf\xb5\xcd\xb3\xd0\xe8\xd2\xaa\xd6\xd8\xc6\xf4\xd2\xd4\xca\xb9\xb0\xb2\xd7\xb0\xc9\xfa\xd0\xa7,\n\xca\xc7\xb7\xf1\xcf\xd6\xd4\xda\xd6\xd8\xc6\xf4?\n" ), // 安装成功,\n系统需要重启以使安装生效,\n是否现在重启?\n
                     gbkString( "\xca\xc7" ),                                             // 是
                     gbkString( "\xb7\xf1" ) ) == 0 )                                     // 否
                system( "sync;sleep 2;reboot" );
        } else {
            QMessageBox::warning( listView(),
                gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                    // 信息提示
                gbkString( "\xb0\xb2\xd7\xb0\xca\xa7\xb0\xdc!" ),                   // 安装失败!
                gbkString( "\xc8\xb7\xb6\xa8" ) );                                  // 确定
        }
        return flag;
    }

    if ( getFileType().lower().compare( QString( "unipk" ) ) != 0 )
        return -1;

    // unipk: remove every package listed in the file, one ipkg-cl remove per line.
    flag = -1;
    NMFileBrowser * owner = (NMFileBrowser *) listView()->parent();
    owner->showTip( gbkString( "\xd0\xb6\xd4\xd8\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) ); // 卸载中...\n请稍候..

    QFile file( fileInfo.filePath() );
    if ( file.open( IO_ReadOnly ) ) {
        {
            QString cmd = "mount -o remount rw /\n";
            cmd += QString( "mount -o remount rw /mnt/Data\n" );
            cmd += QString( "mount -o remount rw /mnt/ProgFS\n" );
            system( cmd.local8Bit().data() );

            QTextStream ts( &file );
            int counter = 1;
            QString line;
            // The exit test is QTextStream::atEnd() (inline: dev ? dev->atEnd()
            // : FALSE, the virtual QIODevice::atEnd). `s` is constructed per
            // line; the remove command reuses the script string.
            while ( !ts.atEnd() ) {
                line = ts.readLine();
                printf( "%3d: %s\n", counter, line.latin1() );

                QString s;
                QString unused;   // dead vendor local (per line, ctor/dtor only)
                cmd = QString( "ipkg-cl remove %1 2>&1\n" ).arg( line, 0 );
                FILE * fp = popen( cmd.local8Bit().data(), "r" );
                if ( fp == 0 ) {
                    flag = -1;
                } else {
                    char buf[132];
                    while ( fgets( buf, 0x82, fp ) != 0 ) {
                        s = buf;
                        s = s.left( s.length() - 1 );
                        if ( s.contains( "Successfully", TRUE ) != 0 )
                            flag = 0;
                        QCopEnvelope env( QCString( "QPE/System" ), QCString( "setScreenSaverInterval(int)" ) );
                        env << -1;
                        qApp->processEvents();
                    }
                }
                pclose( fp );
                if ( flag == 0 ) {
                    cmd = QString( "rm -f %1/%2.unipk\n" )
                              .arg( gbkString( "/mnt/UsrDisk/\xb9\xa4\xbe\xdf" ), 0 )   // /mnt/UsrDisk/工具
                              .arg( gbkString( "\xd0\xb6\xd4\xd8" ) + line, 0 );       // 卸载
                    cmd += QString( "rm -f %1\n" ).arg( fileInfo.filePath(), 0 );
                    system( cmd.local8Bit().data() );
                }
                counter++;
            }

            cmd = QString( "sync\n" );
            cmd += QString( "mount -o remount r /mnt/ProgFS\n" );
            cmd += QString( "mount -o remount r /mnt/Data\n" );
            cmd += QString( "mount -o remount r /\n" );
            system( cmd.local8Bit().data() );
            file.close();
        }
        owner->hideTip();
    } else {
        owner->hideTip();
    }

    if ( flag == 0 ) {
        if ( QMessageBox::warning( 0,
                 gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                    // 信息提示
                 gbkString( "\xd0\xb6\xd4\xd8\xb3\xc9\xb9\xa6,\n\xcf\xb5\xcd\xb3\xd0\xe8\xd2\xaa\xd6\xd8\xc6\xf4\xd2\xd4\xca\xb9\xd0\xb6\xd4\xd8\xc9\xfa\xd0\xa7,\n\xca\xc7\xb7\xf1\xcf\xd6\xd4\xda\xd6\xd8\xc6\xf4?\n" ), // 卸载成功,\n系统需要重启以使卸载生效,\n是否现在重启?\n
                 gbkString( "\xca\xc7" ),
                 gbkString( "\xb7\xf1" ) ) == 0 )
            system( "sync;sleep 2;reboot" );
    } else {
        QMessageBox::warning( listView(),
            gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                            // 信息提示
            gbkString( "\xd0\xb6\xd4\xd8\xca\xa7\xb0\xdc!" ),                           // 卸载失败!
            gbkString( "\xc8\xb7\xb6\xa8" ) );                                          // 确定
    }
    return flag;
}

int NMFileItem::launch()
{
    // Application association: $OPIEDIR/apps/resourcemanager.app, group MineType, keyed by
    // the lower-cased extension.
    // vendor 0x422e14 (2026-12-18): Config::File (a2 = 0) -- the path is
    // used literally (ours used Config::User, i.e. ~/Settings/<path>.conf,
    // so the association never loaded). The one-argument readEntryDirect (the
    // const overload, default QString::null); the launch is gated on
    // lnk.isValid() (mLinkFile at +64) -- NOT on the exec string, as ours
    // was (we returned -1 for a non-null empty exec and launched an invalid
    // link).
    QString opieDir( getenv( "OPIEDIR" ) );    // vendor: a named local (freed at the end)
    Config cfg( opieDir + "/apps/resourcemanager.app", Config::File );
    cfg.setGroup( QString( "MineType" ) );

    QString app = cfg.readEntryDirect( getFileType().lower() );

    if ( app.isNull() || app.isEmpty() )
        return privateLaunch();

    AppLnk lnk( QPEApplication::qpeDir() + app );
    if ( lnk.isValid() ) {
        Global::terminate( &lnk );
        QString cmd = QString( "%1######%2" ).arg( lnk.exec() ).arg( fileInfo.filePath() );
        Global::xxExecute( QTextCodec::codecForName( "gbk" )->toUnicode( cmd.local8Bit().data() ), QString::null );
        return 0;
    }
    return -1;
}

bool NMFileItem::rename( const QString & name )
{
    // Vendor 0x41d7b4. Return values, verified in the disassembly (CORRECTED
    // 2026-12-19 -- the older notes claimed non-zero "scratch register" returns,
    // but each of these paths loads 0 in a branch delay slot):
    //   empty name, forbidden characters, leading dot, rename(2) failure -> FALSE
    //   (so endRenaming() shows "Rename failed!"); 否/escape at the replace
    //   prompt -> TRUE (silent no-op); success -> /bin/sync, TRUE.
    QString oldPath;
    QString newPath;
    if ( name.isEmpty() )            // vendor reads name.d->len == 0 (0x41d830)
        return FALSE;

    // Characters that are not allowed in a file name: / " ' * ?
    if ( name.contains( QRegExp( "[/\"'\\*\\?]", TRUE, FALSE ) ) )
        return FALSE;

    if ( name.startsWith( QString( "." ) ) )
        return FALSE;

    oldPath = fileInfo.filePath();
    newPath = fileInfo.dirPath( FALSE ) + "/" + name;

    if ( QFile::exists( newPath ) ) {
        // "File name in use, replace?" -- parent = 0 (NMFileItem is not a QWidget).
        if ( QMessageBox::warning( 0,
                                   gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),   // 信息提示
                                   gbkString( "\xce\xc4\xbc\xfe\xd6\xd8\xc3\xfb,\xc8\xb7\xb6\xa8\xcc\xe6\xbb\xbb?" ), // 文件重名,确定替换?
                                   gbkString( "\xca\xc7" ),     // 是
                                   gbkString( "\xb7\xf1" ) )    // 否
             != 0 )
            return TRUE;
    }

    if ( ::rename( oldPath.local8Bit().data(), newPath.local8Bit().data() ) != 0 ) {
        perror( "rename\n" );
        return FALSE;
    }
    system( "/bin/sync" );
    return TRUE;
}

// Dead vendor code (2026-12-18, rmanager import check): the vendor binary has
// an unexported NMFileItem member at 0x414b4c..0x415c40, the upstream Opie filebrowser
// FileItem::drawThumbnail(const QFileInfo &) (noncore/unsupported/filebrowser/
// filebrowser.cpp:181): /tmp/filebrowserThumbnailCache lookup, QImage load,
// DocLnk pixmap fallback, Config("Filebrowser")/View/ThumbSize (default 72),
// smoothScale, "/bin/mkdir -p", QPixmap::save and "/bin/touch -r". Nothing
// calls it (no GOT entry, no bal/jal, no vtable slot; the only copy of its
// address is in .pdr), so it is not reproduced. It accounts for these vendor
// imports that ours lacks: Config::readNumEntry, DocLnk::DocLnk(QString),
// QImage::QImage(QString,const char*), QImage::~QImage, QImage::smoothScale,
// QPixmap::QPixmap(int,int,int,Optimization), QPixmap::convertFromImage,
// QPixmap::imageFormat, QPixmap::save, QDateTime::operator==,
// QFileInfo::dir and QFileInfo::exists.
