/*
 * NMResultItem -- one row of the search-result list (NMResultView / NMSearchResult).
 *
 * Same family as NMFileItem: key, getFileType and launch are callee-identical to the
 * NMFileItem versions. The constructor is smaller (name and size columns, no disk-size
 * branches). privateLaunch is NMFileItem::privateLaunch without the _tnm_p branch, with the
 * install-loop banner (puts) and the reboot command "sync;reboot"; it reports through the
 * NMSearchResult owner. RE: see notes/15-rmanager.md.
 */
#include "nmresultitem.h"
#include "gbkstring.h"
#include "nmfiletypeiconset.h"
#include "nmsearchresult.h"

#include <qpe/global.h>
#include <qpe/config.h>
#include <qpe/applnk.h>
#include <qpe/qpeapplication.h>
#include <qpe/qcopenvelope_qws.h>
#include <qtextcodec.h>
#include <qtextstream.h>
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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

NMResultItem::NMResultItem( QListView * parent, const QFileInfo & fi )
    : QListViewItem( parent ), fileInfo( fi )
{
    // Vendor 0x43835c (sizeString(unsigned int) here, unlike NMFileItem).
    setText( 0, fi.fileName() );
    if ( fi.isDir() )
        setText( 1, QString( "<DIR> " ) );
    else
        setText( 1, sizeString( fi.size() ) + " " );

    QString iconName;
    if ( fi.isDir() ) {
        if ( fi.filePath().right( 2 ).compare( QString( ".." ) ) == 0 )
            iconName = "UPDIRECT";
        else
            iconName = "FOLDER";
    } else {
        QString ext = fi.fileName();
        ext.remove( 0, ext.findRev( QChar( '.' ) ) + 1 );
        iconName = ext;
    }

    setPixmap( 0, NMFileTypeIconSet::Instance()->icon( iconName ) );
}

// No out-of-line ~NMResultItem: the vendor destructor is implicit (2026-12-18;
// D1/D0 0x43c3ec/0x43c380, emitted on demand, and no D2).

QString NMResultItem::key( int column, bool ascending ) const
{
    // vendor 0x430944 (same form as NMFileItem::key): a scratch QString (tmp, the sprintf target) and the two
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

QString NMResultItem::getFileType()
{
    QString t = fileInfo.fileName();
    t.remove( 0, t.findRev( QChar( '.' ) ) + 1 );
    return t;
}

QString NMResultItem::sizeString( unsigned int size )
{
    // Same scaling as NMFileItem::sizeString; the size is taken as a signed int first and
    // negative values are corrected by 2^32 (vendor behaviour).
    double d = (double)(int)size;
    if ( (int)size < 0 )
        d += 4294967296.0;
    /* vendor: a flat "> limit" chain (c.lt.d each, so NaN ends in the B arm);
       each arm returns QString().sprintf(...) + "X" directly (no local, unlike
       NMFileItem::sizeString). Strings in vendor order G, M, K, B. */
    if ( d > 1073741824.0 )                       // > 1 GiB
        return QString().sprintf( "%.1f", d * 9.313225746154785e-10 ) + "G";
    if ( d > 1048576.0 )                          // > 1 MiB
        return QString().sprintf( "%.1f", d * 9.5367431640625e-07 ) + "M";
    if ( d > 1024.0 )
        return QString().sprintf( "%.1f", d * 9.765625e-04 ) + "K";
    return QString::number( d, 'g', 6 ) + "B";
}

int NMResultItem::launch()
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

int NMResultItem::privateLaunch()
{
    // Package handling for the file types the vendor knows: ipk (ipkg-cl install) and unipk
    // (ipkg-cl remove for each listed package); no _tnm_p arm here.
    // Anything else returns -1.
    // Vendor shape (2026-12-19, from the Ghidra decompile and the
    // disassembly): getFileType().lower() is called again for each test;
    // one script QString is reused by assignment; every GBK string is
    // built at its use (gbkString); QMessageBox::warning uses its default
    // QString::null arguments. pclose(fp) runs even when popen failed
    // (pclose(NULL) at 0x4349a4 / 0x435a18, which crashes in glibc; vendor
    // quirk, reproduced).
    int flag;
    printf( "######%s######\n", "int NMResultItem::privateLaunch()" );
    system( "rm /tmp/ipkg_can_not_uninstall -f" );

    if ( getFileType().lower().compare( QString( "ipk" ) ) == 0 ) {
        // RE: owner window recovered as the list view's parent (see notes).
        NMSearchResult * owner = (NMSearchResult *) listView()->parent();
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
                puts( "############installing#####################" );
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
                system( "sync;reboot" );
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
    NMSearchResult * owner = (NMSearchResult *) listView()->parent();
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
            system( "sync;reboot" );
    } else {
        QMessageBox::warning( listView(),
            gbkString( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                            // 信息提示
            gbkString( "\xd0\xb6\xd4\xd8\xca\xa7\xb0\xdc!" ),                           // 卸载失败!
            gbkString( "\xc8\xb7\xb6\xa8" ) );                                          // 确定
    }
    return flag;
}

// Dead vendor code (2026-12-18, rmanager import check): the vendor binary has
// an unexported NMResultItem member at 0x43ad9c..0x43be90, the upstream Opie filebrowser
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
