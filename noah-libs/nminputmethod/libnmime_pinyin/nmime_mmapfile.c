/*
 * libnmime_pinyin.so.1 (NP1501), first object: maps a data file read/write and shared
 * (the association list is updated in place: NMIME_UpdateLianXiangLib). One file at a
 * time: the descriptor and the size are kept here for nmime_munmapfile.
 *
 * The library is stripped; the file names are ours.
 */
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

#include "nmime_pinyin.h"

static int s_fd;
static int s_size;

int nmime_munmapfile( void *addr )
{
    close( s_fd );
    munmap( addr, s_size );
    return 1;
}

/* 1 and the mapping in *addr, or 0. Vendor quirk kept: the descriptor stays open
 * while the file is mapped (closed by nmime_munmapfile). */
int nmime_mmapfile( char *file, void **addr )
{
    if ( file == NULL || *file == '\0' ) {
        puts( "NMIME: datafile name error!" );
        return 0;
    }
    s_fd = open( file, O_RDWR );
    if ( s_fd == -1 ) {
        printf( "NMIME: cann't open \"%s\"!\n", file );
        return 0;
    }
    s_size = lseek( s_fd, 0, SEEK_END );
    *addr = mmap( 0, s_size, PROT_READ | PROT_WRITE, MAP_SHARED, s_fd, 0 );
    if ( *addr == MAP_FAILED ) {
        printf( "---- errorno=%d\n", errno );
        printf( "NMIME: mmap file \"%s\" exception!!\n ", file );
        close( s_fd );
        return 0;
    }
    return 1;
}
