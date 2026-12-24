// libNK2PimDo.so and liblibNK2PimDo.so.1: the same two functions, the second
// library with sync() where the first asks the flash driver to write back.
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#ifndef __mips__
#include <string.h>
#endif
#include <sys/vfs.h>
#include <sqlite3.h>
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include "nk2pimdo.h"

// TRUE with less than 1 MB free (or no user disk).
// RE: vendor quirk: the product has 32 bits, so 4 GB free (and any multiple
// of it, plus less than 1 MB) counts as full.
bool PimDiskIsFull()
{
    struct statfs fs;
#ifdef NOAH_HOST_PORT
    return statfs( NOAH_PATH_C( "/mnt/UsrDisk/" ), &fs ) != 0
           || (unsigned long long)fs.f_bsize * fs.f_bavail < 1024 * 1024;
#endif
    if ( statfs( "/mnt/UsrDisk/", &fs ) != 0 )
        return true;
    return (unsigned int)( fs.f_bsize * fs.f_bfree ) < 1024 * 1024;
}

// Deletes one record of a full disk: on a copy in /tmp, since SQLite needs
// room for its journal. 0: done, 1: no copy, 2: not deleted, 3: not compacted.
// RE: vendor bugs: the copy stays in /tmp and the database open after an
// error; a path of about 60 characters overruns cmd.
int NK2PimDelRecInRam( const char *db, const char *table, int oid )
{
#ifdef NOAH_HOST_PORT       // in the file itself, no copies through a shell
    sqlite3 *file = 0;
    int result = sqlite3_open( NOAH_PATH_C( db ), &file );
    if ( result == 0 ) {
        char *del = sqlite3_mprintf( "DELETE FROM %q WHERE OID = %u;", table, oid );
        result = sqlite3_exec( file, del, 0, 0, 0 );
        sqlite3_free( del );
    }
    sqlite3_close( file );
    return result ? 2 : 0;
#endif
    char *tmp = tmpnam( 0 );
#ifdef __mips__
    char cmd[128];
#else
    char cmd[8192];
    if ( strlen( db ) + strlen( tmp ) + 16 > sizeof( cmd ) )
        return 1;
#endif
    sprintf( cmd, "cp %s %s", db, tmp );
    system( cmd );

    sqlite3 *handle;
    if ( sqlite3_open( tmp, &handle ) != 0 )
        return 1;
    char *sql = sqlite3_mprintf( "DELETE FROM %q WHERE OID = %u;", table, oid );
    int ret = sqlite3_exec( handle, sql, 0, 0, 0 );
    sqlite3_free( sql );
    if ( ret != 0 )
        return 2;
    sql = sqlite3_mprintf( "VACUUM %q;", table );
    ret = sqlite3_exec( handle, sql, 0, 0, 0 );
    sqlite3_free( sql );
    if ( ret != 0 )
        return 3;
    sqlite3_close( handle );

    sprintf( cmd, "rm -rf %s", db );
    system( cmd );
    sprintf( cmd, "cp %s %s", tmp, db );
    system( cmd );
    sprintf( cmd, "rm -rf %s", tmp );
    system( cmd );
#ifdef PIMDO_SYNC
    sync();
#else
    system( "cat /proc/jz/ssfdc" );
#endif
    return 0;
}
