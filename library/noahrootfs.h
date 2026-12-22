/* noahrootfs.h - the device file system under $NOAH_ROOTFS, for
 * host-native builds (noah-qws; compiled with -DNOAH_HOST_ROOTFS).
 *
 * The vendor code uses the device's absolute paths (/mnt/UsrDisk,
 * /Settings, /opt/QtPalmtop, /tmp/vle, ...).  On a host those live in a
 * copy of the device root, $NOAH_ROOTFS (set by noah-qws).  The code
 * keeps its device paths, and compares, builds and shows them as
 * before; they are translated where they reach the host:
 *  - Qt file access (QFile, QDir, QFileInfo): QFile::encodeName and
 *    decodeName, installed by noahrootfs.cpp when libqpe loads;
 *  - direct libc calls: NOAH_PATH_C(bytes) for a path argument,
 *    NOAH_SHELL_C(bytes) for a command line given to system().
 * Translated: /mnt, /Settings, /opt, /tmp and /etc, to $NOAH_ROOTFS/...
 * (not the QWS and QVFb files under /tmp, which the host server
 * shares).  File names: the device's were GBK, the locale's encoding,
 * which the vendor code's bytes are in; the rootfs copy has them in the
 * host's UTF-8 (converted when the firmware was extracted), so that is
 * what the host gets.
 * Plugins: noahPluginPath() loads the native build's ($NOAH_PLUGINS)
 * instead of the vendor's MIPS ones.
 *
 * Without NOAH_HOST_ROOTFS (the device build) the macros are the
 * identity and nothing here is compiled. */
#ifndef NOAHROOTFS_H
#define NOAHROOTFS_H

#ifdef NOAH_HOST_ROOTFS
#include <qstring.h>
#include <qcstring.h>

/* Host bytes for the device path @devicePath (device encoding). */
QCString noahHostPathC( const char *devicePath );
/* @cmd (device encoding) with the device paths in it translated. */
QCString noahHostShellC( const char *cmd );
/* A plugin library to load: the native one for a vendor plugin path. */
QString noahPluginPath( const QString &file );

#define NOAH_PATH_C(p)  (noahHostPathC(p).data())
#define NOAH_SHELL_C(c) (noahHostShellC(c).data())
#define NOAH_PLUGIN(f)  noahPluginPath(f)
#else
/* the bare argument (a whole call argument): the preprocessed device
 * sources are token for token the vendor's */
#define NOAH_PATH_C(p)  p
#define NOAH_SHELL_C(c) c
#define NOAH_PLUGIN(f)  f
#endif

#endif
