/*
 * libnmime_bihua.so.1 (NP1501): the stroke-count lookup (nmime_bihua.h). Reconstructed
 * from the vendor binary; the definitions follow the vendor's .text order. The messages
 * are the vendor's (spelling included).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "nmime_bihua.h"

static int s_maxStroke;                 /* N (16 bits read) */
static unsigned short *s_index;         /* the list offsets, then the end of the file */
static FILE *s_fp;
static int s_headerSize;                /* the first list offset (16 bits read) */

int bihua_getMaxStrokeCount( void )
{
    return s_maxStroke;
}

/* Residue: the vendor loads p[0] with a sign-extending lh before the start test and
 * masks it afterwards; ours loads it zero-extended (15 lines, 4 bytes longer). Probes
 * reproduce lh + andi only with a short source value, which then also changes the start
 * load; no form tried gives both. */
int bihua_getCharsBufferSize( int strokes )
{
    unsigned short *p;
    int start, end;

    if ( strokes > s_maxStroke ) {
        puts( "BIHUA_ENGINE: max counts exceed boardary!" );
        return 0;
    }
    p = &s_index[strokes];
    start = p[-1];
    if ( start == 0 )
        return 0;
    /* No characters with one more stroke: the next count's start (quirk: the one after
     * that is not tried). */
    end = p[0];
    if ( end == 0 )
        end = p[1];
    return end - start;
}

/* Residue: the same p[0] load as in bihua_getCharsBufferSize (24 lines, the branch
 * offsets included; same size). The copy pointer `d` is the vendor's (it keeps `out` in
 * its own register). */
int BIHUA_GetCharsByStrokeCnt( int strokes, char *out )
{
    unsigned short *p;
    int start, size;
    unsigned short end;
    char *buf, *q, *d;

    if ( out == NULL ) {
        puts( "BIHUA_ENGINE: buffer for output chars is NULL!" );
        return 0;
    }
    if ( strokes > s_maxStroke ) {
        printf( "BIHUA_ENGINE: max counts exceed boardary! Max=%d.\n", s_maxStroke );
        return 0;
    }
    p = &s_index[strokes];
    start = p[-1];
    end = p[0];
    if ( start == 0 )
        return 0;
    if ( end == 0 )
        end = p[1];
    /* The vendor's arithmetic: size is 0x40 short of the list's size and the 0x40 is
     * added back below. */
    start += 0x40;
    fseek( s_fp, start, SEEK_SET );
    size = end - start;
    buf = (char *)malloc( size + 0x42 );
    if ( buf == NULL ) {
        puts( "----BIHUA_GetCharsByStrokeCnt: malloc memory fail, return!" );
        return 0;
    }
    memset( buf, 0, size + 0x42 );
    fread( buf, size + 0x40, 1, s_fp );
    /* 3-byte records to GBK pairs; private glyphs keep their 0xff prefix. */
    d = out;
    q = buf;
    while ( *q != 0 ) {
        if ( *q == (char)0xff ) {
            memcpy( d, q, 3 );
            q += 3;
            d += 3;
        } else {
            memcpy( d, q, 2 );
            q += 3;
            d += 2;
        }
    }
    *d = 0;
    free( buf );
    return ( size + 0x40 - 3 ) / 3;
}

int BIHUA_Uninitialize( void )
{
    if ( s_fp != NULL ) {
        fclose( s_fp );
        s_fp = NULL;
    }
    if ( s_index != NULL ) {
        free( s_index );
        s_index = NULL;
    }
    s_maxStroke = 0;
    s_headerSize = 0;
    return 1;
}

/* Residue: `end = 0` scheduled into memset's delay slot, and the vendor addresses the
 * last index entry as &s_index[N - 1] + 2 bytes where ours folds it to &s_index[N]
 * (every source form tried folds); 18 lines, same size. */
int BIHUA_Initialize( void )
{
    unsigned short end = 0;
    char path[512];
    int ret = 1;
    int size;

    if ( s_fp == NULL ) {
        memset( path, 0, sizeof( path ) );
        strcpy( path, getenv( "OPIEDIR" ) );
        strcat( path, "/3rdParty/" );
        strcat( path, "bihua.mb" );
        s_fp = fopen( path, "rb" );
        if ( s_fp == NULL ) {
            printf( "BIHUA_engine: open %s fail!\n", path );
            printf( "BIHUA_engine: errno=%d !\n", errno );
            return 0;
        }
        fseek( s_fp, 0x40, SEEK_SET );
        fread( &s_maxStroke, 2, 1, s_fp );
        fread( &s_headerSize, 2, 1, s_fp );
        size = s_headerSize - 2;
        s_index = (unsigned short *)malloc( size );
        if ( s_index == NULL ) {
            fclose( s_fp );     /* quirk: s_fp is left set */
            return 0;
        }
        memset( s_index, 0, size );
        fseek( s_fp, -2, SEEK_CUR );
        fread( s_index, size, 1, s_fp );
        /* The end of the last list: the end of the file, into the slot after the N
         * offsets (byte copies: the vendor's memcpy to an unaligned char address). */
        fseek( s_fp, 0, SEEK_END );
        end = ftell( s_fp ) - 0x40;
        memcpy( (char *)s_index + ( s_maxStroke - 1 ) * 2 + 2, &end, 2 );
    }
    return ret;
}
