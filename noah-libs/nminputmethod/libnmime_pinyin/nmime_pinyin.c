/*
 * libnmime_pinyin.so.1 (NP1501), second object: the pinyin and association lookups
 * (nmime_pinyin.h). Reconstructed from the vendor binary; the definitions follow the
 * vendor's .text order.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nmime_pinyin.h"

char ImeLock;
char ImeNo;

static int s_refcnt;                    /* NMIME_InitDataEngine/..1 calls not undone */
static int s_lxLen;                     /* the last association string: its length */
static int s_lxOff;                     /* and its offset in lianXiang.mb */
static unsigned char s_input[10];       /* the typed syllable (or the GBK character) */
static unsigned char s_entry[10];       /* the index entry being compared */
static int s_inCount;                   /* letters in s_input */
static int s_off;                       /* the candidate offset of s_entry */
static unsigned char *s_pyData;         /* quanPin.mb */
static unsigned char *s_lxData;         /* lianXiang.mb */

/* quanPin.mb index entry `i` into s_entry/s_off. */
#define READ_PY_INDEX( i ) \
    { \
        unsigned short pos = 0x42 + ( i ) * 8; \
        memcpy( s_entry, s_pyData + pos, 6 ); \
        memcpy( off, s_pyData + pos + 6, 2 ); \
        s_off = off[0] + ( off[1] << 8 ); \
    }

/* lianXiang.mb entry `i` into s_entry/s_off. */
#define READ_LX_INDEX( i ) \
    { \
        unsigned char *p = s_lxData + 0x43 + ( i ) * 5; \
        s_entry[0] = p[0]; \
        s_entry[1] = p[1]; \
        memcpy( off, p + 2, 3 ); \
        s_off = off[0] + ( off[1] << 8 ) + ( off[2] << 16 ); \
    }

/* s_input against s_entry: 1 equal, 2 s_input is a proper prefix of s_entry, 3 s_input
 * sorts before s_entry, 4 after it (or s_entry is a proper prefix of s_input). */
static unsigned char nmime_compare( void )
{
    unsigned char i;
    for ( i = 0; s_input[i] != 0; i++ ) {
        if ( s_entry[i] == 0 )
            return 4;
        if ( s_input[i] != s_entry[i] )
            return s_input[i] < s_entry[i] ? 3 : 4;
    }
    if ( s_entry[i] == 0 )
        return 1;
    return 2;
}

void NMIME_InitAllBuff( void )
{
    int i;
    for ( i = 0; i < 10; i++ ) {
        s_input[i] = 0;
        s_entry[i] = 0;
    }
    s_inCount = 0;
}

/* Binary search of s_input in the quanPin.mb index. Found: the syllable into `py`, its
 * candidates into `cands`. A prefix of syllables (or not found, at the end): only the
 * syllable into `py`. */
static void nmime_search( char *py, char *cands )
{
    unsigned char cnt[2];
    unsigned char off[2];
    char buf[1024];
    unsigned short count, low, high, mid;
    int state = 0;

    memset( buf, 0, sizeof( buf ) );
    memcpy( cnt, s_pyData + 0x40, 2 );
    count = cnt[0] + ( cnt[1] << 8 );
    low = 0;
    high = count - 1;
    mid = 0;
    while ( state == 0 ) {
        if ( low + 1 == high ) {
            READ_PY_INDEX( mid + 1 );
            switch ( nmime_compare() ) {
            case 1:
                state = 1;
                break;
            case 2:
                state = 2;
                break;
            default:
                state = 3;
                break;
            }
            break;
        }
        mid = ( low + high ) / 2;
        READ_PY_INDEX( mid );
        switch ( nmime_compare() ) {
        case 1:
            state = 1;
            break;
        case 2:
            /* a prefix: back to the first syllable it starts */
            while ( nmime_compare() != 4 ) {
                mid--;
                READ_PY_INDEX( mid );
            }
            mid++;
            READ_PY_INDEX( mid );
            switch ( nmime_compare() ) {
            case 1:
                state = 1;
                break;
            case 2:
            case 3:
                state = 2;
                break;
            }
            break;
        case 3:
            high = mid;
            break;
        case 4:
            if ( mid < count )
                low = mid;
            else
                state = 3;
            break;
        }
    }
    if ( state == 2 ) {
        strcpy( py, (char *)s_input );
    } else if ( state == 3 ) {
        strcpy( py, (char *)s_input );
    } else if ( state == 1 ) {
        s_off += 0x40;
        memcpy( buf, s_pyData + s_off, 1000 );
        strcpy( cands, buf );
        strcpy( py, (char *)s_input );
    }
}

/* Vendor quirk kept: frees the quanPin.mb buffer, which NMIME_InitDataEngine1 does not
 * load, and leaves the pointers set. */
void NMIME_UninitDataEngine1( void )
{
    if ( s_refcnt < 2 ) {
        free( s_pyData );
        nmime_munmapfile( s_lxData );
        s_refcnt = 0;
    } else {
        s_refcnt--;
    }
}

void NMIME_UninitDataEngine( void )
{
    free( s_pyData );
    s_pyData = 0;
    if ( s_refcnt < 2 ) {
        nmime_munmapfile( s_lxData );
        s_lxData = 0;
        s_refcnt = 0;
    } else {
        s_refcnt--;
    }
}

void NMIME_InitDataEngine1( void )
{
    char path[512];

    if ( s_refcnt != 0 ) {
        s_refcnt++;
        return;
    }
    memset( path, 0, sizeof( path ) );
    memset( path, 0, sizeof( path ) );  /* vendor quirk: twice */
    strcat( path, "/mnt/Settings/lianXiang.mb" );
    if ( nmime_mmapfile( path, (void **)&s_lxData ) )
        s_refcnt++;
    else
        puts( "NMIME_InitDataEngine fail..." );
}

void NMIME_InitDataEngine( void )
{
    char path[512];
    FILE *fp;
    int size;

    memset( path, 0, sizeof( path ) );
    NMIME_InitAllBuff();
    strcpy( path, getenv( "OPIEDIR" ) );
    strcat( path, "/3rdParty/" );
    strcat( path, "quanPin.mb" );
    fp = fopen( path, "rb" );
    if ( fp == NULL ) {
        printf( "NMIME_InitDataEngine: open %s error!\n ", path );
    } else {
        fseek( fp, 0, SEEK_END );
        size = ftell( fp );
        fseek( fp, 0, SEEK_SET );
        s_pyData = malloc( size + 4 );
        memset( s_pyData, 0, size + 4 );
        fread( s_pyData, 1, size, fp );
        fclose( fp );
    }
    if ( s_refcnt != 0 ) {
        s_refcnt++;
        return;
    }
    memset( path, 0, sizeof( path ) );
    strcat( path, "/mnt/Settings/lianXiang.mb" );
    if ( nmime_mmapfile( path, (void **)&s_lxData ) )
        s_refcnt++;
    else
        puts( "NMIME_InitDataEngine fail..." );
}

void NMIME_UpdateLianXiangLib( int index )
{
    if ( s_refcnt == 0 )
        NMIME_InitDataEngine();
    if ( index > 0 && index < s_lxLen / 2 ) {
        unsigned char tmp[3] = { 0 };
        unsigned char *p = s_lxData + s_lxOff;
        memcpy( tmp, p + index * 2, 2 );
        memmove( p + 2, p, index * 2 );
        memcpy( p, tmp, 2 );
        s_lxLen = 0;
        s_lxOff = 0;
    }
}

/* Binary search of the character `ch` in lianXiang.mb (nmime_search's shape). */
void NMIME_LianXiangImeApp( unsigned short ch, char *key, char *cands )
{
    unsigned char cnt[3];
    unsigned char off[3];
    char buf[1024];
    unsigned int count, low, high, mid;
    int state = 0;

    memset( buf, 0, sizeof( buf ) );
    if ( s_refcnt == 0 )
        NMIME_InitDataEngine();
    NMIME_InitAllBuff();
    if ( ch == 0x1003 )
        return;
    memcpy( cnt, s_lxData + 0x40, 3 );
    count = cnt[0] + ( cnt[1] << 8 ) + ( cnt[2] << 16 );
    s_input[1] = ch >> 8;
    s_input[0] = ch;
    low = 0;
    high = count - 1;
    mid = 0;
    while ( state == 0 ) {
        if ( low + 1 == high ) {
            READ_LX_INDEX( mid + 1 );
            switch ( nmime_compare() ) {
            case 1:
                state = 1;
                break;
            case 2:
                state = 2;
                break;
            default:
                state = 3;
                break;
            }
            break;
        }
        mid = ( low + high ) / 2;
        READ_LX_INDEX( mid );
        switch ( nmime_compare() ) {
        case 1:
            state = 1;
            break;
        case 2:
            while ( nmime_compare() != 4 ) {
                mid--;
                READ_LX_INDEX( mid );
            }
            mid++;
            READ_LX_INDEX( mid );
            switch ( nmime_compare() ) {
            case 1:
                state = 1;
                break;
            case 2:
            case 3:
                state = 2;
                break;
            }
            break;
        case 3:
            high = mid;
            break;
        case 4:
            if ( mid < count )
                low = mid;
            else
                state = 3;
            break;
        }
    }
    switch ( state ) {
    case 1:
        s_off += 0x40;
        memcpy( buf, s_lxData + s_off, 1000 );
        s_lxOff = s_off;
        s_lxLen = strlen( buf );
        strcpy( key, (char *)s_input );
        strcpy( cands, buf );
        break;
    case 2:
    case 3:
        NMIME_InitAllBuff();
        break;
    }
}

int NMIME_PLianXiangImeKeyApp( unsigned short key, char *py, char *cands )
{
    unsigned char had = s_inCount;

    if ( s_refcnt == 0 )
        NMIME_InitDataEngine();
    if ( (unsigned short)( key - 'a' ) < 26 ) {
        /* the buffer holds a GBK character from an association lookup */
        if ( (signed char)s_input[0] < 0 )
            NMIME_InitAllBuff();
        if ( s_inCount < 6 )
            s_input[s_inCount] = key;
        else
            s_inCount = 5;
        s_inCount++;
        nmime_search( py, cands );
    } else if ( key == 0x1003 ) {
        if ( s_inCount > 0 )
            s_inCount--;
        s_input[s_inCount] = 0;
        if ( s_input[0] != 0 )
            nmime_search( py, cands );
    }
    return had != 0;
}
