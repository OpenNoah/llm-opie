/*
 * libnmime_bushou.so.1 (NP1501): the radical lookup (nmime_bushou.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order. The messages
 * are the vendor's (spelling included).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nmime_bushou.h"

#define PART_OFFSET( p )  ( *(unsigned int *)(p)->offset & 0xffffff )

static FILE *s_fp;
static unsigned short s_maxStroke;      /* N */
static unsigned short *s_index;         /* N + 1 offsets (the last: end of the parts) */

unsigned short BUSHOU_GetPartMaxNum( void )
{
    return s_maxStroke;
}

int BUSHOU_GetPartBufSizeByStrokeCnt( int strokes )
{
    unsigned short *p;
    int start, end;

    if ( s_fp == NULL ) {
        puts( " BUSHOU_ENGINE: file pointer is null" );
        return 0;
    }
    if ( strokes > s_maxStroke ) {
        puts( " BUSHOU_ENGINE: stroke count of part exceed boardary!" );
        return 0;
    }
    p = &s_index[strokes];
    start = p[-1];
    if ( start == 0 )
        return 0;
    end = p[0];
    if ( end == 0 ) {
        /* No radicals with one more stroke: the next count's start (quirk: the one
         * after that is not tried; past N, 0 - start). */
        if ( strokes + 1 > s_maxStroke )
            end = 0;
        else
            end = p[1];
    }
    return end - start;
}

int BUSHOU_GetPartNumByStrokeCnt( int strokes )
{
    return BUSHOU_GetPartBufSizeByStrokeCnt( strokes ) / sizeof( BushouPart );
}

/* Residue: block layout. gcc gives the rest < count - 1 test even odds and puts the
 * counting loop inline; the vendor's has the lookahead loop inline (same instructions
 * otherwise; about 17 source forms tried). */
int BUSHOU_GetCharsBufferSize( BushouPart *part, int rest )
{
    unsigned int start = 0;
    unsigned int next = 0;
    char rec[3] = { 0 };
    int i, n;

    if ( s_fp == NULL ) {
        puts( " database isn't opened!" );
        return 0;
    }
    if ( part == NULL ) {
        puts( " partInfo pointer if NULL!" );
        return 0;
    }
    if ( rest >= part->count ) {
        puts( " input rest-part count exceed boudary!" );
        return 0;
    }
    fseek( s_fp, PART_OFFSET( part ) + 0x40 + rest * 3, SEEK_SET );
    fread( &start, 3, 1, s_fp );
    if ( start == 0 )
        return 0;
    if ( rest < part->count - 1 ) {
        fread( &next, 3, 1, s_fp );
        /* The size is the distance to the next non-empty list (quirk: but only when the
         * next entry is empty; otherwise the list is counted below, as for the last). */
        if ( next == 0 ) {
            for ( i = rest + 2; i < part->count; i++ ) {
                fread( &next, 3, 1, s_fp );
                if ( next != 0 )
                    return ( next & 0xffffff ) - ( start & 0xffffff );
            }
        }
    }
    fseek( s_fp, start + 0x40, SEEK_SET );
    n = 0;
    while ( fread( rec, 3, 1, s_fp ) && rec[0] != 0 )
        n++;
    return n * 3 + 3;
}

int BUSHOU_GetCharsByRestCount( BushouPart *part, int rest, char *out )
{
    int start = 0;
    int size;
    char *buf, *p, *q;

    if ( s_fp == NULL ) {
        puts( " database isn't opened!" );
        return 0;
    }
    if ( part == NULL ) {
        puts( " partInfo pointer if NULL!" );
        return 0;
    }
    if ( out == NULL )
        puts( " OutBuf for chars is NULL!" );     /* quirk: goes on */
    if ( rest >= part->count ) {
        puts( " input rest-part count exceed boudary!" );
        return 0;
    }
    size = BUSHOU_GetCharsBufferSize( part, rest );
    if ( size == 0 )
        return 0;
    fseek( s_fp, PART_OFFSET( part ) + 0x40, SEEK_SET );
    fseek( s_fp, rest * 3, SEEK_CUR );
    fread( &start, 3, 1, s_fp );
    if ( start == 0 )
        return 0;
    fseek( s_fp, start + 0x40, SEEK_SET );
    fread( out, size, 1, s_fp );
    buf = (char *)malloc( size );
    if ( buf != NULL ) {
        memcpy( buf, out, size );
        memset( out, 0, size );
        /* 3-byte records to GBK pairs; private glyphs keep their 0xff prefix. */
        p = buf;
        q = out;
        while ( *p != 0 ) {
            if ( *p == (char)0xff ) {
                memcpy( q, p, 3 );
                p += 3;
                q += 3;
            } else {
                memcpy( q, p, 2 );
                p += 3;
                q += 2;
            }
        }
        free( buf );
    }
    return size / 3 - 1;
}

int BUSHOU_GetPartByStrokeCount( int strokes, BushouPart *parts )
{
    int start, size;

    if ( s_fp == NULL )
        return 0;
    if ( parts == NULL ) {
        puts( " partInfo buffer is NULL." );
        return 0;
    }
    if ( strokes > s_maxStroke ) {
        printf( " stroke count exceed MAX VALUE %d.\n", s_maxStroke );
        return 0;
    }
    start = s_index[strokes - 1];
    if ( start == 0 )
        return 0;
    size = BUSHOU_GetPartBufSizeByStrokeCnt( strokes );
    if ( size <= 0 )
        return 0;
    fseek( s_fp, start + 0x40, SEEK_SET );
    fread( parts, size, 1, s_fp );
    return size / sizeof( BushouPart ) - 1;
}

int BUSHOU_Uninitialise( void )
{
    if ( s_fp != NULL ) {
        fclose( s_fp );
        s_fp = NULL;
    }
    if ( s_index != NULL ) {
        free( s_index );
        s_index = NULL;
    }
    return 1;
}

int BUSHOU_Initialise( void )
{
    BushouPart first;
    char path[512];

    if ( s_fp != NULL )
        return 1;
    memset( path, 0, sizeof( path ) );
    strcpy( path, getenv( "OPIEDIR" ) );
    strcat( path, "/3rdParty/" );
    strcat( path, "bushou.mb" );
    s_fp = fopen( path, "rb" );
    if ( s_fp == NULL ) {
        puts( " Can't open database file!" );
        return 0;
    }
    fseek( s_fp, 0x40, SEEK_SET );
    fread( &s_maxStroke, 2, 1, s_fp );
    s_index = (unsigned short *)malloc( s_maxStroke * 2 + 2 );
    if ( s_index == NULL ) {
        puts( " malloc partIndex fail!." );
        fclose( s_fp );
        s_fp = NULL;
        return 0;
    }
    memset( s_index, 0, s_maxStroke * 2 + 2 );
    fread( s_index, s_maxStroke * 2, 1, s_fp );
    /* The end of the index: the first part entry's table offset (low 16 bits). */
    memset( &first, 0, sizeof( first ) );
    fseek( s_fp, 0, SEEK_CUR );
    fread( &first, 8, 1, s_fp );
    memcpy( &s_index[s_maxStroke], first.offset, 2 );
    return 1;
}
