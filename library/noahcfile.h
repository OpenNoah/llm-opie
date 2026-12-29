/* noahcfile.h - host-native builds (noah-qws): the C sources of the
 * dictionary libraries (libDictEngine) with the device's files
 * under $NOAH_ROOTFS.  native/Makefile includes it before each source
 * (gcc -include), so the sources themselves stay the vendor's: the libc
 * calls with a path get it translated (noahrootfs.h).
 *
 * system(): these libraries run "mkdir -p <dir>", which is done here, and
 * "cd", "cat /proc/jz/ssfdc" (writes the flash), which do nothing here.
 * srch.c's find is noahCFind(); nothing else is ever passed to a shell. */
#ifndef NOAHCFILE_H
#define NOAHCFILE_H

#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif
/* libqpe (noahrootfs.cpp): the host path of path, in buf. */
const char *noahCPath( const char *path, char *buf, unsigned size );
int noahCSystem( const char *cmd );
/* find dir -name pattern > list (noahFind(); names in the device's code) */
void noahCFind( const char *dir, const char *pattern, const char *list );
/* noahNotSupported() */
void noahCNotSupported( void );
#ifdef __cplusplus
}
#endif

static inline FILE *noahCFopen( const char *p, const char *m )
{ char b[PATH_MAX]; return fopen( noahCPath( p, b, sizeof b ), m ); }
static inline int noahCOpen( const char *p, int f, int m )
{ char b[PATH_MAX]; return open( noahCPath( p, b, sizeof b ), f, m ); }
static inline int noahCRemove( const char *p )
{ char b[PATH_MAX]; return remove( noahCPath( p, b, sizeof b ) ); }
static inline int noahCAccess( const char *p, int m )
{ char b[PATH_MAX]; return access( noahCPath( p, b, sizeof b ), m ); }
static inline int noahCStat( const char *p, struct stat *st )
{ char b[PATH_MAX]; return stat( noahCPath( p, b, sizeof b ), st ); }
static inline int noahCRename( const char *p, const char *q )
{ char b[PATH_MAX], c[PATH_MAX];
  return rename( noahCPath( p, b, sizeof b ), noahCPath( q, c, sizeof c ) ); }

#define fopen(p, m)    noahCFopen( p, m )
#define open(p, f, m)  noahCOpen( p, f, m )
#define remove(p)      noahCRemove( p )
#define access(p, m)   noahCAccess( p, m )
#define stat(p, st)    noahCStat( p, st )
#define rename(p, q)   noahCRename( p, q )
#define system(c)      noahCSystem( c )
#define sync()         ((void)0)    /* the whole host's disks */

#endif
