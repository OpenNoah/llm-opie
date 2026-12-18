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
    setText( 0, fi.fileName() );
    QString sz;
    if ( fi.isDir() == 0 ) {
        sz = sizeString( fi.size() );
        sz += QString::fromLatin1( " ", -1 );
        setText( 1, sz );
    } else {
        setText( 1, QString( "<DIR> " ) );
    }

    QString iconName;
    if ( fi.isDir() == 0 ) {
        QString ext = fi.fileName();
        ext.remove( 0, ext.findRev( QChar( '.' ) ) + 1 );
        iconName = ext;
    } else {
        QString tail = fi.filePath().right( 2 );
        if ( tail.compare( QString( ".." ) ) == 0 )
            iconName = "UPDIRECT";
        else
            iconName = "FOLDER";
    }

    QPixmap icon = NMFileTypeIconSet::Instance()->icon( QString( iconName ) );
    setPixmap( 0, icon );
}

// No out-of-line ~NMResultItem: the vendor destructor is implicit (2026-12-18;
// D1/D0 0x43c3ec/0x43c380, emitted on demand, and no D2).

QString NMResultItem::key( int column, bool ascending ) const
{
    // same form as NMFileItem::key (2026-12-18 form): s1/s2 default-constructed then
    // assigned; every branch returns one concatenation expression (the
    // size via a QString().sprintf temporary).
    // Two one-character direction prefixes (QChar row 0; the cell byte is 0x00 or 0xff).
    QString s1, s2;
    s1 = QString( QChar( (uchar)( ascending ? 0x00 : 0xff ) ) );
    s2 = QString( QChar( (uchar)( ascending ? 0xff : 0x00 ) ) );

    if ( fileInfo.isDir() == 0 ) {
        if ( column == 1 )
            return s1 + s2 + s2 + QString().sprintf( "%08d", (int)fileInfo.size() );
        return s1 + s2 + s2 + text( column ).lower();
    }
    if ( column == 0 ) {
        // ".." (up) and the user disk sort ahead of the other directories.
        bool special = fileInfo.filePath().right( 2 ).compare( QString( ".." ) ) == 0;
        if ( !special )
            special = fileInfo.filePath().compare( QString( "/mnt/UsrDisk" ) ) == 0;
        if ( special )
            return s1 + s1 + s1 + text( 0 ).lower();
        return s1 + s1 + s2 + text( 0 ).lower();
    }
    if ( column == 1 ) {
        if ( fileInfo.filePath().right( 2 ).compare( QString( ".." ) ) == 0 )
            return s1 + s1 + s1 + QString().sprintf( "%08d", (int)fileInfo.size() );
        return s1 + s1 + s2 + QString().sprintf( "%08d", (int)fileInfo.size() );
    }
    return s1 + s2 + text( column ).lower();
}

QString NMResultItem::getFileType()
{
    QString t = fileInfo.fileName();
    t.remove( 0, t.findRev( QChar( '.' ) ) + 1 );
    return t;
}

QString NMResultItem::sizeString( unsigned int size )
{
    // Same scaling as NMResultItem::sizeString; the size is taken as a signed int first and
    // negative values are corrected by 2^32 (vendor behaviour).
    double d = (double)(int)size;
    if ( (int)size < 0 )
        d += 4294967296.0;
    QString s;
    if ( d > 1073741824.0 ) {
        s = s.sprintf( "%.1f", d * 9.313225746154785e-10 );
        s += QString::fromLatin1( "G", -1 );
    } else if ( d <= 1048576.0 ) {
        if ( d <= 1024.0 ) {
            s = QString::number( d, 'g', 6 );
            s += QString::fromLatin1( "B", -1 );
        } else {
            s = s.sprintf( "%.1f", d * 9.765625e-04 );
            s += QString::fromLatin1( "K", -1 );
        }
    } else {
        s = s.sprintf( "%.1f", d * 9.5367431640625e-07 );
        s += QString::fromLatin1( "M", -1 );
    }
    return s;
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
    Config cfg( QString( getenv( "OPIEDIR" ) ) + "/apps/resourcemanager.app", Config::File );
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
    // Package handling for the file types the vendor knows: _tnm_p (unpack and run
    // install.sh), ipk (ipkg-cl install), unipk (ipkg-cl remove for each listed package).
    // Anything else returns -1.
    printf( "######%s######\n", "int NMResultItem::privateLaunch()" );
    system( "rm /tmp/ipkg_can_not_uninstall -f" );

    QTextCodec * gbk = QTextCodec::codecForName( "GBK", 0 );
    QString ext = getFileType().lower();

    if ( ext.compare( QString( "ipk" ) ) == 0 ) {
        // RE: owner window recovered as the list view's parent (see notes).
        NMSearchResult * owner = (NMSearchResult *) listView()->parent();
        owner->showTip( gbk->toUnicode( "\xb0\xb2\xd7\xb0\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) ); // 安装中...\n请稍候..

        QString pre = QString( "mount -o remount rw /\n" );
        pre += QString( "mount -o remount rw /mnt/Data\n" );
        pre += QString( "mount -o remount rw /mnt/ProgFS\n" );
        system( pre.local8Bit().data() );

        QString cmd = QString( "ipkg-cl install %1  -force-overwrite 2>&1\n" ).arg( fileInfo.filePath(), 0 );
        // RE (2026-12-18): `line` lives outside the loop (line = buf), and
        // pclose(fp) runs even when popen failed -- pclose(NULL) at 0x4349a4,
        // which crashes in glibc. Vendor quirk, reproduced.
        QString pkg;
        QString line;
        int flag = -1;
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

        {
            if ( flag == 0 ) {
                QString marker = "/tmp/ipkg_can_not_uninstall";
                if ( QFile::exists( marker ) == 0 ) {
                    system( "rm /tmp/ipkg_can_not_uninstall -f" );
                    QString dir2 = gbk->toUnicode( "/mnt/UsrDisk/\xb9\xa4\xbe\xdf" );  // /mnt/UsrDisk/工具
                    QString rec = QString( "mkdir -p %1\n" ).arg( dir2, 0 );
                    QString un = gbk->toUnicode( "\xd0\xb6\xd4\xd8" );                 // 卸载
                    rec += QString( "echo \"%1\" > %2/%3.unipk\n" ).arg( pkg, 0 ).arg( dir2, 0 ).arg( un + pkg, 0 );
                    QString here = fileInfo.filePath();
                    QString dirname = here.left( here.findRev( QChar( '/' ), -1, TRUE ) );
                    rec += QString( "echo \"%1\" > %2/%3.unipk\n" ).arg( pkg, 0 ).arg( dirname, 0 ).arg( un + pkg, 0 );
                    system( rec.local8Bit().data() );
                }
            }
        }

        QString post = QString( "sync\n" );
        post += QString( "mount -o remount r /mnt/ProgFS\n" );
        post += QString( "mount -o remount r /mnt/Data\n" );
        post += QString( "mount -o remount r /\n" );
        system( post.local8Bit().data() );
        owner->hideTip();

        if ( flag == 0 ) {
            int answer = QMessageBox::warning( 0,
                gbk->toUnicode( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                    // 信息提示
                gbk->toUnicode( "\xb0\xb2\xd7\xb0\xb3\xc9\xb9\xa6,\n\xcf\xb5\xcd\xb3\xd0\xe8\xd2\xaa\xd6\xd8\xc6\xf4\xd2\xd4\xca\xb9\xb0\xb2\xd7\xb0\xc9\xfa\xd0\xa7,\n\xca\xc7\xb7\xf1\xcf\xd6\xd4\xda\xd6\xd8\xc6\xf4?\n" ), // 安装成功,\n系统需要重启以使安装生效,\n是否现在重启?\n
                gbk->toUnicode( "\xca\xc7" ),                                             // 是
                gbk->toUnicode( "\xb7\xf1" ),                                             // 否
                QString(), 0, -1 );
            if ( answer == 0 )
                system( "sync;reboot" );
        } else {
            QMessageBox::warning( listView(),
                gbk->toUnicode( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                    // 信息提示
                gbk->toUnicode( "\xb0\xb2\xd7\xb0\xca\xa7\xb0\xdc!" ),                   // 安装失败!
                gbk->toUnicode( "\xc8\xb7\xb6\xa8" ),                                    // 确定
                QString(), QString(), 0, -1 );
        }
        return flag;
    }

    if ( ext.compare( QString( "unipk" ) ) != 0 )
        return -1;

    // unipk: remove every package listed in the file, one ipkg-cl remove per line.
    NMSearchResult * owner = (NMSearchResult *) listView()->parent();
    owner->showTip( gbk->toUnicode( "\xd0\xb6\xd4\xd8\xd6\xd0...\n\xc7\xeb\xc9\xd4\xba\xf2.." ) ); // 卸载中...\n请稍候..

    QFile file( fileInfo.filePath() );
    int flag = -1;
    if ( file.open( IO_ReadOnly ) ) {
        QString pre = QString( "mount -o remount rw /\n" );
        pre += QString( "mount -o remount rw /mnt/Data\n" );
        pre += QString( "mount -o remount rw /mnt/ProgFS\n" );
        system( pre.local8Bit().data() );

        QTextStream ts( &file );
        int counter = 1;
        QString line;
        // RE (2026-12-18): the exit test is QTextStream::atEnd() (inline: dev ?
        // dev->atEnd() : FALSE, the virtual QIODevice::atEnd). `line` and `s`
        // are assigned per line, and pclose(fp) runs even when popen failed
        // (pclose(NULL) at 0x435a18; vendor quirk, reproduced).
        while ( !ts.atEnd() ) {
            line = ts.readLine();
            printf( "%3d: %s\n", counter, line.latin1() );

            QString rm = QString( "ipkg-cl remove %1 2>&1\n" ).arg( line, 0 );
            QString s;
            FILE * fp = popen( rm.local8Bit().data(), "r" );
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
            {
                if ( flag == 0 ) {
                    QString dir2 = gbk->toUnicode( "/mnt/UsrDisk/\xb9\xa4\xbe\xdf" );  // /mnt/UsrDisk/工具
                    QString un = gbk->toUnicode( "\xd0\xb6\xd4\xd8" );                 // 卸载
                    QString cmd = QString( "rm -f %1/%2.unipk\n" ).arg( dir2, 0 ).arg( un + line, 0 );
                    cmd += QString( "rm -f %1\n" ).arg( fileInfo.filePath(), 0 );
                    system( cmd.local8Bit().data() );
                }
            }
            counter++;
        }

        QString post = QString( "sync\n" );
        post += QString( "mount -o remount r /mnt/ProgFS\n" );
        post += QString( "mount -o remount r /mnt/Data\n" );
        post += QString( "mount -o remount r /\n" );
        system( post.local8Bit().data() );
        file.close();
        owner->hideTip();

        if ( flag == 0 ) {
            int answer = QMessageBox::warning( 0,
                gbk->toUnicode( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                    // 信息提示
                gbk->toUnicode( "\xd0\xb6\xd4\xd8\xb3\xc9\xb9\xa6,\n\xcf\xb5\xcd\xb3\xd0\xe8\xd2\xaa\xd6\xd8\xc6\xf4\xd2\xd4\xca\xb9\xd0\xb6\xd4\xd8\xc9\xfa\xd0\xa7,\n\xca\xc7\xb7\xf1\xcf\xd6\xd4\xda\xd6\xd8\xc6\xf4?\n" ), // 卸载成功,\n系统需要重启以使卸载生效,\n是否现在重启?\n
                gbk->toUnicode( "\xca\xc7" ),
                gbk->toUnicode( "\xb7\xf1" ),
                QString(), 0, -1 );
            if ( answer == 0 )
                system( "sync;reboot" );
            return flag;
        }
    } else {
        owner->hideTip();
    }

    QMessageBox::warning( listView(),
        gbk->toUnicode( "\xd0\xc5\xcf\xa2\xcc\xe1\xca\xbe" ),                            // 信息提示
        gbk->toUnicode( "\xd0\xb6\xd4\xd8\xca\xa7\xb0\xdc!" ),                           // 卸载失败!
        gbk->toUnicode( "\xc8\xb7\xb6\xa8" ),                                            // 确定
        QString(), QString(), 0, -1 );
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
