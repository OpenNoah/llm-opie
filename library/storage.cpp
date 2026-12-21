/**********************************************************************
** Copyright (C) Holger 'zecke' Freyther <freyther@kde.org>
** Copyright (C) Lorn Potter <llornkcor@handhelds.org>
** Copyright (C) 2000 Trolltech AS.  All rights reserved.
**
** This file is part of Opie Environment.
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
** See http://www.trolltech.com/gpl/ for GPL licensing information.
**
** Contact info@trolltech.com if any conditions of this licensing are
** not clear to you.
**
**********************************************************************/

#include <qpe/storage.h>

#include <qcopchannel_qws.h>

#include <stdio.h>
#include <string.h>

#if defined(_OS_LINUX_) || defined(Q_OS_LINUX)
#include <sys/vfs.h>
#include <mntent.h>
#endif

#ifdef Q_OS_MACX
#  include <sys/param.h>
#  include <sys/ucred.h>
#  include <sys/mount.h>
#  include <stdio.h>  // For strerror()
#  include <errno.h>
#endif /* Q_OS_MACX */


// Shouldn't be here ! (eilers)
// #include <sys/vfs.h>
// #include <mntent.h>


static bool isCF(const QString& m)
{

#ifndef Q_OS_MACX
    FILE* f = fopen("/var/run/stab", "r");
    if (!f) f = fopen("/var/state/pcmcia/stab", "r");
    if (!f) f = fopen("/var/lib/pcmcia/stab", "r");
    if ( f )
    {
        char line[1024];
        char devtype[80];
        char devname[80];
        while ( fgets( line, 1024, f ) )
        {
            // 0       ide     ide-cs  0       hda     3       0
            if ( sscanf(line,"%*d %s %*s %*s %s", devtype, devname )==2 )
            {
                if ( QString(devtype) == "ide" && m.find(devname)>0 )
                {
                    fclose(f);
                    return TRUE;
                }
            }
        }
        fclose(f);
    }
#endif /* Q_OS_MACX */
    return FALSE;
}

/*! \class StorageInfo storage.h
  \brief The StorageInfo class describes the disks mounted on the file system.
 
  This class provides access to the mount information for the Linux
  filesystem. Each mount point is represented by the FileSystem class.
  To ensure this class has the most up to date size information, call
  the update() method. Note that this will automatically be signaled
  by the operating system when a disk has been mounted or unmounted.

  \ingroup qtopiaemb
*/

/*! Constructor that determines the current mount points of the filesystem.
  The standard \a parent parameters is passed on to QObject.
 */
StorageInfo::StorageInfo( QObject *parent )
        : QObject( parent )
{
    mFileSystems.setAutoDelete( TRUE );
    channel = new QCopChannel( "QPE/Card", this );
    connect( channel, SIGNAL(received(const QCString&,const QByteArray&)),
             this, SLOT(cardMessage(const QCString&,const QByteArray&)) );
    update();
}

/*! Returns the longest matching FileSystem that starts with the
   same prefix as \a filename as its mount point.
*/
const FileSystem *StorageInfo::fileSystemOf( const QString &filename )
{
    for (QListIterator<FileSystem> i(mFileSystems); i.current(); ++i)
    {
        if ( filename.startsWith( (*i)->path() ) )
            return (*i);
    }
    return 0;
}

/*! Vendor NP1000 variant: returns the FileSystem whose disk() prefix
   matches \a disk (fileSystemOf() matches path() instead).
*/
const FileSystem *StorageInfo::fileSystemOf_disk( const QString &disk )
{
    for (QListIterator<FileSystem> i(mFileSystems); i.current(); ++i)
    {
        if ( disk.startsWith( (*i)->disk() ) )
            return (*i);
    }
    return 0;
}


void StorageInfo::cardMessage( const QCString& msg, const QByteArray& )
{
    if ( msg == "mtabChanged()" )
        update();
}


/*! Updates the mount and free space available information for each mount
  point. This method is automatically called when a disk is mounted or
  unmounted.
*/
// cause of the lack of a d pointer we need
// to store informations in a config file :(
void StorageInfo::update()
{
    //qDebug("StorageInfo::updating");
#if defined(_OS_LINUX_) || defined(Q_OS_LINUX)
    struct mntent *me;
    /* np1501 vendor: scan /proc/mounts (not /etc/mtab) — decoded from
       libqpe.so.1.5.0 StorageInfo::update @0xe9dc8. */
    FILE *mntfp = setmntent( "/proc/mounts", "r" );

    QStringList curdisks;
    QStringList curopts;
    QStringList curfs;
    bool rebuild = FALSE;
    int n=0;
    if ( mntfp )
    {
        while ( (me = getmntent( mntfp )) != 0 )
        {
            QString fs = me->mnt_fsname;
            /* np1501 vendor filter (decoded): hd + mtd kept; sd/mmcd/
               mmc-part1/tmpfs/mmcblk/root dropped; ssfdc (left(10) — the
               vendor's own off-by-one, never matches) and a single
               startsWith("/dev/mmc") (covers mmcd/mmcblk/mmc-part1) added. */
            if ( fs.left(7)=="/dev/hd" || fs.left(8)=="/dev/mtd"
                    || fs.left(10)=="/dev/ssfdc" || fs.startsWith("/dev/mmc") )
            {
                n++;
                curdisks.append(fs);
                curopts.append( me->mnt_opts );
                //qDebug("-->fs %s opts %s", fs.latin1(), me->mnt_opts );
                curfs.append( me->mnt_dir );
                bool found = FALSE;
                for (QListIterator<FileSystem> i(mFileSystems); i.current(); ++i)
                {
                    if ( (*i)->disk() == fs )
                    {
                        found = TRUE;
                        break;
                    }
                }
                if ( !found )
                    rebuild = TRUE;
            }
        }
        endmntent( mntfp );
    }
    if ( rebuild || n != (int)mFileSystems.count() )
    {
        mFileSystems.clear();
        QStringList::ConstIterator it=curdisks.begin();
        QStringList::ConstIterator fsit=curfs.begin();
        QStringList::ConstIterator optsIt=curopts.begin();
        for (; it!=curdisks.end(); ++it, ++fsit, ++optsIt)
        {
            QString opts = *optsIt;

            QString disk = *it;
            QString humanname;
            bool removable = FALSE;
            /* np1501 vendor chain (decoded): isCF/mmcd/mmc-part1/sd/
               mtdblock6/root/tmpfs branches dropped; the vanilla
               survivors keep their relative order; ssfdc (left(10) —
               vendor off-by-one, never matches) → "UsrDisk" and
               startsWith("/dev/mmc") → "SD Card" (removable) added. */
            if ( disk == "/dev/hda1" )
            {
                humanname = tr("Hard Disk");
            }
            else if ( disk.left(7) == "/dev/hd" )
                humanname = tr("Hard Disk") + " " + disk;
            else if ( disk == "/dev/mtdblock1" || humanname == "/dev/mtdblock/1" )
                humanname = tr("Internal Storage");
            else if ( disk.left(14) == "/dev/mtdblock/" )
                humanname = tr("Internal Storage") + " " + disk;
            else if ( disk.left(13) == "/dev/mtdblock" )
                humanname = tr("Internal Storage") + " " + disk;
            else if ( disk.left(10) == "/dev/ssfdc" )
                humanname = tr("UsrDisk");
            else if ( disk.startsWith("/dev/mmc") ) {
                humanname = tr("SD Card");
                removable = TRUE;
            }
            FileSystem *fs = new FileSystem( disk, *fsit, humanname, removable, opts );
            mFileSystems.append( fs );
        }
        emit disksChanged();
    }
    else
    {
        // just update them
        for (QListIterator<FileSystem> i(mFileSystems); i.current(); ++i)
            i.current()->update();
    }
#endif
}

bool deviceTab( const char *device)
{
    QString name = device;
    bool hasDevice=false;

#ifdef Q_OS_MACX
    // Darwin (MacOS X)
    struct statfs** mntbufp;
    int count = 0;
    if ( ( count = getmntinfo( mntbufp, MNT_WAIT ) ) == 0 )
    {
        qWarning("deviceTab: Error in getmntinfo(): %s",strerror( errno ) );
        hasDevice = false;
    }
    for( int i = 0; i < count; i++ )
    {
        QString deviceName = mntbufp[i]->f_mntfromname;
        qDebug(deviceName);
        if( deviceName.left( name.length() ) == name )
            hasDevice = true;
    }
#else
    // Linux
    struct mntent *me;
    /* np1501 vendor: /proc/mounts here too (vendor .rodata string at the
       deviceTab setmntent call), as in StorageInfo::update. */
    FILE *mntfp = setmntent( "/proc/mounts", "r" );
    if ( mntfp )
    {
        while ( (me = getmntent( mntfp )) != 0 )
        {
            QString deviceName = me->mnt_fsname;
            //          qDebug(deviceName);
            if( deviceName.left(name.length()) == name)
            {
                hasDevice = true;
            }
        }
    }
    endmntent( mntfp );
#endif /* Q_OS_MACX */


    return hasDevice;
}

/*!
 * @fn static bool StorageInfo::hasCf()
 * @brief returns whether device has Cf mounted
 *
 */
bool StorageInfo::hasCf()
{
    return deviceTab("/dev/hd");
}

/*!
 * @fn static bool StorageInfo::hasSd()
 * @brief returns whether device has SD mounted
 *
 */
/* np1501 vendor rewrite (decoded from libqpe.so.1.5.0 @0xe93d4, 0x73c —
   the vanilla deviceTab("/dev/mmcd") body is REPLACED): parse
   /proc/partitions — lines 9..14 ONLY (the first 8 entries are skipped,
   entry 15 ends the scan) — for "mmcblk0" / "mmcblk0p1".."mmcblk0p5"
   and record each entry's #blocks in a persistent static table
   {dev,p1,p2,p3,p4,p5}. Then pick a device path with the SAME
   !=0-chain shape as Global::Np1000_mmc_fat_check: the first partition
   present (p1..p4 in order) with #blocks>=2 wins; a present partition
   with exactly #blocks==1 defers to p5 (if p5 exists); a present
   partition with #blocks<0 (or 1 with no p5) leaves x NULL (the
   remaining partitions are NOT consulted); with no partition at all x
   becomes the raw "/dev/mmcblk0". Return x.unicode() && x.length()>0
   — TRUE for every case except a null x.
   sscanf format " %d %d %d %[^\n ]" (4 conversions required). The
   per-branch QString temporaries and the null-initialized local x
   (shared_null ref dance) are the vendor's own codegen shape. */
/* (2026-12-21) not instruction-identical (7 lines, the tail): scheduling. emu.py (16
   random seeds): 0 mismatching (coverage 40 %). */
bool StorageInfo::hasSd()
{
    /* {mmcblk0, p1..p5} #blocks, persistent. Vendor .bss: 40 bytes at
       0x1cf9f0 (the next object is 16-aligned at 0x1cfa20), the same
       size as Np1000_mmc_fat_check's table; only six ints are used. */
    static int sdBlocks[10];
    QString x;
    char line[250];
    char name[100];
    int major, minor, blocks;
    int count;
    FILE *f;

    memset( line, 0, sizeof( line ) );
    memset( name, 0, sizeof( name ) );
    major = 0; minor = 0; blocks = 0;

    f = fopen( "/proc/partitions", "r" );
    if ( f ) {
	count = 0;
	while ( fgets( line, sizeof( line ), f ) ) {
	    count++;
	    if ( (unsigned)(count - 1) < 8 )
		continue;
	    if ( count >= 15 )
		break;
	    if ( sscanf( line, " %d %d %d %[^\n ]",
			 &major, &minor, &blocks, name ) != 4 )
		continue;
	    if ( strcmp( name, "mmcblk0" ) == 0 ) {
		sdBlocks[0] = blocks;
		continue;
	    }
	    if ( strncmp( name, "mmcblk0", 7 ) != 0 )
		continue;
	    int b = blocks;	/* vendor: loaded once before the strcmp chain (2026-12-21) */
	    if ( strcmp( name, "mmcblk0p1" ) == 0 ) { sdBlocks[1] = b; continue; }
	    if ( strcmp( name, "mmcblk0p2" ) == 0 ) { sdBlocks[2] = b; continue; }
	    if ( strcmp( name, "mmcblk0p3" ) == 0 ) { sdBlocks[3] = b; continue; }
	    if ( strcmp( name, "mmcblk0p4" ) == 0 ) { sdBlocks[4] = b; continue; }
	    if ( strcmp( name, "mmcblk0p5" ) == 0 ) { sdBlocks[5] = b; continue; }
	}
	fclose( f );
    }

    if      ( sdBlocks[1] != 0 ) {
        if ( sdBlocks[1] >= 2 ) x = QString( "/dev/mmcblk0p1" );
        else if ( sdBlocks[1] == 1 && sdBlocks[5] ) x = QString( "/dev/mmcblk0p5" );
    } else if ( sdBlocks[2] != 0 ) {
        if ( sdBlocks[2] >= 2 ) x = QString( "/dev/mmcblk0p2" );
        else if ( sdBlocks[2] == 1 && sdBlocks[5] ) x = QString( "/dev/mmcblk0p5" );
    } else if ( sdBlocks[3] != 0 ) {
        if ( sdBlocks[3] >= 2 ) x = QString( "/dev/mmcblk0p3" );
        else if ( sdBlocks[3] == 1 && sdBlocks[5] ) x = QString( "/dev/mmcblk0p5" );
    } else if ( sdBlocks[4] != 0 ) {
        if ( sdBlocks[4] >= 2 ) x = QString( "/dev/mmcblk0p4" );
        else if ( sdBlocks[4] == 1 && sdBlocks[5] ) x = QString( "/dev/mmcblk0p5" );
    } else {
        x = QString( "/dev/mmcblk0" );
    }

    return x.unicode() && x.length() > 0;
}

/*!
 * @fn static bool StorageInfo::hasMmc()
 * @brief returns whether device has mmc mounted
 *
 */
bool StorageInfo::hasMmc()
{
    /* np1501 vendor (decoded from libqpe.so.1.5.0 @0xe9d48, 0x40): the
       vanilla two-check body (deviceTab("/dev/mmc/part") ||
       deviceTab("/dev/mmcd")) is REPLACED by a single tail call —
       the mmcblk0 world (cf. the vendor hasSd() /proc/partitions
       rewrite). The '/dev/mmcblk0' string @0x15d274 is tail-shared
       with hasSd()'s fallback path. */
    return deviceTab("/dev/mmcblk0");
}

/*! \fn const QList<FileSystem> &StorageInfo::fileSystems() const
  Returns a list of all available mounted file systems.

  \warning This may change in Qtopia 3.x to return only relevant Qtopia file systems (and ignore mount points such as /tmp)
*/

/*! \fn void StorageInfo::disksChanged()
  Gets emitted when a disk has been mounted or unmounted, such as when
  a CF c
*/
//---------------------------------------------------------------------------

FileSystem::FileSystem( const QString &disk, const QString &path, const QString &name, bool rem, const QString &o )
        : fsdisk( disk ), fspath( path ), humanname( name ), blkSize(512), totalBlks(0), availBlks(0), removable( rem ), opts( o )
{
    update();
}

void FileSystem::update()
{
#if defined(_OS_LINUX_) || defined(Q_OS_LINUX)
    struct statfs fs;
    if ( !statfs( fspath.latin1(), &fs ) )
    {
        blkSize = fs.f_bsize;
        totalBlks = fs.f_blocks;
        availBlks = fs.f_bavail;
    }
    else
    {
        blkSize = 0;
        totalBlks = 0;
        availBlks = 0;
    }
#endif
}

/*! \class FileSystem storage.h
  \brief The FileSystem class describes a single mount point.
 
  This class simply returns information about a mount point, including
  file system name, mount point, human readable name, size information
  and mount options information.
  \ingroup qtopiaemb
 
  \sa StorageInfo
*/

/*! \fn const QString &FileSystem::disk() const
  Returns the file system name, such as /dev/hda3
*/

/*! \fn const QString &FileSystem::path() const
  Returns the mount path, such as /home
*/

/*! \fn const QString &FileSystem::name() const
  Returns the translated, human readable name for the mount directory.
*/

/*! \fn const QString &FileSystem::options() const
  Returns the mount options
*/

/*! \fn long FileSystem::blockSize() const
  Returns the size of each block on the file system.
*/

/*! \fn long FileSystem::totalBlocks() const
  Returns the total number of blocks on the file system
*/

/*! \fn long FileSystem::availBlocks() const
  Returns the number of available blocks on the file system
 */

/*! \fn bool FileSystem::isRemovable() const
  Returns flag whether the file system can be removed, such as a CF card
  would be removable, but the internal memory wouldn't
*/

/*! \fn bool FileSystem::isWritable() const
  Returns flag whether the file system is mounted as writable or read-only.
  Returns FALSE if read-only, TRUE if read and write.
*/

/*! \fn QStringList StorageInfo::fileSystemNames() const
  Returns a list of filesystem names.
*/
