/* noahmedialist.h - the file lists of the vendor's players (audio, cinema,
 * vainteract), for host-native builds (noah-qws; compiled with
 * -DNOAH_HOST_ROOTFS).
 *
 * On the device they search with find, and add and delete lines with echo and
 * grep, through system() with the files' names in the command: names with
 * quotes or blanks break it, a deleted name takes others along that contain
 * it.  These use libc and compare whole lines.
 *
 * Names are as the vendor code has them in its lists: the bytes of the device
 * path (GBK), one in each character of the string. */
#ifndef NOAHMEDIALIST_H
#define NOAHMEDIALIST_H

#ifdef NOAH_HOST_ROOTFS
#include <qstring.h>
#include <qstringlist.h>

/* The files below dir (device encoding) whose names contain word and end with
 * one of the types ("avi rm mp4"), in the order of the types; upper and lower
 * case are the same. */
QStringList noahFindMedia( const char *dir, const char *types, const char *word = "" );
/* The same into the list file, replacing it. */
void noahWriteList( const char *listFile, const QStringList &names );
void noahAppendToList( const char *listFile, const QString &name );
void noahRemoveFromList( const char *listFile, const QString &name );
#endif

#endif
