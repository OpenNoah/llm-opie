/* noahfileops.h - file operations of vendor apps done with libc calls, for
 * host-native builds (noah-qws; compiled with -DNOAH_HOST_ROOTFS).
 *
 * The vendor's programs run rm, mv, cp, mkdir and find through
 * system(); on a host those commands, with a file name in them that the
 * shell or the path translation reads differently, would work on the
 * host's own files.  These take device paths (as the vendor code has
 * them) and touch nothing outside $NOAH_ROOTFS: the directory holding the
 * file is resolved first, and symbolic links are never followed below
 * it.  "." and ".." as the file to work on are refused.
 *
 * All return 0 or an errno value. */
#ifndef NOAHFILEOPS_H
#define NOAHFILEOPS_H

#ifdef NOAH_HOST_ROOTFS
#include <qstring.h>
#include <qstringlist.h>
#include <qcstring.h>

/* rm -rf path; refused for a top-level directory */
int noahRemove( const QString &path );
/* mv -f path dir */
int noahMove( const QString &path, const QString &dir );
/* cp -fpR path target; an existing directory target gets path in it */
int noahCopy( const QString &path, const QString &target );
/* rename(2) */
int noahRename( const QString &from, const QString &to );
/* mkdir(2), mode 0777 */
int noahMakeDir( const QString &path );
/* mkdir -p path */
int noahMakeDirs( const QString &path );
/* rm -rf prefix*: what is in prefix's directory and has a name that starts
 * like the rest of it ("/tmp/vle/": all but the hidden files).  Refused for
 * all of a top-level directory ("/tmp/"). */
int noahRemoveAll( const QString &prefix );
/* touch -r from to */
int noahCopyTimes( const QString &from, const QString &to );
/* find dir -name pattern: device paths, in find's order */
QStringList noahFind( const QString &dir, const QString &pattern );

/* The files of ISO 9660 image @image into the existing directory @dir, for
 * vendor code that loop-mounts it (which takes root); on an error the
 * directory is left empty.  Joliet names are used where the image has them,
 * Rock Ridge is not read. */
int noahUnpackIso( const QString &image, const QString &dir );
/* A prefix below @base ("/mnt/x/") of this process's own for such
 * directories: another running copy of the program keeps its files.  What
 * copies no longer running have left is removed. */
QString noahUnpackBase( const QString &base );

/* What Global::xxExecute asks the device's launcher to do: start @exec (a
 * launcher entry's command) on @file.  FALSE if there is no native
 * build of the program.  @after: arguments behind the file's name, with
 * blanks between them. */
bool noahLaunch( const QString &exec, const QString &file, const QString &after = QString::null );
/* The same with a list of arguments (they may have blanks), and with the
 * process's number for noahRunning(); 0 if there is no native build (the
 * popup says so) or it did not start. */
long noahStart( const QString &exec, const QStringList &args );
/* Whether a program started by noahStart() still runs. */
bool noahRunning( long pid );
class QWidget;
/* A message in place of something dangerous that is not compiled in: what it
 * @does on the device and @why it is not done here. */
void noahLeftOut( QWidget *parent, const QString &does, const QString &why );
/* The popup for what host builds do not do. */
void noahNotSupported( QWidget *parent = 0 );   /* 0: the active window */
/* Whether the program of command @exec has a native build; if not, the
 * popup says so. */
bool noahCanExecute( const QString &exec );
/* The host path of the native build of @name in @dir (below qpeDir()), or
 * null: a vendor program (which binfmt_misc may well run) is none. */
QCString noahNativeProgram( const QString &name, const QString &dir = "bin/" );
#endif

#endif
